// include/canvas.h
#pragma once
#include <stdint.h>
#include <stdlib.h>

typedef struct
{
    uint32_t *pixels; // Flat 1D array representing a 2D grid: width * height
    int width;
    int height;
} Canvas;

extern Canvas *canvas_create(int width, int height);
extern void canvas_destroy(Canvas *canvas);
extern void canvas_set_pixel(Canvas *canvas, int x, int y, uint32_t color);
extern uint32_t canvas_get_pixel(const Canvas *canvas, int x, int y);

// A clean constructor function for color packing
static inline uint32_t make_color(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    return ((uint32_t)r << 24) | ((uint32_t)g << 16) | ((uint32_t)b << 8) | a;
}
