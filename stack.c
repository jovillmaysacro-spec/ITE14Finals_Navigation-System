
#include <stdio.h>
#include <string.h>
#include "stack.h"

// Initialize the stack
void initStack(SearchStack *stack) {
    stack->top = -1;
}

// Check if stack is empty
int isStackEmpty(const SearchStack *stack) {
    return stack->top == -1;
}

// Check if stack is full
int isStackFull(const SearchStack *stack) {
    return stack->top == MAX_HISTORY - 1;
}

// Add a search to the stack
int pushSearch(SearchStack *stack, const char *location) {
    if (isStackFull(stack)) {
        printf("Search history is full!\n");
        return 0;
    }

    if (location == NULL || location[0] == '\0') {
        return 0;
    }

    stack->top++;

    strncpy(stack->items[stack->top], location,
            MAX_LOCATION_NAME - 1);

    stack->items[stack->top][MAX_LOCATION_NAME - 1] = '\0';

    return 1;
}

// Remove the most recent search
int popSearch(SearchStack *stack, char *location) {
    if (isStackEmpty(stack) || location == NULL) {
        return 0;
    }

    strcpy(location, stack->items[stack->top]);

    stack->top--;

    return 1;
}

// View the most recent search without removing it
int peekSearch(const SearchStack *stack, char *location) {
    if (isStackEmpty(stack) || location == NULL) {
        return 0;
    }

    strcpy(location, stack->items[stack->top]);

    return 1;
}

// Display search history
void displaySearchHistory(const SearchStack *stack) {
    int i;

    if (isStackEmpty(stack)) {
        printf("\nSearch history is empty.\n");
        return;
    }

    printf("\n===== RECENT SEARCH HISTORY =====\n");

    for (i = stack->top; i >= 0; i--) {
        printf("%d. %s\n", stack->top - i + 1,
               stack->items[i]);
    }

    printf("=================================\n");
}
