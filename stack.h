
#ifndef STACK_H
#define STACK_H

#define MAX_HISTORY 100
#define MAX_LOCATION_NAME 50

typedef struct {
    char items[MAX_HISTORY][MAX_LOCATION_NAME];
    int top;
} SearchStack;

// Stack operations
void initStack(SearchStack *stack);
int isStackEmpty(const SearchStack *stack);
int isStackFull(const SearchStack *stack);

int pushSearch(SearchStack *stack, const char *location);
int popSearch(SearchStack *stack, char *location);
int peekSearch(const SearchStack *stack, char *location);

void displaySearchHistory(const SearchStack *stack);

#endif

