#include "main.h"

#include "globals.h"

int createBOB(BOB_PTR bob, // the bob to create
  int x, int y, // initial posiiton
  int width, int height, // size of bob
  int num_frames, // number of frames
  int attr, // attrs
  int mem_flags, // memory flags in DD format
  USHORT color_key_value, // default color key
  int bpp) // bits per pixel
{
  // Create the BOB object, note that all BOBs
  // are created as offscreen surfaces in VRAM as the
  // default, if you want to use system memory then
  // set flags equal to:
  // DDSCAPS_SYSTEMMEMORY
  // for video memory you can create either local VRAM surfaces or AGP
  // surfaces via the second set of constants shown below in the regular expression
  // DDSCAPS_VIDEOMEMORY | (DDSCAPS_NONLOCALVIDMEM | DDSCAPS_LOCALVIDMEM )

  DDSURFACEDESC2 ddsd; // used to create surface
  int index; // looping var

  // set state and attributes of BOB
  bob->state = BOB_STATE_ALIVE;
  bob->attr = attr;
  bob->anim_state = 0;
  bob->counter_1 = 0;
  bob->counter_2 = 0;
  bob->max_count_1 = 0;
  bob->max_count_2 = 0;

  bob->curr_frame = 0;
  bob->num_frames = num_frames;
  bob->bpp = bpp;
  bob->curr_animation = 0;
  bob->anim_counter = 0;
  bob->anim_index = 0;
  bob->anim_count_max = 0;
  bob->x = x;
  bob->y = y;
  bob->xv = 0;
  bob->yv = 0;

  // set dimensions of the new bitmap surface
  bob->width = width;
  bob->height = height;

  // set all images to null
  for (index = 0; index < MAX_BOB_FRAMES; index++)
    bob->images[index] = NULL;

  // set all animations to null
  for (index = 0; index < MAX_BOB_ANIMATIONS; index++)
    bob->animations[index] = NULL;

  #if 0
  // make sure surface width is a multiple of 8, some old version of dd like that
  // now, it's unneeded...
  bob->width_fill = ((width % 8 != 0) ? (8 - width % 8) : 0);
  writeError("\nCreate BOB: width_fill=%d", bob->width_fill);
  #endif

  // now create each surface
  for (index = 0; index < bob->num_frames; index++) {
    // set to access caps, width, and height
    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    ddsd.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;

    ddsd.dwWidth = bob->width + bob->width_fill;
    ddsd.dwHeight = bob->height;

    // set surface to offscreen plain
    ddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | mem_flags;

    // create the surfaces, return failure if problem
    if (FAILED(lpdd->CreateSurface(&ddsd,&(bob->images[index]), NULL)))
      return (0);

    // set color key to default color 000
    // note that if this is a 8bit bob then palette index 0 will be
    // transparent by default
    // note that if this is a 16bit bob then RGB value 000 will be
    // transparent
    DDCOLORKEY color_key; // used to set color key
    color_key.dwColorSpaceLowValue = color_key_value;
    color_key.dwColorSpaceHighValue = color_key_value;

    // now set the color key for source blitting
    (bob->images[index])->SetColorKey(DDCKEY_SRCBLT,&color_key);

  }

  return (1);
}

int cloneBOB(BOB_PTR source, BOB_PTR dest) {
  // this function clones a BOB and updates the attr var to reflect that
  // the BOB is a clone and not real, this is used later in the destroy
  // function so a clone doesn't destroy the memory of a real bob

  if ((source && dest) && (source != dest)) {
    // copy the bob data
    memcpy(dest, source, sizeof(BOB));

    // set the clone attribute
    dest->attr |= BOB_ATTR_CLONE;

  } else
    return (0);

  return (1);
}

int destroyBOB(BOB_PTR bob) {
  // destroy the BOB, tests if this is a real bob or a clone
  // if real then release all the memory, otherwise, just resets
  // the pointers to null

  int index; // looping var

  // is this bob valid
  if (!bob)
    return (0);

  // test if this is a clone
  if (bob->attr && BOB_ATTR_CLONE) {
    // null link all surfaces
    for (index = 0; index < MAX_BOB_FRAMES; index++)
      if (bob->images[index])
        bob->images[index] = NULL;

    // release memory for animation sequences
    for (index = 0; index < MAX_BOB_ANIMATIONS; index++)
      if (bob->animations[index])
        bob->animations[index] = NULL;

  } else {
    // destroy each bitmap surface
    for (index = 0; index < MAX_BOB_FRAMES; index++)
      if (bob->images[index])
        (bob->images[index])->Release();

    // release memory for animation sequences
    for (index = 0; index < MAX_BOB_ANIMATIONS; index++)
      if (bob->animations[index])
        free(bob->animations[index]);

  }

  return (1);
}

int drawBOB(BOB_PTR bob, // bob to draw
  LPDIRECTDRAWSURFACE7 dest) // surface to draw the bob on
{
  // draw a bob at the x,y defined in the BOB
  // on the destination surface defined in dest

  RECT dest_rect, // the destination rectangle
  source_rect; // the source rectangle

  // is this a valid bob
  if (!bob)
    return (0);

  // is bob visible
  if (!(bob->attr & BOB_ATTR_VISIBLE))
    return (1);

  // fill in the destination rect
  dest_rect.left = bob->x;
  dest_rect.top = bob->y;
  dest_rect.right = bob->x + bob->width;
  dest_rect.bottom = bob->y + bob->height;

  // fill in the source rect
  source_rect.left = 0;
  source_rect.top = 0;
  source_rect.right = bob->width;
  source_rect.bottom = bob->height;

  // blt to destination surface
  if (FAILED(dest->Blt(&dest_rect, bob->images[bob->curr_frame], &
      source_rect, (DDBLT_WAIT | DDBLT_KEYSRC),
      NULL)))
    return (0);

  return (1);
}

int drawScaledBOB(BOB_PTR bob, int swidth, int sheight, // bob and new dimensions
  LPDIRECTDRAWSURFACE7 dest) // surface to draw the bob on)
{
  // this function draws a scaled bob to the size swidth, sheight

  RECT dest_rect, // the destination rectangle
  source_rect; // the source rectangle

  // is this a valid bob
  if (!bob)
    return (0);

  // is bob visible
  if (!(bob->attr & BOB_ATTR_VISIBLE))
    return (1);

  // fill in the destination rect
  dest_rect.left = bob->x;
  dest_rect.top = bob->y;
  dest_rect.right = bob->x + swidth;
  dest_rect.bottom = bob->y + sheight;

  // fill in the source rect
  source_rect.left = 0;
  source_rect.top = 0;
  source_rect.right = bob->width;
  source_rect.bottom = bob->height;

  // blt to destination surface
  if (FAILED(dest->Blt(&dest_rect, bob->images[bob->curr_frame], &
      source_rect, (DDBLT_WAIT | DDBLT_KEYSRC),
      NULL)))
    return (0);

  return (1);
}

int drawBOB16(BOB_PTR bob, // bob to draw
  LPDIRECTDRAWSURFACE7 dest) // surface to draw the bob on
{
  // draw a bob at the x,y defined in the BOB
  // on the destination surface defined in dest

  RECT dest_rect, // the destination rectangle
  source_rect; // the source rectangle

  // is this a valid bob
  if (!bob)
    return (0);

  // is bob visible
  if (!(bob->attr & BOB_ATTR_VISIBLE))
    return (1);

  // fill in the destination rect
  dest_rect.left = bob->x;
  dest_rect.top = bob->y;
  dest_rect.right = bob->x + bob->width;
  dest_rect.bottom = bob->y + bob->height;

  // fill in the source rect
  source_rect.left = 0;
  source_rect.top = 0;
  source_rect.right = bob->width;
  source_rect.bottom = bob->height;

  // blt to destination surface
  if (FAILED(dest->Blt(&dest_rect, bob->images[bob->curr_frame], &
      source_rect, (DDBLT_WAIT | DDBLT_KEYSRC),
      NULL)))
    return (0);

  return (1);
}

int drawScaledBOB16(BOB_PTR bob, int swidth, int sheight, // bob and new dimensions
  LPDIRECTDRAWSURFACE7 dest) // surface to draw the bob on)
{
  // this function draws a scaled bob to the size swidth, sheight

  RECT dest_rect, // the destination rectangle
  source_rect; // the source rectangle

  // is this a valid bob
  if (!bob)
    return (0);

  // is bob visible
  if (!(bob->attr & BOB_ATTR_VISIBLE))
    return (1);

  // fill in the destination rect
  dest_rect.left = bob->x;
  dest_rect.top = bob->y;
  dest_rect.right = bob->x + swidth;
  dest_rect.bottom = bob->y + sheight;

  // fill in the source rect
  source_rect.left = 0;
  source_rect.top = 0;
  source_rect.right = bob->width;
  source_rect.bottom = bob->height;

  // blt to destination surface
  if (FAILED(dest->Blt(&dest_rect, bob->images[bob->curr_frame], &
      source_rect, (DDBLT_WAIT | DDBLT_KEYSRC),
      NULL)))
    return (0);

  return (1);
}

int loadFrameBOB(BOB_PTR bob, // bob to load with data
  BITMAP_FILE_PTR bitmap, // bitmap to scan image data from
  int frame, // frame to load
  int cx, int cy, // cell or absolute pos. to scan image from
  int mode) // if 0 then cx,cy is cell position, else
// cx,cy are absolute coords
{
  // this function extracts a bitmap out of a bitmap file

  DDSURFACEDESC2 ddsd; //  direct draw surface description

  // is this a valid bob
  if (!bob)
    return (0);

  UCHAR * source_ptr, // working pointers
    * dest_ptr;

  // test the mode of extraction, cell based or absolute
  if (mode == BITMAP_EXTRACT_MODE_CELL) {
    // re-compute x,y
    cx = cx * (bob->width + 1) + 1;
    cy = cy * (bob->height + 1) + 1;
  }

  // extract bitmap data
  source_ptr = bitmap->buffer + cy * bitmap->bitmapinfoheader.biWidth + cx;

  // get the addr to destination surface memory

  // set size of the structure
  ddsd.dwSize = sizeof(ddsd);

  // lock the display surface
  (bob->images[frame])->Lock(NULL, &
    ddsd,
    DDLOCK_WAIT | DDLOCK_SURFACEMEMORYPTR,
    NULL);

  // assign a pointer to the memory surface for manipulation
  dest_ptr = (UCHAR * ) ddsd.lpSurface;

  // iterate thru each scanline and copy bitmap
  for (int index_y = 0; index_y < bob->height; index_y++) {
    // copy next line of data to destination
    memcpy(dest_ptr, source_ptr, bob->width);

    // advance pointers
    dest_ptr += (ddsd.lPitch); // (bob->width+bob->width_fill);
    source_ptr += bitmap->bitmapinfoheader.biWidth;
  }

  // unlock the surface
  (bob->images[frame])->Unlock(NULL);

  // set state to loaded
  bob->attr |= BOB_ATTR_LOADED;

  return (1);
}

int loadFrameBOB16(BOB_PTR bob, // bob to load with data
  BITMAP_FILE_PTR bitmap, // bitmap to scan image data from
  int frame, // frame to load
  int cx, int cy, // cell or absolute pos. to scan image from
  int mode) // if 0 then cx,cy is cell position, else
// cx,cy are absolute coords
{
  // this function extracts a 16-bit bitmap out of a 16-bit bitmap file

  DDSURFACEDESC2 ddsd; //  direct draw surface description

  // is this a valid bob
  if (!bob)
    return (0);

  USHORT * source_ptr, // working pointers
    * dest_ptr;

  // test the mode of extraction, cell based or absolute
  if (mode == BITMAP_EXTRACT_MODE_CELL) {
    // re-compute x,y
    cx = cx * (bob->width + 1) + 1;
    cy = cy * (bob->height + 1) + 1;
  }

  // extract bitmap data
  source_ptr = (USHORT * ) bitmap->buffer + cy * bitmap->bitmapinfoheader.biWidth + cx;

  // get the addr to destination surface memory

  // set size of the structure
  ddsd.dwSize = sizeof(ddsd);

  // lock the display surface
  (bob->images[frame])->Lock(NULL, &
    ddsd,
    DDLOCK_WAIT | DDLOCK_SURFACEMEMORYPTR,
    NULL);

  // assign a pointer to the memory surface for manipulation
  dest_ptr = (USHORT * ) ddsd.lpSurface;

  // iterate thru each scanline and copy bitmap
  for (int index_y = 0; index_y < bob->height; index_y++) {
    // copy next line of data to destination
    memcpy(dest_ptr, source_ptr, (bob->width * 2));

    // advance pointers
    dest_ptr += (ddsd.lPitch >> 1);
    source_ptr += bitmap->bitmapinfoheader.biWidth;
  }

  // unlock the surface
  (bob->images[frame])->Unlock(NULL);

  // set state to loaded
  bob->attr |= BOB_ATTR_LOADED;

  return (1);
}

int animateBOB(BOB_PTR bob) {
  // this function animates a bob, basically it takes a look at
  // the attributes of the bob and determines if the bob is
  // a single frame, multiframe, or multi animation, updates
  // the counters and frames appropriately

  // is this a valid bob
  if (!bob)
    return (0);

  // test the level of animation
  if (bob->attr & BOB_ATTR_SINGLE_FRAME) {
    // current frame always = 0
    bob->curr_frame = 0;
    return (1);
  } else if (bob->attr & BOB_ATTR_MULTI_FRAME) {
    // update the counter and test if its time to increment frame
    if (++bob->anim_counter >= bob->anim_count_max) {
      // reset counter
      bob->anim_counter = 0;

      // move to next frame
      if (++bob->curr_frame >= bob->num_frames)
        bob->curr_frame = 0;
    }
  } else if (bob->attr & BOB_ATTR_MULTI_ANIM) {
    // this is the most complex of the animations it must look up the
    // next frame in the animation sequence

    // first test if its time to animate
    if (++bob->anim_counter >= bob->anim_count_max) {
      // reset counter
      bob->anim_counter = 0;

      // increment the animation frame index
      bob->anim_index++;

      // extract the next frame from animation list
      bob->curr_frame = bob->animations[bob->curr_animation][bob->anim_index];

      // is this and end sequence flag -1
      if (bob->curr_frame == -1) {
        // test if this is a single shot animation
        if (bob->attr & BOB_ATTR_ANIM_ONE_SHOT) {
          // set animation state message to done
          bob->anim_state = BOB_STATE_ANIM_DONE;

          // reset frame back one
          bob->anim_index--;

          // extract animation frame
          bob->curr_frame = bob->animations[bob->curr_animation][bob->anim_index];

        } else {
          // reset animation index
          bob->anim_index = 0;

          // extract first animation frame
          bob->curr_frame = bob->animations[bob->curr_animation][bob->anim_index];
        }
      }
    }
  }

  return (1);

}

int Scroll_BOB(void) {
  // this function scrolls a bob
  // not implemented

  return (1);
}

int moveBOB(BOB_PTR bob) {
  // this function moves the bob based on its current velocity
  // also, the function test for various motion attributes of the'
  // bob and takes the appropriate actions

  // is this a valid bob
  if (!bob)
    return (0);

  // translate the bob
  bob->x += bob->xv;
  bob->y += bob->yv;

  // test for wrap around
  if (bob->attr & BOB_ATTR_WRAPAROUND) {
    // test x extents first
    if (bob->x > maxClipX)
      bob->x = minClipX - bob->width;
    else if (bob->x < minClipX - bob->width)
      bob->x = maxClipX;

    // now y extents
    if (bob->x > maxClipX)
      bob->x = minClipX - bob->width;
    else if (bob->x < minClipX - bob->width)
      bob->x = maxClipX;

  } else
    // test for bounce
    if (bob->attr & BOB_ATTR_BOUNCE) {
      // test x extents first
      if ((bob->x > maxClipX - bob->width) || (bob->x < minClipX))
        bob->xv = -bob->xv;

      // now y extents
      if ((bob->y > maxClipY - bob->height) || (bob->y < minClipY))
        bob->yv = -bob->yv;

    }

  return (1);
}

int loadAnimationBOB(BOB_PTR bob,
  int anim_index,
  int num_frames,
  int * sequence) {
  // this function load an animation sequence for a bob
  // the sequence consists of frame indices, the function
  // will append a -1 to the end of the list so the display
  // software knows when to restart the animation sequence

  // is this bob valid
  if (!bob)
    return (0);

  // allocate memory for bob animation
  if (!(bob->animations[anim_index] = (int * ) malloc((num_frames + 1) * sizeof(int))))
    return (0);

  // load data into
  int index;

  for (index = 0; index < num_frames; index++)
    bob->animations[anim_index][index] = sequence[index];

  // set the end of the list to a -1
  bob->animations[anim_index][index] = -1;

  return (1);
}

int setPosBOB(BOB_PTR bob, int x, int y) {
  // this functions sets the postion of a bob

  // is this a valid bob
  if (!bob)
    return (0);

  // set positin
  bob->x = x;
  bob->y = y;

  return (1);
}

int setAnimSpeedBOB(BOB_PTR bob, int speed) {
  // this function simply sets the animation speed of a bob

  // is this a valid bob
  if (!bob)
    return (0);

  // set speed
  bob->anim_count_max = speed;

  return (1);
}

int setAnimationBOB(BOB_PTR bob, int anim_index) {
  // this function sets the animation to play

  // is this a valid bob
  if (!bob)
    return (0);

  // set the animation index
  bob->curr_animation = anim_index;

  // reset animation
  bob->anim_index = 0;

  return (1);
}

int setVelBOB(BOB_PTR bob, int xv, int yv) {
  // this function sets the velocity of a bob

  // is this a valid bob
  if (!bob)
    return (0);

  // set velocity
  bob->xv = xv;
  bob->yv = yv;

  return (1);
}

int hideBOB(BOB_PTR bob) {
  // this functions hides bob

  // is this a valid bob
  if (!bob)
    return (0);

  // reset the visibility bit
  RESET_BIT(bob->attr, BOB_ATTR_VISIBLE);

  return (1);
}

int showBOB(BOB_PTR bob) {
  // this function shows a bob

  // is this a valid bob
  if (!bob)
    return (0);

  // set the visibility bit
  SET_BIT(bob->attr, BOB_ATTR_VISIBLE);

  return (1);
}

int collisionBOBS(BOB_PTR bob1, BOB_PTR bob2) {
  // are these a valid bobs
  if (!bob1 || !bob2)
    return (0);

  // get the radi of each rect
  int width1 = (bob1->width >> 1) - (bob1->width >> 3);
  int height1 = (bob1->height >> 1) - (bob1->height >> 3);

  int width2 = (bob2->width >> 1) - (bob2->width >> 3);
  int height2 = (bob2->height >> 1) - (bob2->height >> 3);

  // compute center of each rect
  int cx1 = bob1->x + width1;
  int cy1 = bob1->y + height1;

  int cx2 = bob2->x + width2;
  int cy2 = bob2->y + height2;

  // compute deltas
  int dx = abs(cx2 - cx1);
  int dy = abs(cy2 - cy1);

  // test if rects overlap
  if (dx < (width1 + width2) && dy < (height1 + height2))
    return (1);
  else
    // else no collision
    return (0);

}