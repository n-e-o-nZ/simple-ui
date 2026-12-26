#include "../src/simpleUi.h"
#include <stdio.h>

int main(){
    SimpleWindow* simpleWindow = create_window("title", 720, 360);

    int quit = 0;
    while(!quit) {
        SimpleEvent event;
        get_event(simpleWindow, &event);

        switch(event.type){
            case Simple_KeyPress:
            
            case Simple_Quit:
                printf("Catch Quit. Exiting...\n");
                break;

            default:
                break;
        }
        
    }

    return 0;
}