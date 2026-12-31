#include "../src/simpleUi.h"
#include <stdio.h>

int main(){
    SimpleWindow* simpleWindow = create_window("title", 720, 360);
    if (simpleWindow == NULL) return 1;

    int quit = 0;
    while(!quit) {
        SimpleEvent event;
        get_event(simpleWindow, &event);

        if(event.type == Simple_KeyPress)
            printf("Some key was pressed. I don`t know yet each one...\n");
        else if(event.type == Simple_Quit){
            printf("Catch Quit. Exiting...\n");
            break;
        }
        
    }

    return 0;
}
