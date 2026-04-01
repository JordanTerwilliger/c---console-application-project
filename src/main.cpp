/* primitives.c ... */

/*
 * This example creates an SDL window and renderer, and then draws some lines,
 * rectangles and points to it every frame.
 *
 * This code is public domain. Feel free to use it for any purpose!
 */

#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>

/* We will use this renderer to draw into this window every frame. */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;

struct Circle{
    public: 
    int size;
    int x;
    int y;
    Circle(int size, int x, int y){
        this->size = size;
        this->x = x;
        this->y = y;
    }
};
//Generate an unfilled circle of radius r at location x_offset, y_offset
void SDL_circle(Circle* toRender){
        for (float theta = 0; theta < SDL_PI_F * toRender->size; theta = theta + 0.25){
            float x = toRender->size * SDL_cos(theta);
            float y = toRender->size * SDL_sin(theta);
            SDL_FRect pixel = {x + toRender->x, y + toRender->y, 1, 1};
            SDL_RenderFillRect(renderer,&pixel);
        }
    }

int getDistanceBetweenTwoCircles(Circle *circle1, Circle* circle2){
    return SDL_sqrt((circle1->x - circle2->x) * (circle1->x - circle2->x) + (circle1->y - circle2->y) * (circle1->y - circle2->y));
}


/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    SDL_SetAppMetadata("Example Renderer Primitives", "1.0", "com.example.renderer-primitives");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("examples/renderer/primitives", 640, 480, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(renderer, 640, 480, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }
    return SDL_APP_CONTINUE;  /* carry on with the program! */
}


/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void *appstate)
{
    SDL_SetRenderDrawColor(renderer, 122, 121, 122, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);

    // Uint8 red = 0;
    // for (float y = 0; y < 480; y++){
    //     for (float x = 0; x < 640; x++){
    //         if(red < 256){
    //             SDL_FRect pixel = {x, y, 1, 1};
    //             SDL_SetRenderDrawColor(renderer,red,0,0,SDL_ALPHA_OPAQUE);
    //             SDL_RenderFillRect(renderer, &pixel);
    //             red++;
    //         }
    //         else red = 0;
    //     }
    // }

    SDL_SetRenderDrawColor(renderer, 255 ,255, 255, SDL_ALPHA_OPAQUE);
    Circle myCircle(50, 100, 100); 
    Circle myOtherCircle(25, 50, 100);
    SDL_RenderDebugTextFormat(renderer, 280, 400, "%u", getDistanceBetweenTwoCircles(&myCircle, &myOtherCircle));
    SDL_circle(&myCircle);
    SDL_circle(&myOtherCircle);
    
    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}




/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    /* SDL will clean up the window/renderer for us. */
}