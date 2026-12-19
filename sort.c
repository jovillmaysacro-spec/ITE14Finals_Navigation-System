#include <stdlib.h>
#include "graph.h"

/*
 * Merge Sort for destination indexes.
 * The graph's Dijkstra distances are used as sorting keys.
 * With one fixed walking speed, sorting by estimated travel time
 * produces the same order as sorting by distance.
 */
static void mergeDestinationIndexes(const Graph *graph,
                                    int values[], int temp[],
                                    int left, int middle, int right)
{
    int i = left;
    int j = middle + 1;
    int k = left;

    while (i <= middle && j <= right)
    {
        int leftDistance = graph->vertices[values[i]].dist;
        int rightDistance = graph->vertices[values[j]].dist;

        if (leftDistance < rightDistance ||
            (leftDistance == rightDistance && values[i] <= values[j]))
            temp[k++] = values[i++];
        else
            temp[k++] = values[j++];
    }

    while (i <= middle)
        temp[k++] = values[i++];

    while (j <= right)
        temp[k++] = values[j++];

    for (i = left; i <= right; i++)
        values[i] = temp[i];
}

static void mergeSortDestinationIndexes(const Graph *graph,
                                        int values[], int temp[],
                                        int left, int right)
{
    if (left >= right)
        return;

    int middle = left + (right - left) / 2;

    mergeSortDestinationIndexes(graph, values, temp, left, middle);
    mergeSortDestinationIndexes(graph, values, temp, middle + 1, right);
    mergeDestinationIndexes(graph, values, temp, left, middle, right);
}

int sortDestinations(const Graph *graph, int indexes[], int count)
{
    if (graph == NULL || indexes == NULL || count < 0)
        return 0;

    if (count <= 1)
        return 1;

    int *temp = malloc((size_t)count * sizeof(*temp));
    if (temp == NULL)
        return 0;

    mergeSortDestinationIndexes(graph, indexes, temp, 0, count - 1);
    free(temp);
    return 1;
}
