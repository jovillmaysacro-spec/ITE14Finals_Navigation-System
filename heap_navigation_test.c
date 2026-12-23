#include <assert.h>
#include <stdio.h>
#include <time.h>

#include "graph.c"
#include "heap.c"
#include "graph.h"
#include "heap.h"


static void testHeapOrdering(void)
{




    MinHeap heap;
    minHeapInit(&heap);
    assert(minHeapIsEmpty(&heap));
    assert(!minHeapPop(&heap, &(HeapItem){0, 0}));
    assert(minHeapPush(&heap, 8, 3));
    assert(minHeapPush(&heap, 4, 9));
    assert(minHeapPush(&heap, 4, 2));
    assert(minHeapPush(&heap, 12, 1));

    HeapItem item;
    assert(minHeapPop(&heap, &item) && item.priority == 4 && item.value == 2);
    assert(minHeapPop(&heap, &item) && item.priority == 4 && item.value == 9);
    assert(minHeapPop(&heap, &item) && item.priority == 8 && item.value == 3);
    assert(minHeapPop(&heap, &item) && item.priority == 12 && item.value == 1);
    assert(minHeapIsEmpty(&heap));

    for (int i = 99; i >= 0; i--)
    {
        assert(minHeapPush(&heap, i, i));
    }

    for (int i = 0; i < 100; i++)
    {
        assert(minHeapPop(&heap, &item));
        assert(item.priority == i && item.value == i);
    }

    minHeapDestroy(&heap);
}

static void testShortestTimeRankingPreservesDistance(void)
{
    Graph *graph = createGraph(5, 0);
    assert(graph != NULL);

    int a = addVertex(graph, "A");
    int b = addVertex(graph, "B");
    int c = addVertex(graph, "C");
    int d = addVertex(graph, "D");
    int e = addVertex(graph, "E");
    assert(a == 0 && b == 1 && c == 2 && d == 3 && e == 4);

    assert(addEdgeWithTime(graph, a, b, 2, 20));
    assert(addEdgeWithTime(graph, a, c, 10, 5));
    assert(addEdgeWithTime(graph, c, b, 1, 4));
    assert(addEdgeWithTime(graph, b, d, 1, 2));
    assert(addEdgeWithTime(graph, a, d, 1, 40));
    assert(addEdge(graph, d, e, 1));
    assert(!addEdgeWithTime(graph, a, e, 1, 0));

    assert(dijkstraByTime(graph, a));
    assert(graph->vertices[c].dist == 5);
    assert(graph->vertices[b].dist == 9);
    assert(graph->vertices[d].dist == 11);
    assert(graph->vertices[e].dist == INF);
    assert(graph->vertices[d].parent == b);
    assert(!dijkstraByTime(graph, -1));

    dijkstra(graph, a);
    assert(graph->vertices[d].dist == 1);
    assert(graph->vertices[e].dist == 2);

    freeGraph(&graph);
    assert(graph == NULL);
}

static void testDirectedTimeEdges(void)
{
    Graph *graph = createGraph(2, 1);
    assert(graph != NULL);

    int start = addVertex(graph, "Start");
    int destination = addVertex(graph, "Destination");
    assert(addDirectedEdgeWithTime(graph, start, destination, 100, 3));
    assert(!hasEdge(graph, destination, start));

    assert(dijkstraByTime(graph, start));
    assert(graph->vertices[destination].dist == 3);
    assert(dijkstraByTime(graph, destination));
    assert(graph->vertices[start].dist == INF);

    freeGraph(&graph);
}

int main(void)
{

    
    
    testHeapOrdering();
    



    clock_t start = clock();
    testShortestTimeRankingPreservesDistance();
    clock_t end = clock();

        if (start == (clock_t)-1 || end == (clock_t)-1) {
    printf("Could not measure elapsed time.\n");
} else {
    double seconds = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Shortest Time Ranking Preserve Distance: %.6f seconds\n", seconds);
}




    testDirectedTimeEdges();
    puts("Heap and navigation tests passed.");
    //elapsed time test




    return 0;
}
