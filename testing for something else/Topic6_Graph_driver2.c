/** ITE 14 � Graph Traversal Exercise (guided, whole-class) */
#include "Topic6_Graph_Lib.c"

void divider(const char *t) {
    printf("\n========== %s ==========\n", t);
}

/* Shared graph used by Stages 1�4 */
GRAPH *buildLabGraph(void) {
    GRAPH *g = createGraph(7, 0);
    for (int i = 0; i < 7; i++) setVertexData(g, i, i * 10);

    addEdge(g, 0, 1, 4);
    addEdge(g, 0, 2, 3);
    addEdge(g, 1, 2, 1);
    addEdge(g, 1, 3, 2);
    addEdge(g, 2, 3, 4);
    addEdge(g, 3, 4, 2);
    addEdge(g, 4, 5, 6);
    /* vertex 6 intentionally isolated */
    return g;
}

int main(void) {
    /************ STAGE 1 - ORIENTATION ************/
    divider("STAGE 1 - Read the Structure Before Running Anything");
    GRAPH *g = buildLabGraph();
    printGraph(g);

    printf("\n[PREDICT] Which vertices can be reached from 0?  ______\n");
    printf("[PREDICT] How many connected components?          ______\n");
    printf("[PREDICT] Does this graph have a cycle?           ______\n");
    printf("-- Press Enter to run the checks --\n");
    getchar();

    printf("\nComponent count: %d\n", countComponents(g));
    printf("hasCycle = %s\n", hasCycle(g) ? "yes" : "no");

    /************ STAGE 2 - BFS ************/
    divider("STAGE 2 - Breadth-First Search");
    printf("[PREDICT] Order vertices are FINISHED by BFS from 0: ______\n");
    printf("[PREDICT] Distance to vertex 5: ______\n");
    printf("-- Press Enter to run --\n");
    getchar();

    bfs(g, 0);
    printAllPaths(g, 0);

    printf("\n[CHECK] BFS gives SHORTEST paths in EDGE COUNT.\n");
    printf("[CHECK] Vertex 5 distance should be 3 hops (0-1-3-4-5? recount).\n");

    /************ STAGE 3 - DFS ************/
    divider("STAGE 3 - Depth-First Search");
    printf("[PREDICT] Order vertices are VISITED by DFS from 0: ______\n");
    printf("[PREDICT] Will DFS and BFS print the SAME order? Why or why not?\n");
    printf("-- Press Enter to run --\n");
    getchar();

    dfs(g, 0);

    printf("\n[CHECK] DFS follows one branch to its end before backtracking.\n");
    printf("[CHECK] The order depends on adjacency-list insertion order.\n");

    /************ STAGE 4 - DIJKSTRA ************/
    divider("STAGE 4 - Dijkstra: Weighted Shortest Paths");
    printf("[PREDICT] Distance from 0 to 5 (by WEIGHT): ______\n");
    printf("[PREDICT] Is the weighted shortest path the same as the\n");
    printf("          fewest-hops path from Stage 2? ______\n");
    printf("-- Press Enter to run --\n");
    getchar();

    dijkstra(g, 0);
    printf("\nVertex : weighted distance\n");
    for (int v = 0; v < vertexCount(g); v++) {
        if (g->vertices[v].dist == INF) printf("  %d    : unreachable\n", v);
        else                            printf("  %d    : %d\n", v, g->vertices[v].dist);
    }
    printAllPaths(g, 0);

    freeGraph(&g);

    /************ STAGE 5 - SPARSE VS DENSE ************/
    divider("STAGE 5 - Sparse vs Dense: Why Complexity Matters");

    /* Sparse: 1000 vertices, ~1000 edges */
    GRAPH *sparse = createGraph(1000, 0);
    for (int i = 0; i < 999; i++) addEdge(sparse, i, i + 1, 1);
    /* Dense: 100 vertices, ~4950 edges */
    GRAPH *dense = createGraph(100, 0);
    for (int i = 0; i < 100; i++)
        for (int j = i + 1; j < 100; j++)
            addEdge(dense, i, j, 1);

    printf("Sparse: V=%d, E=%d  (E approx V)\n",
           vertexCount(sparse), edgeCount(sparse));
    printf("Dense : V=%d, E=%d  (E approx V^2)\n",
           vertexCount(dense), edgeCount(dense));

    printf("\n[THINK] Both BFS runs are Theta(V + E).\n");
    printf("[THINK] Which one does MORE TOTAL WORK? By roughly how much?\n");
    printf("-- Press Enter to run both --\n");
    getchar();

    printf("\nBFS on sparse:\n"); bfs(sparse, 0);
    printf("\nBFS on dense:\n");  bfs(dense, 0);

    freeGraph(&sparse);
    freeGraph(&dense);

    /************ STAGE 6 - YOUR TURN ************/
    divider("STAGE 6 - Independent Task (last 12 minutes)");
    printf("Build a NEW graph that satisfies ALL of these at once:\n");
    printf("  1. Exactly 6 vertices, all reachable from vertex 0\n");
    printf("  2. Contains exactly one cycle\n");
    printf("  3. Dijkstra from 0 gives distance 7 or more to vertex 5\n");
    printf("  4. BFS and DFS from 0 produce DIFFERENT visit orders\n");
    printf("\nUse addEdge() only. Then verify with the library calls.\n");

    return 0;
    
}
