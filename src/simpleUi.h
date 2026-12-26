#ifndef SIMPLE_UI
#define SIMPLE_UI

#include <X11/Xlib.h>

extern Atom WM_DELETE_MSG;

/* Window */

typedef struct SimpleWindow{
    Display* _display;
    Window _window;
} SimpleWindow;

SimpleWindow* create_window(const char* title, int width, int height);
void set_window_name(SimpleWindow* simpleWindow, const char* name);

/* Events */

typedef enum{
    Simple_KeyPress, Simple_KeyRelease, /* Keyboard events */
    Simple_Quit /* Quit event */
} Simple_EventType;

typedef union{
    Simple_EventType type;
    char key;
} SimpleEvent;

void get_event(SimpleWindow* simpleWindow, SimpleEvent* simpleEvent);

#endif