#pragma once

#include <windows.h>
#include <windowsx.h>

// should also add WINMM.LIB as linker dependency 
#include <mmsystem.h>
#include <iostream>

#include <ddraw.h>

#include "globals.h"


// PROTOTYPES /////////////////////////////////////////////

// DirectDraw functions
int DirectDrawInit(int width, int height, int bpp, int windowed = 0);
int DirectDrawShutdown(void);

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

// BOB functions
int createBOB(BOB_PTR bob, int x, int y, int width, int height, int num_frames, int attr,
  int mem_flags = 0, USHORT color_key_value = 0, int bpp = 8);
int cloneBOB(BOB_PTR source, BOB_PTR dest);
int destroyBOB(BOB_PTR bob);
int drawBOB(BOB_PTR bob, LPDIRECTDRAWSURFACE7 dest);
int drawScaledBOB(BOB_PTR bob, int swidth, int sheight, LPDIRECTDRAWSURFACE7 dest);
int drawBOB16(BOB_PTR bob, LPDIRECTDRAWSURFACE7 dest);
int drawScaledBOB16(BOB_PTR bob, int swidth, int sheight, LPDIRECTDRAWSURFACE7 dest);

int loadFrameBOB(BOB_PTR bob, BITMAP_FILE_PTR bitmap, int frame, int cx, int cy, int mode);
int loadFrameBOB16(BOB_PTR bob, BITMAP_FILE_PTR bitmap, int frame, int cx, int cy, int mode);
int animateBOB(BOB_PTR bob);
int moveBOB(BOB_PTR bob);
int loadAnimationBOB(BOB_PTR bob, int anim_index, int num_frames, int * sequence);
int setPosBOB(BOB_PTR bob, int x, int y);
int setVelBOB(BOB_PTR bob, int xv, int yv);
int setAnimSpeedBOB(BOB_PTR bob, int speed);
int setAnimationBOB(BOB_PTR bob, int anim_index);
int hideBOB(BOB_PTR bob);
int showBOB(BOB_PTR bob);
int collisionBOBS(BOB_PTR bob1, BOB_PTR bob2);

// general utility functions
DWORD getClock(void);
DWORD startClock(void);
DWORD waitClock(DWORD count);

int collisionTest(int x1, int y1, int w1, int h1,
  int x2, int y2, int w2, int h2);

int colorScan(int x1, int y1, int x2, int y2,
  UCHAR scan_start, UCHAR scan_end,
  UCHAR * scan_buffer, int scan_lpitch);

int colorScan16(int x1, int y1, int x2, int y2,
  USHORT scan_start, USHORT scan_end,
  UCHAR * scan_buffer, int scan_lpitch);

// graphics functions
int drawClipLine(int x0, int y0, int x1, int y1, int color, UCHAR * dest_buffer, int lpitch);
int drawClipLine16(int x0, int y0, int x1, int y1, int color, UCHAR * dest_buffer, int lpitch);
int clipLine(int & x1, int & y1, int & x2, int & y2);
int drawLine(int xo, int yo, int x1, int y1, int color, UCHAR * vb_start, int lpitch);
int drawLine16(int xo, int yo, int x1, int y1, int color, UCHAR * vb_start, int lpitch);
int drawPixel(int x, int y, int color, UCHAR * video_buffer, int lpitch);
int drawRectangle(int x1, int y1, int x2, int y2, int color, LPDIRECTDRAWSURFACE7 lpdds);

void HLine(int x1, int x2, int y, int color, UCHAR * vbuffer, int lpitch);
void VLine(int y1, int y2, int x, int color, UCHAR * vbuffer, int lpitch);
void HLine16(int x1, int x2, int y, int color, UCHAR * vbuffer, int lpitch);
void VLine16(int y1, int y2, int x, int color, UCHAR * vbuffer, int lpitch);
void screenTransitions(int effect, UCHAR * vbuffer, int lpitch);
int drawPixel16(int x, int y, int color, UCHAR * video_buffer, int lpitch);

// palette functions
int setPaletteEntry(int color_index, LPPALETTEENTRY color);
int getPaletteEntry(int color_index, LPPALETTEENTRY color);
int loadPaletteEntryFromFile(char * filename, LPPALETTEENTRY palette);
int savePaletteToFile(char * filename, LPPALETTEENTRY palette);
int savePalette(LPPALETTEENTRY sav_palette);
int setPalette(LPPALETTEENTRY set_palette);
int rotateColors(int start_index, int end_index);
int blinkColors(int command, BLINKER_PTR new_light, int id);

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

// bitmap file functions
int loadBitmapFile(BITMAP_FILE_PTR bitmap, char * filename);
int unloadBitmapFile(BITMAP_FILE_PTR bitmap);

// gdi functions
int drawTextGDI(char * text, int x, int y, COLORREF color, LPDIRECTDRAWSURFACE7 lpdds);
int drawTextGDI(char * text, int x, int y, int color, LPDIRECTDRAWSURFACE7 lpdds);

// error functions
int openErrorFile(char * filename, FILE * fp_override = NULL);
int closeErrorFile(void);
int writeError(char * string, ...);

// 2d 8-bit, 16-bit triangle rendering
void drawTopTriangle(int x1, int y1, int x2, int y2, int x3, int y3, int color, UCHAR * dest_buffer, int mempitch);
void drawBottomTriangle(int x1, int y1, int x2, int y2, int x3, int y3, int color, UCHAR * dest_buffer, int mempitch);

void drawTopTriangle16(int x1, int y1, int x2, int y2, int x3, int y3, int color, UCHAR * dest_buffer, int mempitch);
void drawBottomTriangle16(int x1, int y1, int x2, int y2, int x3, int y3, int color, UCHAR * dest_buffer, int mempitch);

void drawTopTriangleFP(int x1, int y1, int x2, int y2, int x3, int y3, int color, UCHAR * dest_buffer, int mempitch);
void drawBottomTriangleFP(int x1, int y1, int x2, int y2, int x3, int y3, int color, UCHAR * dest_buffer, int mempitch);

void drawTriangle2D(int x1, int y1, int x2, int y2, int x3, int y3,
  int color, UCHAR * dest_buffer, int mempitch);

void drawTriangle2D16(int x1, int y1, int x2, int y2, int x3, int y3,
  int color, UCHAR * dest_buffer, int mempitch);

void drawTriangleFP2D(int x1, int y1, int x2, int y2, int x3, int y3,
  int color, UCHAR * dest_buffer, int mempitch);

inline void drawQuadrilateralFP2D(int x0, int y0, int x1, int y1,
  int x2, int y2, int x3, int y3,
  int color, UCHAR * dest_buffer, int mempitch);

// general 2D 8-bit, 16-bit polygon rendering and transforming functions
void drawFilledPolygon2D(POLYGON2D_PTR poly, UCHAR * vbuffer, int mempitch);
void drawFilledPolygon2D16(POLYGON2D_PTR poly, UCHAR * vbuffer, int mempitch);
int translatePolygon2D(POLYGON2D_PTR poly, int dx, int dy);
int rotatePolygon2D(POLYGON2D_PTR poly, int theta);
int scalePolygon2D(POLYGON2D_PTR poly, float sx, float sy);

void buildSineCosineTables(void);

int translatePolygon2DMatrix(POLYGON2D_PTR poly, int dx, int dy);
int rotatePolygon2DMatrix(POLYGON2D_PTR poly, int theta);
int scalePolygon2DMatrix(POLYGON2D_PTR poly, float sx, float sy);
int drawPolygon2D(POLYGON2D_PTR poly, UCHAR * vbuffer, int lpitch);
int drawPolygon2D16(POLYGON2D_PTR poly, UCHAR * vbuffer, int lpitch);

// math functions
int calcFastDistance2D(int x, int y);
float calcFastDistance3D(float x, float y, float z);

// collision detection functions
int findBoundingBoxPolygon2D(POLYGON2D_PTR poly,
  float & min_x, float & max_x,
  float & min_y, float & max_y);

int Mat_Mul_1X2_3X2(MATRIX1X2_PTR ma,
  MATRIX3X2_PTR mb,
  MATRIX1X2_PTR mprod);

int Mat_Mul_1X3_3X3(MATRIX1X3_PTR ma,
  MATRIX3X3_PTR mb,
  MATRIX1X3_PTR mprod);

int Mat_Mul_3X3(MATRIX3X3_PTR ma,
  MATRIX3X3_PTR mb,
  MATRIX3X3_PTR mprod);

inline int Mat_Init_3X2(MATRIX3X2_PTR ma,
  float m00, float m01,
  float m10, float m11,
  float m20, float m21);

// memory manipulation functions
inline void Mem_Set_WORD(void * dest, USHORT data, int count);
inline void Mem_Set_QUAD(void * dest, UINT data, int count);