#include "../simpleUi.h"
#include <X11/X.h>
#include <X11/Xlib.h>


void get_event(SimpleWindow* simpleWindow, SimpleEvent* simpleEvent){
    if (XPending(simpleWindow->_display) <= 0) return;
    
    XEvent event = {0};
    XNextEvent(simpleWindow->_display, &event);

    switch(event.type){
        case KeyPress:
            simpleEvent->type = Simple_KeyPress;
            break;
        case KeyRelease:
            simpleEvent->type = Simple_KeyRelease;
            break;
        case ClientMessage:
            if (event.xclient.data.l[0] == WM_DELETE_MSG)
                simpleEvent->type = Simple_Quit;
            break;
    }
}