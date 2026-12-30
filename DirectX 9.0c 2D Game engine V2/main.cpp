
#define WIN32_LEAN_AND_MEAN   

#include "lib.h"
#include "surfaces.h"
#include "util.h"

int gameInit(void *parms=NULL);
int gameShutdown(void *parms=NULL);
int gameMain(void *parms=NULL);

HWND mainWindowHandle           = NULL; // save the window handle
HINSTANCE mainInstance           = NULL; // save the instance
char buffer[256];                          // used to print text

LRESULT CALLBACK WindowProc(HWND hwnd, 
							UINT msg, 
							WPARAM wparam, 
							LPARAM lparam)
{
	// this is the main message handler of the system
	PAINTSTRUCT	ps;		   // used in WM_PAINT
	HDC			hdc;	   // handle to a device context

	// what is the message 
	switch(msg)
	{	
	case WM_CREATE: 
		{
			// do initialization stuff here
			return(0);
		} break;

	case WM_PAINT:
		{
			// start painting
			hdc = BeginPaint(hwnd,&ps);

			// end painting
			EndPaint(hwnd,&ps);
			return(0);
		} break;

	case WM_DESTROY: 
		{
			// kill the application			
			PostQuitMessage(0);
			return(0);
		} break;

	default:break;
	}

	// process any messages that we didn't take care of 
	return (DefWindowProc(hwnd, msg, wparam, lparam));
}

int WINAPI WinMain(	HINSTANCE hinstance,
				   HINSTANCE hprevinstance,
				   LPSTR lpcmdline,
				   int ncmdshow)
{
	// this is the winmain function
	WNDCLASSEX winclass; // this will hold the class we create
	HWND	   hwnd;	 // generic window handle
	MSG		   msg;		 // generic message
	HDC        hdc;      // graphics device context

	// first fill in the window class stucture
	winclass.cbSize         = sizeof(WNDCLASSEX);
	winclass.style			= CS_DBLCLKS | CS_OWNDC | 
		CS_HREDRAW | CS_VREDRAW;
	winclass.lpfnWndProc	= WindowProc;
	winclass.cbClsExtra		= 0;
	winclass.cbWndExtra		= 0;
	winclass.hInstance		= hinstance;
	winclass.hIcon			= LoadIcon(NULL, IDI_APPLICATION);
	winclass.hCursor		= LoadCursor(NULL, IDC_ARROW); 
	winclass.hbrBackground	= (HBRUSH)GetStockObject(BLACK_BRUSH);
	winclass.lpszMenuName	= NULL;
	winclass.lpszClassName	= WINDOW_CLASS_NAME;
	winclass.hIconSm        = LoadIcon(NULL, IDI_APPLICATION);

	// register the window class
	if (!RegisterClassEx(&winclass))
		return(0);

	// create the window
	if (!(hwnd = CreateWindowEx(NULL,              // extended style
		WINDOW_CLASS_NAME, // class
		WINDOW_TITLE, // title
		(WINDOWED_APP ? (WS_OVERLAPPED | WS_SYSMENU | WS_CAPTION) : (WS_POPUP | WS_VISIBLE)), 
		0,0,	  // initial x,y
		WINDOW_WIDTH,WINDOW_HEIGHT,  // initial width, height
		NULL,	  // handle to parent 
		NULL,	  // handle to menu
		hinstance,// instance of this application
		NULL)))   // extra creation parms
		return(0);

	// save the window handle and instance in a global
	mainWindowHandle = hwnd;
	mainInstance      = hinstance;

	// resize the window so that client is really width x height
	if (WINDOWED_APP)
	{
		// now resize the window, so the client area is the actual size requested
		// since there may be borders and controls if this is going to be a windowed app
		// if the app is not windowed then it won't matter
		RECT window_rect = {0,0,WINDOW_WIDTH-1,WINDOW_HEIGHT-1};

		// make the call to adjust window_rect
		AdjustWindowRectEx(&window_rect,
			GetWindowStyle(mainWindowHandle),
			GetMenu(mainWindowHandle) != NULL,
			GetWindowExStyle(mainWindowHandle));

		// save the global client offsets, they are needed in flipSurface()
		windowClientx0 = -window_rect.left;
		windowClienty0 = -window_rect.top;

		// now resize the window with a call to MoveWindow()
		MoveWindow(mainWindowHandle,
			0, // x position
			0, // y position
			window_rect.right - window_rect.left, // width
			window_rect.bottom - window_rect.top, // height
			FALSE);

		// show the window, so there's no garbage on first render
		ShowWindow(mainWindowHandle, SW_SHOW);
	}

	// perform all game console specific initialization
	gameInit();

	// enter main event loop
	while(1)
	{
		if (PeekMessage(&msg,NULL,0,0,PM_REMOVE))
		{ 
			// test if this is a quit
			if (msg.message == WM_QUIT)
				break;

			// translate any accelerator keys
			TranslateMessage(&msg);

			// send the message to the window proc
			DispatchMessage(&msg);
		}

		// main game processing goes here
		gameMain();
	}

	// shutdown game and release all resources
	gameShutdown();


	// return to Windows like this
	return(msg.wParam);
}

int gameInit(void *parms)
{
	// this function is where you do all the initialization 
	// for your game

	// start up DirectDraw (replace the parms as you desire)
	DirectDrawInit(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_BPP, WINDOWED_APP);

	// hide the mouse
	if (!WINDOWED_APP)
		ShowCursor(FALSE);

	// seed random number generator
	srand(startClock());

	// all your initialization code goes here...

	return(1);
}

int gameShutdown(void *parms)
{
	// this function is where you shutdown your game and
	// release all resources that you allocated

	// release all your resources created for the game here....

	DirectDrawShutdown();

	return(1);
} 

int gameMain(void *parms)
{
	// this is the workhorse of your game it will be called
	// continuously in real-time this is like main() in C
	// all the calls for you game go here!

	startClock();

	// clear the drawing surface 
	fillSurface(lpddsback, 0);

	// game logic here...

	flipSurface();

	// sync to 30ish fps
	waitClock(30);

	// check of user is trying to exit
	if (KEY_DOWN(VK_ESCAPE))
	{
		PostMessage(mainWindowHandle, WM_DESTROY,0,0);
	}

	return(1);
}
