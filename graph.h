#ifndef GRAPH_H
#define GRAPH_H


#define MAX_LOCATIONS 50
#define MAX_NAME_LEN  50
#define INF 1000000000



//define the struct for the graph library
typedef struct edge 
{
    int   dest;        /// destination vertex index
    int   weight;      /// edge weight
    struct edge *next; /// next edge in this vertex's list  

}Edge;

typedef struct vertex
{
    char locationName[MAX_NAME_LEN];/// location name 
    int  visited;        /// 1 - visited, 0 - unvisited
    int  dist;         /// BFS distance or Dijkstra tentative distance
    int  parent;       /// index of the predecessor vertex, or -1
    Edge *head;        /// head of this vertex's adjacency list

}Vertex;


typedef struct graph
{
    Vertex vertices[MAX_LOCATIONS]; //set 0
    int capacity;
    int     vCount;  /// number of vertices, set 0
    int     eCount;    /// number of edges
    int     directed;  /// 1 = directed, 0 = undirected

}Graph;




//define the functions for the graph library
Graph *createGraph(int v, int directed); //change int data type  into char type for building names
int addVertex(Graph *g, const char *name);
int hasEdge(const Graph *g, int src, int dest);
//Edge *createEdge(int dest, int weight);
void addDirectedEdge(Graph *g, int src, int dest, int weight);
void addEdge(Graph *g, int src, int dest, int weight);
void dijkstra(Graph *g, int src); //Shortest path thing
void bfs(Graph *g, int src);



//int extractMin(Graph *g);
//void resetTraversalState(GRAPH *g);
void printPath(Graph *g, int v);
//void freeEdges(Edge *head);
void freeGraph(Graph **g);
void printGraph(Graph *g);
void removeEdge(Graph *g, int src, int dest);













#endif






