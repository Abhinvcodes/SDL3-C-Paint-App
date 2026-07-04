#pragma once
#include <stdint.h>
#include "canvas.h"

// Forward declaration of the Tool struct so the function pointers know it exists
typedef struct Tool Tool;

struct Tool
{
    // Function Pointers (Our Virtual Methods)
    void (*on_mouse_down)(Tool *self, int x, int y, Canvas *canvas, uint32_t color);
    void (*on_mouse_move)(Tool *self, int x, int y, Canvas *canvas, uint32_t color);
    void (*on_mouse_up)(Tool *self, int x, int y, Canvas *canvas, uint32_t color);

    // The Virtual Destructor Slot
    void (*destroy)(Tool *self);

    // Encapsulated Custom Data (Our "Instance Variables")
    // Different tools need different settings (e.g., Brush size, shape configurations).
    // A void* pointer allows each tool to link to its own custom settings struct.
    void *data;
};