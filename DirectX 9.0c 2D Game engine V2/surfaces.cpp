#include <io.h>

#include "globals.h"
#include "lib.h"
#include "surfaces.h"

extern HWND mainWindowHandle;

LPDIRECTDRAWCLIPPER attachClipper(LPDIRECTDRAWSURFACE7 lpdds,
  int num_rects,
  LPRECT clip_list) {
  // this function creates a clipper from the sent clip list and attaches
  // it to the sent surface

  int index; // looping var
  LPDIRECTDRAWCLIPPER lpddclipper; // pointer to the newly created dd clipper
  LPRGNDATA region_data; // pointer to the region data that contains
  // the header and clip list

  // first create the direct draw clipper
  if (FAILED(lpdd->CreateClipper(0, &lpddclipper, NULL)))
    return (NULL);

  // now create the clip list from the sent data

  // first allocate memory for region data
  region_data = (LPRGNDATA) malloc(sizeof(RGNDATAHEADER) + num_rects * sizeof(RECT));

  // now copy the rects into region data
  memcpy(region_data->Buffer, clip_list, sizeof(RECT) * num_rects);

  // set up fields of header
  region_data->rdh.dwSize = sizeof(RGNDATAHEADER);
  region_data->rdh.iType = RDH_RECTANGLES;
  region_data->rdh.nCount = num_rects;
  region_data->rdh.nRgnSize = num_rects * sizeof(RECT);

  region_data->rdh.rcBound.left = 64000;
  region_data->rdh.rcBound.top = 64000;
  region_data->rdh.rcBound.right = -64000;
  region_data->rdh.rcBound.bottom = -64000;

  // find bounds of all clipping regions
  for (index = 0; index < num_rects; index++) {
    // test if the next rectangle unioned with the current bound is larger
    if (clip_list[index].left < region_data->rdh.rcBound.left)
      region_data->rdh.rcBound.left = clip_list[index].left;

    if (clip_list[index].right > region_data->rdh.rcBound.right)
      region_data->rdh.rcBound.right = clip_list[index].right;

    if (clip_list[index].top < region_data->rdh.rcBound.top)
      region_data->rdh.rcBound.top = clip_list[index].top;

    if (clip_list[index].bottom > region_data->rdh.rcBound.bottom)
      region_data->rdh.rcBound.bottom = clip_list[index].bottom;
  }

  // now we have computed the bounding rectangle region and set up the data
  // now let's set the clipping list

  if (FAILED(lpddclipper->SetClipList(region_data, 0))) {
    // release memory and return error
    free(region_data);
    return (NULL);
  }

  // now attach the clipper to the surface
  if (FAILED(lpdds->SetClipper(lpddclipper))) {
    // release memory and return error
    free(region_data);
    return (NULL);
  }

  // all is well, so release memory and send back the pointer to the new clipper
  free(region_data);

  return (lpddclipper);
}

LPDIRECTDRAWSURFACE7 createSurface(int width,
  int height,
  int mem_flags,
  USHORT color_key_value) {
  // this function creates an offscreen plain surface

  DDSURFACEDESC2 ddsd; // working description
  LPDIRECTDRAWSURFACE7 lpdds; // temporary surface

  // set to access caps, width, and height
  memset( &ddsd, 0, sizeof(ddsd));
  ddsd.dwSize = sizeof(ddsd);
  ddsd.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;

  // set dimensions of the new bitmap surface
  ddsd.dwWidth = width;
  ddsd.dwHeight = height;

  // set surface to offscreen plain
  ddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | mem_flags;

  // create the surface
  if (FAILED(lpdd->CreateSurface( &ddsd, &lpdds, NULL)))
    return (NULL);

  // set color key to default color 000
  // note that if this is a 8bit bob then palette index 0 will be
  // transparent by default
  // note that if this is a 16bit bob then RGB value 000 will be
  // transparent
  DDCOLORKEY color_key; // used to set color key
  color_key.dwColorSpaceLowValue = color_key_value;
  color_key.dwColorSpaceHighValue = color_key_value;

  // now set the color key for source blitting
  lpdds->SetColorKey(DDCKEY_SRCBLT, &color_key);

  // return surface
  return (lpdds);
}

int flipSurface(void) {
  // this function flip the primary surface with the secondary surface

  // test if either of the buffers are locked
  if (primaryBuffer || backBuffer)
    return (0);

  // flip pages
  if (!screenWindowed)
    while (FAILED(lpddsprimary->Flip(NULL, DDFLIP_WAIT)));
  else {
    RECT dest_rect; // used to compute destination rectangle

    // get the window's rectangle in screen coordinates
    GetWindowRect(mainWindowHandle, &dest_rect);

    // compute the destination rectangle
    dest_rect.left += windowClientx0;
    dest_rect.top += windowClienty0;

    dest_rect.right = dest_rect.left + screenWidth;
    dest_rect.bottom = dest_rect.top + screenHeight;

    // clip the screen coords

    // blit the entire back surface to the primary
    if (FAILED(lpddsprimary->Blt( &dest_rect, lpddsback, NULL, DDBLT_WAIT, NULL)))
      return (0);
  }

  return (1);
}

int waitForVSync(void) {
  // this function waits for a vertical blank to begin

  lpdd->WaitForVerticalBlank(DDWAITVB_BLOCKBEGIN, 0);

  return (1);
}

int fillSurface(LPDIRECTDRAWSURFACE7 lpdds, USHORT color, RECT * client) {
  DDBLTFX ddbltfx; // this contains the DDBLTFX structure

  // clear out the structure and set the size field
  DDRAW_INIT_STRUCT(ddbltfx);

  // set the dwfillcolor field to the desired color
  ddbltfx.dwFillColor = color;

  // ready to blt to surface
  lpdds->Blt(client, // ptr to dest rectangle
    NULL, // ptr to source surface, NA
    NULL, // ptr to source rectangle, NA
    DDBLT_COLORFILL | DDBLT_WAIT, // fill and wait
    &
    ddbltfx); // ptr to DDBLTFX structure

  return (1);
}

UCHAR * lockSurface(LPDIRECTDRAWSURFACE7 lpdds, int * lpitch) {
  // this function locks the sent surface and returns a pointer to it

  // is this surface valid
  if (!lpdds)
    return (NULL);

  // lock the surface
  DDRAW_INIT_STRUCT(ddsd);
  lpdds->Lock(NULL, &ddsd, DDLOCK_WAIT | DDLOCK_SURFACEMEMORYPTR, NULL);

  // set the memory pitch
  if (lpitch)
    *
    lpitch = ddsd.lPitch;

  // return pointer to surface
  return ((UCHAR * ) ddsd.lpSurface);

}

int unlockSurface(LPDIRECTDRAWSURFACE7 lpdds) {
  // this unlocks a general surface

  // is this surface valid
  if (!lpdds)
    return (0);

  // unlock the surface memory
  lpdds->Unlock(NULL);

  return (1);
}

UCHAR * lockPrimarySurface(void) {
  // this function locks the priamary surface and returns a pointer to it
  // and updates the global variables primaryBuffer, and primaryLPitch

  // is this surface already locked
  if (primaryBuffer) {
    // return to current lock
    return (primaryBuffer);
  }

  // lock the primary surface
  DDRAW_INIT_STRUCT(ddsd);
  lpddsprimary->Lock(NULL, &ddsd, DDLOCK_WAIT | DDLOCK_SURFACEMEMORYPTR, NULL);

  // set globals
  primaryBuffer = (UCHAR * ) ddsd.lpSurface;
  primaryLPitch = ddsd.lPitch;

  // return pointer to surface
  return (primaryBuffer);
}

int unlockPrimarySurface(void) {
  // this unlocks the primary

  // is this surface valid
  if (!primaryBuffer)
    return (0);

  // unlock the primary surface
  lpddsprimary->Unlock(NULL);

  // reset the primary surface
  primaryBuffer = NULL;
  primaryLPitch = 0;

  return (1);
}

UCHAR * lockBackSurface(void) {
  // this function locks the secondary back surface and returns a pointer to it
  // and updates the global variables secondary buffer, and backLPitch

  // is this surface already locked
  if (backBuffer) {
    // return to current lock
    return (backBuffer);
  }

  // lock the primary surface
  DDRAW_INIT_STRUCT(ddsd);
  lpddsback->Lock(NULL, &ddsd, DDLOCK_WAIT | DDLOCK_SURFACEMEMORYPTR, NULL);

  // set globals
  backBuffer = (UCHAR * ) ddsd.lpSurface;
  backLPitch = ddsd.lPitch;

  // return pointer to surface
  return (backBuffer);

}

int unlockBackSurface(void) {
  // this unlocks the secondary

  // is this surface valid
  if (!backBuffer)
    return (0);

  // unlock the secondary surface
  lpddsback->Unlock(NULL);

  // reset the secondary surface
  backBuffer = NULL;
  backLPitch = 0;

  return (1);
}