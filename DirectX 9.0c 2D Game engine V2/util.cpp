#include <windows.h>
#include <windowsx.h>

#include <time.h>
#include <sys/timeb.h>

#include "globals.h"
#include "lib.h"
#include "util.h"

DWORD getClock(void) {
  // this function returns the current tick count

  // return time
  return (GetTickCount());
}

DWORD startClock(void) {
  // this function starts the clock, that is, saves the current
  // count, use in conjunction with waitClock()

  return (startClockCount = getClock());
}

DWORD waitClock(DWORD count) {
  // this function is used to wait for a specific number of clicks
  // since the call to startClock

  while ((getClock() - startClockCount) < count);

  return (getClock());
}


int openErrorFile(char * filename, FILE * fp_override) {
  // this function creates the output error file

  // is user requesting special file handle? stdout, stderr, etc.?
  if (fp_override) {
    fpError = fp_override;
  } else {
    // test if this file is valid
    if ((fpError = fopen(filename, "w")) == NULL)
      return (0);
  }

  // get the current time
  struct _timeb timebuffer;
  char * timeline;
  char timestring[280];

  _ftime( &timebuffer);
  timeline = ctime( &(timebuffer.time));

  sprintf(timestring, "%.19s.%hu, %s", timeline, timebuffer.millitm, &timeline[20]);

  // write out error header with time
  writeError("\nOpening Error Output File (%s) on %s\n", filename, timestring);

  // now the file is created, re-open with append mode

  if (!fp_override) {
    fclose(fpError);
    if ((fpError = fopen(filename, "a+")) == NULL)
      return (0);
  }

  return (1);

}

int closeErrorFile(void) {
  // this function closes the error file

  if (fpError) {
    // write close file string
    writeError("\nClosing Error Output File.");

    if (fpError != stdout || fpError != stderr) {
      // close the file handle
      fclose(fpError);
    }

    fpError = NULL;

    return (1);
  } else
    return (0);

}

int writeError(char * string, ...) {
  // this function prints out the error string to the error file

  char buffer[80]; // working buffer

  va_list arglist; // variable argument list

  // make sure both the error file and string are valid
  if (!string || !fpError)
    return (0);

  // print out the string using the variable number of arguments on stack
  va_start(arglist, string);
  vsprintf(buffer, string, arglist);
  va_end(arglist);

  // write string to file
  fprintf(fpError, buffer);

  // flush buffer incase the system bails
  fflush(fpError);

  return (1);
}
