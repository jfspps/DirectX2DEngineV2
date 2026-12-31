#include "rasterisation.h"

inline void Mem_Set_WORD(void * dest, USHORT data, int count) {
  // this function fills or sets unsigned 16-bit aligned memory
  // count is number of words

  _asm {
    mov edi, dest; edi points to destination memory
    mov ecx, count; number of 16 - bit words to move
    mov ax, data; 16 - bit data
    rep stosw; move data
  }
}

inline void Mem_Set_QUAD(void * dest, UINT data, int count) {
  // this function fills or sets unsigned 32-bit aligned memory
  // count is number of quads

  _asm {
    mov edi, dest; edi points to destination memory
    mov ecx, count; number of 32 - bit words to move
    mov eax, data; 32 - bit data
    rep stosd; move data
  }
}

int clipLine(int &x1, int &y1, int &x2, int &y2){

	// internal clipping codes
	#define CLIP_CODE_C  0x0000 // completely in clipping region
	#define CLIP_CODE_N  0x0008 // crosses top edge (bits 1000)
	#define CLIP_CODE_S  0x0004 // crosses bottom edge (bits 0100)
	#define CLIP_CODE_E  0x0002 // crosses right edge (bits 0010)
	#define CLIP_CODE_W  0x0001 // crosses left edge (bits 0001)

	#define CLIP_CODE_NE 0x000a // bits 1010
	#define CLIP_CODE_SE 0x0006 // bits 0110
	#define CLIP_CODE_NW 0x0009 // bits 1001
	#define CLIP_CODE_SW 0x0005 // bits 0101

	// this function updates the passed coords;
	// store them here temporarily and update
	// at the end if all OK
	int x1Clipped = x1, 
		y1Clipped = y1, 
		x2Clipped = x2, 
		y2Clipped = y2;

	// points 1 and 2 clip codes
	int p1_code = 0, 
		p2_code = 0;

	// determine codes for p1 and p2
	if (y1 < minClipY)
		p1_code |= CLIP_CODE_S;
	else
	if (y1 > maxClipY)
		p1_code |= CLIP_CODE_N;

	if (x1 < minClipX)
		p1_code |= CLIP_CODE_W;
	else
	if (x1 > maxClipX)
		p1_code |= CLIP_CODE_E;

	if (y2 < minClipY)
		p2_code |= CLIP_CODE_S;
	else
	if (y2 > maxClipY)
		p2_code |= CLIP_CODE_N;

	if (x2 < minClipX)
		p2_code |= CLIP_CODE_W;
	else
	if (x2 > maxClipX)
		p2_code |= CLIP_CODE_E;

	// try and trivially reject
	if ((p1_code & p2_code)) 
		return(0);

	// test for totally visible, if so leave points untouched
	if (p1_code == 0 && p2_code == 0)
		return(1);

	// determine end clip point for p1
	switch(p1_code){
		case CLIP_CODE_C: 
			break;

		case CLIP_CODE_N:
			{
				y1Clipped = maxClipY;
				x1Clipped = x1 + 0.5+(maxClipY-y1)*(x2-x1)/(y2-y1);
			} break;

		case CLIP_CODE_S:
			{
				y1Clipped = minClipY;
				x1Clipped = x1 + 0.5+(minClipY-y1)*(x2-x1)/(y2-y1);
			} break;

		case CLIP_CODE_W:
			{
				x1Clipped = minClipX;
				y1Clipped = y1 + 0.5+(minClipX-x1)*(y2-y1)/(x2-x1);
			} break;

		case CLIP_CODE_E:
			{
				x1Clipped = maxClipX;
				y1Clipped = y1 + 0.5+(maxClipX-x1)*(y2-y1)/(x2-x1);
			} break;

		// these cases are more complex, must compute 2 intersections
		case CLIP_CODE_NE:
			{
				// north hline intersection
				y1Clipped = maxClipY;
				x1Clipped = x1 + 0.5+(maxClipY-y1)*(x2-x1)/(y2-y1);

				// test if intersection is valid, of so then done, else compute next
				if (x1Clipped < minClipX || x1Clipped > maxClipX){
					// east vline intersection
					x1Clipped = maxClipX;
					y1Clipped = y1 + 0.5+(maxClipX-x1)*(y2-y1)/(x2-x1);
				}
			} break;

		case CLIP_CODE_SE:
			{
				// south hline intersection
				y1Clipped = minClipY;
				x1Clipped = x1 + 0.5+(minClipY-y1)*(x2-x1)/(y2-y1);
				
				// test if intersection is valid, of so then done, else compute next
				if (x1Clipped < minClipX || x1Clipped > maxClipX){
					// east vline intersection
					x1Clipped = maxClipX;
					y1Clipped = y1 + 0.5+(maxClipX-x1)*(y2-y1)/(x2-x1);
				}
			} break;
		 
		case CLIP_CODE_NW:
			{
				// north hline intersection
				y1Clipped = maxClipY;
				x1Clipped = x1 + 0.5+(maxClipY-y1)*(x2-x1)/(y2-y1);
				
				// test if intersection is valid, of so then done, else compute next
				if (x1Clipped < minClipX || x1Clipped > maxClipX){
					x1Clipped = minClipX;
					y1Clipped = y1 + 0.5+(minClipX-x1)*(y2-y1)/(x2-x1);	
				}
			} break;
		
		case CLIP_CODE_SW:
			{
				// south hline intersection
				y1Clipped = minClipY;
				x1Clipped = x1 + 0.5+(minClipY-y1)*(x2-x1)/(y2-y1);
				
				// test if intersection is valid, of so then done, else compute next
				if (x1Clipped < minClipX || x1Clipped > maxClipX){
					x1Clipped = minClipX;
					y1Clipped = y1 + 0.5+(minClipX-x1)*(y2-y1)/(x2-x1);
				}
			} break;
		
		default:break;
	}

	// determine clip point for p2
	switch(p2_code){
		case CLIP_CODE_C: break;

		case CLIP_CODE_N:
			{
				y2Clipped = maxClipY;
				x2Clipped = x2 + (maxClipY-y2)*(x1-x2)/(y1-y2);
			} break;
		
		case CLIP_CODE_S:
			{
				y2Clipped = minClipY;
				x2Clipped = x2 + (minClipY-y2)*(x1-x2)/(y1-y2);
			} break;
		
		case CLIP_CODE_W:
			{
				x2Clipped = minClipX;
				y2Clipped = y2 + (minClipX-x2)*(y1-y2)/(x1-x2);
			} break;
		
		case CLIP_CODE_E:
			{
				x2Clipped = maxClipX;
				y2Clipped = y2 + (maxClipX-x2)*(y1-y2)/(x1-x2);
			} break;
			
		// these cases are more complex, must compute 2 intersections
		case CLIP_CODE_NE:
			{
				// north hline intersection
				y2Clipped = maxClipY;
				x2Clipped = x2 + 0.5 + (maxClipY-y2)*(x1-x2)/(y1-y2);
				
				// test if intersection is valid, of so then done, else compute next
				if (x2Clipped < minClipX || x2Clipped > maxClipX){
					// east vline intersection
					x2Clipped = maxClipX;
					y2Clipped = y2 + 0.5 + (maxClipX-x2)*(y1-y2)/(x1-x2);
				}
			} break;
		
		case CLIP_CODE_SE:
			{
				// south hline intersection
				y2Clipped = minClipY;
				x2Clipped = x2 + 0.5 + (minClipY-y2)*(x1-x2)/(y1-y2);
				
				// test if intersection is valid, of so then done, else compute next
				
				if (x2Clipped < minClipX || x2Clipped > maxClipX){
					// east vline intersection
					x2Clipped = maxClipX;
					y2Clipped = y2 + 0.5 + (maxClipX-x2)*(y1-y2)/(x1-x2);
				}
			} break;
		
		case CLIP_CODE_NW:
			{
				// north hline intersection
				y2Clipped = maxClipY;
				x2Clipped = x2 + 0.5 + (maxClipY-y2)*(x1-x2)/(y1-y2);
				
				// test if intersection is valid, of so then done, else compute next
				if (x2Clipped < minClipX || x2Clipped > maxClipX){
					x2Clipped = minClipX;
					y2Clipped = y2 + 0.5 + (minClipX-x2)*(y1-y2)/(x1-x2);
				}
			} break;
		
		case CLIP_CODE_SW:
			{
				// south hline intersection
				y2Clipped = minClipY;
				x2Clipped = x2 + 0.5 + (minClipY-y2)*(x1-x2)/(y1-y2);
				
				// test if intersection is valid, of so then done, else compute next
				if (x2Clipped < minClipX || x2Clipped > maxClipX)
				{
					x2Clipped = minClipX;
					y2Clipped = y2 + 0.5 + (minClipX-x2)*(y1-y2)/(x1-x2);
				}
			} break;
		
		default:break;
	}

	// do bounds check
	if ((x1Clipped < minClipX) || (x1Clipped > maxClipX) ||
		(y1Clipped < minClipY) || (y1Clipped > maxClipY) ||
		(x2Clipped < minClipX) || (x2Clipped > maxClipX) ||
		(y2Clipped < minClipY) || (y2Clipped > maxClipY) ){
			return(0);
	} 

	// update coords
	x1 = x1Clipped;
	y1 = y1Clipped;
	x2 = x2Clipped;
	y2 = y2Clipped;

	return(1);
}

int drawLine8bit(int x0, int y0, int x1, int y1, int color, 
             UCHAR * vbuffer, int lpitch){

  int dx,   // difference in x's
		dy,   // difference in y's
		dx2,  // equals (dx*2), used to calc. error
		dy2,  // equals (dy*2), used to calc. error
		xInc, // no. of pixels to move along x-axis
	  yInc, // no. of pixels to move along y-axis
		decision, // decision variable
		index; // used for looping

	// pre-compute first pixel address in video buffer
	vbuffer = vbuffer + x0 + y0*lpitch;

	// compute horizontal and vertical deltas
	dx = x1 - x0;
	dy = y1 - y0;

	// test which direction the line is going in 
	// and then expect x to change by one unit
	if (dx >= 0){
		xInc = 1;
	} else if (dx < 0) {
		xInc = -1;
		dx = -dx; // need absolute value
	} else {
		dx = 0;
	}

	// test which direction the line is going in 
	// and then expect y to change by one scan line (pitch)
	if (dy >= 0){
		yInc = lpitch;
	} else if (dy < 0) {
		yInc = -lpitch;
		dy = -dy;  // need absolute value
	} else {
		dy = 0;
	}

	// prep
	dx2 = dx << 1;
	dy2 = dy << 1;


	if (dx > dy){
		// |m| < 1, eventually we will 
		// move one unit along the x-axis;
		// ignore the else block, this will never run
		// in this case

		// initialise, then update decision in y
		decision = dy2 - dx;
		
		// draw the line
		for (index = 0; index <= dx; index++){
			// plot pixel
			*vbuffer = color;
			
			if (decision >= 0){
				// ready to move pointer to next row (y);
				// bring back decision and test again later
				decision -= dx2;
				vbuffer += yInc;
			}
			
			decision += dy2;
			
			// move to the next column (x)
			vbuffer += xInc;
		}
	} else {
		// |m| >= 1, eventually we will 
		// move one unit along the y-axis;
		// ignore the if block, that will never run
		// in this case
		decision = dx2 - dy;
		
		// draw the line
		for (index = 0; index <= dy; index++){
			// set the pixel
			*vbuffer = color;
			
			// test if error overflowed
			if (decision >= 0){
				// ready to move pointer to next column (x);
				// bring back decision and test again later
				decision -= dy2;
				vbuffer += xInc;
			}
			
			decision += dx2;
			
			// move to the next row (y)
			vbuffer += yInc;
		}
	}

	// return success
	return(1);
}

int drawLine16bit(int x0, int y0, int x1, int y1, 
				  USHORT colour, UCHAR *vbuffer, int lpitch){

	int dx,   // difference in x's
		dy,   // difference in y's
		dx2,  // equals (dx*2), used to calc. error
		dy2,  // equals (dy*2), used to calc. error
		xInc, // no. of pixels to move along x-axis
	    yInc, // no. of pixels to move along y-axis
		decision, // decision variable
		index; // used for looping

	int lpitch2 = lpitch >> 1;

	// pre-compute first pixel address in video buffer based on 16bit data
	USHORT *videoBufferUShort = (USHORT *)vbuffer + x0 + y0*lpitch2;

	// compute horizontal and vertical deltas
	dx = x1 - x0;
	dy = y1 - y0;

	// test which direction the line is going in 
	// and then expect x to change by one unit
	if (dx >= 0){
		xInc = 1;
	} else if (dx < 0) {
		xInc = -1;
		dx = -dx; // need absolute value
	} else {
		dx = 0;
	}

	// test which direction the line is going in 
	// and then expect y to change by one scan line (pitch)
	if (dy >= 0){
		yInc = lpitch2;
	} else if (dy < 0) {
		yInc = -lpitch2;
		dy = -dy;  // need absolute value
	} else {
		dy = 0;
	}

	// prep
	dx2 = dx << 1;
	dy2 = dy << 1;


	if (dx > dy){
		// |m| < 1, eventually we will 
		// move one unit along the x-axis;
		// ignore the else block, this will never run
		// in this case

		// initialise, then update decision in y
		decision = dy2 - dx;
		
		// draw the line
		for (index = 0; index <= dx; index++){
			// plot pixel
			*videoBufferUShort = (USHORT)colour;
			
			if (decision >= 0){
				// ready to move pointer to next row (y);
				// bring back decision and test again later
				decision -= dx2;
				videoBufferUShort += yInc;
			}
			
			decision += dy2;
			
			// move to the next column (x)
			videoBufferUShort += xInc;
		}
	} else {
		// |m| >= 1, eventually we will 
		// move one unit along the y-axis;
		// ignore the if block, that will never run
		// in this case
		decision = dx2 - dy;
		
		// draw the line
		for (index = 0; index <= dy; index++){
			// set the pixel
			*videoBufferUShort = (USHORT)colour;
			
			// test if error overflowed
			if (decision >= 0){
				// ready to move pointer to next column (x);
				// bring back decision and test again later
				decision -= dy2;
				videoBufferUShort += xInc;
			}
			
			decision += dx2;
			
			// move to the next row (y)
			videoBufferUShort += yInc;
		}
	}

	// return success
	return(1);
}


int drawClipLine8bit(int x0, int y0, int x1, int y1, UCHAR colour, 
					 UCHAR *vbuffer, int lpitch){

	int cxs, cys,
		cxe, cye;

	// clip and draw each line
	cxs = x0;
	cys = y0;
	cxe = x1;
	cye = y1;

	// clip the line
	if (clipLine(cxs, cys, cxe, cye))
		drawLine8bit(cxs, cys, cxe, cye, colour, vbuffer, lpitch);

	// return success
	return(1);
}

int drawClipLine16bit(int x0, int y0, int x1, int y1, int color,
  UCHAR *vbuffer, int lpitch) {
 
  int cxs, cys,
  cxe, cye;

  // clip and draw each line
  cxs = x0;
  cys = y0;
  cxe = x1;
  cye = y1;

  // clip the line
  if (clipLine(cxs, cys, cxe, cye))
    drawLine16bit(cxs, cys, cxe, cye, color, vbuffer, lpitch);

  return (1);
}

int drawPixel8bit(int x, int y, int color, UCHAR *vbuffer, int lpitch) {

  vbuffer[x + y * lpitch] = color;

  return (1);
}

int drawPixel16bit(int x, int y, int color, UCHAR * vbuffer, int lpitch) {

  ((USHORT *) vbuffer)[x + y * (lpitch >> 1)] = color;

  return (1);
}

int drawRectangle(int x1, int y1, int x2, int y2, int color, LPDIRECTDRAWSURFACE7 lpdds) {
  
  DDBLTFX ddbltfx; // this contains the DDBLTFX structure
  RECT fill_area; // this contains the destination rectangle

  // clear out the structure and set the size field
  DDRAW_INIT_STRUCT(ddbltfx);

  // set the dwfillcolor field to the desired color
  ddbltfx.dwFillColor = color;

  // fill in the destination rectangle data (your data)
  fill_area.top = y1;
  fill_area.left = x1;
  fill_area.bottom = y2;
  fill_area.right = x2;

  // ready to blt to surface, in this case blt to primary
  lpdds->Blt( &fill_area, // ptr to dest rectangle
    NULL, // ptr to source surface, NA
    NULL, // ptr to source rectangle, NA
    DDBLT_COLORFILL | DDBLT_WAIT, // fill and wait
    &
    ddbltfx); // ptr to DDBLTFX structure

  return (1);
}

void horizontalLine16bit(int x1, int x2, int y, int color, UCHAR * vbuffer, int lpitch) {

  int temp; // used for temporary storage during endpoint swap

  USHORT * vbuffer2 = (USHORT * ) vbuffer; // short pointer to buffer

  // convert pitch to words
  lpitch = lpitch >> 1;

  // perform trivial rejections
  if (y > maxClipY || y < minClipY)
    return;

  // sort x1 and x2, so that x2 > x1
  if (x1 > x2) {
    temp = x1;
    x1 = x2;
    x2 = temp;
  }

  // perform trivial rejections
  if (x1 > maxClipX || x2 < minClipX)
    return;

  // now clip
  x1 = ((x1 < minClipX) ? minClipX : x1);
  x2 = ((x2 > maxClipX) ? maxClipX : x2);

  // draw the row of pixels
  Mem_Set_WORD((vbuffer2 + (y * lpitch) + x1), color, x2 - x1 + 1);
}

void verticalLine16bit(int y1, int y2, int x, int color, UCHAR * vbuffer, int lpitch) {
  // draw a vertical line, note that a memset function can no longer be
  // used since the pixel addresses are no longer contiguous in memory
  // note that the end points of the line must be on the screen

  USHORT * start_offset; // starting memory offset of line

  int index, // loop index
  temp; // used for temporary storage during swap

  // convert lpitch to number of words
  lpitch = lpitch >> 1;

  // perform trivial rejections
  if (x > maxClipX || x < minClipX)
    return;

  // make sure y2 > y1
  if (y1 > y2) {
    temp = y1;
    y1 = y2;
    y2 = temp;
  }

  // perform trivial rejections
  if (y1 > maxClipY || y2 < minClipY)
    return;

  // now clip
  y1 = ((y1 < minClipY) ? minClipY : y1);
  y2 = ((y2 > maxClipY) ? maxClipY : y2);

  // compute starting position
  start_offset = (USHORT * ) vbuffer + (y1 * lpitch) + x;

  // draw line one pixel at a time
  for (index = 0; index <= y2 - y1; index++) {
    // set the pixel
    * start_offset = color;

    // move downward to next line
    start_offset += lpitch;

  }

}

void horizontalLine8bit(int x1, int x2, int y, int color, UCHAR * vbuffer, int lpitch) {
  
  int temp; // used for temporary storage during endpoint swap

  // perform trivial rejections
  if (y > maxClipY || y < minClipY)
    return;

  // sort x1 and x2, so that x2 > x1
  if (x1 > x2) {
    temp = x1;
    x1 = x2;
    x2 = temp;
  }

  // perform trivial rejections
  if (x1 > maxClipX || x2 < minClipX)
    return;

  // now clip
  x1 = ((x1 < minClipX) ? minClipX : x1);
  x2 = ((x2 > maxClipX) ? maxClipX : x2);

  // draw the row of pixels
  memset((UCHAR * )(vbuffer + (y * lpitch) + x1),
    (UCHAR) color, x2 - x1 + 1);
}

void verticalLine8bit(int y1, int y2, int x, int color, UCHAR * vbuffer, int lpitch) {
  // draw a vertical line, note that a memset function can no longer be
  // used since the pixel addresses are no longer contiguous in memory
  // note that the end points of the line must be on the screen

  UCHAR * start_offset; // starting memory offset of line

  int index, // loop index
  temp; // used for temporary storage during swap

  // perform trivial rejections
  if (x > maxClipX || x < minClipX)
    return;

  // make sure y2 > y1
  if (y1 > y2) {
    temp = y1;
    y1 = y2;
    y2 = temp;
  }

  // perform trivial rejections
  if (y1 > maxClipY || y2 < minClipY)
    return;

  // now clip
  y1 = ((y1 < minClipY) ? minClipY : y1);
  y2 = ((y2 > maxClipY) ? maxClipY : y2);

  // compute starting position
  start_offset = vbuffer + (y1 * lpitch) + x;

  // draw line one pixel at a time
  for (index = 0; index <= y2 - y1; index++) {
    // set the pixel
    * start_offset = (UCHAR) color;

    // move downward to next line
    start_offset += lpitch;
  }
}

void drawFlatTopTriangle8bit(
	int xleft, int yleft, int xright, int yright, int xb, int yb,
	int colour, UCHAR *vbuffer, int mempitch){

	float dx_right,    // the dx/dy ratio of the right edge of line
		  dx_left,     // the dx/dy ratio of the left edge of line
		  xStart, xEnd,    
		  height;

	int temp_x,        // used during sorting as temps
		temp_y,
		right,         // used by clipping
		left;

	// destination address of next scanline
	UCHAR *dest_addr = NULL;

	// test order of xleft and xright
	if (xright < xleft){
		temp_x = xright;
		xright = xleft;
		xleft = temp_x;
	}

	// compute delta's
	height = yb - yleft;

	dx_left  = (xb - xleft) / height;
	dx_right = (xb - xright) / height;

	// set starting points
	xStart = (float) xleft;
	xEnd = (float) xright + (float) 0.5;

	// perform y clipping
	if (yleft < minClipY){
	   xStart += dx_left*(float)(-yleft + minClipY);
	   xEnd += dx_right*(float)(-yleft + minClipY);

	   // reset yleft
	   yleft = minClipY;
	}

	if (yb > maxClipY)
	   yb = maxClipY;

	// compute starting address in video memory
	dest_addr = vbuffer + yleft*mempitch;

	// test if x clipping is needed
	if (xleft >= minClipX && xleft <= maxClipX &&
		xright >= minClipX && xright <= maxClipX &&
		xb >= minClipX && xb <= maxClipX){
			
			for (temp_y = yleft; temp_y <= yb; temp_y++, dest_addr += mempitch){
				memset((UCHAR *)dest_addr + (unsigned int)xStart,
					colour, (unsigned int)(xEnd - xStart + 1));

				// adjust starting point and ending point
				xStart += dx_left;
				xEnd += dx_right;
			}

		} else {
			// clip x axis with slower version
			
			for (temp_y = yleft; temp_y <= yb; temp_y++, dest_addr += mempitch){
				// do x clip
				left  = (int)xStart;
				right = (int)xEnd;
				
				// adjust starting point and ending point
				xStart += dx_left;
				xEnd += dx_right;
				
				// clip line
				if (left < minClipX){
					left = minClipX;

					if (right < minClipX)
						continue;
				}

				if (right > maxClipX){
					right = maxClipX;
					
					if (left > maxClipX)
						continue;
				}
				
				memset((UCHAR *) dest_addr + (unsigned int)left,
					colour, (unsigned int)(right - left + 1));
			}
	}
}

void drawFlatBottomTriangle8bit(
	int xt, int yt, int xleft, int yleft, int xright, int yright, 
	int colour, UCHAR *vbuffer, int mempitch){

	float dx_right,    // the dx/dy ratio of the right edge of line
		dx_left,     // the dx/dy ratio of the left edge of line
		xStart, xEnd,
		height;

	int temp_x,        // used during sorting as temps
		temp_y,
		right,         // used by clipping
		left;

	// destination address of next scanline
	UCHAR *dest_addr;

	// test order of xleft and xright
	if (xright < xleft){
		temp_x = xleft;
		xleft     = xright;
		xright     = temp_x;
	}

	// compute delta's
	height = yright - yt;

	dx_left  = (xleft - xt) / height;
	dx_right = (xright - xt) / height;

	// set starting points
	xStart = (float) xt;
	xEnd = (float) xt; // +(float)0.5;

	// perform y clipping
	if (yt < minClipY){
		xStart += dx_left * (float)(-yt + minClipY);
		xEnd += dx_right * (float)(-yt + minClipY);

		// reset yt
		yt = minClipY;
	}

	if (yright > maxClipY)
		yright = maxClipY;

	// compute starting address in video memory
	dest_addr = vbuffer + yt*mempitch;

	// test if x clipping is needed
	if (xt >= minClipX && xt <= maxClipX &&
		xleft >= minClipX && xleft <= maxClipX &&
		xright >= minClipX && xright <= maxClipX){
			
			for (temp_y = yt; temp_y <= yright; temp_y++, dest_addr += mempitch){
				memset((UCHAR  *)dest_addr + (unsigned int)xStart,
					colour,(unsigned int)(xEnd - xStart + 1));

				// adjust starting point and ending point
				xStart += dx_left;
				xEnd += dx_right;
			}

	} else {
		// clip x axis with slower version

		for (temp_y = yt; temp_y <= yright; temp_y++, dest_addr += mempitch){
			// do x clip
			left  = (int)xStart;
			right = (int)xEnd;

			// adjust starting point and ending point
			xStart += dx_left;
			xEnd += dx_right;

			// clip line
			if (left < minClipX){
				left = minClipX;

				if (right < minClipX)
					continue;
			}

			if (right > maxClipX){
				right = maxClipX;

				if (left > maxClipX)
					continue;
			}
			
			memset((UCHAR *)dest_addr + (unsigned int)left,
				colour,(unsigned int)(right - left + 1));
		}
	}
}

void drawTopTriangle16(int x1, int y1,
  int x2, int y2,
  int x3, int y3,
  int color,
  UCHAR * _dest_buffer, int mempitch) {

  float dx_right, // the dx/dy ratio of the right edge of line
  dx_left, // the dx/dy ratio of the left edge of line
  xs, xe, // the starting and ending points of the edges
  height; // the height of the triangle

  int temp_x, // used during sorting as temps
  temp_y,
  right, // used by clipping
  left;

  // cast dest buffer to ushort
  USHORT * vbuffer = (USHORT * ) _dest_buffer;

  // destination address of next scanline
  USHORT * dest_addr = NULL;

  // recompute mempitch in 16-bit words
  mempitch = (mempitch >> 1);

  // test order of x1 and x2
  if (x2 < x1) {
    temp_x = x2;
    x2 = x1;
    x1 = temp_x;
  }

  // compute delta's
  height = y3 - y1;

  dx_left = (x3 - x1) / height;
  dx_right = (x3 - x2) / height;

  // set starting points
  xs = (float) x1;
  xe = (float) x2 + (float) 0.5;

  // perform y clipping
  if (y1 < minClipY) {
    // compute new xs and ys
    xs = xs + dx_left * (float)(-y1 + minClipY);
    xe = xe + dx_right * (float)(-y1 + minClipY);

    // reset y1
    y1 = minClipY;

  }

  if (y3 > maxClipY)
    y3 = maxClipY;

  // compute starting address in video memory
  dest_addr = vbuffer + y1 * mempitch;

  // test if x clipping is needed
  if (x1 >= minClipX && x1 <= maxClipX &&
    x2 >= minClipX && x2 <= maxClipX &&
    x3 >= minClipX && x3 <= maxClipX) {
    // draw the triangle
    for (temp_y = y1; temp_y <= y3; temp_y++, dest_addr += mempitch) {
      // draw the line
      Mem_Set_WORD(dest_addr + (unsigned int) xs, color, (unsigned int)(xe - xs + 1));

      // adjust starting point and ending point
      xs += dx_left;
      xe += dx_right;
    }
  } else {
    // clip x axis with slower version

    // draw the triangle
    for (temp_y = y1; temp_y <= y3; temp_y++, dest_addr += mempitch) {
      // do x clip
      left = (int) xs;
      right = (int) xe;

      // adjust starting point and ending point
      xs += dx_left;
      xe += dx_right;

      // clip line
      if (left < minClipX) {
        left = minClipX;

        if (right < minClipX)
          continue;
      }

      if (right > maxClipX) {
        right = maxClipX;

        if (left > maxClipX)
          continue;
      }

      // draw the line
      Mem_Set_WORD(dest_addr + (unsigned int) left, color, (unsigned int)(right - left + 1));
    }
  }
}

void drawBottomTriangle16(int x1, int y1,
  int x2, int y2,
  int x3, int y3,
  int color,
  UCHAR * _dest_buffer, int mempitch) {

  float dx_right, // the dx/dy ratio of the right edge of line
  dx_left, // the dx/dy ratio of the left edge of line
  xs, xe, // the starting and ending points of the edges
  height; // the height of the triangle

  int temp_x, // used during sorting as temps
  temp_y,
  right, // used by clipping
  left;

  // cast dest buffer to ushort
  USHORT * vbuffer = (USHORT * ) _dest_buffer;

  // destination address of next scanline
  USHORT * dest_addr = NULL;

  // recompute mempitch in 16-bit words
  mempitch = (mempitch >> 1);

  // test order of x1 and x2
  if (x3 < x2) {
    temp_x = x2;
    x2 = x3;
    x3 = temp_x;
  }

  // compute delta's
  height = y3 - y1;

  dx_left = (x2 - x1) / height;
  dx_right = (x3 - x1) / height;

  // set starting points
  xs = (float) x1;
  xe = (float) x1; // +(float)0.5;

  // perform y clipping
  if (y1 < minClipY) {
    // compute new xs and ys
    xs = xs + dx_left * (float)(-y1 + minClipY);
    xe = xe + dx_right * (float)(-y1 + minClipY);

    // reset y1
    y1 = minClipY;
  }

  if (y3 > maxClipY)
    y3 = maxClipY;

  // compute starting address in video memory
  dest_addr = vbuffer + y1 * mempitch;

  // test if x clipping is needed
  if (x1 >= minClipX && x1 <= maxClipX &&
    x2 >= minClipX && x2 <= maxClipX &&
    x3 >= minClipX && x3 <= maxClipX) {
    // draw the triangle
    for (temp_y = y1; temp_y <= y3; temp_y++, dest_addr += mempitch) {
      // draw the line
      Mem_Set_WORD(dest_addr + (unsigned int) xs, color, (unsigned int)(xe - xs + 1));

      // adjust starting point and ending point
      xs += dx_left;
      xe += dx_right;
    }
  } else {
    // clip x axis with slower version

    // draw the triangle
    for (temp_y = y1; temp_y <= y3; temp_y++, dest_addr += mempitch) {
      // do x clip
      left = (int) xs;
      right = (int) xe;

      // adjust starting point and ending point
      xs += dx_left;
      xe += dx_right;

      // clip line
      if (left < minClipX) {
        left = minClipX;

        if (right < minClipX)
          continue;
      }

      if (right > maxClipX) {
        right = maxClipX;

        if (left > maxClipX)
          continue;
      }
      // draw the line
      Mem_Set_WORD(dest_addr + (unsigned int) left, color, (unsigned int)(right - left + 1));
    }
  }
}

void drawTriangleFP2D(int x1, int y1,
  int x2, int y2,
  int x3, int y3,
  int color,
  UCHAR * vbuffer, int mempitch) {
  // this function draws a triangle on the destination buffer using fixed point
  // it decomposes all triangles into a pair of flat top, flat bottom

  int temp_x, // used for sorting
  temp_y,
  new_x;

  // test for h lines and v lines
  if ((x1 == x2 && x2 == x3) || (y1 == y2 && y2 == y3))
    return;

  // sort p1,p2,p3 in ascending y order
  if (y2 < y1) {
    temp_x = x2;
    temp_y = y2;
    x2 = x1;
    y2 = y1;
    x1 = temp_x;
    y1 = temp_y;
  }

  // now we know that p1 and p2 are in order
  if (y3 < y1) {
    temp_x = x3;
    temp_y = y3;
    x3 = x1;
    y3 = y1;
    x1 = temp_x;
    y1 = temp_y;
  }

  // finally test y3 against y2
  if (y3 < y2) {
    temp_x = x3;
    temp_y = y3;
    x3 = x2;
    y3 = y2;
    x2 = temp_x;
    y2 = temp_y;

  }

  // do trivial rejection tests for clipping
  if (y3 < minClipY || y1 > maxClipY ||
    (x1 < minClipX && x2 < minClipX && x3 < minClipX) ||
    (x1 > maxClipX && x2 > maxClipX && x3 > maxClipX))
    return;

  // test if top of triangle is flat
  if (y1 == y2) {
    drawTopTriangleFP(x1, y1, x2, y2, x3, y3, color, vbuffer, mempitch);
  } else if (y2 == y3) {
    drawBottomTriangleFP(x1, y1, x2, y2, x3, y3, color, vbuffer, mempitch);
  } else {
    // general triangle that's needs to be broken up along long edge
    new_x = x1 + (int)(0.5 + (float)(y2 - y1) * (float)(x3 - x1) / (float)(y3 - y1));

    // draw each sub-triangle
    drawBottomTriangleFP(x1, y1, new_x, y2, x2, y2, color, vbuffer, mempitch);
    drawTopTriangleFP(x2, y2, new_x, y2, x3, y3, color, vbuffer, mempitch);
  }
}

void drawTriangle2D(int x1, int y1,
  int x2, int y2,
  int x3, int y3,
  int color,
  UCHAR * vbuffer, int mempitch) {
  // this function draws a triangle on the destination buffer
  // it decomposes all triangles into a pair of flat top, flat bottom

  int temp_x, // used for sorting
  temp_y,
  new_x;

  // test for h lines and v lines
  if ((x1 == x2 && x2 == x3) || (y1 == y2 && y2 == y3))
    return;

  // sort p1,p2,p3 in ascending y order
  if (y2 < y1) {
    temp_x = x2;
    temp_y = y2;
    x2 = x1;
    y2 = y1;
    x1 = temp_x;
    y1 = temp_y;
  }

  // now we know that p1 and p2 are in order
  if (y3 < y1) {
    temp_x = x3;
    temp_y = y3;
    x3 = x1;
    y3 = y1;
    x1 = temp_x;
    y1 = temp_y;
  }

  // finally test y3 against y2
  if (y3 < y2) {
    temp_x = x3;
    temp_y = y3;
    x3 = x2;
    y3 = y2;
    x2 = temp_x;
    y2 = temp_y;

  }

  // do trivial rejection tests for clipping
  if (y3 < minClipY || y1 > maxClipY ||
    (x1 < minClipX && x2 < minClipX && x3 < minClipX) ||
    (x1 > maxClipX && x2 > maxClipX && x3 > maxClipX))
    return;

  // test if top of triangle is flat
  if (y1 == y2) {
    drawFlatTopTriangle8bit(x1, y1, x2, y2, x3, y3, color, vbuffer, mempitch);
  } else if (y2 == y3) {
    drawFlatBottomTriangle8bit(x1, y1, x2, y2, x3, y3, color, vbuffer, mempitch);
  } else {
    // general triangle that's needs to be broken up along long edge
    new_x = x1 + (int)(0.5 + (float)(y2 - y1) * (float)(x3 - x1) / (float)(y3 - y1));

    // draw each sub-triangle
    drawFlatBottomTriangle8bit(x1, y1, new_x, y2, x2, y2, color, vbuffer, mempitch);
    drawFlatTopTriangle8bit(x2, y2, new_x, y2, x3, y3, color, vbuffer, mempitch);
  }
}

void drawTriangle2D16(int x1, int y1,
  int x2, int y2,
  int x3, int y3,
  int color,
  UCHAR * vbuffer, int mempitch) {
  // this function draws a triangle on the destination buffer
  // it decomposes all triangles into a pair of flat top, flat bottom

  int temp_x, // used for sorting
  temp_y,
  new_x;

  // test for h lines and v lines
  if ((x1 == x2 && x2 == x3) || (y1 == y2 && y2 == y3))
    return;

  // sort p1,p2,p3 in ascending y order
  if (y2 < y1) {
    temp_x = x2;
    temp_y = y2;
    x2 = x1;
    y2 = y1;
    x1 = temp_x;
    y1 = temp_y;
  }

  // now we know that p1 and p2 are in order
  if (y3 < y1) {
    temp_x = x3;
    temp_y = y3;
    x3 = x1;
    y3 = y1;
    x1 = temp_x;
    y1 = temp_y;
  }

  // finally test y3 against y2
  if (y3 < y2) {
    temp_x = x3;
    temp_y = y3;
    x3 = x2;
    y3 = y2;
    x2 = temp_x;
    y2 = temp_y;

  }

  // do trivial rejection tests for clipping
  if (y3 < minClipY || y1 > maxClipY ||
    (x1 < minClipX && x2 < minClipX && x3 < minClipX) ||
    (x1 > maxClipX && x2 > maxClipX && x3 > maxClipX))
    return;

  // test if top of triangle is flat
  if (y1 == y2) {
    drawTopTriangle16(x1, y1, x2, y2, x3, y3, color, vbuffer, mempitch);
  } else if (y2 == y3) {
    drawBottomTriangle16(x1, y1, x2, y2, x3, y3, color, vbuffer, mempitch);
  } else {
    // general triangle that's needs to be broken up along long edge
    new_x = x1 + (int)(0.5 + (float)(y2 - y1) * (float)(x3 - x1) / (float)(y3 - y1));

    // draw each sub-triangle
    drawBottomTriangle16(x1, y1, new_x, y2, x2, y2, color, vbuffer, mempitch);
    drawTopTriangle16(x2, y2, new_x, y2, x3, y3, color, vbuffer, mempitch);

  }

}

inline void drawQuadrilateralFP2D(int x0, int y0,
  int x1, int y1,
  int x2, int y2,
  int x3, int y3,
  int color,
  UCHAR * vbuffer, int mempitch) {
  // this function draws a 2D quadrilateral

  // simply call the triangle function 2x, let it do all the work
  drawTriangleFP2D(x0, y0, x1, y1, x3, y3, color, vbuffer, mempitch);
  drawTriangleFP2D(x1, y1, x2, y2, x3, y3, color, vbuffer, mempitch);

}

void drawTopTriangleFP(int x1, int y1,
  int x2, int y2,
  int x3, int y3,
  int color,
  UCHAR * vbuffer, int mempitch) {
  // this function draws a triangle that has a flat top using fixed point math

  int dx_right, // the dx/dy ratio of the right edge of line
  dx_left, // the dx/dy ratio of the left edge of line
  xs, xe, // the starting and ending points of the edges
  height; // the height of the triangle

  int temp_x, // used during sorting as temps
  temp_y,
  right, // used by clipping
  left;

  UCHAR * dest_addr;

  // test for degenerate
  if (y1 == y3 || y2 == y3)
    return;

  // test order of x1 and x2
  if (x2 < x1) {
    temp_x = x2;
    x2 = x1;
    x1 = temp_x;
  }

  // compute delta's
  height = y3 - y1;

  dx_left = ((x3 - x1) << FIXP16_SHIFT) / height;
  dx_right = ((x3 - x2) << FIXP16_SHIFT) / height;

  // set starting points
  xs = (x1 << FIXP16_SHIFT);
  xe = (x2 << FIXP16_SHIFT);

  // perform y clipping
  if (y1 < minClipY) {
    // compute new xs and ys
    xs = xs + dx_left * (-y1 + minClipY);
    xe = xe + dx_right * (-y1 + minClipY);

    // reset y1
    y1 = minClipY;

  }

  if (y3 > maxClipY)
    y3 = maxClipY;

  // compute starting address in video memory
  dest_addr = vbuffer + y1 * mempitch;

  // test if x clipping is needed
  if (x1 >= minClipX && x1 <= maxClipX &&
    x2 >= minClipX && x2 <= maxClipX &&
    x3 >= minClipX && x3 <= maxClipX) {
    // draw the triangle
    for (temp_y = y1; temp_y <= y3; temp_y++, dest_addr += mempitch) {
      memset((UCHAR * ) dest_addr + ((xs + FIXP16_ROUND_UP) >> FIXP16_SHIFT),
        color, (((xe - xs + FIXP16_ROUND_UP) >> FIXP16_SHIFT) + 1));

      // adjust starting point and ending point
      xs += dx_left;
      xe += dx_right;
    }

  } else {
    // clip x axis with slower version

    // draw the triangle
    for (temp_y = y1; temp_y <= y3; temp_y++, dest_addr += mempitch) {
      // do x clip
      left = ((xs + FIXP16_ROUND_UP) >> 16);
      right = ((xe + FIXP16_ROUND_UP) >> 16);

      // adjust starting point and ending point
      xs += dx_left;
      xe += dx_right;

      // clip line
      if (left < minClipX) {
        left = minClipX;

        if (right < minClipX)
          continue;
      }

      if (right > maxClipX) {
        right = maxClipX;

        if (left > maxClipX)
          continue;
      }

      memset((UCHAR * ) dest_addr + (unsigned int) left,
        color, (unsigned int)(right - left + 1));

    }

  }
}

void drawBottomTriangleFP(int x1, int y1,
  int x2, int y2,
  int x3, int y3,
  int color,
  UCHAR * vbuffer, int mempitch) {

  // this function draws a triangle that has a flat bottom using fixed point math

  int dx_right, // the dx/dy ratio of the right edge of line
  dx_left, // the dx/dy ratio of the left edge of line
  xs, xe, // the starting and ending points of the edges
  height; // the height of the triangle

  int temp_x, // used during sorting as temps
  temp_y,
  right, // used by clipping
  left;

  UCHAR * dest_addr;

  if (y1 == y2 || y1 == y3)
    return;

  // test order of x1 and x2
  if (x3 < x2) {
    temp_x = x2;
    x2 = x3;
    x3 = temp_x;

  }

  // compute delta's
  height = y3 - y1;

  dx_left = ((x2 - x1) << FIXP16_SHIFT) / height;
  dx_right = ((x3 - x1) << FIXP16_SHIFT) / height;

  // set starting points
  xs = (x1 << FIXP16_SHIFT);
  xe = (x1 << FIXP16_SHIFT);

  // perform y clipping
  if (y1 < minClipY) {
    // compute new xs and ys
    xs = xs + dx_left * (-y1 + minClipY);
    xe = xe + dx_right * (-y1 + minClipY);

    // reset y1
    y1 = minClipY;

  }

  if (y3 > maxClipY)
    y3 = maxClipY;

  // compute starting address in video memory
  dest_addr = vbuffer + y1 * mempitch;

  // test if x clipping is needed
  if (x1 >= minClipX && x1 <= maxClipX &&
    x2 >= minClipX && x2 <= maxClipX &&
    x3 >= minClipX && x3 <= maxClipX) {
    // draw the triangle
    for (temp_y = y1; temp_y <= y3; temp_y++, dest_addr += mempitch) {
      memset((UCHAR * ) dest_addr + ((xs + FIXP16_ROUND_UP) >> FIXP16_SHIFT),
        color, (((xe - xs + FIXP16_ROUND_UP) >> FIXP16_SHIFT) + 1));

      // adjust starting point and ending point
      xs += dx_left;
      xe += dx_right;

    }

  } else {
    // clip x axis with slower version

    // draw the triangle
    for (temp_y = y1; temp_y <= y3; temp_y++, dest_addr += mempitch) {
      // do x clip
      left = ((xs + FIXP16_ROUND_UP) >> FIXP16_SHIFT);
      right = ((xe + FIXP16_ROUND_UP) >> FIXP16_SHIFT);

      // adjust starting point and ending point
      xs += dx_left;
      xe += dx_right;

      // clip line
      if (left < minClipX) {
        left = minClipX;

        if (right < minClipX)
          continue;
      }

      if (right > maxClipX) {
        right = maxClipX;

        if (left > maxClipX)
          continue;
      }

      memset((UCHAR * ) dest_addr + left,
        color, (right - left + 1));

    }

  }

}



int translatePolygon2D(POLYGON2D_PTR poly, int dx, int dy) {
  // this function translates the center of a polygon

  // test for valid pointer
  if (!poly)
    return (0);

  // translate
  poly->x0 += dx;
  poly->y0 += dy;

  return (1);

}

int rotatePolygon2D(POLYGON2D_PTR poly, int theta) {
  // this function rotates the local coordinates of the polygon

  // test for valid pointer
  if (!poly)
    return (0);

  // test for negative rotation angle
  if (theta < 0)
    theta += 360;

  // loop and rotate each point, very crude, no lookup!!!
  for (int curr_vert = 0; curr_vert < poly->numVerts; curr_vert++) {

    // perform rotation
    float xr = (float) poly->vList[curr_vert].x * cosineLookup[theta] -
      (float) poly->vList[curr_vert].y * sineLookup[theta];

    float yr = (float) poly->vList[curr_vert].x * sineLookup[theta] +
      (float) poly->vList[curr_vert].y * cosineLookup[theta];

    // store result back
    poly->vList[curr_vert].x = xr;
    poly->vList[curr_vert].y = yr;

  }

  return (1);

}

int scalePolygon2D(POLYGON2D_PTR poly, float sx, float sy) {
  // this function scalesthe local coordinates of the polygon

  // test for valid pointer
  if (!poly)
    return (0);

  // loop and scale each point
  for (int curr_vert = 0; curr_vert < poly->numVerts; curr_vert++) {
    // scale and store result back
    poly->vList[curr_vert].x *= sx;
    poly->vList[curr_vert].y *= sy;

  }

  return (1);

}

int drawPolygon2D16(POLYGON2D_PTR poly, UCHAR * vbuffer, int lpitch) {
  // this function draws a POLYGON2D based on

  // test if the polygon is visible
  if (poly->state) {
    int index;
    // loop thru and draw a line from vertices 1 to n
    for (index = 0; index < poly->numVerts - 1; index++) {
      // draw line from ith to ith+1 vertex
      drawClipLine16bit(poly->vList[index].x + poly->x0,
        poly->vList[index].y + poly->y0,
        poly->vList[index + 1].x + poly->x0,
        poly->vList[index + 1].y + poly->y0,
        poly->color,
        vbuffer, lpitch);

    }

    // now close up polygon
    // draw line from last vertex to 0th
    drawClipLine16bit(poly->vList[0].x + poly->x0,
      poly->vList[0].y + poly->y0,
      poly->vList[index].x + poly->x0,
      poly->vList[index].y + poly->y0,
      poly->color,
      vbuffer, lpitch);

    return (1);
  } else
    return (0);

}

int drawPolygon2D(POLYGON2D_PTR poly, UCHAR * vbuffer, int lpitch) {
  // this function draws a POLYGON2D based on

  // test if the polygon is visible
  if (poly->state) {

    int index;
    // loop thru and draw a line from vertices 1 to n
    for (index = 0; index < poly->numVerts - 1; index++) {
      // draw line from ith to ith+1 vertex
      drawClipLine8bit(poly->vList[index].x + poly->x0,
        poly->vList[index].y + poly->y0,
        poly->vList[index + 1].x + poly->x0,
        poly->vList[index + 1].y + poly->y0,
        poly->color,
        vbuffer, lpitch);

    }

    // now close up polygon
    // draw line from last vertex to 0th
    drawClipLine8bit(poly->vList[0].x + poly->x0,
      poly->vList[0].y + poly->y0,
      poly->vList[index].x + poly->x0,
      poly->vList[index].y + poly->y0,
      poly->color,
      vbuffer, lpitch);

    return (1);
  } else
    return (0);

}

// these are the matrix versions, note they are more inefficient for
// single transforms, but their power comes into play when you concatenate
// multiple transformations, not to mention that all transforms are accomplished
// with the same code, just the matrix differs

int translatePolygon2DMatrix(POLYGON2D_PTR poly, int dx, int dy) {
  // this function translates the center of a polygon by using a matrix multiply
  // on the the center point, this is incredibly inefficient, but for educational purposes
  // if we had an object that wasn't in local coordinates then it would make more sense to
  // use a matrix, but since the origin of the object is at x0,y0 then 2 lines of code can
  // translate, but lets do it the hard way just to see :)

  // test for valid pointer
  if (!poly)
    return (0);

  MATRIX3X2 mt; // used to hold translation transform matrix

  // initialize the matrix with translation values dx dy
  Mat_Init_3X2(&mt, 1, 0, 0, 1, dx, dy);

  // create a 1x2 matrix to do the transform
  MATRIX1X2 p0 = {
    poly->x0,
    poly->y0
  };
  MATRIX1X2 p1 = {
    0,
    0
  }; // this will hold result

  // now translate via a matrix multiply
  Mat_Mul_1X2_3X2(&p0,&mt,&p1);

  // now copy the result back into polygon
  poly->x0 = p1.M[0];
  poly->y0 = p1.M[1];

  return (1);

}

int rotatePolygon2DMatrix(POLYGON2D_PTR poly, int theta) {
  // this function rotates the local coordinates of the polygon

  // test for valid pointer
  if (!poly)
    return (0);

  // test for negative rotation angle
  if (theta < 0)
    theta += 360;

  MATRIX3X2 mr; // used to hold rotation transform matrix

  // initialize the matrix with translation values dx dy
  Mat_Init_3X2(&mr, cosineLookup[theta], sineLookup[theta],
    -sineLookup[theta], cosineLookup[theta],
    0, 0);

  // loop and rotate each point, very crude, no lookup!!!
  for (int curr_vert = 0; curr_vert < poly->numVerts; curr_vert++) {
    // create a 1x2 matrix to do the transform
    MATRIX1X2 p0 = {
      poly->vList[curr_vert].x,
      poly->vList[curr_vert].y
    };
    MATRIX1X2 p1 = {
      0,
      0
    }; // this will hold result

    // now rotate via a matrix multiply
    Mat_Mul_1X2_3X2(&p0,&mr,&p1);

    // now copy the result back into vertex
    poly->vList[curr_vert].x = p1.M[0];
    poly->vList[curr_vert].y = p1.M[1];

  }

  return (1);

}

int scalePolygon2DMatrix(POLYGON2D_PTR poly, float sx, float sy) {
  // this function scalesthe local coordinates of the polygon

  // test for valid pointer
  if (!poly)
    return (0);

  MATRIX3X2 ms; // used to hold scaling transform matrix

  // initialize the matrix with translation values dx dy
  Mat_Init_3X2(&ms, sx, 0,
    0, sy,
    0, 0);

  // loop and scale each point
  for (int curr_vert = 0; curr_vert < poly->numVerts; curr_vert++) {
    // scale and store result back

    // create a 1x2 matrix to do the transform
    MATRIX1X2 p0 = {
      poly->vList[curr_vert].x,
      poly->vList[curr_vert].y
    };
    MATRIX1X2 p1 = {
      0,
      0
    }; // this will hold result

    // now scale via a matrix multiply
    Mat_Mul_1X2_3X2(&p0,&ms,&p1);

    // now copy the result back into vertex
    poly->vList[curr_vert].x = p1.M[0];
    poly->vList[curr_vert].y = p1.M[1];

  }

  return (1);

}

int Mat_Mul_3X3(MATRIX3X3_PTR ma, MATRIX3X3_PTR mb, MATRIX3X3_PTR mprod) {
  // this function multiplies two matrices together and
  // and stores the result

  for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 3; col++) {
      // compute dot product from row of ma
      // and column of mb

      float sum = 0; // used to hold result

      for (int index = 0; index < 3; index++) {
        // add in next product pair
        sum += (ma->M[row][index] * mb->M[index][col]);
      }

      // insert resulting row,col element
      mprod->M[row][col] = sum;

    }

  }

  return (1);

}

int Mat_Mul_1X3_3X3(MATRIX1X3_PTR ma, MATRIX3X3_PTR mb, MATRIX1X3_PTR mprod) {
  // this function multiplies a 1x3 matrix against a
  // 3x3 matrix - ma*mb and stores the result

  for (int col = 0; col < 3; col++) {
    // compute dot product from row of ma
    // and column of mb

    float sum = 0; // used to hold result

    for (int index = 0; index < 3; index++) {
      // add in next product pair
      sum += (ma->M[index] * mb->M[index][col]);
    }

    // insert resulting col element
    mprod->M[col] = sum;

  }

  return (1);

}

int Mat_Mul_1X2_3X2(MATRIX1X2_PTR ma, MATRIX3X2_PTR mb, MATRIX1X2_PTR mprod) {
  // this function multiplies a 1x2 matrix against a
  // 3x2 matrix - ma*mb and stores the result
  // using a dummy element for the 3rd element of the 1x2
  // to make the matrix multiply valid i.e. 1x3 X 3x2

  for (int col = 0; col < 2; col++) {
    // compute dot product from row of ma
    // and column of mb

    float sum = 0; // used to hold result

    int index;

    for (index = 0; index < 2; index++) {
      // add in next product pair
      sum += (ma->M[index] * mb->M[index][col]);
    }

    // add in last element * 1
    sum += mb->M[index][col];

    // insert resulting col element
    mprod->M[col] = sum;

  }

  return (1);
}

inline int Mat_Init_3X2(MATRIX3X2_PTR ma,
  float m00, float m01,
  float m10, float m11,
  float m20, float m21) {
  // this function fills a 3x2 matrix with the sent data in row major form
  ma->M[0][0] = m00;
  ma->M[0][1] = m01;
  ma->M[1][0] = m10;
  ma->M[1][1] = m11;
  ma->M[2][0] = m20;
  ma->M[2][1] = m21;

  return (1);
}

void drawFilledPolygon2D(POLYGON2D_PTR poly, UCHAR * vbuffer, int mempitch) {
  // this function draws a general n sided polygon

  int ydiff1, ydiff2, // difference between starting x and ending x
  xdiff1, xdiff2, // difference between starting y and ending y
  start, // starting offset of line between edges
  length, // distance from edge 1 to edge 2
  errorterm1, errorterm2, // error terms for edges 1 & 2
  offset1, offset2, // offset of current pixel in edges 1 & 2
  count1, count2, // increment count for edges 1 & 2
  xunit1, xunit2; // unit to advance x offset for edges 1 & 2

  // initialize count of number of edges drawn:
  int edgecount = poly->numVerts - 1;

  // determine which vertex is at top of polygon:

  int firstvert = 0; // start by assuming vertex 0 is at top

  int min_y = poly->vList[0].y; // find y coordinate of vertex 0

  for (int index = 1; index < poly->numVerts; index++) {
    // Search thru vertices
    if ((poly->vList[index].y) < min_y) {
      // is another vertex higher?
      firstvert = index;
      min_y = poly->vList[index].y;
    }

  }

  // finding starting and ending vertices of first two edges:
  int startvert1 = firstvert; // get starting vertex of edge 1
  int startvert2 = firstvert; // get starting vertex of edge 2
  int xstart1 = poly->vList[startvert1].x + poly->x0;
  int ystart1 = poly->vList[startvert1].y + poly->y0;
  int xstart2 = poly->vList[startvert2].x + poly->x0;
  int ystart2 = poly->vList[startvert2].y + poly->y0;
  int endvert1 = startvert1 - 1; // get ending vertex of edge 1

  if (endvert1 < 0)
    endvert1 = poly->numVerts - 1; // check for wrap

  int xend1 = poly->vList[endvert1].x + poly->x0; // get x & y coordinates
  int yend1 = poly->vList[endvert1].y + poly->y0; // of ending vertices
  int endvert2 = startvert2 + 1; // get ending vertex of edge 2

  if (endvert2 == (poly->numVerts))
    endvert2 = 0; // Check for wrap

  int xend2 = poly->vList[endvert2].x + poly->x0; // get x & y coordinates
  int yend2 = poly->vList[endvert2].y + poly->y0; // of ending vertices

  // draw the polygon:

  while (edgecount > 0) {
    // continue drawing until all edges drawn
    offset1 = mempitch * ystart1 + xstart1; // offset of edge 1
    offset2 = mempitch * ystart2 + xstart2; // offset of edge 2

    // initialize error terms
    // for edges 1 & 2
    errorterm1 = 0;
    errorterm2 = 0;

    // get absolute value of
    if ((ydiff1 = yend1 - ystart1) < 0)
      ydiff1 = -ydiff1;

    // x & y lengths of edges
    if ((ydiff2 = yend2 - ystart2) < 0)
      ydiff2 = -ydiff2;

    if ((xdiff1 = xend1 - xstart1) < 0) {
      // get value of length
      xunit1 = -1; // calculate X increment
      xdiff1 = -xdiff1;
    } else {
      xunit1 = 1;
    }

    if ((xdiff2 = xend2 - xstart2) < 0) {
      // Get value of length
      xunit2 = -1; // calculate X increment
      xdiff2 = -xdiff2;
    } else {
      xunit2 = 1;
    }

    // choose which of four routines to use
    if (xdiff1 > ydiff1) {
      // if x length of edge 1 is greater than y length
      if (xdiff2 > ydiff2) {
        // if X length of edge 2 is greater than y length

        // increment edge 1 on X and edge 2 on X:
        count1 = xdiff1; // count for x increment on edge 1
        count2 = xdiff2; // count for x increment on edge 2

        while (count1 && count2) {
          // continue drawing until one edge is done
          // calculate edge 1:
          while ((errorterm1 < xdiff1) && (count1 > 0)) {
            // finished w/edge 1?
            if (count1--) {
              // count down on edge 1
              offset1 += xunit1; // increment pixel offset
              xstart1 += xunit1;
            }

            errorterm1 += ydiff1; // increment error term

            if (errorterm1 < xdiff1) { // if not more than XDIFF
              vbuffer[offset1] = (UCHAR) poly->color; // ...plot a pixel
            }

          }

          errorterm1 -= xdiff1; // if time to increment X, restore error term

          // calculate edge 2:

          while ((errorterm2 < xdiff2) && (count2 > 0)) {
            // finished w/edge 2?
            if (count2--) {
              // count down on edge 2
              offset2 += xunit2; // increment pixel offset
              xstart2 += xunit2;
            }

            errorterm2 += ydiff2; // increment error term

            if (errorterm2 < xdiff2) { // if not more than XDIFF
              vbuffer[offset2] = (UCHAR) poly->color; // ...plot a pixel
            }

          }

          errorterm2 -= xdiff2; // if time to increment X, restore error term

          // draw line from edge 1 to edge 2:

          length = offset2 - offset1; // determine length of horizontal line

          if (length < 0) { // if negative...
            length = -length; // make it positive
            start = offset2; // and set START to edge 2
          } else
            start = offset1; // else set START to edge 1

          for (int index = start; index < start + length + 1; index++) { // From edge to edge...
            vbuffer[index] = (UCHAR) poly->color; // ...draw the line
          }

          offset1 += mempitch; // advance edge 1 offset to next line
          ystart1++;
          offset2 += mempitch; // advance edge 2 offset to next line
          ystart2++;

        }

      } else {
        // increment edge 1 on X and edge 2 on Y:
        count1 = xdiff1; // count for X increment on edge 1
        count2 = ydiff2; // count for Y increment on edge 2

        while (count1 && count2) { // continue drawing until one edge is done
          // calculate edge 1:
          while ((errorterm1 < xdiff1) && (count1 > 0)) { // finished w/edge 1?
            if (count1--) {
              // count down on edge 1
              offset1 += xunit1; // increment pixel offset
              xstart1 += xunit1;
            }

            errorterm1 += ydiff1; // increment error term

            if (errorterm1 < xdiff1) { // If not more than XDIFF
              vbuffer[offset1] = (UCHAR) poly->color; // ...plot a pixel
            }

          }

          errorterm1 -= xdiff1; // If time to increment X, restore error term

          // calculate edge 2:
          errorterm2 += xdiff2; // increment error term

          if (errorterm2 >= ydiff2) { // if time to increment Y...
            errorterm2 -= ydiff2; // ...restore error term
            offset2 += xunit2; // ...and advance offset to next pixel
            xstart2 += xunit2;
          }

          count2--;

          // draw line from edge 1 to edge 2:

          length = offset2 - offset1; // determine length of horizontal line

          if (length < 0) { // if negative...
            length = -length; // ...make it positive
            start = offset2; // and set START to edge 2
          } else
            start = offset1; // else set START to edge 1

          for (int index = start; index < start + length + 1; index++) // from edge to edge
          {
            vbuffer[index] = (UCHAR) poly->color; // ...draw the line
          }

          offset1 += mempitch; // advance edge 1 offset to next line
          ystart1++;
          offset2 += mempitch; // advance edge 2 offset to next line
          ystart2++;

        }
      }
    } else {
      if (xdiff2 > ydiff2) {
        // increment edge 1 on Y and edge 2 on X:

        count1 = ydiff1; // count for Y increment on edge 1
        count2 = xdiff2; // count for X increment on edge 2

        while (count1 && count2) { // continue drawing until one edge is done
          // calculate edge 1:

          errorterm1 += xdiff1; // Increment error term

          if (errorterm1 >= ydiff1) { // if time to increment Y...
            errorterm1 -= ydiff1; // ...restore error term
            offset1 += xunit1; // ...and advance offset to next pixel
            xstart1 += xunit1;
          }

          count1--;

          // Calculate edge 2:

          while ((errorterm2 < xdiff2) && (count2 > 0)) { // finished w/edge 1?
            if (count2--) { // count down on edge 2
              offset2 += xunit2; // increment pixel offset
              xstart2 += xunit2;
            }

            errorterm2 += ydiff2; // increment error term

            if (errorterm2 < xdiff2) { // if not more than XDIFF
              vbuffer[offset2] = (UCHAR) poly->color; // ...plot a pixel
            }
          }

          errorterm2 -= xdiff2; // if time to increment X, restore error term

          // draw line from edge 1 to edge 2:

          length = offset2 - offset1; // determine length of horizontal line

          if (length < 0) { // if negative...
            length = -length; // ...make it positive
            start = offset2; // and set START to edge 2
          } else
            start = offset1; // else set START to edge 1

          for (int index = start; index < start + length + 1; index++) // from edge to edge...
          {
            vbuffer[index] = (UCHAR) poly->color; // ...draw the line
          }

          offset1 += mempitch; // advance edge 1 offset to next line
          ystart1++;
          offset2 += mempitch; // advance edge 2 offset to next line
          ystart2++;

        }
      } else {
        // increment edge 1 on Y and edge 2 on Y:
        count1 = ydiff1; // count for Y increment on edge 1
        count2 = ydiff2; // count for Y increment on edge 2

        while (count1 && count2) {
          // continue drawing until one edge is done
          // calculate edge 1:
          errorterm1 += xdiff1; // increment error term

          if (errorterm1 >= ydiff1) { // if time to increment Y
            errorterm1 -= ydiff1; // ...restore error term
            offset1 += xunit1; // ...and advance offset to next pixel
            xstart1 += xunit1;
          }

          count1--;

          // calculate edge 2:
          errorterm2 += xdiff2; // increment error term

          if (errorterm2 >= ydiff2) { // if time to increment Y
            errorterm2 -= ydiff2; // ...restore error term
            offset2 += xunit2; // ...and advance offset to next pixel
            xstart2 += xunit2;
          }

          --count2;

          // draw line from edge 1 to edge 2:

          length = offset2 - offset1; // determine length of horizontal line

          if (length < 0) {
            // if negative...
            length = -length; // ...make it positive
            start = offset2; // and set START to edge 2
          } else
            start = offset1; // else set START to edge 1

          for (int index = start; index < start + length + 1; index++) { // from edge to edge
            vbuffer[index] = (UCHAR) poly->color; // ...draw the linee
          }

          offset1 += mempitch; // advance edge 1 offset to next line
          ystart1++;
          offset2 += mempitch; // advance edge 2 offset to next line
          ystart2++;

        }

      }

    }

    // another edge (at least) is complete. Start next edge, if any.
    if (!count1) { // if edge 1 is complete...
      --edgecount; // decrement the edge count
      startvert1 = endvert1; // make ending vertex into start vertex
      --endvert1; // and get new ending vertex

      if (endvert1 < 0)
        endvert1 = poly->numVerts - 1; // check for wrap

      xend1 = poly->vList[endvert1].x + poly->x0; // get x & y of new end vertex
      yend1 = poly->vList[endvert1].y + poly->y0;
    }

    if (!count2) { // if edge 2 is complete...
      --edgecount; // decrement the edge count
      startvert2 = endvert2; // make ending vertex into start vertex
      endvert2++; // and get new ending vertex

      if (endvert2 == (poly->numVerts))
        endvert2 = 0; // check for wrap

      xend2 = poly->vList[endvert2].x + poly->x0; // get x & y of new end vertex
      yend2 = poly->vList[endvert2].y + poly->y0;
    }
  }
}

void drawFilledPolygon2D16(POLYGON2D_PTR poly, UCHAR * _vbuffer, int mempitch) {
  // this function draws a general n sided polygon

  int ydiff1, ydiff2, // difference between starting x and ending x
  xdiff1, xdiff2, // difference between starting y and ending y
  start, // starting offset of line between edges
  length, // distance from edge 1 to edge 2
  errorterm1, errorterm2, // error terms for edges 1 & 2
  offset1, offset2, // offset of current pixel in edges 1 & 2
  count1, count2, // increment count for edges 1 & 2
  xunit1, xunit2; // unit to advance x offset for edges 1 & 2

  // recast vbuffer into short version since this is a 16 bit mode
  USHORT * vbuffer = (USHORT * ) _vbuffer;

  // convert mempitch into WORD or 16bit stride
  mempitch = (mempitch >> 1);

  // initialize count of number of edges drawn:
  int edgecount = poly->numVerts - 1;

  // determine which vertex is at top of polygon:

  int firstvert = 0; // start by assuming vertex 0 is at top

  int min_y = poly->vList[0].y; // find y coordinate of vertex 0

  for (int index = 1; index < poly->numVerts; index++) {
    // Search thru vertices
    if ((poly->vList[index].y) < min_y) {
      // is another vertex higher?
      firstvert = index;
      min_y = poly->vList[index].y;
    }

  }

  // finding starting and ending vertices of first two edges:
  int startvert1 = firstvert; // get starting vertex of edge 1
  int startvert2 = firstvert; // get starting vertex of edge 2
  int xstart1 = poly->vList[startvert1].x + poly->x0;
  int ystart1 = poly->vList[startvert1].y + poly->y0;
  int xstart2 = poly->vList[startvert2].x + poly->x0;
  int ystart2 = poly->vList[startvert2].y + poly->y0;
  int endvert1 = startvert1 - 1; // get ending vertex of edge 1

  if (endvert1 < 0)
    endvert1 = poly->numVerts - 1; // check for wrap

  int xend1 = poly->vList[endvert1].x + poly->x0; // get x & y coordinates
  int yend1 = poly->vList[endvert1].y + poly->y0; // of ending vertices
  int endvert2 = startvert2 + 1; // get ending vertex of edge 2

  if (endvert2 == (poly->numVerts))
    endvert2 = 0; // Check for wrap

  int xend2 = poly->vList[endvert2].x + poly->x0; // get x & y coordinates
  int yend2 = poly->vList[endvert2].y + poly->y0; // of ending vertices

  // draw the polygon:

  while (edgecount > 0) {
    // continue drawing until all edges drawn
    offset1 = mempitch * ystart1 + xstart1; // offset of edge 1
    offset2 = mempitch * ystart2 + xstart2; // offset of edge 2

    // initialize error terms
    // for edges 1 & 2
    errorterm1 = 0;
    errorterm2 = 0;

    // get absolute value of
    if ((ydiff1 = yend1 - ystart1) < 0)
      ydiff1 = -ydiff1;

    // x & y lengths of edges
    if ((ydiff2 = yend2 - ystart2) < 0)
      ydiff2 = -ydiff2;

    if ((xdiff1 = xend1 - xstart1) < 0) {
      // get value of length
      xunit1 = -1; // calculate X increment
      xdiff1 = -xdiff1;
    } else {
      xunit1 = 1;
    }

    if ((xdiff2 = xend2 - xstart2) < 0) {
      // Get value of length
      xunit2 = -1; // calculate X increment
      xdiff2 = -xdiff2;
    } else {
      xunit2 = 1;
    }

    // choose which of four routines to use
    if (xdiff1 > ydiff1) {
      // if x length of edge 1 is greater than y length
      if (xdiff2 > ydiff2) {
        // if X length of edge 2 is greater than y length

        // increment edge 1 on X and edge 2 on X:
        count1 = xdiff1; // count for x increment on edge 1
        count2 = xdiff2; // count for x increment on edge 2

        while (count1 && count2) {
          // continue drawing until one edge is done
          // calculate edge 1:
          while ((errorterm1 < xdiff1) && (count1 > 0)) {
            // finished w/edge 1?
            if (count1--) {
              // count down on edge 1
              offset1 += xunit1; // increment pixel offset
              xstart1 += xunit1;
            }

            errorterm1 += ydiff1; // increment error term

            if (errorterm1 < xdiff1) { // if not more than XDIFF
              vbuffer[offset1] = (USHORT) poly->color; // ...plot a pixel
            }

          }

          errorterm1 -= xdiff1; // if time to increment X, restore error term

          // calculate edge 2:

          while ((errorterm2 < xdiff2) && (count2 > 0)) {
            // finished w/edge 2?
            if (count2--) {
              // count down on edge 2
              offset2 += xunit2; // increment pixel offset
              xstart2 += xunit2;
            }

            errorterm2 += ydiff2; // increment error term

            if (errorterm2 < xdiff2) { // if not more than XDIFF
              vbuffer[offset2] = (USHORT) poly->color; // ...plot a pixel
            }

          }

          errorterm2 -= xdiff2; // if time to increment X, restore error term

          // draw line from edge 1 to edge 2:

          length = offset2 - offset1; // determine length of horizontal line

          if (length < 0) { // if negative...
            length = -length; // make it positive
            start = offset2; // and set START to edge 2
          } else
            start = offset1; // else set START to edge 1

          for (int index = start; index < start + length + 1; index++) { // From edge to edge...
            vbuffer[index] = (USHORT) poly->color; // ...draw the line
          }

          offset1 += mempitch; // advance edge 1 offset to next line
          ystart1++;
          offset2 += mempitch; // advance edge 2 offset to next line
          ystart2++;

        }

      } else {
        // increment edge 1 on X and edge 2 on Y:
        count1 = xdiff1; // count for X increment on edge 1
        count2 = ydiff2; // count for Y increment on edge 2

        while (count1 && count2) { // continue drawing until one edge is done
          // calculate edge 1:
          while ((errorterm1 < xdiff1) && (count1 > 0)) { // finished w/edge 1?
            if (count1--) {
              // count down on edge 1
              offset1 += xunit1; // increment pixel offset
              xstart1 += xunit1;
            }

            errorterm1 += ydiff1; // increment error term

            if (errorterm1 < xdiff1) { // If not more than XDIFF
              vbuffer[offset1] = (USHORT) poly->color; // ...plot a pixel
            }

          }

          errorterm1 -= xdiff1; // If time to increment X, restore error term

          // calculate edge 2:
          errorterm2 += xdiff2; // increment error term

          if (errorterm2 >= ydiff2) { // if time to increment Y...
            errorterm2 -= ydiff2; // ...restore error term
            offset2 += xunit2; // ...and advance offset to next pixel
            xstart2 += xunit2;
          }

          count2--;

          // draw line from edge 1 to edge 2:

          length = offset2 - offset1; // determine length of horizontal line

          if (length < 0) { // if negative...
            length = -length; // ...make it positive
            start = offset2; // and set START to edge 2
          } else
            start = offset1; // else set START to edge 1

          for (int index = start; index < start + length + 1; index++) // from edge to edge
          {
            vbuffer[index] = (USHORT) poly->color; // ...draw the line
          }

          offset1 += mempitch; // advance edge 1 offset to next line
          ystart1++;
          offset2 += mempitch; // advance edge 2 offset to next line
          ystart2++;

        }
      }
    } else {
      if (xdiff2 > ydiff2) {
        // increment edge 1 on Y and edge 2 on X:

        count1 = ydiff1; // count for Y increment on edge 1
        count2 = xdiff2; // count for X increment on edge 2

        while (count1 && count2) { // continue drawing until one edge is done
          // calculate edge 1:

          errorterm1 += xdiff1; // Increment error term

          if (errorterm1 >= ydiff1) { // if time to increment Y...
            errorterm1 -= ydiff1; // ...restore error term
            offset1 += xunit1; // ...and advance offset to next pixel
            xstart1 += xunit1;
          }

          count1--;

          // Calculate edge 2:

          while ((errorterm2 < xdiff2) && (count2 > 0)) { // finished w/edge 1?
            if (count2--) { // count down on edge 2
              offset2 += xunit2; // increment pixel offset
              xstart2 += xunit2;
            }

            errorterm2 += ydiff2; // increment error term

            if (errorterm2 < xdiff2) { // if not more than XDIFF
              vbuffer[offset2] = (USHORT) poly->color; // ...plot a pixel
            }
          }

          errorterm2 -= xdiff2; // if time to increment X, restore error term

          // draw line from edge 1 to edge 2:

          length = offset2 - offset1; // determine length of horizontal line

          if (length < 0) { // if negative...
            length = -length; // ...make it positive
            start = offset2; // and set START to edge 2
          } else
            start = offset1; // else set START to edge 1

          for (int index = start; index < start + length + 1; index++) // from edge to edge...
          {
            vbuffer[index] = (USHORT) poly->color; // ...draw the line
          }

          offset1 += mempitch; // advance edge 1 offset to next line
          ystart1++;
          offset2 += mempitch; // advance edge 2 offset to next line
          ystart2++;

        }
      } else {
        // increment edge 1 on Y and edge 2 on Y:
        count1 = ydiff1; // count for Y increment on edge 1
        count2 = ydiff2; // count for Y increment on edge 2

        while (count1 && count2) {
          // continue drawing until one edge is done
          // calculate edge 1:
          errorterm1 += xdiff1; // increment error term

          if (errorterm1 >= ydiff1) { // if time to increment Y
            errorterm1 -= ydiff1; // ...restore error term
            offset1 += xunit1; // ...and advance offset to next pixel
            xstart1 += xunit1;
          }

          count1--;

          // calculate edge 2:
          errorterm2 += xdiff2; // increment error term

          if (errorterm2 >= ydiff2) { // if time to increment Y
            errorterm2 -= ydiff2; // ...restore error term
            offset2 += xunit2; // ...and advance offset to next pixel
            xstart2 += xunit2;
          }

          --count2;

          // draw line from edge 1 to edge 2:

          length = offset2 - offset1; // determine length of horizontal line

          if (length < 0) {
            // if negative...
            length = -length; // ...make it positive
            start = offset2; // and set START to edge 2
          } else
            start = offset1; // else set START to edge 1

          for (int index = start; index < start + length + 1; index++) { // from edge to edge
            vbuffer[index] = (USHORT) poly->color; // ...draw the linee
          }

          offset1 += mempitch; // advance edge 1 offset to next line
          ystart1++;
          offset2 += mempitch; // advance edge 2 offset to next line
          ystart2++;

        }

      }

    }

    // another edge (at least) is complete. Start next edge, if any.
    if (!count1) { // if edge 1 is complete...
      --edgecount; // decrement the edge count
      startvert1 = endvert1; // make ending vertex into start vertex
      --endvert1; // and get new ending vertex

      if (endvert1 < 0)
        endvert1 = poly->numVerts - 1; // check for wrap

      xend1 = poly->vList[endvert1].x + poly->x0; // get x & y of new end vertex
      yend1 = poly->vList[endvert1].y + poly->y0;
    }

    if (!count2) { // if edge 2 is complete...
      --edgecount; // decrement the edge count
      startvert2 = endvert2; // make ending vertex into start vertex
      endvert2++; // and get new ending vertex

      if (endvert2 == (poly->numVerts))
        endvert2 = 0; // check for wrap

      xend2 = poly->vList[endvert2].x + poly->x0; // get x & y of new end vertex
      yend2 = poly->vList[endvert2].y + poly->y0;

    }

  }
}