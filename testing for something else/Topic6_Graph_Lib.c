/** Graph ADT (Weighted, Undirected by Default) with Adjacency List */

#include <stdio.h>
#include <stdlib.h>

#define W 0     /// WHITE, unvisited
#define G 1    /// GRAY, discovered, not finished
#define B 2     /// BLACK, finished
#define INF   2147483647

/* ================= EDGE NODE ================= */

/// Define the Edge node structure (one adjacency-list entry)
typedef struct Edge {
    int   dest;        /// destination vertex index
    int   weight;      /// edge weight
    struct Edge *next; /// next edge in this vertex's list
} EDGE;

/* ================= VERTEX ================= */

typedef struct Vertex {
    int   data;         /// payload stored at this vertex
    int  color;        /// W-HITE / G-RAY / B-LACK
    int  dist;         /// BFS distance or Dijkstra tentative distance
    int  parent;       /// index of the predecessor vertex, or -1
    EDGE *head;        /// head of this vertex's adjacency list
} VERTEX;

/* ================= GRAPH ================= */

typedef struct Graph {
    VERTEX *vertices;
    int     vCount;    /// number of vertices
    int     eCount;    /// number of edges
    int     directed;  /// 1 = directed, 0 = undirected
} GRAPH;

/** ================= CONSTRUCTORS ================= */

// Function to create a new edge node
EDGE *createEdge(int dest, int weight) {
    EDGE *newEdge = (EDGE *) malloc(sizeof(EDGE));
    if (newEdge == NULL) {
        printf("\nWarning: Allocation fails for edge to %d.\n", dest);
        return NULL;
    }
    newEdge->dest   = dest;
    newEdge->weight = weight;
    newEdge->next   = NULL;
    return newEdge;
}

// Function to create a new graph with v vertices
GRAPH *createGraph(int v, int directed) {
    GRAPH *g = (GRAPH *) malloc(sizeof(GRAPH));
    if (g == NULL) {
        printf("Error: Graph is unsuccessfully allocated.\n");
        return NULL;
    }
    g->vertices = (VERTEX *) malloc(v * sizeof(VERTEX));
    if (g->vertices == NULL) {
        printf("Error: Vertex array is unsuccessfully allocated.\n");
        free(g);
        return NULL;
    }
    for (int i = 0; i < v; i++) {
        g->vertices[i].data   = 0;
        g->vertices[i].color  = W;
        g->vertices[i].dist   = INF;
        g->vertices[i].parent = -1;
        g->vertices[i].head   = NULL;
    }
    g->vCount   = v;
    g->eCount   = 0;
    g->directed = directed;
    return g;
}

/* ================= STATE CHECKS ================= */

int isGraphEmpty(GRAPH *g) {
    return (g->vCount == 0);
}

int vertexCount(GRAPH *g) {
    return g->vCount;
}

int edgeCount(GRAPH *g) {
    return g->eCount;
}

// Function to validate a vertex index
int validVertex(GRAPH *g, int v) {
    if (v < 0 || v >= g->vCount) {
        printf("Warning: Vertex %d is out of range.\n", v);
        return 0;
    }
    return 1;
}

/* ================= VERTEX DATA ================= */

// Function to set a vertex's payload
void setVertexData(GRAPH *g, int v, int data) {
    if (!validVertex(g, v)) {
        return;
    }
    g->vertices[v].data = data;
}

// Function to read a vertex's payload
int getVertexData(GRAPH *g, int v) {
    if (!validVertex(g, v)) {
        return 0;
    }
    return g->vertices[v].data;
}

/* ================= EDGE INSERTION ================= */

// Function to prepend one directed edge to a vertex's adjacency list
void addDirectedEdge(GRAPH *g, int src, int dest, int weight) {
    EDGE *newEdge = createEdge(dest, weight);
    if (newEdge == NULL) {
        return;
    }
    newEdge->next = g->vertices[src].head;
    g->vertices[src].head = newEdge;
}

// Function to add an edge; respects the graph's directed flag
void addEdge(GRAPH *g, int src, int dest, int weight) {
    if (!validVertex(g, src) || !validVertex(g, dest)) {
        return;
    }
    addDirectedEdge(g, src, dest, weight);
    if (!g->directed) {
        addDirectedEdge(g, dest, src, weight);
        g->eCount++;              /// undirected edge counted once
    } else {
        g->eCount++;
    }
}

// Function to test whether an edge exists
int hasEdge(GRAPH *g, int src, int dest) {
    if (!validVertex(g, src) || !validVertex(g, dest)) {
        return 0;
    }
    EDGE *scn = g->vertices[src].head;
    while (scn != NULL) {
        if (scn->dest == dest) {
            return 1;
        }
        scn = scn->next;
    }
    return 0;
}

/* ================= EDGE DELETION ================= */

// Function to remove one directed edge; returns 1 on success, 0 otherwise
int removeDirectedEdge(GRAPH *g, int src, int dest) {
    EDGE *scn  = g->vertices[src].head;
    EDGE *prev = NULL;
    while (scn != NULL) {
        if (scn->dest == dest) {
            if (prev == NULL) {
                g->vertices[src].head = scn->next;
            } else {
                prev->next = scn->next;
            }
            free(scn);
            return 1;
        }
        prev = scn;
        scn  = scn->next;
    }
    return 0;
}

// Function to remove an edge; respects the graph's directed flag
void removeEdge(GRAPH *g, int src, int dest) {
    if (!validVertex(g, src) || !validVertex(g, dest)) {
        return;
    }
    int removed = removeDirectedEdge(g, src, dest);
    if (removed && !g->directed) {
        removeDirectedEdge(g, dest, src);
    }
    if (removed) {
        g->eCount--;
    } else {
        printf("Warning: Edge %d -> %d not found.\n", src, dest);
    }
}

/* ================= TRAVERSALS ================= */

// Function to reset traversal state across all vertices
void resetTraversalState(GRAPH *g) {
    for (int i = 0; i < g->vCount; i++) {
        g->vertices[i].color  = W;
        g->vertices[i].dist   = INF;
        g->vertices[i].parent = -1;
    }
}

// Function to print the shortest path recorded by a traversal
void printPath(GRAPH *g, int v) {
    if (v == -1) {
        return;
    }
    printPath(g, g->vertices[v].parent);
    printf("%d ", v);
}

// Function to print the predecessor chain captured by a recent traversal
void printAllPaths(GRAPH *g, int src) {
    printf("\nShortest paths from vertex %d:\n", src);
    for (int i = 0; i < g->vCount; i++) {
        printf("  to %d (dist %s): ", i,
               g->vertices[i].dist == INF ? "unreachable" : "ok");
        if (g->vertices[i].dist == INF) {
            printf("none\n");
        } else {
            printPath(g, i);
            printf("%s\n", i == src ? "  (source)" : "");
        }
    }
}

/* ================= BREADTH-FIRST SEARCH ================= */

// Function to scan all vertices at a given BFS depth
void bfsLevelScan(GRAPH *g, int v) {
    printf("  level scan from %d:", v);
    EDGE *scn = g->vertices[v].head;
    while (scn != NULL) {
        printf(" %d", scn->dest);
        scn = scn->next;
    }
    printf("\n");
}

// Function to run BFS from a source vertex; O(V + E)
void bfs(GRAPH *g, int src) {
    if (!validVertex(g, src)) {
        return;
    }
    resetTraversalState(g);

    int *queue = (int *) malloc(g->vCount * sizeof(int));
    if (queue == NULL) {
        printf("Warning: BFS queue allocation failed.\n");
        return;
    }
    int front = 0, rear = 0;

    g->vertices[src].color = G;
    g->vertices[src].dist  = 0;
    queue[rear++] = src;

    printf("\nBFS traversal from %d: ", src);
    while (front < rear) {
        int v = queue[front++];
        bfsLevelScan(g, v);

        EDGE *scn = g->vertices[v].head;
        while (scn != NULL) {
            if (g->vertices[scn->dest].color == W) {
                g->vertices[scn->dest].color  = G;
                g->vertices[scn->dest].dist   = g->vertices[v].dist + 1;
                g->vertices[scn->dest].parent = v;
                queue[rear++] = scn->dest;
            }
            scn = scn->next;
        }
        g->vertices[v].color = B;
    }
    free(queue);
}

/* ================= DEPTH-FIRST SEARCH ================= */

// Helper: recursive DFS visit
void dfsVisit(GRAPH *g, int v) {
    g->vertices[v].color = G;
    printf("%d ", v);

    EDGE *scn = g->vertices[v].head;
    while (scn != NULL) {
        if (g->vertices[scn->dest].color == W) {
            g->vertices[scn->dest].parent = v;
            dfsVisit(g, scn->dest);
        }
        scn = scn->next;
    }
    g->vertices[v].color = B;
}

// Function to run DFS from a source vertex; O(V + E)
void dfs(GRAPH *g, int src) {
    if (!validVertex(g, src)) {
        return;
    }
    resetTraversalState(g);

    printf("\nDFS traversal from %d: ", src);
    dfsVisit(g, src);
    printf("\n");
}

/* ================= CONNECTED COMPONENTS ================= */

// Function to count and list connected components; O(V + E)
int countComponents(GRAPH *g) {
    resetTraversalState(g);
    int components = 0;

    printf("\nConnected components:\n");
    for (int v = 0; v < g->vCount; v++) {
        if (g->vertices[v].color == W) {
            components++;
            printf("  component %d: ", components);
            dfsVisit(g, v);
            printf("\n");
        }
    }
    return components;
}

/* ================= CYCLE DETECTION ================= */

// Helper: DFS that reports a back edge when found
int dfsCycleDetect(GRAPH *g, int v, int parent) {
    g->vertices[v].color = G;

    EDGE *scn = g->vertices[v].head;
    while (scn != NULL) {
        int next = scn->dest;
        if (g->vertices[next].color == W) {
            if (dfsCycleDetect(g, next, v)) {
                return 1;
            }
        } else if (next != parent) {
            return 1;                  /// back edge found
        }
        scn = scn->next;
    }
    g->vertices[v].color = B;
    return 0;
}

// Function to test whether the graph contains a cycle
int hasCycle(GRAPH *g) {
    if (g->directed) {
        printf("Warning: hasCycle is implemented for undirected graphs only.\n");
        return 0;
    }
    resetTraversalState(g);
    for (int v = 0; v < g->vCount; v++) {
        if (g->vertices[v].color == W) {
            if (dfsCycleDetect(g, v, -1)) {
                return 1;
            }
        }
    }
    return 0;
}

/* ================= TOPOLOGICAL SORT ================= */

// Function to reverse post-order DFS, pushing onto a stack array
void topoVisit(GRAPH *g, int v, int *order, int *idx) {
    g->vertices[v].color = G;

    EDGE *scn = g->vertices[v].head;
    while (scn != NULL) {
        if (g->vertices[scn->dest].color == W) {
            topoVisit(g, scn->dest, order, idx);
        }
        scn = scn->next;
    }
    g->vertices[v].color = B;
    order[(*idx)++] = v;               /// finish-time order
}

// Function to produce a topological order; requires a DAG
int topologicalSort(GRAPH *g, int *order) {
    if (!g->directed) {
        printf("Warning: Topological sort requires a directed graph.\n");
        return 0;
    }
    resetTraversalState(g);
    int idx = 0;

    for (int v = 0; v < g->vCount; v++) {
        if (g->vertices[v].color == W) {
            topoVisit(g, v, order, &idx);
        }
    }
    /// Reverse the finish-time order to obtain the topological order
    for (int i = 0; i < idx / 2; i++) {
        int tmp = order[i];
        order[i] = order[idx - 1 - i];
        order[idx - 1 - i] = tmp;
    }
    return idx;
}

/* ================= DIJKSTRA (SHORTEST PATH) ================= */

// Function to pick the unvisited vertex with the smallest tentative distance
int extractMin(GRAPH *g) {
    int best = -1;
    for (int v = 0; v < g->vCount; v++) {
        if (g->vertices[v].color != B) {
            if (best == -1 || g->vertices[v].dist < g->vertices[best].dist) {
                best = v;
            }
        }
    }
    return best;
}

// Function to compute single-source shortest paths; O(V^2) with array scan
void dijkstra(GRAPH *g, int src) {
    if (!validVertex(g, src)) {
        return;
    }
    resetTraversalState(g);
    g->vertices[src].dist   = 0;
    g->vertices[src].color  = W;

    for (int i = 0; i < g->vCount; i++) {
        int v = extractMin(g);
        if (v == -1 || g->vertices[v].dist == INF) {
            break;
        }
        g->vertices[v].color = B;

        EDGE *scn = g->vertices[v].head;
        while (scn != NULL) {
            int alt = g->vertices[v].dist + scn->weight;
            if (alt < g->vertices[scn->dest].dist) {
                g->vertices[scn->dest].dist   = alt;
                g->vertices[scn->dest].parent = v;
            }
            scn = scn->next;
        }
    }
}

/* ================= PRIM (MINIMUM SPANNING TREE) ================= */

// Function to compute the MST total weight; O(V^2) with array scan
int primMST(GRAPH *g, int src) {
    if (!validVertex(g, src)) {
        return -1;
    }
    resetTraversalState(g);
    g->vertices[src].dist = 0;

    int total = 0;
    for (int i = 0; i < g->vCount; i++) {
        int v = extractMin(g);
        if (v == -1 || g->vertices[v].dist == INF) {
            break;
        }
        g->vertices[v].color = B;
        total += g->vertices[v].dist;

        EDGE *scn = g->vertices[v].head;
        while (scn != NULL) {
            if (g->vertices[scn->dest].color != B &&
                scn->weight < g->vertices[scn->dest].dist) {
                g->vertices[scn->dest].dist   = scn->weight;
                g->vertices[scn->dest].parent = v;
            }
            scn = scn->next;
        }
    }
    return total;
}

/* ================= DISPLAY ================= */

// Function to print the adjacency list
void printGraph(GRAPH *g) {
    printf("\nAdjacency list (%s, V = %d, E = %d):\n",
           g->directed ? "directed" : "undirected", g->vCount, g->eCount);

    for (int v = 0; v < g->vCount; v++) {
        printf("  [%d]", v);
        EDGE *scn = g->vertices[v].head;
        while (scn != NULL) {
            printf(" -> %d(w=%d)", scn->dest, scn->weight);
            scn = scn->next;
        }
        printf(" -> NULL\n");
    }
}

/* ================= MEMORY MANAGEMENT ================= */

// Helper: free one vertex's adjacency list
void freeEdges(EDGE *head) {
    EDGE *scn = head;
    while (scn != NULL) {
        EDGE *next = scn->next;
        free(scn);
        scn = next;
    }
}

// Function to free all nodes and the graph itself; nulls the caller's pointer
void freeGraph(GRAPH **g) {
    if ((*g) == NULL) {
        printf("\nThe Graph is now freed.\n");
        return;
    }
    if (!isGraphEmpty(*g)) {
        for (int v = 0; v < (*g)->vCount; v++) {
            freeEdges((*g)->vertices[v].head);
        }
        free((*g)->vertices);
        printf("\nThe Graph is now empty.\n");
    }
    free(*g);
    *g = NULL;
    printf("\nThe Graph is now freed.\n");
}
