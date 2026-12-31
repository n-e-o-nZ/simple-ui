#include "../simpleUi.h"

#if (defined (_WIN32) || defined (_WIN64))

void get_event(SimpleWindow* simpleWindow, SimpleEvent* simpleEvent){
    simpleEvent->type = Simple_Null;
    
    if(PeekMessageA(&simpleWindow->_msg, NULL, 0, 0, PM_REMOVE) != 0){
        switch(simpleWindow->_msg.message){
            case WM_KEYDOWN:
                simpleEvent->type = Simple_KeyPress;
                break;
    
            case WM_KEYUP:
                simpleEvent->type = Simple_KeyRelease;
                break;

            case WM_QUIT:
                simpleEvent->type = Simple_Quit;
                break;

            default: break;
        }

        TranslateMessage(&simpleWindow->_msg);
        DispatchMessageA(&simpleWindow->_msg); 
    }    
}

#elif defined (__linux__)

void get_event(SimpleWindow* simpleWindow, SimpleEvent* simpleEvent){
    simpleEvent->type = Simple_Null;
    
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

#endif