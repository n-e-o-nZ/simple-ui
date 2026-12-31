#ifndef SIMPLE_UI
#define SIMPLE_UI
#include <stdlib.h>
#include <string.h>

#if (defined (_WIN32) || defined (_WIN64))

#include <windows.h>
#include <winuser.h>

typedef struct SimpleWindow{
    HWND _hwnd;
    WNDCLASSEX _wc;
    MSG _msg;
} SimpleWindow;

#elif defined (__linux__)

#include <X11/Xlib.h>

extern Atom WM_DELETE_MSG;

/* Window */

typedef struct SimpleWindow{
    Display* _display;
    Window _window;
} SimpleWindow;

#endif

SimpleWindow* create_window(const char* title, int width, int height);
void set_window_name(SimpleWindow* simpleWindow, const char* name);

/* Events */

typedef enum{
    Simple_KeyPress, Simple_KeyRelease, /* Keyboard events */
    Simple_Quit, /* Quit event */

    Simple_Null
} Simple_EventType;

typedef union{
    Simple_EventType type;
    char key;
} SimpleEvent;

void get_event(SimpleWindow* simpleWindow, SimpleEvent* simpleEvent);

#endif