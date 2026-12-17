### Program Project that uses: Search, Sort, Hash, and Algorithmic Reasoning

#### System that has searching and sorting.

### PROJECT: Campus Navigation System

#### Features:
-  Add, remove and connect locations
- Search for a location by name
- Find the route with the fewest stops (BFS)
- Find the shortest route by distance (Dijkstra)
- View and go back through recent searches
- Save and load the map from a text file

#### File Layout/Library Needed:
- `graph.c` / `graph.h` for the adjacency list, BFS and Dijkstra
- `avl.c` / `avl.h` to map each location name to its vertex number
- `stack.c` / `stack.h` for search history
- `fileio.c` / `fileio.h` for saving and loading
- `main.c` for the menu

#### Data Structure Core Concepts Applied:

- Searching and Sorting
- AVL Trees and Graphs

#### Needed Graph Function for the Project

- **Structs:** `EDGE`, `VERTEX`, `GRAPH`.
- **Setup:** `createGraph`, `createEdge`, `addDirectedEdge`, `addEdge`, `validVertex`.
- **Core feature:** `dijkstra`, `extractMin`, `resetTraversalState`, `printPath`.
- **Cleanup:** `freeGraph`, `freeEdges`.





 

