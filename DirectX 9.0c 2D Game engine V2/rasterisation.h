#pragma once

#include "globals.h"

int drawClipLine(int x0, int y0, int x1, int y1, int color, UCHAR * dest_buffer, int lpitch);
int drawClipLine16(int x0, int y0, int x1, int y1, int color, UCHAR * dest_buffer, int lpitch);
int clipLine(int &x1, int &y1, int &x2, int &y2);
int drawLine(int xo, int yo, int x1, int y1, int color, UCHAR * vb_start, int lpitch);
int drawLine16(int xo, int yo, int x1, int y1, int color, UCHAR * vb_start, int lpitch);
int drawPixel(int x, int y, int color, UCHAR * video_buffer, int lpitch);
int drawRectangle(int x1, int y1, int x2, int y2, int color, LPDIRECTDRAWSURFACE7 lpdds);

void HLine(int x1, int x2, int y, int color, UCHAR * vbuffer, int lpitch);
void VLine(int y1, int y2, int x, int color, UCHAR * vbuffer, int lpitch);
void HLine16(int x1, int x2, int y, int color, UCHAR * vbuffer, int lpitch);
void VLine16(int y1, int y2, int x, int color, UCHAR * vbuffer, int lpitch);
int drawPixel16(int x, int y, int color, UCHAR * video_buffer, int lpitch);

// 2D 8-bit, 16-bit triangle rendering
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