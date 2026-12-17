#ifndef graph
#define graph

//define the struct for the graph library
typedef struct edge{} Edge;
typedef struct vertex{} Vertex;
typedef struct Graph{} GRAPH;


//define the functions for the graph library
GRAPH *createGraph(int v, int directed); //change int data type  into char type for building names
Edge *createEdge(int dest, int weight);
void addDirectedEdge(GRAPH *g, int src, int dest, int weight);
void addEdge(GRAPH *g, int src, int dest, int weight);
void dijikstra(GRAPH *g, int src); //Shortest path thing
int extractMin(GRAPH *g);
void resetTraversalState(GRAPH *g);
void printPath(GRAPH *g, int v);
void freeEdges(Edge *head);
void freeGraph(GRAPH **g);
void printGraph(GRAPH *g);







#endif






