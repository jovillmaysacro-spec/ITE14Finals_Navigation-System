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

static int validVertex(const Graph *g, int index)
{
    return g != NULL &&
           index >= 0 &&
           index < g->vCount;
}


void addEdge(Graph *g, int src, int dest, int weight) {
     if (!validVertex(g, src) || !validVertex(g, dest)) {
        return;
    }

    if (hasEdge(g, src, dest)) {
        return;
    }

    addDirectedEdge(g, src, dest, weight);

    if (!g->directed) {
        if (src != dest) {
            addDirectedEdge(g, dest, src, weight);
        }
        g->eCount++;
    } else {
        g->eCount++;
    }

}

void addDirectedEdge(Graph *g, int src, int dest, int weight) {

    if (!validVertex(g, src) || !validVertex(g, dest)) {
        return;
    }

    if (hasEdge(g, src, dest)) {
        return;
    }

    addDirectedEdge(g, src, dest, weight);

    if (!g->directed) {
        if (src != dest) {
            addDirectedEdge(g, dest, src, weight);
        }
    }

    g->eCount++;





}

