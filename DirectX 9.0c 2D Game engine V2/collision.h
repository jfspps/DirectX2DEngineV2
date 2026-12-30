#pragma once

#include "globals.h"

// collision detection functions
int findBoundingBoxPolygon2D(POLYGON2D_PTR poly,
  float &min_x, float &max_x,
  float &min_y, float &max_y);

int collisionTest(int x1, int y1, int w1, int h1,
  int x2, int y2, int w2, int h2);

int colorScan(int x1, int y1, int x2, int y2,
  UCHAR scan_start, UCHAR scan_end,
  UCHAR * scan_buffer, int scan_lpitch);

int colorScan16(int x1, int y1, int x2, int y2,
  USHORT scan_start, USHORT scan_end,
  UCHAR * scan_buffer, int scan_lpitch);