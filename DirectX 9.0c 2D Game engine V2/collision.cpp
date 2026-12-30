#include "main.h"

#include "globals.h"

int findBoundingBoxPolygon2D(POLYGON2D_PTR poly,
  float &min_x, float &max_x,
  float &min_y, float &max_y) {
  // this function finds the bounding box of a 2D polygon
  // and returns the values in the sent vars

  // is this poly valid?
  if (poly->numVerts == 0)
    return (0);

  // initialize output vars (note they are pointers)
  // also note that the algorithm assumes local coordinates
  // that is, the poly verts are relative to 0,0
  max_x = max_y = min_x = min_y = 0;

  // process each vertex
  for (int index = 0; index < poly->numVerts; index++) {
    // update vars - run min/max seek
    if (poly->vList[index].x > max_x)
      max_x = poly->vList[index].x;

    if (poly->vList[index].x < min_x)
      min_x = poly->vList[index].x;

    if (poly->vList[index].y > max_y)
      max_y = poly->vList[index].y;

    if (poly->vList[index].y < min_y)
      min_y = poly->vList[index].y;

  }

  return (1);

}


int collisionTest(int x1, int y1, int w1, int h1,
  int x2, int y2, int w2, int h2) {
  // this function tests if the two rects overlap

  // get the radi of each rect
  int width1 = (w1 >> 1) - (w1 >> 3);
  int height1 = (h1 >> 1) - (h1 >> 3);

  int width2 = (w2 >> 1) - (w2 >> 3);
  int height2 = (h2 >> 1) - (h2 >> 3);

  // compute center of each rect
  int cx1 = x1 + width1;
  int cy1 = y1 + height1;

  int cx2 = x2 + width2;
  int cy2 = y2 + height2;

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

int colorScan(int x1, int y1, int x2, int y2,
  UCHAR scan_start, UCHAR scan_end,
  UCHAR * scan_buffer, int scan_lpitch) {
  // this function implements a crude collision technique
  // based on scanning for a range of colors within a rectangle

  // clip rectangle

  // x coords first
  if (x1 >= screenWidth)
    x1 = screenWidth - 1;
  else if (x1 < 0)
    x1 = 0;

  if (x2 >= screenWidth)
    x2 = screenWidth - 1;
  else if (x2 < 0)
    x2 = 0;

  // now y-coords
  if (y1 >= screenHeight)
    y1 = screenHeight - 1;
  else if (y1 < 0)
    y1 = 0;

  if (y2 >= screenHeight)
    y2 = screenHeight - 1;
  else if (y2 < 0)
    y2 = 0;

  // scan the region
  scan_buffer += y1 * scan_lpitch;

  for (int scan_y = y1; scan_y <= y2; scan_y++) {
    for (int scan_x = x1; scan_x <= x2; scan_x++) {
      if (scan_buffer[scan_x] >= scan_start && scan_buffer[scan_x] <= scan_end)
        return (1);
    }

    // move down a line
    scan_buffer += scan_lpitch;

  }

  // return failure
  return (0);

}

int colorScan16(int x1, int y1, int x2, int y2,
  USHORT scan_start, USHORT scan_end,
  UCHAR * scan_buffer, int scan_lpitch) {
  // this function implements a crude collision technique
  // based on scanning for a range of colors within a rectangle
  // this is the 16-bit version, thus the interpretation of scan_start
  // and end are different, they are they EXACT RGB values you are looking
  // for, thus you can test for 2 values at most, else make them equal to
  // test for one value
  USHORT * scan_buffer2 = (USHORT * ) scan_buffer;

  // convert number of bytes per line to number of 16-bit shorts
  scan_lpitch = (scan_lpitch >> 1);

  // clip rectangle

  // x coords first
  if (x1 >= screenWidth)
    x1 = screenWidth - 1;
  else if (x1 < 0)
    x1 = 0;

  if (x2 >= screenWidth)
    x2 = screenWidth - 1;
  else if (x2 < 0)
    x2 = 0;

  // now y-coords
  if (y1 >= screenHeight)
    y1 = screenHeight - 1;
  else if (y1 < 0)
    y1 = 0;

  if (y2 >= screenHeight)
    y2 = screenHeight - 1;
  else if (y2 < 0)
    y2 = 0;

  // scan the region
  scan_buffer2 += y1 * scan_lpitch;

  for (int scan_y = y1; scan_y <= y2; scan_y++) {
    for (int scan_x = x1; scan_x <= x2; scan_x++) {
      if (scan_buffer2[scan_x] == scan_start || scan_buffer2[scan_x] == scan_end)
        return (1);
    }

    // move down a line
    scan_buffer2 += scan_lpitch;
  }

  // return failure
  return (0);
}