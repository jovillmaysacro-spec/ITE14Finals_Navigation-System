### Program Project that uses: Search, Sort, Hash, and Algorithmic Reasoning

#### System that has searching and sorting.

### PROJECT: Campus Navigation System

#### Features:
-  Add, remove and connect locations
- Search for a location by name
- Find the route with the fewest stops (BFS)
- Find the shortest route by distance (Dijkstra)
- Rank reachable destinations by shortest estimated travel time (heap-backed Dijkstra)
- View and go back through recent searches
- Save and load the map from a text file

#### File Layout/Library Needed:
- `graph.c` / `graph.h` for the adjacency list, BFS and distance/time Dijkstra
- `heap.c` / `heap.h` for a reusable min-heap priority queue
- `avl.c` / `avl.h` to map each location name to its vertex number
- `stack.c` / `stack.h` for search history
- `fileio.c` / `fileio.h` for saving and loading
- `main.c` for the menu

#### Data Structure Core Concepts Applied:

- Searching and Sorting
- AVL Trees, Graphs, and Heaps

When adding a path, enter both its walking distance in meters and its
estimated traversal time in positive whole minutes. The time-ranking feature
uses the shortest estimated time across all reachable paths; paths created
through the legacy distance-only graph API have no time estimate and are
excluded from time-based routes.

Build the application from the repository root with:

```sh
gcc -std=c11 -Wall -Wextra main.c -o main
```

Run the focused heap and graph tests with:

```sh
gcc -std=c11 -Wall -Wextra -Werror -I. \
    tests/heap_navigation_test.c graph.c heap.c -o /tmp/heap_navigation_test
/tmp/heap_navigation_test
```

#### Needed Graph Function for the Project

- **Structs:** `EDGE`, `VERTEX`, `GRAPH`.
- **Setup:** `createGraph`, `createEdge`, `addDirectedEdge`, `addEdge`, `validVertex`.
- **Core feature:** `dijkstra`, `extractMin`, `resetTraversalState`, `printPath`.
- **Cleanup:** `freeGraph`, `freeEdges`.





 

