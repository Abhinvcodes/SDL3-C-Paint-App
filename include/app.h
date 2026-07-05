#pragma once
#include <SDL3/SDL.h>
#include "canvas.h"
#include "tool.h"
#include "history.h"

typedef struct
{
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;   // The streaming texture we copy pixels to
    Canvas *canvas;         // Our raw pixel data structure
    Tool *current_tool;     // Pointer to the active tool behavior
    uint32_t current_color; // The current drawing color (e.g., 0xFFFFFFFF)
    bool is_drawing;        // Mouse state tracking

    // Two instances of the exact same data structure shape to get the REDO and UNDO stacks
    HistoryStack *undo_stack;
    HistoryStack *redo_stack;
} App;

// Hook declarations for the main callback functions
SDL_AppResult app_init(App *app);
SDL_AppResult app_event(App *app, SDL_Event *event);
SDL_AppResult app_iterate(App *app);
void app_quit(App *app);