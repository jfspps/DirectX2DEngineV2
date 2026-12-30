#pragma once

#include "globals.h"

LPDIRECTDRAWCLIPPER attachClipper(LPDIRECTDRAWSURFACE7 lpdds, int num_rects, LPRECT clip_list);
LPDIRECTDRAWSURFACE7 createSurface(int width, int height, int mem_flags = 0, USHORT color_key_value = 0);

int waitForVSync(void);

int flipSurface(void);
int fillSurface(LPDIRECTDRAWSURFACE7 lpdds, USHORT color, RECT * client = NULL);
UCHAR * lockSurface(LPDIRECTDRAWSURFACE7 lpdds, int * lpitch);
int unlockSurface(LPDIRECTDRAWSURFACE7 lpdds);
UCHAR * lockPrimarySurface(void);
int unlockPrimarySurface(void);
UCHAR * lockBackSurface(void);
int unlockBackSurface(void);
