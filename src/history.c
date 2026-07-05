#include "../include/history.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
HistoryStack *history_create(int width, int height)
{
    HistoryStack *stack = (HistoryStack *)malloc(sizeof(HistoryStack));
    if (stack == NULL)
    {
        printf("\nERROR: STACK ALLOCATION ERROR\n");
        return NULL;
    }
    stack->top = -1;
    stack->height = height;
    stack->width = width;
    for (int i = 0; i < HISTORY_MAX_STATES; i++)
        stack->states[i] = NULL;

    return stack;
}

void history_push(HistoryStack *stack, const uint32_t *pixels)
{
    if (!stack)
    {
        printf("\nERROR: STACK DOES NOT EXIST\n");
        return;
    }
    // if stack is full remove the oldest snapshot
    if (stack->top == HISTORY_MAX_STATES - 1)
    {
        // check if the oldest state exists
        if (!stack->states[0])
        {
            printf("\nERROR: STATE DOES NOT EXIST\n");
            return;
        }
        // free oldest state
        free(stack->states[0]);

        // shift pointers 1 down.
        for (int i = 1; i < HISTORY_MAX_STATES; i++)
            stack->states[i - 1] = stack->states[i];
        // then set the last pointer to NULL
        stack->states[HISTORY_MAX_STATES - 1] = NULL;
        // decrement top since a new spot is free
        stack->top--;
    }

    // define the size of the canvas frame
    size_t frame_size = stack->width * stack->height * sizeof(uint32_t);
    // allocate a space buffer for this snapshot
    uint32_t *snapshot = (uint32_t *)malloc(frame_size);
    if (!snapshot)
    {
        printf("\nERROR: SNAPSHOT COULD NOT BE CREATED\n");
        return;
    }
    memcpy(snapshot, pixels, frame_size);
    stack->states[++stack->top] = snapshot;
}
uint32_t *history_pop(HistoryStack *stack)
{
    // check if stack is empty
    if (stack->top == -1)
    {
        printf("\nERROR: STACK UNDERFLOW\n");
        return 0;
    }
    // get top state
    uint32_t *pixel = stack->states[stack->top];
    // point top pointer to NULL
    stack->states[stack->top] = NULL;
    // decrement top pointer
    stack->top--;
    // return top state
    return pixel;
}
void history_clear(HistoryStack *stack)
{
    for (int i = 0; i < HISTORY_MAX_STATES; i++)
    {
        // if that state exists, free it
        if (stack->states[i])
            free(stack->states[i]);
        // point that state's pointer to NULL
        stack->states[i] = NULL;
    }
    // reset top
    stack->top = -1;
}
void history_destroy(HistoryStack *stack)
{
    if (!stack)
        return;
    history_clear(stack);
    free(stack);
}