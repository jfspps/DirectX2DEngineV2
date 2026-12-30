#include <windows.h>
#include <windowsx.h>

// should also add WINMM.LIB as linker dependency 
#include <mmsystem.h>

#include <iostream>
#include <conio.h>
#include <stdlib.h>
#include <malloc.h>
#include <memory.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include <math.h>
#include <io.h>
#include <fcntl.h>
#include <sys/timeb.h>
#include <time.h>

#include "rasterisation.h"
#include "8bitpalette.h"
#include "surfaces.h"
#include "blitterobjectengine.h"
#include "collision.h"
#include "util.h"

#include <ddraw.h>    // directX includes


extern HWND mainWindowHandle; // save the window handle

// GLOBALS ////////////////////////////////////////////////

FILE * fpError = NULL; // general error file
char errorFilename[80]; // error file name

// notice that interface 7.0 is used on a number of interfaces
LPDIRECTDRAW7 lpdd = NULL; // dd object
LPDIRECTDRAWSURFACE7 lpddsprimary = NULL; // dd primary surface
LPDIRECTDRAWSURFACE7 lpddsback = NULL; // dd back surface
LPDIRECTDRAWPALETTE lpddpal = NULL; // a pointer to the created dd palette
LPDIRECTDRAWCLIPPER lpddclipper = NULL; // dd clipper for back surface
LPDIRECTDRAWCLIPPER lpddclipperwin = NULL; // dd clipper for window

PALETTEENTRY palette[MAX_COLORS_PALETTE]; // color palette
PALETTEENTRY backupPalette[MAX_COLORS_PALETTE]; // used to save palettes
DDSURFACEDESC2 ddsd; // a direct draw surface description struct
DDBLTFX ddbltfx; // used to fill
DDSCAPS2 ddscaps; // a direct draw surface capabilities struct
HRESULT ddrval; // result back from dd calls
UCHAR * primaryBuffer = NULL; // primary video buffer
UCHAR * backBuffer = NULL; // secondary back buffer
int primaryLPitch = 0; // memory line pitch for primary buffer
int backLPitch = 0; // memory line pitch for back buffer
BITMAP_FILE bitmap8bit; // a 8 bit bitmap file
BITMAP_FILE bitmap16bit; // a 16 bit bitmap file
BITMAP_FILE bitmap24bit; // a 24 bit bitmap file

DWORD startClockCount = 0; // used for timing
int windowed_mode = FALSE; // tracks if dd is windowed or not

// these defined the general clipping rectangle
int minClipX = 0, // clipping rectangle
  maxClipX = (DEFAULT_SCREEN_WIDTH - 1),
  minClipY = 0,
  maxClipY = (DEFAULT_SCREEN_HEIGHT - 1);

// these are overwritten globally by DirectDrawInit()
int screenWidth = DEFAULT_SCREEN_WIDTH, // width of screen
  screenHeight = DEFAULT_SCREEN_HEIGHT, // height of screen
  screenBpp = DEFAULT_SCREEN_BPP, // bits per pixel
  screenWindowed = 0; // is this a windowed app?

int defaultPixelFormat = DD_PIXEL_FORMAT565; // default pixel format

int windowClientx0 = 0; // used to track the starting (x,y) client area for
int windowClienty0 = 0; // for windowed mode directdraw operations

// storage for our lookup tables
float cosineLookup[361]; // 1 extra element so we can store 0-360 inclusive
float sineLookup[361];

// function ptr to RGB16 builder
USHORT( * RGB16Bit)(int r, int g, int b) = NULL;

// FUNCTIONS //////////////////////////////////////////////

USHORT RGB16Bit565(int r, int g, int b) {
  // this function simply builds a 5.6.5 format 16 bit pixel
  // assumes input is RGB 0-255 each channel
  r >>= 3;
  g >>= 2;
  b >>= 3;
  return (_RGB16BIT565((r), (g), (b)));
}

USHORT RGB16Bit555(int r, int g, int b) {
  // this function simply builds a 5.5.5 format 16 bit pixel
  // assumes input is RGB 0-255 each channel
  r >>= 3;
  g >>= 3;
  b >>= 3;
  return (_RGB16BIT555((r), (g), (b)));
}

int DirectDrawInit(int width, int height, int bpp, int windowed) {
  // this function initializes directdraw
  int index; // looping variable

  // create IDirectDraw interface 7.0 object and test for error
  if (FAILED(DirectDrawCreateEx(NULL, (void ** ) &lpdd, IID_IDirectDraw7, NULL)))
    return (0);

  // based on windowed or fullscreen set coorperation level
  if (windowed) {
    // set cooperation level to windowed mode
    if (FAILED(lpdd->SetCooperativeLevel(mainWindowHandle, DDSCL_NORMAL)))
      return (0);
  } else {
    // set cooperation level to fullscreen mode
    if (FAILED(lpdd->SetCooperativeLevel(mainWindowHandle,
        DDSCL_ALLOWMODEX | DDSCL_FULLSCREEN |
        DDSCL_EXCLUSIVE | DDSCL_ALLOWREBOOT | DDSCL_MULTITHREADED)))
      return (0);

    // set the display mode
    if (FAILED(lpdd->SetDisplayMode(width, height, bpp, 0, 0)))
      return (0);
  }

  // set globals
  screenHeight = height;
  screenWidth = width;
  screenBpp = bpp;
  screenWindowed = windowed;

  // Create the primary surface
  memset( &ddsd, 0, sizeof(ddsd));
  ddsd.dwSize = sizeof(ddsd);

  // we need to let dd know that we want a complex
  // flippable surface structure, set flags for that
  if (!screenWindowed) {
    // fullscreen mode
    ddsd.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
    ddsd.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX;

    // set the backbuffer count to 0 for windowed mode
    // 1 for fullscreen mode, 2 for triple buffering
    ddsd.dwBackBufferCount = 1;
  } else {
    // windowed mode
    ddsd.dwFlags = DDSD_CAPS;
    ddsd.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;

    // set the backbuffer count to 0 for windowed mode
    // 1 for fullscreen mode, 2 for triple buffering
    ddsd.dwBackBufferCount = 0;
  }

  // create the primary surface
  lpdd->CreateSurface( &ddsd, &lpddsprimary, NULL);

  // get the pixel format of the primary surface
  DDPIXELFORMAT ddpf; // used to get pixel format

  // initialize structure
  DDRAW_INIT_STRUCT(ddpf);

  // query the format from primary surface
  lpddsprimary->GetPixelFormat( &ddpf);

  // based on masks determine if system is 5.6.5 or 5.5.5
  //RGB Masks for 5.6.5 mode
  //DDPF_RGB  16 R: 0x0000F800
  //             G: 0x000007E0
  //             B: 0x0000001F

  //RGB Masks for 5.5.5 mode
  //DDPF_RGB  16 R: 0x00007C00
  //             G: 0x000003E0
  //             B: 0x0000001F
  // test for 6 bit green mask)
  //if (ddpf.dwGBitMask == 0x000007E0)
  //   defaultPixelFormat = DD_PIXEL_FORMAT565;

  // use number of bits, better method
  defaultPixelFormat = ddpf.dwRGBBitCount;

  writeError("\npixel format = %d", defaultPixelFormat);

  // set up conversion macros, so you don't have to test which one to use
  if (defaultPixelFormat == DD_PIXEL_FORMAT555) {
    RGB16Bit = RGB16Bit555;
    writeError("\npixel format = 5.5.5");
  } else {
    RGB16Bit = RGB16Bit565;
    writeError("\npixel format = 5.6.5");
  }

  // only need a backbuffer for fullscreen modes
  if (!screenWindowed) {
    // query for the backbuffer i.e the secondary surface
    ddscaps.dwCaps = DDSCAPS_BACKBUFFER;

    if (FAILED(lpddsprimary->GetAttachedSurface( &ddscaps, &lpddsback)))
      return (0);
  } else {
    // must be windowed, so create a double buffer that will be blitted
    // rather than flipped as in full screen mode
    lpddsback = createSurface(width, height); // int mem_flags, USHORT color_key_flag);
  }

  // create a palette only if 8bit mode
  if (screenBpp == DD_PIXEL_FORMAT8) {
    // create and attach palette
    // clear all entries, defensive programming
    memset(palette, 0, MAX_COLORS_PALETTE * sizeof(PALETTEENTRY));

    // load a pre-made "good" palette off disk
    loadPaletteEntryFromFile(DEFAULT_PALETTE_FILE, palette);

    // load and attach the palette, test for windowed mode
    if (screenWindowed) {
      // in windowed mode, so the first 10 and last 10 entries have
      // to be slightly modified as does the call to createpalette
      // reset the peFlags bit to PC_EXPLICIT for the "windows" colors
      for (index = 0; index < 10; index++)
        palette[index].peFlags = palette[index + 246].peFlags = PC_EXPLICIT;

      // now create the palette object, but disable access to all 256 entries
      if (FAILED(lpdd->CreatePalette(DDPCAPS_8BIT | DDPCAPS_INITIALIZE,
          palette, &lpddpal, NULL)))
        return (0);
    } else {
      // in fullscreen mode, so simple create the palette with the default palette
      // and fill in all 256 entries
      if (FAILED(lpdd->CreatePalette(DDPCAPS_8BIT | DDPCAPS_INITIALIZE | DDPCAPS_ALLOW256,
          palette, &lpddpal, NULL)))
        return (0);
    }

    // now attach the palette to the primary surface
    if (FAILED(lpddsprimary->SetPalette(lpddpal)))
      return (0);
  }

  // clear out both primary and secondary surfaces
  if (screenWindowed) {
    // only clear backbuffer
    fillSurface(lpddsback, 0);
  } else {
    // fullscreen, simply clear everything
    fillSurface(lpddsprimary, 0);
    fillSurface(lpddsback, 0);
  }

  // set software algorithmic clipping region
  minClipX = 0;
  maxClipX = screenWidth - 1;
  minClipY = 0;
  maxClipY = screenHeight - 1;

  // setup backbuffer clipper always
  RECT screen_rect = {
    0,
    0,
    screenWidth,
    screenHeight
  };
  lpddclipper = attachClipper(lpddsback, 1, &screen_rect);

  // set up windowed mode clipper
  if (screenWindowed) {
    // set windowed clipper
    if (FAILED(lpdd->CreateClipper(0, &lpddclipperwin, NULL)))
      return (0);

    if (FAILED(lpddclipperwin->SetHWnd(0, mainWindowHandle)))
      return (0);

    if (FAILED(lpddsprimary->SetClipper(lpddclipperwin)))
      return (0);
  }

  return (1);

}

int DirectDrawShutdown(void) {
  // this function release all the resources directdraw
  // allocated, mainly to com objects

  // release the clippers first
  if (lpddclipper)
    lpddclipper->Release();

  if (lpddclipperwin)
    lpddclipperwin->Release();

  // release the palette if there is one
  if (lpddpal)
    lpddpal->Release();

  // release the secondary surface
  if (lpddsback)
    lpddsback->Release();

  // release the primary surface
  if (lpddsprimary)
    lpddsprimary->Release();

  // finally, the main dd object
  if (lpdd)
    lpdd->Release();

  return (1);
}
