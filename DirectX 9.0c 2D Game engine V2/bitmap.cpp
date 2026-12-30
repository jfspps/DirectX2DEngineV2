#include <io.h>

#include "lib.h"
#include "bitmap.h"

int createBitmap(BITMAP_IMAGE_PTR image, int x, int y, int width, int height, int bpp) {
  // this function is used to intialize a bitmap, 8 or 16 bit

  // allocate the memory
  if (!(image->buffer = (UCHAR * ) malloc(width * height * (bpp >> 3))))
    return (0);

  // initialize variables
  image->state = BITMAP_STATE_ALIVE;
  image->attr = 0;
  image->width = width;
  image->height = height;
  image->bpp = bpp;
  image->x = x;
  image->y = y;
  image->num_bytes = width * height * (bpp >> 3);

  // clear memory out
  memset(image->buffer, 0, width * height * (bpp >> 3));

  return (1);

}

int destroyBitmap(BITMAP_IMAGE_PTR image) {
  // this function releases the memory associated with a bitmap

  if (image && image->buffer) {
    // free memory and reset vars
    free(image->buffer);

    // set all vars in structure to 0
    memset(image, 0, sizeof(BITMAP_IMAGE));

    return (1);

  } else // invalid entry pointer of the object wasn't initialized
    return (0);

}

int drawBitmap(BITMAP_IMAGE_PTR source_bitmap, UCHAR * dest_buffer, int lpitch, int transparent) {
  // this function draws the bitmap onto the destination memory surface
  // if transparent is 1 then color 0 (8bit) or 0.0.0 (16bit) will be transparent
  // note this function does NOT clip, so be carefull!!!

  // test if this bitmap is loaded
  if (!(source_bitmap->attr & BITMAP_ATTR_LOADED))
    return (0);

  UCHAR * dest_addr, // starting address of bitmap in destination
    * source_addr; // starting adddress of bitmap data in source

  UCHAR pixel; // used to hold pixel value

  int index, // looping vars
  pixel_x;

  // compute starting destination address
  dest_addr = dest_buffer + source_bitmap->y * lpitch + source_bitmap->x;

  // compute the starting source address
  source_addr = source_bitmap->buffer;

  // is this bitmap transparent
  if (transparent) {
    // copy each line of bitmap into destination with transparency
    for (index = 0; index < source_bitmap->height; index++) {
      // copy the memory
      for (pixel_x = 0; pixel_x < source_bitmap->width; pixel_x++) {
        if ((pixel = source_addr[pixel_x]) != 0)
          dest_addr[pixel_x] = pixel;

      }

      // advance all the pointers
      dest_addr += lpitch;
      source_addr += source_bitmap->width;

    }
  } else {
    // non-transparent version
    // copy each line of bitmap into destination

    for (index = 0; index < source_bitmap->height; index++) {
      // copy the memory
      memcpy(dest_addr, source_addr, source_bitmap->width);

      // advance all the pointers
      dest_addr += lpitch;
      source_addr += source_bitmap->width;

    }

  }

  return (1);

}

int drawBitmap16(BITMAP_IMAGE_PTR source_bitmap, UCHAR * dest_buffer, int lpitch, int transparent) {
  // this function draws the bitmap onto the destination memory surface
  // if transparent is 1 then color 0 (8bit) or 0.0.0 (16bit) will be transparent
  // note this function does NOT clip, so be carefull!!!

  // test if this bitmap is loaded
  if (!(source_bitmap->attr & BITMAP_ATTR_LOADED))
    return (0);

  USHORT * dest_addr, // starting address of bitmap in destination
    * source_addr; // starting adddress of bitmap data in source

  USHORT pixel; // used to hold pixel value

  int index, // looping vars
  pixel_x,
  lpitch_2 = lpitch >> 1; // lpitch in USHORT terms

  // compute starting destination address
  dest_addr = ((USHORT * ) dest_buffer) + source_bitmap->y * lpitch_2 + source_bitmap->x;

  // compute the starting source address
  source_addr = (USHORT * ) source_bitmap->buffer;

  // is this bitmap transparent
  if (transparent) {
    // copy each line of bitmap into destination with transparency
    for (index = 0; index < source_bitmap->height; index++) {
      // copy the memory
      for (pixel_x = 0; pixel_x < source_bitmap->width; pixel_x++) {
        if ((pixel = source_addr[pixel_x]) != 0)
          dest_addr[pixel_x] = pixel;

      }

      // advance all the pointers
      dest_addr += lpitch_2;
      source_addr += source_bitmap->width;

    }
  } else {
    // non-transparent version
    // copy each line of bitmap into destination

    int source_bytes_per_line = source_bitmap->width * 2;

    for (index = 0; index < source_bitmap->height; index++) {
      // copy the memory
      memcpy(dest_addr, source_addr, source_bytes_per_line);

      // advance all the pointers
      dest_addr += lpitch_2;
      source_addr += source_bitmap->width;

    }

  }

  return (1);

}

int loadImageBitmap(BITMAP_IMAGE_PTR image, // bitmap image to load with data
  BITMAP_FILE_PTR bitmap, // bitmap to scan image data from
  int cx, int cy, // cell or absolute pos. to scan image from
  int mode) // if 0 then cx,cy is cell position, else
// cx,cy are absolute coords
{
  // this function extracts a bitmap out of a bitmap file

  // is this a valid bitmap
  if (!image)
    return (0);

  UCHAR * source_ptr, // working pointers
    * dest_ptr;

  // test the mode of extraction, cell based or absolute
  if (mode == BITMAP_EXTRACT_MODE_CELL) {
    // re-compute x,y
    cx = cx * (image->width + 1) + 1;
    cy = cy * (image->height + 1) + 1;
  }

  // extract bitmap data
  source_ptr = bitmap->buffer +
    cy * bitmap->bitmapinfoheader.biWidth + cx;

  // assign a pointer to the bimap image
  dest_ptr = (UCHAR * ) image->buffer;

  // iterate thru each scanline and copy bitmap
  for (int index_y = 0; index_y < image->height; index_y++) {
    // copy next line of data to destination
    memcpy(dest_ptr, source_ptr, image->width);

    // advance pointers
    dest_ptr += image->width;
    source_ptr += bitmap->bitmapinfoheader.biWidth;
  }

  // set state to loaded
  image->attr |= BITMAP_ATTR_LOADED;

  return (1);

}

int loadImageBitmap16(BITMAP_IMAGE_PTR image, // bitmap image to load with data
  BITMAP_FILE_PTR bitmap, // bitmap to scan image data from
  int cx, int cy, // cell or absolute pos. to scan image from
  int mode) // if 0 then cx,cy is cell position, else
// cx,cy are absolute coords
{
  // this function extracts a 16-bit bitmap out of a 16-bit bitmap file

  // is this a valid bitmap
  if (!image)
    return (0);

  // must be a 16bit bitmap
  USHORT * source_ptr, // working pointers
    * dest_ptr;

  // test the mode of extraction, cell based or absolute
  if (mode == BITMAP_EXTRACT_MODE_CELL) {
    // re-compute x,y
    cx = cx * (image->width + 1) + 1;
    cy = cy * (image->height + 1) + 1;
  }

  // extract bitmap data
  source_ptr = (USHORT * ) bitmap->buffer +
    cy * bitmap->bitmapinfoheader.biWidth + cx;

  // assign a pointer to the bimap image
  dest_ptr = (USHORT * ) image->buffer;

  int bytes_per_line = image->width * 2;

  // iterate thru each scanline and copy bitmap
  for (int index_y = 0; index_y < image->height; index_y++) {
    // copy next line of data to destination
    memcpy(dest_ptr, source_ptr, bytes_per_line);

    // advance pointers
    dest_ptr += image->width;
    source_ptr += bitmap->bitmapinfoheader.biWidth;
  }

  // set state to loaded
  image->attr |= BITMAP_ATTR_LOADED;

  return (1);

}

int scrollBitmap(BITMAP_IMAGE_PTR image, int dx, int dy) {
  // this function scrolls a bitmap

  BITMAP_IMAGE temp_image; // temp image buffer

  // are the parms valid
  if (!image || (dx == 0 && dy == 0))
    return (0);

  // scroll on x-axis first
  if (dx != 0) {
    // step 1: normalize scrolling amount
    dx %= image->width;

    // step 2: which way?
    if (dx > 0) {
      // scroll right
      // create bitmap to hold region that is scrolled around
      createBitmap( &temp_image, 0, 0, dx, image->height, image->bpp);

      // copy region we are going to scroll and wrap around
      copyBitmap( &temp_image, 0, 0,
        image, image->width - dx, 0,
        dx, image->height);

      // set some pointers up
      UCHAR * source_ptr = image->buffer; // start of each line
      int shift = (image->bpp >> 3) * dx;

      // now scroll image to right "scroll" pixels
      for (int y = 0; y < image->height; y++) {
        // scroll the line over
        memmove(source_ptr + shift, source_ptr, (image->width - dx) * (image->bpp >> 3));

        // advance to the next line
        source_ptr += ((image->bpp >> 3) * image->width);
      }

      // and now copy it back
      copyBitmap(image, 0, 0, &temp_image, 0, 0,
        dx, image->height);

    } else {
      // scroll left
      dx = -dx; // invert sign

      // create bitmap to hold region that is scrolled around
      createBitmap( &temp_image, 0, 0, dx, image->height, image->bpp);

      // copy region we are going to scroll and wrap around
      copyBitmap( &temp_image, 0, 0,
        image, 0, 0,
        dx, image->height);

      // set some pointers up
      UCHAR * source_ptr = image->buffer; // start of each line
      int shift = (image->bpp >> 3) * dx;

      // now scroll image to left "scroll" pixels
      for (int y = 0; y < image->height; y++) {
        // scroll the line over
        memmove(source_ptr, source_ptr + shift, (image->width - dx) * (image->bpp >> 3));

        // advance to the next line
        source_ptr += ((image->bpp >> 3) * image->width);
      }

      // and now copy it back
      copyBitmap(image, image->width - dx, 0, &temp_image, 0, 0,
        dx, image->height);

    }
  }

  return (1);
}

int copyBitmap(BITMAP_IMAGE_PTR dest_bitmap, int dest_x, int dest_y,
  BITMAP_IMAGE_PTR source_bitmap, int source_x, int source_y,
  int width, int height) {
  // this function copies a bitmap from one source to another

  // make sure the pointers are at least valid
  if (!dest_bitmap || !source_bitmap)
    return (0);

  // do some computations
  int bytes_per_pixel = (source_bitmap->bpp >> 3);

  // create some pointers
  UCHAR * source_ptr = source_bitmap->buffer + (source_x + source_y * source_bitmap->width) * bytes_per_pixel;
  UCHAR * dest_ptr = dest_bitmap->buffer + (dest_x + dest_y * dest_bitmap->width) * bytes_per_pixel;

  // now copying is easy :)
  for (int y = 0; y < height; y++) {
    // copy this line
    memcpy(dest_ptr, source_ptr, bytes_per_pixel * width);

    // advance the pointers
    source_ptr += (source_bitmap->width * bytes_per_pixel);
    dest_ptr += (dest_bitmap->width * bytes_per_pixel);
  }

  return (1);

}

int loadBitmapFile(BITMAP_FILE_PTR bitmap, char * filename) {
  // this function opens a bitmap file and loads the data into bitmap

  int file_handle, // the file handle
  index; // looping index

  UCHAR * temp_buffer = NULL; // used to convert 24 bit images to 16 bit
  OFSTRUCT file_data; // the file data information

  // open the file if it exists
  if ((file_handle = OpenFile(filename, &file_data, OF_READ)) == -1)
    return (0);

  // now load the bitmap file header
  _lread(file_handle, &bitmap->bitmapfileheader, sizeof(BITMAPFILEHEADER));

  // test if this is a bitmap file
  if (bitmap->bitmapfileheader.bfType != BITMAP_ID) {
    // close the file
    _lclose(file_handle);

    // return error
    return (0);
  }

  // now we know this is a bitmap, so read in all the sections

  // first the bitmap infoheader

  // now load the bitmap file header
  _lread(file_handle, &bitmap->bitmapinfoheader, sizeof(BITMAPINFOHEADER));

  // now load the color palette if there is one
  if (bitmap->bitmapinfoheader.biBitCount == 8) {
    _lread(file_handle, &bitmap->palette, MAX_COLORS_PALETTE * sizeof(PALETTEENTRY));

    // now set all the flags in the palette correctly and fix the reversed
    // BGR RGBQUAD data format
    for (index = 0; index < MAX_COLORS_PALETTE; index++) {
      // reverse the red and green fields
      int temp_color = bitmap->palette[index].peRed;
      bitmap->palette[index].peRed = bitmap->palette[index].peBlue;
      bitmap->palette[index].peBlue = temp_color;

      // always set the flags word to this
      bitmap->palette[index].peFlags = PC_NOCOLLAPSE;
    }

  }

  // finally the image data itself
  _lseek(file_handle, -(int)(bitmap->bitmapinfoheader.biSizeImage), SEEK_END);

  // now read in the image
  if (bitmap->bitmapinfoheader.biBitCount == 8 || bitmap->bitmapinfoheader.biBitCount == 16) {
    // delete the last image if there was one
    if (bitmap->buffer)
      free(bitmap->buffer);

    // allocate the memory for the image
    if (!(bitmap->buffer = (UCHAR * ) malloc(bitmap->bitmapinfoheader.biSizeImage))) {
      // close the file
      _lclose(file_handle);

      // return error
      return (0);
    }

    // now read it in
    _lread(file_handle, bitmap->buffer, bitmap->bitmapinfoheader.biSizeImage);

  } else if (bitmap->bitmapinfoheader.biBitCount == 24) {
    // allocate temporary buffer to load 24 bit image
    if (!(temp_buffer = (UCHAR * ) malloc(bitmap->bitmapinfoheader.biSizeImage))) {
      // close the file
      _lclose(file_handle);

      // return error
      return (0);
    }

    // allocate final 16 bit storage buffer
    if (!(bitmap->buffer = (UCHAR * ) malloc(2 * bitmap->bitmapinfoheader.biWidth * bitmap->bitmapinfoheader.biHeight))) {
      // close the file
      _lclose(file_handle);

      // release working buffer
      free(temp_buffer);

      // return error
      return (0);
    }

    // now read the file in
    _lread(file_handle, temp_buffer, bitmap->bitmapinfoheader.biSizeImage);

    // now convert each 24 bit RGB value into a 16 bit value
    for (index = 0; index < bitmap->bitmapinfoheader.biWidth * bitmap->bitmapinfoheader.biHeight; index++) {
      // build up 16 bit color word
      USHORT color;

      // build pixel based on format of directdraw surface
      if (defaultPixelFormat == DD_PIXEL_FORMAT555) {
        // extract RGB components (in BGR order), note the scaling
        UCHAR blue = (temp_buffer[index * 3 + 0] >> 3),
          green = (temp_buffer[index * 3 + 1] >> 3),
          red = (temp_buffer[index * 3 + 2] >> 3);
        // use the 555 macro
        color = _RGB16BIT555(red, green, blue);
      } else if (defaultPixelFormat == DD_PIXEL_FORMAT565) {
        // extract RGB components (in BGR order), note the scaling
        UCHAR blue = (temp_buffer[index * 3 + 0] >> 3),
          green = (temp_buffer[index * 3 + 1] >> 2),
          red = (temp_buffer[index * 3 + 2] >> 3);

        // use the 565 macro
        color = _RGB16BIT565(red, green, blue);

      }

      // write color to buffer
      ((USHORT * ) bitmap->buffer)[index] = color;

    }

    // finally write out the correct number of bits
    bitmap->bitmapinfoheader.biBitCount = 16;

    // release working buffer
    free(temp_buffer);

  } else {
    // serious problem
    return (0);

  }

  #if 0
  // write the file info out
  printf("\nfilename:%s \nsize=%d \nwidth=%d \nheight=%d \nbitsperpixel=%d \ncolors=%d \nimpcolors=%d",
    filename,
    bitmap->bitmapinfoheader.biSizeImage,
    bitmap->bitmapinfoheader.biWidth,
    bitmap->bitmapinfoheader.biHeight,
    bitmap->bitmapinfoheader.biBitCount,
    bitmap->bitmapinfoheader.biClrUsed,
    bitmap->bitmapinfoheader.biClrImportant);
  #endif

  // close the file
  _lclose(file_handle);

  // flip the bitmap
  flipBitmap(bitmap->buffer,
    bitmap->bitmapinfoheader.biWidth * (bitmap->bitmapinfoheader.biBitCount / 8),
    bitmap->bitmapinfoheader.biHeight);

  return (1);

}

int unloadBitmapFile(BITMAP_FILE_PTR bitmap) {
  // this function releases all memory associated with "bitmap"
  if (bitmap->buffer) {
    // release memory
    free(bitmap->buffer);

    // reset pointer
    bitmap->buffer = NULL;

  }

  return (1);

}

int flipBitmap(UCHAR * image, int bytes_per_line, int height) {
  // this function is used to flip bottom-up .BMP images

  UCHAR * buffer; // used to perform the image processing
  int index; // looping index

  // allocate the temporary buffer
  if (!(buffer = (UCHAR * ) malloc(bytes_per_line * height)))
    return (0);

  // copy image to work area
  memcpy(buffer, image, bytes_per_line * height);

  // flip vertically
  for (index = 0; index < height; index++)
    memcpy( &image[((height - 1) - index) * bytes_per_line], &
      buffer[index * bytes_per_line], bytes_per_line);

  // release the memory
  free(buffer);

  return (1);

}

int scanImageBitmap(BITMAP_FILE_PTR bitmap, LPDIRECTDRAWSURFACE7 lpdds, int cx, int cy){
  // this function extracts a bitmap out of a bitmap file

  UCHAR * source_ptr, // working pointers
    * dest_ptr;

  DDSURFACEDESC2 ddsd; //  direct draw surface description

  // get the addr to destination surface memory

  // set size of the structure
  ddsd.dwSize = sizeof(ddsd);

  // lock the display surface
  lpdds->Lock(NULL, &
    ddsd,
    DDLOCK_WAIT | DDLOCK_SURFACEMEMORYPTR,
    NULL);

  // compute position to start scanning bits from
  cx = cx * (ddsd.dwWidth + 1) + 1;
  cy = cy * (ddsd.dwHeight + 1) + 1;

  // extract bitmap data
  source_ptr = bitmap->buffer + cy * bitmap->bitmapinfoheader.biWidth + cx;

  // assign a pointer to the memory surface for manipulation
  dest_ptr = (UCHAR * ) ddsd.lpSurface;

  // iterate thru each scanline and copy bitmap
  for (int index_y = 0; index_y < ddsd.dwHeight; index_y++) {
    // copy next line of data to destination
    memcpy(dest_ptr, source_ptr, ddsd.dwWidth);

    // advance pointers
    dest_ptr += (ddsd.lPitch);
    source_ptr += bitmap->bitmapinfoheader.biWidth;
  }

  // unlock the surface
  lpdds->Unlock(NULL);

  return (1);
}