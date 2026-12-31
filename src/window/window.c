#include "../simpleUi.h"

unsigned int event = 0;

#if (defined (_WIN32) || defined (_WIN64))

LRESULT windowProcedure(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

SimpleWindow* create_window(const char* title, int width, int height){
    SimpleWindow* simpleWindow = malloc(sizeof(SimpleWindow));
    
    HINSTANCE hInstance = GetModuleHandleA(NULL);
    
    STARTUPINFOA si= {0};
    si.cb = sizeof(si);
    GetStartupInfoA(&si);  
    int nCmdShow = si.wShowWindow;

    WNDCLASSEXA wc;
    MSG Msg;

    wc.lpszClassName = "SimpleUI";
	wc.lpfnWndProc = windowProcedure;	
	wc.cbSize = sizeof(WNDCLASSEXA);
	wc.style  = 0;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = hInstance;
	wc.hIcon = LoadIconA(NULL, IDI_APPLICATION);
	wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
	wc.lpszMenuName = NULL;	
	wc.hIconSm = LoadIconA(NULL, IDI_APPLICATION); 

	if(!RegisterClassExA(&wc)) 
		return NULL;
	
	int pos_left = 400, pos_top = 100;
	
	HWND hwnd = CreateWindowA(
		wc.lpszClassName,
		title,
		WS_OVERLAPPEDWINDOW,
		pos_left,
		pos_top,
		width,
		height,
		NULL,
		NULL,
		hInstance,
		NULL
	);
		
	if(hwnd == NULL)
	    return NULL;
	
	ShowWindow(hwnd, nCmdShow);
	UpdateWindow(hwnd);

	return simpleWindow;
}

LRESULT windowProcedure(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam){ 
    switch (msg){
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

#elif defined (__linux__)

Atom WM_DELETE_MSG; /* Variable for catching quit. */

SimpleWindow* create_window(const char* title, int width, int height){
    SimpleWindow* simpleWindow = malloc(sizeof(SimpleWindow));

    Display* display = XOpenDisplay(NULL);
    if(display == NULL){
        XCloseDisplay(display);
        return NULL;
    }

    Window window = XCreateSimpleWindow(display, XDefaultRootWindow(display), 0, 0, width, height, 0, 0, 0xFFFFFFFF);

    simpleWindow->_display = display;
    simpleWindow->_window = window;

    set_window_name(simpleWindow, title);
    XSelectInput(display, window, KeyPressMask | KeyReleaseMask);

    WM_DELETE_MSG = XInternAtom(display, "WM_DELETE_WINDOW", False);
    XSetWMProtocols(display, window, &WM_DELETE_MSG, 1);

    XMapWindow(display, window);
    XSync(display, False);

    return simpleWindow;
}

void set_window_name(SimpleWindow* simpleWindow, const char* name){
    XStoreName(simpleWindow->_display, simpleWindow->_window, name);
}

void close_window(SimpleWindow* simpleWindow){}

#endif