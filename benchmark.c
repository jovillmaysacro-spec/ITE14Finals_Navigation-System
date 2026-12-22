/*
 * ITE14 Campus Navigation - Algorithm Benchmark
 *
 * Compares:
 *   1. Distance-based Dijkstra (array/linear extract-min)
 *   2. Estimated-time Dijkstra (min-heap)
 *
 * Compile:
 *   gcc benchmark.c graph.c heap.c -o benchmark
 *
 * Run:
 *   ./benchmark
 *
 * Note: This benchmark measures elapsed CPU time with clock().
 * It does not modify main.c or the existing navigation tests.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "graph.c"
#include "heap.c"

#define REPEATS 1000

static Graph *buildGraph(int vertexCount, int dense)
{
    Graph *g = createGraph(vertexCount, 0);
    if (g == NULL)
        return NULL;

    char name[30];

    for (int i = 0; i < vertexCount; i++)
    {
        snprintf(name, sizeof(name), "Location_%d", i);
        if (addVertex(g, name) == -1)
        {
            freeGraph(&g);
            return NULL;
        }
    }

    /*
     * Always connect consecutive vertices so every test graph is connected.
     * Distances and estimated times are positive.
     */
    for (int i = 0; i < vertexCount - 1; i++)
    {
        if (!addEdgeWithTime(g, i, i + 1, 10 + (i % 9), 2 + (i % 5)))
        {
            freeGraph(&g);
            return NULL;
        }
    }

    if (dense)
    {
        /* Add the remaining possible undirected connections. */
        for (int i = 0; i < vertexCount; i++)
        {
            for (int j = i + 2; j < vertexCount; j++)
            {
                if (!hasEdge(g, i, j))
                {
                    int distance = 5 + ((i + j) % 20);
                    int minutes = 1 + ((i * 3 + j) % 8);

                    if (!addEdgeWithTime(g, i, j, distance, minutes))
                    {
                        freeGraph(&g);
                        return NULL;
                    }
                }
            }
        }
    }
    else
    {
        /*
         * Sparse graph: add a limited, repeatable set of extra connections.
         * The condition avoids relying on random numbers.
         */
        for (int i = 0; i < vertexCount; i++)
        {
            for (int j = i + 2; j < vertexCount; j++)
            {
                if ((i * 7 + j * 3) % 13 == 0 && !hasEdge(g, i, j))
                {
                    if (!addEdgeWithTime(g, i, j,
                                         8 + ((i + j) % 15),
                                         2 + ((i + j) % 6)))
                    {
                        freeGraph(&g);
                        return NULL;
                    }
                }
            }
        }
    }

    return g;
}

static double benchmarkDistanceDijkstra(Graph *g)
{
    clock_t start = clock();

    for (int i = 0; i < REPEATS; i++)
        dijkstra(g, 0);

    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC;
}

static double benchmarkTimeDijkstra(Graph *g)
{
    clock_t start = clock();

    for (int i = 0; i < REPEATS; i++)
    {
        if (!dijkstraByTime(g, 0))
        {
            fprintf(stderr, "Error running dijkstraByTime.\n");
            return -1.0;
        }
    }

    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC;
}

static void runTest(int vertexCount, int dense)
{
    Graph *g = buildGraph(vertexCount, dense);

    if (g == NULL)
    {
        fprintf(stderr, "Could not build test graph.\n");
        return;
    }

    /* Collect operation counts from one clean execution of each algorithm. */
    resetGraphBenchmarkStats();
    dijkstra(g, 0);
    GraphBenchmarkStats distanceStats = getGraphBenchmarkStats();

    resetGraphBenchmarkStats();
    if (!dijkstraByTime(g, 0))
    {
        fprintf(stderr, "Error running dijkstraByTime.\n");
        freeGraph(&g);
        return;
    }
    GraphBenchmarkStats timeStats = getGraphBenchmarkStats();

    /* Measure repeated execution time separately from the one-run counters. */
    resetGraphBenchmarkStats();
    double distanceSeconds = benchmarkDistanceDijkstra(g);

    resetGraphBenchmarkStats();
    double timeSeconds = benchmarkTimeDijkstra(g);

    printf("%-6s | %2d | %4d | %8llu | %8llu | %8llu | %8llu | %8llu | %10.6f | %10.6f\n",
           dense ? "Dense" : "Sparse",
           g->vCount,
           g->eCount,
           distanceStats.distanceVertexScans,
           distanceStats.distanceEdgeExaminations,
           timeStats.timeEdgeExaminations,
           timeStats.heapPushes,
           timeStats.heapPops,
           distanceSeconds,
           timeSeconds);

    freeGraph(&g);
}

int main(void)
{
    printf("===============================================================\n");
    printf(" ITE14 CAMPUS NAVIGATION - ALGORITHM BENCHMARK\n");
    printf("===============================================================\n");
    printf("Operation counts are from ONE run; times are from %d runs.\n\n",
           REPEATS);

    printf("%-6s | V  | E    | VertexSc | DistEdges | TimeEdges | HeapPush | HeapPop | DistTime(s) | TimeTime(s)\n",
           "Graph");
    printf("-----------------------------------------------------------------------------------------------------------\n");

    for (int n = 10; n <= MAX_LOCATIONS; n += 10)
    {
        runTest(n, 0); /* Sparse graph */
        runTest(n, 1); /* Dense graph */
    }

    printf("\nV = locations (vertices); E = undirected connections (g->eCount).\n");
    printf("VertexSc = vertex entries scanned by distance Dijkstra's extractMin.\n");
    printf("DistEdges/TimeEdges = adjacency-list edges examined in one run.\n");
    printf("HeapPush/HeapPop = successful heap insertions/removals in one run.\n");
    printf("Times = total CPU seconds for %d repeated runs.\n", REPEATS);

    return 0;
}
