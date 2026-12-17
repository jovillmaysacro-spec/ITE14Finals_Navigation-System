#include <stdio.h>
#include <stdlib.h>
#include "graph.h"

// STRUCTURES

//============CONSTRUCTORS==============//

Edge *createEdge(int dest, int weight)
{
    Edge *newEdge = (Edge *)malloc(sizeof(Edge));
    if (newEdge == NULL)
    {
        printf("\nWarning: Allocation fails for edge to %d.\n", dest);
        return NULL;
    }

    newEdge->dest = dest;
    newEdge->weight = weight;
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

    for (int i = 0; i < v; i++)
    {
        g->vertices[i].locationName[0] = '\0';
        g->vertices[i].visited = 0;
        g->vertices[i].dist = INF;
        g->vertices[i].parent = -1;
        g->vertices[i].head = NULL;
    }

    g->vCount = 0;
    g->eCount = 0;
    g->directed = directed ? 1 : 0;

    return g;
}

//======EDGES AND VERTEX RELATED FUNCTION======//
static int validVertex(const Graph *g, int index)
{
    return g != NULL &&
           index >= 0 &&
           index < g->vCount;
}

void addEdge(Graph *g, int src, int dest, int weight)
{
    if (!validVertex(g, src) || !validVertex(g, dest))
    {
        return;
    }

    if (hasEdge(g, src, dest))
    {
        return;
    }

    addDirectedEdge(g, src, dest, weight);

    if (!g->directed)
    {
        if (src != dest)
        {
            addDirectedEdge(g, dest, src, weight);
        }
        g->eCount++;
    }
    else
    {
        g->eCount++;
    }
}

void addDirectedEdge(Graph *g, int src, int dest, int weight)
{

    if (!validVertex(g, src) || !validVertex(g, dest))
    {
        return;
    }

    if (hasEdge(g, src, dest))
    {
        return;
    }

    addDirectedEdge(g, src, dest, weight);

    if (!g->directed)
    {
        if (src != dest)
        {
            addDirectedEdge(g, dest, src, weight);
        }
    }

    g->eCount++;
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


void bfs(Graph *g, int src)
{
    if (!validVertex(g, src)) {
        printf("Error: Invalid starting vertex.\n");
        return;
    }

    for (int i = 0; i < g->vCount; i++) {
        g->vertices[i].visited = 0;
        g->vertices[i].dist = INF;
        g->vertices[i].parent = -1;
    }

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

    printf("\nBFS traversal from %d", src);

    if (g->vertices[src].locationName[0] != '\0') {
        printf(" [%s]", g->vertices[src].locationName);
    }

    printf(": ");

    while (front < rear) {
        int vertex = queue[front++];

        printf("%d", vertex);

        if (g->vertices[vertex].locationName[0] != '\0') {
            printf(" [%s]", g->vertices[vertex].locationName);
        }

        if (front < rear) {
            printf(" -> ");
        }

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

    printf("\n");
    free(queue);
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
