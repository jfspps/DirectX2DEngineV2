#pragma once

#include "globals.h"

// gdi functions
int drawTextGDI(char * text, int x, int y, COLORREF color, LPDIRECTDRAWSURFACE7 lpdds);
int drawTextGDI(char * text, int x, int y, int color, LPDIRECTDRAWSURFACE7 lpdds);
