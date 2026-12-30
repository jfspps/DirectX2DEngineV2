#pragma once

#include "globals.h"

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