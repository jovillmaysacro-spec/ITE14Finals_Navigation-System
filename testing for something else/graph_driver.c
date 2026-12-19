/*
 * graph_driver.c - quick test driver for graph.c / graph.h
 *
 * Build:  gcc -Wall -Wextra -g graph_driver.c graph.c heap.c -o graph_driver
 * Run:    ./graph_driver
 * Leaks:  valgrind --leak-check=full ./graph_driver
 *
 * Test map (undirected, weights in meters):
 *
 *   Gate --500-- Gym
 *     \          /
 *     150      100
 *       \      /
 *        Library
 *
 *   Far  (no connections, so it is unreachable)
 */

#include <stdio.h>
#include "graph.h"

static int passed = 0;
static int failed = 0;

static void check(const char *label, int condition)
{
    if (condition) {
        printf("  PASS: %s\n", label);
        passed++;
    } else {
        printf("  FAIL: %s\n", label);
        failed++;
    }
}

int main(void)
{
    Graph *g = createGraph(10, 0);   /* undirected, room for 10 locations */
    if (g == NULL) {
        printf("createGraph failed\n");
        return 1;
    }

    printf("== Vertices ==\n");
    int gate    = addVertex(g, "Gate");
    int library = addVertex(g, "Library");
    int gym     = addVertex(g, "Gym");
    int far     = addVertex(g, "Far");

    check("four vertices added with indexes 0..3",
          gate == 0 && library == 1 && gym == 2 && far == 3);
    check("duplicate name rejected", addVertex(g, "Gate") == -1);
    check("empty name rejected", addVertex(g, "") == -1);
    check("NULL name rejected", addVertex(g, NULL) == -1);

    printf("\n== Edges ==\n");
    check("add Gate-Gym (500)",      addEdge(g, gate, gym, 500) == 1);
    check("add Gate-Library (150)",  addEdge(g, gate, library, 150) == 1);
    check("add Library-Gym (100)",   addEdge(g, library, gym, 100) == 1);
    check("eCount is 3", g->eCount == 3);

    check("duplicate edge rejected", addEdge(g, gate, library, 5) == 0);
    check("negative weight rejected", addEdge(g, gate, far, -1) == 0);
    check("invalid vertex rejected", addEdge(g, gate, 99, 10) == 0);
    check("eCount still 3 after rejected adds", g->eCount == 3);

    check("undirected: reverse edge exists", hasEdge(g, gym, gate) == 1);
    check("no edge to Far", hasEdge(g, gate, far) == 0);

    printf("\n== BFS (fewest stops) ==\n");
    bfs(g, gate);
    check("Gate -> Gym is 1 stop", g->vertices[gym].dist == 1);
    check("Gate -> Library is 1 stop", g->vertices[library].dist == 1);
    printf("  route to Gym: ");
    printPath(g, gym);
    printf("\n");

    printf("\n== Dijkstra (shortest distance) ==\n");
    dijkstra(g, gate);
    check("Gate -> Gym is 250 m (not 500)", g->vertices[gym].dist == 250);
    check("Gate -> Library is 150 m", g->vertices[library].dist == 150);
    printf("  route to Gym: ");
    printPath(g, gym);
    printf("\n");

    printf("\n== Unreachable vertex ==\n");
    check("Far stays at INF after Dijkstra", g->vertices[far].dist == INF);
    bfs(g, gate);
    check("Far stays at INF after BFS", g->vertices[far].dist == INF);

    printf("\n== Same start and destination ==\n");
    dijkstra(g, gate);
    check("Gate -> Gate is 0", g->vertices[gate].dist == 0);

    printf("\n== Remove edge ==\n");
    removeEdge(g, gate, gym);
    check("Gate-Gym removed", hasEdge(g, gate, gym) == 0);
    check("reverse direction removed too", hasEdge(g, gym, gate) == 0);
    check("eCount is 2", g->eCount == 2);

    dijkstra(g, gate);
    check("Gate -> Gym is still 250 m via Library", g->vertices[gym].dist == 250);

    printf("\n== Graph print ==\n");
    printGraph(g);

    printf("\n== Free ==\n");
    freeGraph(&g);
    check("graph pointer is NULL after free", g == NULL);

    printf("\nResult: %d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
