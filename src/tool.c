#include "../include/tool.h"
#include "../include/brush_tool.h"
#include <stdlib.h>
#include <stdbool.h>

typedef struct
{
    int prev_x;
    int prev_y;
    bool has_previous;
} BrushData;

// Bresenham's algorithm to fix line polling issue
static void draw_line_bresenham(Canvas *canvas, int x0, int y0, int x1, int y1, uint32_t color)
{
    int dx = abs(x1 - x0);
    int dy = -abs(y1 - y0);
    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int error = dx + dy;

    while (true)
    {
        canvas_set_pixel(canvas, x0, y0, color);

        if (x0 == x1 && y0 == y1)
            break;

        int e2 = 2 * error;
        if (e2 >= dy)
        {
            error += dy;
            x0 += sx;
        }
        if (e2 <= dx)
        {
            error += dx;
            y0 += sy;
        }
    }
}

// 1. Concrete execution behaviors for the Brush
static void brush_on_mouse_down(Tool *self, int x, int y, Canvas *canvas, uint32_t color)
{
    BrushData *d = self->data;
    d->has_previous = true;
    d->prev_x = x;
    d->prev_y = y;
    canvas_set_pixel(canvas, x, y, color);
}

static void brush_on_mouse_move(Tool *self, int x, int y, Canvas *canvas, uint32_t color)
{
    BrushData *d = self->data;
    if (d->has_previous)
    {
        draw_line_bresenham(canvas, d->prev_x, d->prev_y, x, y, color);
        d->prev_x = x;
        d->prev_y = y;
    }
}

static void brush_on_mouse_up(Tool *self, int x, int y, Canvas *canvas, uint32_t color)
{
    BrushData *d = self->data;
    d->has_previous = false;
}

// The concrete cleanup behavior for a Brush
static void brush_destroy(Tool *self)
{
    if (self)
    {
        // delete the data
        free(self->data);
        // delete the tool
        free(self);
    }
}

// 2. The Brush "Constructor"
Tool *brush_tool_create(void)
{
    Tool *tool = (Tool *)malloc(sizeof(Tool));
    if (!tool)
        return NULL;

    BrushData *temp = (BrushData *)malloc(sizeof(BrushData));
    if (temp == NULL)
    {
        free(tool);
        return NULL;
    }
    temp->has_previous = false;
    tool->data = temp;
    // Map the function pointers to concrete brush implementations
    tool->on_mouse_down = brush_on_mouse_down;
    tool->on_mouse_move = brush_on_mouse_move;
    tool->on_mouse_up = brush_on_mouse_up;

    tool->destroy = brush_destroy;
    return tool;
}
