#include "../include/app.h"
#include <stdio.h>
#include "../include/brush_tool.h"

SDL_AppResult app_init(App *app)
{
    // 1. Initialize the video subsystem
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("SDL_Init Error: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    // 2. Create Window and Renderer (Vanilla setup, 800x600 windowed)
    if (!SDL_CreateWindowAndRenderer("Raster Paint App", 800, 600, 0, &app->window, &app->renderer))
    {
        SDL_Log("Window/Renderer Creation Error: %s", SDL_GetError());
        SDL_Quit();
        return SDL_APP_FAILURE;
    }

    // 3. Initialize your Canvas data model
    app->canvas = canvas_create(800, 600);
    if (!app->canvas)
    {
        SDL_Log("Canvas Creation Error");
        SDL_DestroyRenderer(app->renderer);
        SDL_DestroyWindow(app->window);
        SDL_Quit();
        return SDL_APP_FAILURE;
    }

    // 4. Create the STREAMING texture
    // This bridges our CPU pixel buffer vector to the GPU VRAM
    app->texture = SDL_CreateTexture(app->renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, 800, 600);
    if (!app->texture)
    {
        SDL_Log("Texture Creation Error: %s", SDL_GetError());
        canvas_destroy(app->canvas);
        SDL_DestroyRenderer(app->renderer);
        SDL_DestroyWindow(app->window);
        SDL_Quit();
        return SDL_APP_FAILURE;
    }

    // 5. Initialize the state variables
    app->current_color = 0x000000FF; // some color
    app->is_drawing = false;
    app->current_tool = NULL; // We will build tools next!

    // 6. Initialise the tools
    app->current_tool = brush_tool_create();

    // 7. create the Undo and Redo stacks
    app->redo_stack = history_create(800, 600);
    app->undo_stack = history_create(800, 600);
    if (!app->undo_stack || !app->redo_stack)
    {
        SDL_Log("History Stack Creation Error");
        // ... add your standard cleanup teardown cascades here ...
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}
SDL_AppResult app_iterate(App *app)
{
    // 1. Upload our CPU pixel buffer to the GPU texture
    // Pitch is the size of one horizontal row of pixels in bytes: width * 4 bytes (sizeof(uint32_t))
    int pitch = app->canvas->width * sizeof(uint32_t);
    if (!SDL_UpdateTexture(app->texture, NULL, app->canvas->pixels, pitch))
    {
        SDL_Log("Texture Update Failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    // 2. Clear the screen background (dark grey matte frame)
    SDL_SetRenderDrawColor(app->renderer, 40, 40, 40, 255);
    SDL_RenderClear(app->renderer);

    // 3. Blit (copy) our canvas streaming texture over the window area
    SDL_RenderTexture(app->renderer, app->texture, NULL, NULL);

    // 4. Push the final composited frame to the physical display
    SDL_RenderPresent(app->renderer);

    return SDL_APP_CONTINUE;
}
SDL_AppResult app_event(App *app, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT)
    {
        return SDL_APP_SUCCESS;
    }
    // if any mouse button pressed
    if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN)
    {
        // if left mouse button pressed
        if (event->button.button == SDL_BUTTON_LEFT)
        {
            // 1. Save current pristine state to undo history before making changes
            history_push(app->undo_stack, app->canvas->pixels);

            // 2. Clear redo timeline because a new action breaks the forward chain
            history_clear(app->redo_stack);

            // set app is drawing bool to true
            app->is_drawing = true;
            // call the on mouse down function for current tool
            if (app->current_tool && app->current_tool->on_mouse_down)
            {
                app->current_tool->on_mouse_down(app->current_tool, (int)event->button.x, (int)event->button.y, app->canvas, app->current_color);
            }
        }
    }
    // if mouse is in motion while drawing is active
    else if (event->type == SDL_EVENT_MOUSE_MOTION && app->is_drawing)
    {
        // check if mouse is drawing something
        if (app->is_drawing)
        {
            // call the on mouse move function
            if (app->current_tool && app->current_tool->on_mouse_move)
            {
                // Notice we use event->motion here instead of event->button!
                app->current_tool->on_mouse_move(app->current_tool, (int)event->motion.x, (int)event->motion.y, app->canvas, app->current_color);
            }
        }
    }
    else if (event->type == SDL_EVENT_MOUSE_BUTTON_UP)
    {
        if (event->button.button == SDL_BUTTON_LEFT)
        {
            app->is_drawing = false;
            if (app->current_tool && app->current_tool->on_mouse_up)
            {
                app->current_tool->on_mouse_up(app->current_tool, (int)event->button.x, (int)event->button.y, app->canvas, app->current_color);
            }
        }
    }
    // if a key is pressed
    if (event->type == SDL_EVENT_KEY_DOWN)
    {
        // Check if Ctrl (or Cmd on Mac) is being held down
        bool ctrl_pressed = (event->key.mod & SDL_KMOD_CTRL);

        if (ctrl_pressed)
        {
            // Ctrl + Z (Undo)
            if (event->key.key == SDLK_Z)
            {
                uint32_t *old_pixels = history_pop(app->undo_stack);
                if (old_pixels)
                {
                    // Save our current live frame onto the redo stack so we can reverse this undo later!
                    history_push(app->redo_stack, app->canvas->pixels);

                    // Overwrite our canvas pixel buffer with the historical frame data
                    size_t frame_size = app->canvas->width * app->canvas->height * sizeof(uint32_t);
                    memcpy(app->canvas->pixels, old_pixels, frame_size);

                    // Pop returned an allocated block we now own; free it to prevent a leak!
                    free(old_pixels);
                }
            }
            // Ctrl + Y (Redo)
            else if (event->key.key == SDLK_Y)
            {
                uint32_t *forward_pixels = history_pop(app->redo_stack);
                if (forward_pixels)
                {
                    // Push current state to undo before moving forward
                    history_push(app->undo_stack, app->canvas->pixels);

                    size_t frame_size = app->canvas->width * app->canvas->height * sizeof(uint32_t);
                    memcpy(app->canvas->pixels, forward_pixels, frame_size);

                    free(forward_pixels);
                }
            }
        }
    }
    return SDL_APP_CONTINUE;
}

void app_quit(App *app)
{
    // Prevent resource leaks by freeing everything cleanly
    if (app->texture)
        SDL_DestroyTexture(app->texture);
    if (app->canvas)
        canvas_destroy(app->canvas);
    if (app->renderer)
        SDL_DestroyRenderer(app->renderer);
    if (app->window)
        SDL_DestroyWindow(app->window);
    if (app->current_tool && app->current_tool->destroy)
        app->current_tool->destroy(app->current_tool);
    if (app->undo_stack)
        history_destroy(app->undo_stack);
    if (app->redo_stack)
        history_destroy(app->redo_stack);
    SDL_Quit();
}