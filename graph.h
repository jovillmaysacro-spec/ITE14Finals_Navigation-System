#ifndef GRAPH_H
#define GRAPH_H


#define MAX_LOCATIONS 50
#define MAX_NAME_LEN  50
#define INF 1000000000



//define the struct for the graph library
typedef struct edge
{
    int   dest;        /// destination vertex index
    int   weight;      /// distance in meters
    int   estimatedTimeMinutes; /// estimated traversal time; zero means unspecified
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



/* Optional counters used only by the standalone benchmark. */
typedef struct graph_benchmark_stats
{
    unsigned long long distanceVertexScans;
    unsigned long long distanceEdgeExaminations;
    unsigned long long timeEdgeExaminations;
    unsigned long long heapPushes;
    unsigned long long heapPops;
} GraphBenchmarkStats;

void resetGraphBenchmarkStats(void);
GraphBenchmarkStats getGraphBenchmarkStats(void);


typedef struct graph
{
    Vertex vertices[MAX_LOCATIONS];
    int capacity;
    int     vCount;  /// number of vertices,
    int     eCount;    /// number of edges
    int     directed;  /// 1 = directed, 0 = undirected

}Graph;




//define the functions for the graph library
Graph *createGraph(int v, int directed);
int addVertex(Graph *g, const char *name);
int hasEdge(const Graph *g, int src, int dest);
//Edge *createEdge(int dest, int weight);
int addDirectedEdge(Graph *g, int src, int dest, int weight);
int addEdge(Graph *g, int src, int dest, int weight);
/* Estimated edge times are positive whole minutes; distance remains meters. */
int addDirectedEdgeWithTime(Graph *g, int src, int dest, int distance,
                            int estimatedTimeMinutes);
int addEdgeWithTime(Graph *g, int src, int dest, int distance,
                    int estimatedTimeMinutes);
void dijkstra(Graph *g, int src); //Shortest path thing
/* Stores shortest estimated minutes in dist and predecessors in parent. */
int dijkstraByTime(Graph *g, int src);
void bfs(Graph *g, int src);



//int extractMin(Graph *g);
//void resetTraversalState(Graph *g);
void printPath(const Graph *g, int v);
//void freeEdges(Edge *head);
void freeGraph(Graph **g);
void printGraph(const Graph *g);
void removeEdge(Graph *g, int src, int dest);













#endif
