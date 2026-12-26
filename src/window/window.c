#include "../simpleUi.h"
#include <X11/X.h>
#include <stdlib.h>

Atom WM_DELETE_MSG; /* Variable for catching quit. */

SimpleWindow* create_window(const char* title, int width, int height){
    SimpleWindow* simpleWindow = malloc(sizeof(SimpleWindow));

    Display* display = XOpenDisplay(NULL);
    if(display == NULL){
        XCloseDisplay(display);
        return simpleWindow;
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
    XStoreName(simpleWindow->_display, simpleWindow->_window, "Launch");
}

void close_window(SimpleWindow* simpleWindow){  }