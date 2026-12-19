#include <stdint.h>
#include <stdlib.h>

#include "heap.h"

static int itemLess(HeapItem left, HeapItem right)
{
    return left.priority < right.priority ||
           (left.priority == right.priority && left.value < right.value);
}

void minHeapInit(MinHeap *heap)
{
    if (heap == NULL)
    {
        return;
    }

    heap->items = NULL;
    heap->size = 0;
    heap->capacity = 0;
}

void minHeapDestroy(MinHeap *heap)
{
    if (heap == NULL)
    {
        return;
    }

    free(heap->items);
    minHeapInit(heap);
}

int minHeapIsEmpty(const MinHeap *heap)
{
    return heap == NULL || heap->size == 0;
}

int minHeapPush(MinHeap *heap, int priority, int value)
{
    if (heap == NULL)
    {
        return 0;
    }

    if (heap->size == heap->capacity)
    {
        size_t newCapacity = heap->capacity == 0 ? 8 : heap->capacity * 2;
        if (newCapacity < heap->capacity ||
            newCapacity > SIZE_MAX / sizeof(*heap->items))
        {
            return 0;
        }

        HeapItem *items = realloc(heap->items,
                                  newCapacity * sizeof(*heap->items));
        if (items == NULL)
        {
            return 0;
        }

        heap->items = items;
        heap->capacity = newCapacity;
    }

    HeapItem item = { priority, value };
    size_t index = heap->size++;

    while (index > 0)
    {
        size_t parent = (index - 1) / 2;
        if (!itemLess(item, heap->items[parent]))
        {
            break;
        }

        heap->items[index] = heap->items[parent];
        index = parent;
    }

    heap->items[index] = item;
    return 1;
}

int minHeapPop(MinHeap *heap, HeapItem *item)
{
    if (heap == NULL || item == NULL || heap->size == 0)
    {
        return 0;
    }

    *item = heap->items[0];
    HeapItem last = heap->items[--heap->size];

    if (heap->size == 0)
    {
        return 1;
    }

    size_t index = 0;
    while (index < heap->size / 2)
    {
        size_t child = index * 2 + 1;
        if (child + 1 < heap->size &&
            itemLess(heap->items[child + 1], heap->items[child]))
        {
            child++;
        }

        if (!itemLess(heap->items[child], last))
        {
            break;
        }

        heap->items[index] = heap->items[child];
        index = child;
    }

    heap->items[index] = last;
    return 1;
}
