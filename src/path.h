#ifndef PATH_H
#define PATH_H

#include "graph.h"

/* Path search types */
typedef enum {
    PATH_SEARCH_BFS,           /* Breadth-First Search (Edmonds-Karp) */
    PATH_SEARCH_DFS,           /* Depth-First Search */
    PATH_SEARCH_SHORTEST       /* Shortest path first */
} PathSearchType;

/* Path structure to store augmenting paths */
typedef struct Path {
    int* vertices;             /* Array of vertices in the path */
    Edge** edges;              /* Array of edges in the path */
    int length;                /* Number of edges in the path */
    int capacity;              /* Current array capacity */
    int bottleneck;            /* Bottleneck capacity (cached) */
    int is_valid;              /* Path validity flag */
} Path;

/* Path creation and destruction */
Path* path_create(int initial_capacity);
void path_destroy(Path* path);

/* Path building */
FFResult path_add_vertex(Path* path, int vertex);
FFResult path_add_edge(Path* path, Edge* edge);
void path_clear(Path* path);

/* Path properties */
int path_get_length(const Path* path);
int path_get_vertex(const Path* path, int index);
Edge* path_get_edge(const Path* path, int index);
int path_is_empty(const Path* path);

/* Augmenting path finding */
Path* path_find_augmenting(const Graph* graph, int source, int sink, PathSearchType search_type);
Path* path_find_bfs(const Graph* graph, int source, int sink);
Path* path_find_dfs(const Graph* graph, int source, int sink);

/* Path operations */
int path_calculate_bottleneck(const Path* path);
FFResult path_apply_flow(const Path* path, int flow_value);
void path_print(const Path* path);

/* Path validation */
int path_is_valid_augmenting(const Path* path, const Graph* graph);
FFResult path_validate(const Path* path);

/* Path utilities */
Path* path_copy(const Path* path);
int path_contains_vertex(const Path* path, int vertex);

#endif /* PATH_H */