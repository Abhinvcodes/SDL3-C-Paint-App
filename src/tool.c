#include "../include/tool.h"
#include "../include/brush_tool.h"
#include <stdlib.h>

// 1. Concrete execution behaviors for the Brush
static void brush_on_mouse_down(Tool *self, int x, int y, Canvas *canvas, uint32_t color)
{
    canvas_set_pixel(canvas, x, y, color);
}

static void brush_on_mouse_move(Tool *self, int x, int y, Canvas *canvas, uint32_t color)
{
    // For now, just click-and-drag draws pixels.
    // (We will fix a minor gap issue here later when we test it!)
    canvas_set_pixel(canvas, x, y, color);
}

static void brush_on_mouse_up(Tool *self, int x, int y, Canvas *canvas, uint32_t color)
{
    // Brush doesn't need to do anything specific when released yet
}

// The concrete cleanup behavior for a Brush
static void brush_destroy(Tool *self)
{
    if (self)
    {
        // If the brush had allocated anything inside self->data, we would free it here first!
        free(self);
    }
}

// 2. The Brush "Constructor"
Tool *brush_tool_create(void)
{
    Tool *tool = (Tool *)malloc(sizeof(Tool));
    if (!tool)
        return NULL;

    // Map the function pointers to concrete brush implementations
    tool->on_mouse_down = brush_on_mouse_down;
    tool->on_mouse_move = brush_on_mouse_move;
    tool->on_mouse_up = brush_on_mouse_up;
    tool->data = NULL; // We don't need custom data properties quite yet
    tool->destroy = brush_destroy;
    return tool;
}
