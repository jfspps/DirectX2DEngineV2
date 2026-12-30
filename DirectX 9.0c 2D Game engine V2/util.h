#pragma once

#include "globals.h"

// general utility functions
DWORD getClock(void);
DWORD startClock(void);
DWORD waitClock(DWORD count);

// error functions
int openErrorFile(char * filename, FILE * fp_override = NULL);
int closeErrorFile(void);
int writeError(char * string, ...);