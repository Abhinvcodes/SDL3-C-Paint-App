#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdlib.h>
#include "../include/app.h"

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    // Allocate the unified application state wrapper on the heap
    App *app = (App *)malloc(sizeof(App));
    if (!app)
    {
        SDL_Log("Fatal: Failed to allocate App state wrapper.");
        return SDL_APP_FAILURE;
    }

    // Save the pointer into SDL3's managed state tracker
    *appstate = app;

    // Route execution down to our initialization engine
    return app_init(app);
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    App *app = (App *)appstate;
    return app_event(app, event);
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    App *app = (App *)appstate;
    return app_iterate(app);
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    App *app = (App *)appstate;
    if (app)
    {
        app_quit(app);
        free(app); // Free the wrapper itself after freeing its contents
    }
}