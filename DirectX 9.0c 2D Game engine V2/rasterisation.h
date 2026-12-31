#pragma once

#include "globals.h"

// memory manipulation functions
inline void Mem_Set_WORD(void * dest, USHORT data, int count);
inline void Mem_Set_QUAD(void * dest, UINT data, int count);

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

/*
* Draws a flat-top triangle, 16-bit mode.
*/
void drawFlatTopTriangle16bit(int xleft, int yleft,
  int xright, int yright,
  int xb, int yb,
  int color,
  UCHAR * _dest_buffer, int mempitch);

/*
* Draws a flat-bottom triangle, 16-bit mode.
*/
void drawFlatBottomTriangle16bit(int xt, int yt,
  int xleft, int yleft,
  int xright, int yright,
  int color,
  UCHAR * _dest_buffer, int mempitch);

/*
* Draws a triangle, decomposing all triangles into a pair of 
* flat top, flat bottom triangles. 8-bit mode.
*/
void drawTriangle2D8Bit(int x1, int y1, int x2, int y2, int x3, int y3,
  int color, UCHAR * vbuffer, int mempitch);

/*
* Draws a triangle, decomposing all triangles into a pair of 
* flat top, flat bottom triangles. 16-bit mode.
*/
void drawTriangle2D16bit(int x1, int y1, int x2, int y2, int x3, int y3,
  int color, UCHAR * vbuffer, int mempitch);

/*
* Draws a triangle using fixed point, decomposing all triangles into a pair 
* of flat top, flat bottom triangles
*/
void drawTriangleFP2D(int x1, int y1, int x2, int y2, int x3, int y3,
  int color, UCHAR * vbuffer, int mempitch);

/*
* Draws a 2D quadrilateral, fixed point
*/
inline void drawQuadrilateralFP2D(int x0, int y0, int x1, int y1,
  int x2, int y2, int x3, int y3,
  int color, UCHAR * vbuffer, int mempitch);

/*
* Draws a triangle that has a flat top using fixed point math
*/
void drawFlatTopTriangleFP(int xleft, int yleft,
  int xright, int yright,
  int xb, int yb,
  int color,
  UCHAR * vbuffer, int mempitch);

/*
* Draws a triangle that has a flat bottom using fixed point math
*/
void drawFlatBottomTriangleFP(int xt, int yt,
  int xleft, int yleft,
  int xright, int yright,
  int color,
  UCHAR * vbuffer, int mempitch);

/*
* Translates the center of a polygon
*/
int translatePolygon2D(POLYGON2D_PTR poly, int dx, int dy);

/*
* Rotates the local coordinates of the polygon by theta degrees
*/
int rotatePolygon2D(POLYGON2D_PTR poly, int theta);

/*
* Scales the local coordinates of the polygon by sx > 0 and sy > 0
*/
int scalePolygon2D(POLYGON2D_PTR poly, float sx, float sy);

/*
* Draws a POLYGON2D based on the struct poly. 8-bit mode.
*/
int drawPolygon2D8bit(POLYGON2D_PTR poly, UCHAR *vbuffer, int lpitch);

/*
* Draws a POLYGON2D based on the struct poly. 16-bit mode.
*/
int drawPolygon2D16bit(POLYGON2D_PTR poly, UCHAR *vbuffer, int lpitch);

/*
* Translates the center of a polygon with a matrix. Not very efficient for single transformations.
*/
int translatePolygon2DMatrix(POLYGON2D_PTR poly, int dx, int dy);

/*
* Rotates the local coordinates of the polygon (by theta degrees) with a matrix. 
* Not very efficient for single transformations.
*/
int rotatePolygon2DMatrix(POLYGON2D_PTR poly, int theta);

/*
* Scales the local coordinates of the polygon (by sx > 0 and sy > 0) with a matrix. 
* Not very efficient for single transformations.
*/
int scalePolygon2DMatrix(POLYGON2D_PTR poly, float sx, float sy);

/* 
* Multiplies a 3x3 matrix with a 3x3matrix, storing the result as mprod
*/
int Mat_Mul_3X3(MATRIX3X3_PTR ma,
  MATRIX3X3_PTR mb,
  MATRIX3X3_PTR mprod);

/* 
* Multiplies a 1x3 matrix with a 3x3matrix, storing the result as mprod
*/
int Mat_Mul_1X3_3X3(MATRIX1X3_PTR ma,
  MATRIX3X3_PTR mb,
  MATRIX1X3_PTR mprod);

/* 
* Adds a dummy (third) element to a 1x2 matrix to make it 1x3, before multiplying 
* it with a 3x2 matrix, storing the result as mprod
*/
int Mat_Mul_1X2_3X2(MATRIX1X2_PTR ma,
  MATRIX3X2_PTR mb,
  MATRIX1X2_PTR mprod);

/*
* Fills a 3x2 matrix with the sent data in row major form
*/
inline int Mat_Init_3X2(MATRIX3X2_PTR ma,
  float m00, float m01,
  float m10, float m11,
  float m20, float m21);

/*
* Draws a general n sided polygon based on the struct poly. 8-bit mode only.
*/
void drawFilledPolygon2D8bit(POLYGON2D_PTR poly, UCHAR * vbuffer, int mempitch);

/*
* Draws a general n sided polygon based on the struct poly. 16-bit mode only.
*/
void drawFilledPolygon2D16bit(POLYGON2D_PTR poly, UCHAR * vbuffer, int mempitch);
