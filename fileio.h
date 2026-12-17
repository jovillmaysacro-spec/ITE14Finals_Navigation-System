
#ifndef FILEIO_H
#define FILEIO_H

#include "stack.h"

// Save search history to a text file
int saveSearchHistory(const SearchStack *stack, const char *filename);

// Load search history from a text file
int loadSearchHistory(SearchStack *stack, const char *filename);

#endif

