#pragma once
#include <stdint.h>
#include <stdbool.h>

#define HISTORY_MAX_STATES 10

typedef struct
{
    uint32_t *states[HISTORY_MAX_STATES]; // Bounded array of pixel buffer snapshots
    int top;                              // Index tracking the top element (-1 means empty)
    int width;                            // Cached dimensions so the stack knows how much memory to allocate
    int height;
} HistoryStack;

// Core Stack Operations
HistoryStack *history_create(int width, int height);
void history_destroy(HistoryStack *stack);
void history_push(HistoryStack *stack, const uint32_t *pixels);
uint32_t *history_pop(HistoryStack *stack);
void history_clear(HistoryStack *stack);