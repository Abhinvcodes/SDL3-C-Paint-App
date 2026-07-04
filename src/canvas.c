#include "../include/canvas.h"
#include <stdio.h>

Canvas *canvas_create(int width, int height)
{
    Canvas *canvas = (Canvas *)malloc(sizeof(Canvas));
    if (canvas == NULL)
    {
        printf("\nERROR: COULD NOT ALLOCATE SPACE FOR CANVAS\n");
        return NULL;
    }

    canvas->height = height;
    canvas->width = width;

    canvas->pixels = (uint32_t *)malloc(sizeof(uint32_t) * height * width);
    for (int i = 0; i < height * width; i++)
        canvas->pixels[i] = 0xFFFFFFFF;
    if (canvas->pixels == NULL)
    {
        printf("\nERROR: PIXEL ARRAY COULD NOT BE CREATED\n");
        free(canvas);
        return NULL;
    }
    return canvas;
}

void canvas_destroy(Canvas *canvas)
{
    if (canvas == NULL)
    {
        printf("\nWARNING: CANVAS DOES NOT EXIST, NOTHING DELETED\n");
        return;
    }
    free(canvas->pixels);
    free(canvas);
    return;
}

void canvas_set_pixel(Canvas *canvas, int x, int y, uint32_t color)
{
    if (0 <= x && x < canvas->width && 0 <= y && y < canvas->height)
    {
        canvas->pixels[y * canvas->width + x] = color;
    }
    else
    {
        printf("\nWARNING: PIXEL DOES NOT EXIST ON CANVAS DIMENSIONS\n");
    }
    return;
}

uint32_t canvas_get_pixel(const Canvas *canvas, int x, int y)
{
    uint32_t desiredPixel = 0;
    if (0 <= x && x < canvas->width && 0 <= y && y < canvas->height)
    {
        desiredPixel = canvas->pixels[y * canvas->width + x];
    }
    else
    {
        printf("\nWARNING: PIXEL DOES NOT EXIST ON CANVAS DIMENSIONS RETURNING DEFAULT VALUE OF 0\n");
    }
    return desiredPixel;
}
