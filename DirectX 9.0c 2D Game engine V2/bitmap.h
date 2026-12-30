#pragma once

#include "globals.h"

// simple bitmap image functions
int createBitmap(BITMAP_IMAGE_PTR image, int x, int y, int width, int height, int bpp = 8);
int destroyBitmap(BITMAP_IMAGE_PTR image);
int drawBitmap(BITMAP_IMAGE_PTR source_bitmap, UCHAR * dest_buffer, int lpitch, int transparent);
int drawBitmap16(BITMAP_IMAGE_PTR source_bitmap, UCHAR * dest_buffer, int lpitch, int transparent);
int loadImageBitmap(BITMAP_IMAGE_PTR image, BITMAP_FILE_PTR bitmap, int cx, int cy, int mode);
int loadImageBitmap16(BITMAP_IMAGE_PTR image, BITMAP_FILE_PTR bitmap, int cx, int cy, int mode);
int scrollBitmap(BITMAP_IMAGE_PTR image, int dx, int dy = 0);

int copyBitmap(BITMAP_IMAGE_PTR dest_bitmap, int dest_x, int dest_y,
  BITMAP_IMAGE_PTR source_bitmap, int source_x, int source_y,
  int width, int height);

int flipBitmap(UCHAR * image, int bytes_per_line, int height);

int scanImageBitmap(BITMAP_FILE_PTR bitmap, LPDIRECTDRAWSURFACE7 lpdds, int cx, int cy);

// bitmap file functions
int loadBitmapFile(BITMAP_FILE_PTR bitmap, char * filename);
int unloadBitmapFile(BITMAP_FILE_PTR bitmap);