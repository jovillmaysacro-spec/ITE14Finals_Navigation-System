
#include <stdio.h>
#include <string.h>
#include "fileio.h"

// Save search history to a text file
int saveSearchHistory(const SearchStack *stack, const char *filename) {
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        printf("Error: Could not save search history.\n");
        return 0;
    }

    for (int i = 0; i <= stack->top; i++) {
        fprintf(file, "%s\n", stack->items[i]);
    }

    fclose(file);

    printf("Search history saved successfully!\n");
    return 1;
}

// Load search history from a text file
int loadSearchHistory(SearchStack *stack, const char *filename) {
    FILE *file = fopen(filename, "r");
    char location[MAX_LOCATION_NAME];

    if (file == NULL) {
        printf("No saved search history found.\n");
        return 0;
    }

    initStack(stack);

    while (fgets(location, sizeof(location), file) != NULL) {
        location[strcspn(location, "\n")] = '\0';

        if (location[0] != '\0') {
            pushSearch(stack, location);
        }
    }

    fclose(file);

    printf("Search history loaded successfully!\n");
    return 1;
}
