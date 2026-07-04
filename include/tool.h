// include/tool.h
#pragma once
#include "canvas.h"

typedef struct Tool
{
    void (*on_mouse_down)(struct Tool *self, int x, int y, Canvas *canvas, uint32_t color);
    void (*on_mouse_move)(struct Tool *self, int x, int y, Canvas *canvas, uint32_t color);
    void (*on_mouse_up)(struct Tool *self, int x, int y, Canvas *canvas, uint32_t color);
} Tool;