#include "globals.h"
#include "rasterisation.h"
#include "util.h"

int setPaletteEntry(int color_index, LPPALETTEENTRY color) {
  // this function sets a palette color in the palette
  lpddpal->SetEntries(0, color_index, 1, color);

  // set data in shadow palette
  memcpy( &palette[color_index], color, sizeof(PALETTEENTRY));

  return (1);
}

int getPaletteEntry(int color_index, LPPALETTEENTRY color) {
  // this function retrieves a palette entry from the color
  // palette

  // copy data out from shadow palette
  memcpy(color, &palette[color_index], sizeof(PALETTEENTRY));

  return (1);
}

int loadPaletteEntryFromFile(char * filename, LPPALETTEENTRY palette) {
  // this function loads a palette from disk into a palette
  // structure, but does not set the pallette

  FILE * fp_file; // working file

  // try and open file
  if ((fp_file = fopen(filename, "r")) == NULL)
    return (0);

  // read in all 256 colors RGBF
  for (int index = 0; index < MAX_COLORS_PALETTE; index++) {
    // read the next entry in
    fscanf(fp_file, "%d %d %d %d", &palette[index].peRed, &
      palette[index].peGreen, &
      palette[index].peBlue, &
      palette[index].peFlags);
  }

  // close the file
  fclose(fp_file);

  return (1);
}

int savePaletteToFile(char * filename, LPPALETTEENTRY palette) {
  // this function saves a palette to disk

  FILE * fp_file; // working file

  // try and open file
  if ((fp_file = fopen(filename, "w")) == NULL)
    return (0);

  // write in all 256 colors RGBF
  for (int index = 0; index < MAX_COLORS_PALETTE; index++) {
    // read the next entry in
    fprintf(fp_file, "\n%d %d %d %d", palette[index].peRed,
      palette[index].peGreen,
      palette[index].peBlue,
      palette[index].peFlags);
  }

  // close the file
  fclose(fp_file);

  return (1);

}

int savePalette(LPPALETTEENTRY sav_palette) {
  // this function saves the current palette

  memcpy(sav_palette, palette, MAX_COLORS_PALETTE * sizeof(PALETTEENTRY));

  return (1);
}

int setPalette(LPPALETTEENTRY set_palette) {
  // this function writes the sent palette

  // first save the new palette in shadow
  memcpy(palette, set_palette, MAX_COLORS_PALETTE * sizeof(PALETTEENTRY));

  // now set the new palette
  lpddpal->SetEntries(0, 0, MAX_COLORS_PALETTE, palette);

  return (1);
}

int rotateColors(int start_index, int end_index) {
  // this function rotates the color between start and end

  int colors = end_index - start_index + 1;

  PALETTEENTRY work_pal[MAX_COLORS_PALETTE]; // working palette

  // get the color palette
  lpddpal->GetEntries(0, start_index, colors, work_pal);

  // shift the colors
  lpddpal->SetEntries(0, start_index + 1, colors - 1, work_pal);

  // fix up the last color
  lpddpal->SetEntries(0, start_index, 1, &work_pal[colors - 1]);

  // update shadow palette
  lpddpal->GetEntries(0, 0, MAX_COLORS_PALETTE, palette);

  return (1);

}

int blinkColors(int command, BLINKER_PTR new_light, int id) {
  // this function blinks a set of lights

  static BLINKER lights[256]; // supports up to 256 blinking lights
  static int initialized = 0; // tracks if function has initialized

  // test if this is the first time function has ran
  if (!initialized) {
    // set initialized
    initialized = 1;

    // clear out all structures
    memset((void * ) lights, 0, sizeof(lights));

  }

  // now test what command user is sending
  switch (command) {
  case BLINKER_ADD: // add a light to the database
  {
    // run thru database and find an open light
    for (int index = 0; index < 256; index++) {
      // is this light available?
      if (lights[index].state == 0) {
        // set light up
        lights[index] = * new_light;

        // set internal fields up
        lights[index].counter = 0;
        lights[index].state = -1; // off

        // update palette entry
        lpddpal->SetEntries(0, lights[index].color_index, 1, &lights[index].off_color);

        // return id to caller
        return (index);

      }

    }

  }
  break;

  case BLINKER_DELETE: // delete the light indicated by id
  {
    // delete the light sent in id
    if (lights[id].state != 0) {
      // kill the light
      memset((void * ) &lights[id], 0, sizeof(BLINKER));

      // return id
      return (id);

    } else
      return (-1); // problem

  }
  break;

  case BLINKER_UPDATE: // update the light indicated by id
  {
    // make sure light is active
    if (lights[id].state != 0) {
      // update on/off parms only
      lights[id].on_color = new_light->on_color;
      lights[id].off_color = new_light->off_color;
      lights[id].on_time = new_light->on_time;
      lights[id].off_time = new_light->off_time;

      // update palette entry
      if (lights[id].state == -1)
        lpddpal->SetEntries(0, lights[id].color_index, 1, &lights[id].off_color);
      else
        lpddpal->SetEntries(0, lights[id].color_index, 1, &lights[id].on_color);

      // return id
      return (id);

    } else
      return (-1); // problem

  }
  break;

  case BLINKER_RUN: // run the algorithm
  {
    // run thru database and process each light
    for (int index = 0; index < 256; index++) {
      // is this active?
      if (lights[index].state == -1) {
        // update counter
        if (++lights[index].counter >= lights[index].off_time) {
          // reset counter
          lights[index].counter = 0;

          // change states
          lights[index].state = -lights[index].state;

          // update color
          lpddpal->SetEntries(0, lights[index].color_index, 1, &lights[index].on_color);

        }

      } else if (lights[index].state == 1) {
        // update counter
        if (++lights[index].counter >= lights[index].on_time) {
          // reset counter
          lights[index].counter = 0;

          // change states
          lights[index].state = -lights[index].state;

          // update color
          lpddpal->SetEntries(0, lights[index].color_index, 1, &lights[index].off_color);

        }
      }
    }

  }
  break;

  default:
    break;

  }

  return (1);

}


void screenTransitions(int effect, UCHAR * vbuffer, int lpitch) {
  // this function can be called to perform a myriad of screen transitions
  // to the destination buffer, make sure to save and restore the palette
  // when performing color transitions in 8-bit modes

  int pal_reg; // used as loop counter
  int index; // used as loop counter
  int red, green, blue; // used in fad algorithm

  PALETTEENTRY color; // temporary color
  PALETTEENTRY work_palette[MAX_COLORS_PALETTE]; // used as a working palette
  PALETTEENTRY work_color; // used in color algorithms

  // test which screen effect is being selected
  switch (effect) {
  case SCREEN_DARKNESS: {
    // fade to black

    for (index = 0; index < 80; index++) {
      // get the palette
      savePalette(work_palette);

      // process each color
      for (pal_reg = 1; pal_reg < MAX_COLORS_PALETTE; pal_reg++) {
        // get the entry data
        color = work_palette[pal_reg];

        // test if this color register is already black
        if (color.peRed > 4) color.peRed -= 3;
        else
          color.peRed = 0;

        if (color.peGreen > 4) color.peGreen -= 3;
        else
          color.peGreen = 0;

        if (color.peBlue > 4) color.peBlue -= 3;
        else
          color.peBlue = 0;

        // set the color to a diminished intensity
        work_palette[pal_reg] = color;

      }

      // write the palette back out
      setPalette(work_palette);

      // wait a bit

      startClock();
      waitClock(12);

    }

  }
  break;

  case SCREEN_WHITENESS: {
    // fade to white
    for (index = 0; index < 64; index++) {
      // get the palette
      savePalette(work_palette);

      // loop thru all palette registers
      for (pal_reg = 0; pal_reg < MAX_COLORS_PALETTE; pal_reg++) {
        // get the entry data
        color = work_palette[pal_reg];

        // make 32 bit copy of color
        red = color.peRed;
        green = color.peGreen;
        blue = color.peBlue;

        if ((red += 4) >= 255)
          red = 255;

        if ((green += 4) >= 255)
          green = 255;

        if ((blue += 4) >= 255)
          blue = 255;

        // store colors back
        color.peRed = red;
        color.peGreen = green;
        color.peBlue = blue;

        // set the color to a diminished intensity
        work_palette[pal_reg] = color;

      }

      // write the palette back out
      setPalette(work_palette);

      // wait a bit

      startClock();
      waitClock(12);

    }

  }
  break;

  case SCREEN_REDNESS: {
    // fade to red

    for (index = 0; index < 64; index++) {
      // get the palette
      savePalette(work_palette);

      // loop thru all palette registers
      for (pal_reg = 0; pal_reg < MAX_COLORS_PALETTE; pal_reg++) {
        // get the entry data
        color = work_palette[pal_reg];

        // make 32 bit copy of color
        red = color.peRed;
        green = color.peGreen;
        blue = color.peBlue;

        if ((red += 6) >= 255)
          red = 255;

        if ((green -= 4) < 0)
          green = 0;

        if ((blue -= 4) < 0)
          blue = 0;

        // store colors back
        color.peRed = red;
        color.peGreen = green;
        color.peBlue = blue;

        // set the color to a diminished intensity
        work_palette[pal_reg] = color;

      }

      // write the palette back out
      setPalette(work_palette);

      // wait a bit

      startClock();
      waitClock(12);

    }

  }
  break;

  case SCREEN_BLUENESS: {
    // fade to blue

    for (index = 0; index < 64; index++) {
      // get the palette
      savePalette(work_palette);

      // loop thru all palette registers
      for (pal_reg = 0; pal_reg < MAX_COLORS_PALETTE; pal_reg++) {
        // get the entry data
        color = work_palette[pal_reg];

        // make 32 bit copy of color
        red = color.peRed;
        green = color.peGreen;
        blue = color.peBlue;

        if ((red -= 4) < 0)
          red = 0;

        if ((green -= 4) < 0)
          green = 0;

        if ((blue += 6) >= 255)
          blue = 255;

        // store colors back
        color.peRed = red;
        color.peGreen = green;
        color.peBlue = blue;

        // set the color to a diminished intensity
        work_palette[pal_reg] = color;

      }

      // write the palette back out
      setPalette(work_palette);

      // wait a bit

      startClock();
      waitClock(12);

    }

  }
  break;

  case SCREEN_GREENNESS: {
    // fade to green
    for (index = 0; index < 64; index++) {
      // get the palette
      savePalette(work_palette);

      // loop thru all palette registers
      for (pal_reg = 0; pal_reg < MAX_COLORS_PALETTE; pal_reg++) {
        // get the entry data
        color = work_palette[pal_reg];

        // make 32 bit copy of color
        red = color.peRed;
        green = color.peGreen;
        blue = color.peBlue;

        if ((red -= 4) < 0)
          red = 0;

        if ((green += 6) >= 255)
          green = 255;

        if ((blue -= 4) < 0)
          blue = 0;

        // store colors back
        color.peRed = red;
        color.peGreen = green;
        color.peBlue = blue;

        // set the color to a diminished intensity
        work_palette[pal_reg] = color;

      }

      // write the palette back out
      setPalette(work_palette);

      // wait a bit

      startClock();
      waitClock(12);

    }

  }
  break;

  case SCREEN_SWIPE_X: {
    // do a screen wipe from right to left, left to right
    for (index = 0; index < (screenWidth / 2); index += 2) {
      // use this as a 1/70th of second time delay

      startClock();
      waitClock(12);

      // test screen depth
      if (screenBpp == 8) {
        // draw two vertical lines at opposite ends of the screen
        verticalLine8bit(0, (screenHeight - 1), (screenWidth - 1) - index, 0, vbuffer, lpitch);
        verticalLine8bit(0, (screenHeight - 1), index, 0, vbuffer, lpitch);
        verticalLine8bit(0, (screenHeight - 1), (screenWidth - 1) - (index + 1), 0, vbuffer, lpitch);
        verticalLine8bit(0, (screenHeight - 1), index + 1, 0, vbuffer, lpitch);
      } else if (screenBpp == 16) {
        // 16-bit mode draw two vertical lines at opposite ends of the screen
        verticalLine16bit(0, (screenHeight - 1), (screenWidth - 1) - index, 0, vbuffer, lpitch);
        verticalLine16bit(0, (screenHeight - 1), index, 0, vbuffer, lpitch);
        verticalLine16bit(0, (screenHeight - 1), (screenWidth - 1) - (index + 1), 0, vbuffer, lpitch);
        verticalLine16bit(0, (screenHeight - 1), index + 1, 0, vbuffer, lpitch);
      }
    }

  }
  break;

  case SCREEN_SWIPE_Y: {
    // do a screen wipe from top to bottom, bottom to top
    for (index = 0; index < (screenHeight / 2); index += 2) {
      // use this as a 1/70th of second time delay

      startClock();
      waitClock(12);

      // test screen depth
      if (screenBpp == 8) {
        // draw two horizontal lines at opposite ends of the screen
        horizontalLine8bit(0, (screenWidth - 1), (screenHeight - 1) - index, 0, vbuffer, lpitch);
        horizontalLine8bit(0, (screenWidth - 1), index, 0, vbuffer, lpitch);
        horizontalLine8bit(0, (screenWidth - 1), (screenHeight - 1) - (index + 1), 0, vbuffer, lpitch);
        horizontalLine8bit(0, (screenWidth - 1), index + 1, 0, vbuffer, lpitch);
      } else if (screenBpp == 16) {
        // draw two horizontal lines at opposite ends of the screen
        horizontalLine16bit(0, (screenWidth - 1), (screenHeight - 1) - index, 0, vbuffer, lpitch);
        horizontalLine16bit(0, (screenWidth - 1), index, 0, vbuffer, lpitch);
        horizontalLine16bit(0, (screenWidth - 1), (screenHeight - 1) - (index + 1), 0, vbuffer, lpitch);
        horizontalLine16bit(0, (screenWidth - 1), index + 1, 0, vbuffer, lpitch);
      }
    }

  }
  break;

  case SCREEN_SCRUNCH: {
    // do a screen wipe from top to bottom, bottom to top
    for (index = 0; index < (screenWidth / 2); index += 2) {
      // use this as a 1/70th of second time delay

      startClock();
      waitClock(12);

      // test screen depth
      if (screenBpp == 8) {
        // draw two horizontal lines at opposite ends of the screen
        horizontalLine8bit(0, (screenWidth - 1), (screenHeight - 1) - index % (screenHeight / 2), 0, vbuffer, lpitch);
        horizontalLine8bit(0, (screenWidth - 1), index % (screenHeight / 2), 0, vbuffer, lpitch);
        horizontalLine8bit(0, (screenWidth - 1), (screenHeight - 1) - (index % (screenHeight / 2) + 1), 0, vbuffer, lpitch);
        horizontalLine8bit(0, (screenWidth - 1), index % (screenHeight / 2) + 1, 0, vbuffer, lpitch);

        // draw two vertical lines at opposite ends of the screen
        verticalLine8bit(0, (screenHeight - 1), (screenWidth - 1) - index, 0, vbuffer, lpitch);
        verticalLine8bit(0, (screenHeight - 1), index, 0, vbuffer, lpitch);
        verticalLine8bit(0, (screenHeight - 1), (screenWidth - 1) - (index + 1), 0, vbuffer, lpitch);
        verticalLine8bit(0, (screenHeight - 1), index + 1, 0, vbuffer, lpitch);
      } else
        // test screen depth
        if (screenBpp == 16) {
          // draw two horizontal lines at opposite ends of the screen
          horizontalLine16bit(0, (screenWidth - 1), (screenHeight - 1) - index % (screenHeight / 2), 0, vbuffer, lpitch);
          horizontalLine16bit(0, (screenWidth - 1), index % (screenHeight / 2), 0, vbuffer, lpitch);
          horizontalLine16bit(0, (screenWidth - 1), (screenHeight - 1) - (index % (screenHeight / 2) + 1), 0, vbuffer, lpitch);
          horizontalLine16bit(0, (screenWidth - 1), index % (screenHeight / 2) + 1, 0, vbuffer, lpitch);

          // draw two vertical lines at opposite ends of the screen
          verticalLine16bit(0, (screenHeight - 1), (screenWidth - 1) - index, 0, vbuffer, lpitch);
          verticalLine16bit(0, (screenHeight - 1), index, 0, vbuffer, lpitch);
          verticalLine16bit(0, (screenHeight - 1), (screenWidth - 1) - (index + 1), 0, vbuffer, lpitch);
          verticalLine16bit(0, (screenHeight - 1), index + 1, 0, vbuffer, lpitch);
        }
    }

  }
  break;

  case SCREEN_DISOLVE: {
    // disolve the screen by plotting zillions of little black dots

    if (screenBpp == 8)
      for (index = 0; index <= screenWidth * screenHeight * 4; index++)
        drawPixel8bit(rand() % screenWidth, rand() % screenHeight, 0, vbuffer, lpitch);
    else if (screenBpp == 16)
      for (index = 0; index <= screenWidth * screenHeight * 4; index++)
        drawPixel16bit(rand() % screenWidth, rand() % screenHeight, 0, vbuffer, lpitch);

  }
  break;

  default:
    break;

  }

}