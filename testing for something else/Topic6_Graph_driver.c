/** Driver for the Graph ADT � traversals, components, cycles, topo, Dijkstra, Prim */

#include "Topic6_Graph_Lib.c"

// Function to render a separator line
void printDivider(const char *title) {
    printf("\n========== %s ==========\n", title);
}

int main(void) {
    printf("-----------------------------------------------\n");
    printf("|     Graph ADT - Driver Program              |\n");
    printf("-----------------------------------------------\n");

    /** ---------- 1. CREATE UNDIRECTED GRAPH ---------- */
    printDivider("Create Undirected Graph");
    GRAPH *g = createGraph(7, 0);
    printf("Graph created. Empty: %s, V: %d, E: %d\n",
           isGraphEmpty(g) ? "yes" : "no", vertexCount(g), edgeCount(g));

    for (int i = 0; i < 7; i++) {
        setVertexData(g, i, i * 10);
    }

    /** ---------- 2. ADD EDGES ---------- */
    printDivider("Add Edges");
    addEdge(g, 0, 1, 4);
    addEdge(g, 0, 2, 3);
    addEdge(g, 1, 2, 1);
    addEdge(g, 1, 3, 2);
    addEdge(g, 2, 3, 4);
    addEdge(g, 3, 4, 2);
    addEdge(g, 4, 5, 6);
    printGraph(g);

    printf("\nBoundary: duplicate edge 0-1\n");
    addEdge(g, 0, 1, 4);            /// parallel edge; reported below
    printf("hasEdge(0,1) = %s\n", hasEdge(g, 0, 1) ? "yes" : "no");
    printf("hasEdge(0,6) = %s\n", hasEdge(g, 0, 6) ? "yes" : "no");

    printf("\nBoundary: invalid vertex 99\n");
    addEdge(g, 0, 99, 1);            /// should print Warning
    printf("count of vertex 99 access: handled\n");

    /** ---------- 3. BFS ---------- */
    printDivider("BFS from Vertex 0");
    bfs(g, 0);
    printAllPaths(g, 0);

    /** ---------- 4. DFS ---------- */
    printDivider("DFS from Vertex 0");
    dfs(g, 0);

    /** ---------- 5. CONNECTED COMPONENTS ---------- */
    printDivider("Connected Components");
    printf("Component count: %d\n", countComponents(g));

    printf("\nBoundary: add isolated vertex 6\n");
    addEdge(g, 6, 6, 0);             /// self-loop, creating a new component
    printf("Component count now: %d\n", countComponents(g));
    removeEdge(g, 6, 6);

    /** ---------- 6. CYCLE DETECTION ---------- */
    printDivider("Cycle Detection (Undirected)");
    printf("hasCycle = %s\n", hasCycle(g) ? "yes" : "no");

    /** ---------- 7. DIJKSTRA ---------- */
    printDivider("Dijkstra from Vertex 0");
    dijkstra(g, 0);
    printf("Vertex : distance\n");
    for (int v = 0; v < vertexCount(g); v++) {
        if (g->vertices[v].dist == INF) {
            printf("  %d    : unreachable\n", v);
        } else {
            printf("  %d    : %d\n", v, g->vertices[v].dist);
        }
    }
    printAllPaths(g, 0);

    /** ---------- 8. PRIM MST ---------- */
    printDivider("Prim MST from Vertex 0");
    int mstWeight = primMST(g, 0);
    printf("MST total weight = %d\n", mstWeight);
    printf("MST edges:\n");
    for (int v = 0; v < vertexCount(g); v++) {
        if (g->vertices[v].parent != -1) {
            printf("  %d -- %d\n", g->vertices[v].parent, v);
        }
    }

    /** ---------- 9. EDGE DELETION ---------- */
    printDivider("Edge Deletion");
    printf("Remove edge 1-2\n");
    removeEdge(g, 1, 2);
    printGraph(g);

    printf("\nBoundary: remove absent edge 0-5\n");
    removeEdge(g, 0, 5);             /// should print Warning
    printf("hasEdge(1,2) after removal = %s\n", hasEdge(g, 1, 2) ? "yes" : "no");

    /** ---------- 10. FREE ---------- */
    printDivider("Free Graph");
    freeGraph(&g);
    printf("Graph pointer after free: %s\n", g == NULL ? "NULL" : "non-NULL");

    /** ---------- 11. DIRECTED GRAPH, TOPO SORT ---------- */
    printDivider("Directed Graph - Topological Sort");
    GRAPH *dag = createGraph(6, 1);
    addEdge(dag, 5, 2, 1);
    addEdge(dag, 5, 0, 1);
    addEdge(dag, 4, 0, 1);
    addEdge(dag, 4, 1, 1);
    addEdge(dag, 2, 3, 1);
    addEdge(dag, 3, 1, 1);
    printGraph(dag);

    int order[16];
    int n = topologicalSort(dag, order);
    printf("\nTopological order (%d vertices): ", n);
    for (int i = 0; i < n; i++) {
        printf("%d ", order[i]);
    }
    printf("\n");

    printDivider("Boundary: Topo Sort on Undirected Graph");
    topologicalSort(g, order);       /// g is already freed; use a fresh one
    GRAPH *ug = createGraph(3, 0);
    addEdge(ug, 0, 1, 1);
    topologicalSort(ug, order);      /// should print Warning

    printDivider("Boundary: Cycle Detection on Directed Graph");
    addEdge(dag, 1, 5, 1);           /// create a cycle
    printf("hasCycle on directed graph: ");
    hasCycle(dag);                   /// should print Warning

    freeGraph(&dag);
    freeGraph(&ug);

    printDivider("End of Demo");

    return 0;
}
