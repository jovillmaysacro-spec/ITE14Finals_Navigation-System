#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "graph.h"
#include "heap.h"

/* Counters are inactive unless the benchmark reads/resets them. */
static GraphBenchmarkStats benchmarkStats;

void resetGraphBenchmarkStats(void)
{
    memset(&benchmarkStats, 0, sizeof(benchmarkStats));
}

GraphBenchmarkStats getGraphBenchmarkStats(void)
{
    return benchmarkStats;
}

// STRUCTURES

//============CONSTRUCTORS==============//

static Edge *createEdge(int dest, int distance, int estimatedTimeMinutes)
{
    Edge *newEdge = (Edge *)malloc(sizeof(Edge));
    if (newEdge == NULL)
    {
        printf("\nWarning: Allocation fails for edge to %d.\n", dest);
        return NULL;
    }

    newEdge->dest = dest;
    newEdge->weight = distance;
    newEdge->estimatedTimeMinutes = estimatedTimeMinutes;
    newEdge->next = NULL;
    return newEdge;
}


Graph *createGraph(int v, int directed)
{
    if (v <= 0 || v > MAX_LOCATIONS)
    {
        printf("Error: Vertex count must be between 1 and %d.\n",
               MAX_LOCATIONS);
        return NULL;
    }

    Graph *g = malloc(sizeof(*g));
    if (g == NULL)
    {
        printf("Error: Graph allocation failed.\n");
        return NULL;
    }

    g->capacity = v; //set capacity
    g->vCount = 0;

    for (int i = 0; i < v; i++)
    {
        g->vertices[i].locationName[0] = '\0';
        g->vertices[i].visited = 0;
        g->vertices[i].dist = INF;
        g->vertices[i].parent = -1;
        g->vertices[i].head = NULL;
    }


    g->eCount = 0;
    g->directed = directed ? 1 : 0;

    return g;
}

//======EDGES AND VERTEX RELATED FUNCTION======//
int addVertex(Graph *g, const char *name)
{
    if (g == NULL || name == NULL || name[0] == '\0') {
        return -1;
    }

    if (g->vCount >= g->capacity) {
        printf("Warning: Graph location capacity reached.\n");
        return -1;
    }

    for (int i = 0; i < g->vCount; i++) {
        if (strcmp(g->vertices[i].locationName, name) == 0) {
            printf("Warning: Location already exists.\n");
            return -1;
        }
    }

    int index = g->vCount;
    Vertex *vertex = &g->vertices[index];

    strncpy(vertex->locationName, name, MAX_NAME_LEN - 1);
    vertex->locationName[MAX_NAME_LEN - 1] = '\0';
    vertex->visited = 0;
    vertex->dist = INF;
    vertex->parent = -1;
    vertex->head = NULL;

    g->vCount++;
    return index;
}




static int validVertex(const Graph *g, int index)
{
    return g != NULL &&
           index >= 0 &&
           index < g->vCount;
}


int hasEdge(const Graph *g, int src, int dest){
     if (!validVertex(g, src) || !validVertex(g, dest)) {
        return 0;
    }

    Edge *edge = g->vertices[src].head;

    while (edge != NULL) {
        if (edge->dest == dest) {
            return 1;
        }

        edge = edge->next;
    }

    return 0;
}


int addDirectedEdgeWithTime(Graph *g, int src, int dest, int distance,
                            int estimatedTimeMinutes)
{
    if (g == NULL ||
        !validVertex(g, src) ||
        !validVertex(g, dest) ||
        distance < 0 ||
        estimatedTimeMinutes <= 0 ||
        estimatedTimeMinutes >= INF ||
        hasEdge(g, src, dest)) {
        return 0;
    }

    Edge *newEdge = createEdge(dest, distance, estimatedTimeMinutes);
    if (newEdge == NULL) {
        return 0;
    }

    newEdge->next = g->vertices[src].head;
    g->vertices[src].head = newEdge;

    return 1;
}

int addDirectedEdge(Graph *g, int src, int dest, int weight)
{
    if (g == NULL ||
        !validVertex(g, src) ||
        !validVertex(g, dest) ||
        weight < 0 ||
        hasEdge(g, src, dest)) {
        return 0;
    }

    Edge *newEdge = createEdge(dest, weight, 0);
    if (newEdge == NULL) {
        return 0;
    }

    newEdge->next = g->vertices[src].head;
    g->vertices[src].head = newEdge;
    return 1;
}

int addEdgeWithTime(Graph *g, int src, int dest, int distance,
                    int estimatedTimeMinutes)
{
    if (g == NULL ||
        !validVertex(g, src) ||
        !validVertex(g, dest) ||
        distance < 0 ||
        estimatedTimeMinutes <= 0 ||
        estimatedTimeMinutes >= INF ||
        hasEdge(g, src, dest) ||
        (!g->directed && src != dest && hasEdge(g, dest, src))) {
        return 0;
    }

    Edge *forward = createEdge(dest, distance, estimatedTimeMinutes);
    if (forward == NULL) {
        return 0;
    }

    Edge *reverse = NULL;
    if (!g->directed && src != dest) {
        reverse = createEdge(src, distance, estimatedTimeMinutes);
        if (reverse == NULL) {
            free(forward);
            return 0;
        }
    }

    forward->next = g->vertices[src].head;
    g->vertices[src].head = forward;

    if (reverse != NULL) {
        reverse->next = g->vertices[dest].head;
        g->vertices[dest].head = reverse;
    }

    g->eCount++;
    return 1;
}

int addEdge(Graph *g, int src, int dest, int weight)
{
    if (g == NULL ||
        !validVertex(g, src) ||
        !validVertex(g, dest) ||
        weight < 0 ||
        hasEdge(g, src, dest) ||
        (!g->directed && src != dest && hasEdge(g, dest, src))) {
        return 0;
    }

    Edge *forward = createEdge(dest, weight, 0);
    if (forward == NULL) {
        return 0;
    }

    Edge *reverse = NULL;
    if (!g->directed && src != dest) {
        reverse = createEdge(src, weight, 0);
        if (reverse == NULL) {
            free(forward);
            return 0;
        }
    }

    forward->next = g->vertices[src].head;
    g->vertices[src].head = forward;

    if (reverse != NULL) {
        reverse->next = g->vertices[dest].head;
        g->vertices[dest].head = reverse;
    }

    g->eCount++;
    return 1;
}





//===HELPERS====///

static void resetTraversalState(Graph *g)
{
    if (g == NULL)
    {
        return;
    }

    for (int i = 0; i < g->vCount; i++)
    {
        g->vertices[i].visited = 0;
        g->vertices[i].dist = INF;
        g->vertices[i].parent = -1;
    }
}

static int extractMin(const Graph *g)
{
    int best = -1;

    for (int i = 0; i < g->vCount; i++)
    {
        benchmarkStats.distanceVertexScans++;
        if (!g->vertices[i].visited &&
            g->vertices[i].dist != INF &&
            (best == -1 ||
             g->vertices[i].dist < g->vertices[best].dist))
        {
            best = i;
        }
    }

    return best;
}

void printPath(const Graph *g, int v)
{
    if (!validVertex(g, v)) {
        printf("Invalid vertex.\n");
        return;
    }

    if (g->vertices[v].parent == -1) {
        printf("%d", v);

        if (g->vertices[v].locationName[0] != '\0') {
            printf(" [%s]", g->vertices[v].locationName);
        }

        return;
    }

    printPath(g, g->vertices[v].parent);

    printf(" -> %d", v);

    if (g->vertices[v].locationName[0] != '\0') {
        printf(" [%s]", g->vertices[v].locationName);
    }
}


    void printGraph(const Graph *g){
    if (g == NULL) {
        printf("Graph is not initialized.\n");
        return;
    }

    printf("\nGraph (%s), Locations: %d, Edges: %d\n",
           g->directed ? "directed" : "undirected",
           g->vCount,
           g->eCount);

    for (int i = 0; i < g->vCount; i++) {
        printf("%d", i);

        if (g->vertices[i].locationName[0] != '\0') {
            printf(" [%s]", g->vertices[i].locationName);
        }

        printf(":");

        Edge *edge = g->vertices[i].head;
        while (edge != NULL) {
            printf(" -> %d", edge->dest);

            if (g->vertices[edge->dest].locationName[0] != '\0') {
                printf(" [%s]",
                       g->vertices[edge->dest].locationName);
            }

            printf("(%d)", edge->weight);
            if (edge->estimatedTimeMinutes > 0) {
                printf(" [%d min]", edge->estimatedTimeMinutes);
            }
            edge = edge->next;
        }

        printf("\n");
    }
 }




//========CORE FEATURES===========//
void dijkstra(Graph *g, int src)
{
    if (!validVertex(g, src))
    {
        return;
    }

    resetTraversalState(g);
    g->vertices[src].dist = 0;

    for (int i = 0; i < g->vCount; i++)
    {
        int v = extractMin(g);

        if (v == -1)
        {
            break;
        }

        g->vertices[v].visited = 1;

        Edge *edge = g->vertices[v].head;

        while (edge != NULL)
        {
            benchmarkStats.distanceEdgeExaminations++;
            int newDistance = g->vertices[v].dist + edge->weight;

            if (newDistance >= 0 &&
                newDistance < g->vertices[edge->dest].dist)
            {
                g->vertices[edge->dest].dist = newDistance;
                g->vertices[edge->dest].parent = v;
            }

            edge = edge->next;
        }
    }
}

int dijkstraByTime(Graph *g, int src)
{
    if (!validVertex(g, src))
    {
        return 0;
    }

    resetTraversalState(g);
    g->vertices[src].dist = 0;

    MinHeap heap;
    minHeapInit(&heap);
    if (!minHeapPush(&heap, 0, src))
    {
        minHeapDestroy(&heap);
        resetTraversalState(g);
        return 0;
    }

    benchmarkStats.heapPushes++;
    HeapItem item;
    while (minHeapPop(&heap, &item))
    {
        benchmarkStats.heapPops++;
        int vertex = item.value;
        if (item.priority != g->vertices[vertex].dist ||
            g->vertices[vertex].visited)
        {
            continue;
        }

        g->vertices[vertex].visited = 1;
        Edge *edge = g->vertices[vertex].head;

        while (edge != NULL)
        {
            benchmarkStats.timeEdgeExaminations++;
            int time = edge->estimatedTimeMinutes;
            if (time > 0 && g->vertices[vertex].dist < INF - time)
            {
                int newTime = g->vertices[vertex].dist + time;
                if (newTime < g->vertices[edge->dest].dist)
                {
                    g->vertices[edge->dest].dist = newTime;
                    g->vertices[edge->dest].parent = vertex;
                    if (!minHeapPush(&heap, newTime, edge->dest))
                    {
                        minHeapDestroy(&heap);
                        resetTraversalState(g);
                        return 0;
                    }
                    benchmarkStats.heapPushes++;
                }
            }

            edge = edge->next;
        }
    }

    minHeapDestroy(&heap);
    return 1;
}


void bfs(Graph *g, int src)
{
    if (!validVertex(g, src)) {
        printf("Error: Invalid starting vertex.\n");
        return;
    }

  resetTraversalState(g);

    int *queue = malloc((size_t)g->vCount * sizeof(*queue));
    if (queue == NULL) {
        printf("Warning: BFS queue allocation failed.\n");
        return;
    }

    int front = 0;
    int rear = 0;

    g->vertices[src].visited = 1;
    g->vertices[src].dist = 0;
    queue[rear++] = src;


    while (front < rear) {
        int vertex = queue[front++];
        Edge *edge = g->vertices[vertex].head;

        while (edge != NULL) {
            int neighbor = edge->dest;

            if (validVertex(g, neighbor) &&
                !g->vertices[neighbor].visited) {
                g->vertices[neighbor].visited = 1;
                g->vertices[neighbor].dist =
                g->vertices[vertex].dist + 1;
                g->vertices[neighbor].parent = vertex;
                queue[rear++] = neighbor;
            }

            edge = edge->next;
        }
    }


    free(queue);
}




//====FREE MEMORY FUNCTIONS====//


static void freeEdges(Edge *head)
{
    while (head != NULL) {
        Edge *next = head->next;
        free(head);
        head = next;
    }
}

void freeGraph(Graph **g)
{
    if (g == NULL || *g == NULL) {
        return;
    }

    for (int i = 0; i < (*g)->vCount; i++) {
        freeEdges((*g)->vertices[i].head);
        (*g)->vertices[i].head = NULL;
    }

    free(*g);
    *g = NULL;


}

//=====REMOVING======//

static int removeDirectedEdge(Graph *g, int src, int dest)
{
    if (!validVertex(g, src) || !validVertex(g, dest)) {
        return 0;
    }

    Edge **edge = &g->vertices[src].head;

    while (*edge != NULL) {
        if ((*edge)->dest == dest) {
            Edge *removed = *edge;
            *edge = removed->next;
            free(removed);
            return 1;
        }

        edge = &(*edge)->next;
    }

    return 0;
}

void removeEdge(Graph *g, int src, int dest)
{
    if (!validVertex(g, src) || !validVertex(g, dest)) {
        printf("Warning: Invalid vertices %d -> %d.\n", src, dest);
        return;
    }

    int removed = removeDirectedEdge(g, src, dest);

    if (!removed) {
        printf("Warning: Edge %d -> %d not found.\n", src, dest);
        return;
    }

    if (!g->directed && src != dest) {
        removeDirectedEdge(g, dest, src);
    }

    if (g->eCount > 0) {
        g->eCount--;
    }
}
