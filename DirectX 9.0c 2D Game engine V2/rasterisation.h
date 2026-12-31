#pragma once

#include "globals.h"

/*
* Clips a line by updating the endpoints (x1, y1) and (x2, y2)
*/
int clipLine(int &x1, int &y1, int &x2, int &y2);

/*
*Draws a line between two endpoints at (x0, y0) and (x1, y1) in 8-bit mode. Based on Bresenham's algorithm.
*/
int drawLine8bit(int xo, int yo, int x1, int y1, int color, UCHAR * vbuffer, int lpitch);

/*
*Draws a line between two endpoints at (x0, y0) and (x1, y1) in 16-bit mode. Based on Bresenham's algorithm.
*/
int drawLine16bit(int x0, int y0, int x1, int y1, USHORT colour, UCHAR *vbuffer, int lpitch);

/*
* Draws a clipped line starting from the endpoints (x1, y1) and (x2, y2), 8-bit mode only.
*/
int drawClipLine8bit(int x0, int y0, int x1, int y1, UCHAR colour, UCHAR *vbuffer, int lpitch);

/*
* Draws a clipped line starting from the endpoints (x1, y1) and (x2, y2), 16-bit mode only.
*/
int drawClipLine16bit(int x0, int y0, int x1, int y1, int color, UCHAR *vbuffer, int lpitch);

/*
* Draws (plots) a coloured pixel at (x, y) in the video buffer provided. 8-bit mode.
*/
int drawPixel8bit(int x, int y, int color, UCHAR *vbuffer, int lpitch);

/*
* Draws (plots) a coloured pixel at (x, y) in the video buffer provided. 16-bit mode.
*/
int drawPixel16bit(int x, int y, int color, UCHAR *vbuffer, int lpitch);

/*
* Draws a filled rectangle with DirectDraw methods
*/
int drawRectangle(int x1, int y1, int x2, int y2, int color, LPDIRECTDRAWSURFACE7 lpdds);

/*
* Draws a horizontal line with Mem_Set_WORD. 8-bit mode.
*/
void horizontalLine8bit(int x1, int x2, int y, int color, UCHAR * vbuffer, int lpitch);

/*
* Draws a vertical line based on the pitch. 8-bit mode.
*/
void verticalLine8bit(int y1, int y2, int x, int color, UCHAR * vbuffer, int lpitch);

/*
* Draws a horizontal line with Mem_Set_WORD. 16-bit mode.
*/
void horizontalLine16bit(int x1, int x2, int y, int color, UCHAR * vbuffer, int lpitch);

/*
* Draws a vertical line based on the pitch. 16-bit mode.
*/
void verticalLine16bit(int y1, int y2, int x, int color, UCHAR * vbuffer, int lpitch);

/*
* Draws a flat-top triangle, 8-bit mode.
*/
void drawFlatTopTriangle8bit(int xleft, int yleft, int xright, int yright, int xb, int yb,
	int colour, UCHAR *vbuffer, int mempitch);

/*
* Draws a flat-bottom triangle, 8-bit mode.
*/
void drawFlatBottomTriangle8bit(int xt, int yt, int xleft, int yleft, int xright, int yright, 
	int colour, UCHAR *vbuffer, int mempitch);

void drawTopTriangle16(int x1, int y1, int x2, int y2, int x3, int y3, int color, UCHAR * vbuffer, int mempitch);
void drawBottomTriangle16(int x1, int y1, int x2, int y2, int x3, int y3, int color, UCHAR * vbuffer, int mempitch);

void drawTopTriangleFP(int x1, int y1, int x2, int y2, int x3, int y3, int color, UCHAR * vbuffer, int mempitch);
void drawBottomTriangleFP(int x1, int y1, int x2, int y2, int x3, int y3, int color, UCHAR * vbuffer, int mempitch);

void drawTriangle2D(int x1, int y1, int x2, int y2, int x3, int y3,
  int color, UCHAR * vbuffer, int mempitch);

void drawTriangle2D16(int x1, int y1, int x2, int y2, int x3, int y3,
  int color, UCHAR * vbuffer, int mempitch);

void drawTriangleFP2D(int x1, int y1, int x2, int y2, int x3, int y3,
  int color, UCHAR * vbuffer, int mempitch);

inline void drawQuadrilateralFP2D(int x0, int y0, int x1, int y1,
  int x2, int y2, int x3, int y3,
  int color, UCHAR * vbuffer, int mempitch);

// general 2D 8-bit, 16-bit polygon rendering and transforming functions
void drawFilledPolygon2D(POLYGON2D_PTR poly, UCHAR * vbuffer, int mempitch);
void drawFilledPolygon2D16(POLYGON2D_PTR poly, UCHAR * vbuffer, int mempitch);
int translatePolygon2D(POLYGON2D_PTR poly, int dx, int dy);
int rotatePolygon2D(POLYGON2D_PTR poly, int theta);
int scalePolygon2D(POLYGON2D_PTR poly, float sx, float sy);

int translatePolygon2DMatrix(POLYGON2D_PTR poly, int dx, int dy);
int rotatePolygon2DMatrix(POLYGON2D_PTR poly, int theta);
int scalePolygon2DMatrix(POLYGON2D_PTR poly, float sx, float sy);
int drawPolygon2D(POLYGON2D_PTR poly, UCHAR * vbuffer, int lpitch);
int drawPolygon2D16(POLYGON2D_PTR poly, UCHAR * vbuffer, int lpitch);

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

void drawFilledPolygon2D16(POLYGON2D_PTR poly, UCHAR * _vbuffer, int mempitch);
void drawFilledPolygon2D(POLYGON2D_PTR poly, UCHAR * vbuffer, int mempitch);