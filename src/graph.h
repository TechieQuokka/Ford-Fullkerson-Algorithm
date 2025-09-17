#ifndef GRAPH_H
#define GRAPH_H

#include "utils.h"

/* Forward declaration */
struct Edge;

/* Edge structure for adjacency list representation */
typedef struct Edge {
    int to;                    /* Destination vertex */
    int capacity;              /* Edge capacity */
    int flow;                  /* Current flow */
    struct Edge* next;         /* Next edge in adjacency list */
    struct Edge* reverse;      /* Pointer to reverse edge */
} Edge;

/* Graph structure using adjacency list */
typedef struct Graph {
    int vertices;              /* Number of vertices */
    Edge** adj_list;           /* Array of adjacency lists */
    int* vertex_labels;        /* Optional vertex labels */
    int edge_count;            /* Total number of edges */
} Graph;

/* Graph creation and destruction */
Graph* graph_create(int vertices);
void graph_destroy(Graph* graph);

/* Edge operations */
FFResult graph_add_edge(Graph* graph, int from, int to, int capacity);
Edge* graph_get_edge(const Graph* graph, int from, int to);
FFResult graph_remove_edge(Graph* graph, int from, int to);

/* Graph properties */
int graph_get_vertex_count(const Graph* graph);
int graph_get_edge_count(const Graph* graph);
int graph_has_edge(const Graph* graph, int from, int to);

/* Graph utilities */
void graph_print(const Graph* graph);
void graph_reset_flows(Graph* graph);
FFResult graph_validate(const Graph* graph);

/* Edge utilities */
Edge* edge_create(int to, int capacity);
void edge_destroy(Edge* edge);
int edge_get_residual_capacity(const Edge* edge);

/* Graph analysis */
int graph_is_connected(const Graph* graph, int source, int sink);
void graph_print_flows(const Graph* graph);

#endif /* GRAPH_H */