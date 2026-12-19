#ifndef HEAP_H
#define HEAP_H

#include <stddef.h>

typedef struct heap_item
{
    int priority;
    int value;
} HeapItem;

typedef struct min_heap
{
    HeapItem *items;
    size_t size;
    size_t capacity;
} MinHeap;

void minHeapInit(MinHeap *heap);
void minHeapDestroy(MinHeap *heap);
int minHeapIsEmpty(const MinHeap *heap);
int minHeapPush(MinHeap *heap, int priority, int value);
int minHeapPop(MinHeap *heap, HeapItem *item);

#endif
