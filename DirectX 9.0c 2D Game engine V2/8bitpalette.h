#pragma once

#include "globals.h"

int setPaletteEntry(int color_index, LPPALETTEENTRY color);
int getPaletteEntry(int color_index, LPPALETTEENTRY color);
int loadPaletteEntryFromFile(char * filename, LPPALETTEENTRY palette);
int savePaletteToFile(char * filename, LPPALETTEENTRY palette);
int savePalette(LPPALETTEENTRY sav_palette);
int setPalette(LPPALETTEENTRY set_palette);

int rotateColors(int start_index, int end_index);
int blinkColors(int command, BLINKER_PTR new_light, int id);

void screenTransitions(int effect, UCHAR * vbuffer, int lpitch);