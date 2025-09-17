#include "path.h"

/* Path creation and destruction */
Path* path_create(int initial_capacity) {
    if (initial_capacity <= 0) initial_capacity = 10;

    Path* path = (Path*)safe_malloc(sizeof(Path));
    if (!path) return NULL;

    path->vertices = (int*)safe_malloc(initial_capacity * sizeof(int));
    if (!path->vertices) {
        safe_free(path);
        return NULL;
    }

    path->edges = (Edge**)safe_malloc(initial_capacity * sizeof(Edge*));
    if (!path->edges) {
        safe_free(path->vertices);
        safe_free(path);
        return NULL;
    }

    path->length = 0;
    path->capacity = initial_capacity;
    path->bottleneck = -1;  /* Not calculated yet */
    path->is_valid = 1;

    return path;
}

void path_destroy(Path* path) {
    if (!path) return;

    safe_free(path->vertices);
    safe_free(path->edges);
    safe_free(path);
}

/* Path building */
static FFResult path_resize(Path* path, int new_capacity) {
    if (!path || new_capacity <= path->capacity) return FF_SUCCESS;

    int* new_vertices = (int*)safe_malloc(new_capacity * sizeof(int));
    if (!new_vertices) return FF_ERROR_MEMORY_ALLOCATION;

    Edge** new_edges = (Edge**)safe_malloc(new_capacity * sizeof(Edge*));
    if (!new_edges) {
        safe_free(new_vertices);
        return FF_ERROR_MEMORY_ALLOCATION;
    }

    /* Copy existing data */
    for (int i = 0; i < path->length; i++) {
        new_vertices[i] = path->vertices[i];
        new_edges[i] = path->edges[i];
    }

    safe_free(path->vertices);
    safe_free(path->edges);

    path->vertices = new_vertices;
    path->edges = new_edges;
    path->capacity = new_capacity;

    return FF_SUCCESS;
}

FFResult path_add_vertex(Path* path, int vertex) {
    if (!path) return FF_ERROR_NULL_POINTER;
    if (vertex < 0) return FF_ERROR_INVALID_VERTEX;

    /* Resize if necessary */
    if (path->length >= path->capacity) {
        FFResult result = path_resize(path, path->capacity * 2);
        if (result != FF_SUCCESS) return result;
    }

    path->vertices[path->length] = vertex;
    path->length++;
    path->bottleneck = -1;  /* Invalidate cached bottleneck */

    return FF_SUCCESS;
}

FFResult path_add_edge(Path* path, Edge* edge) {
    if (!path || !edge) return FF_ERROR_NULL_POINTER;

    /* Resize if necessary */
    if (path->length >= path->capacity) {
        FFResult result = path_resize(path, path->capacity * 2);
        if (result != FF_SUCCESS) return result;
    }

    /* Add the destination vertex if this is the first edge */
    if (path->length == 0) {
        path->vertices[0] = edge->to;  /* We'll set the source separately */
    }

    path->edges[path->length] = edge;
    path->vertices[path->length + 1] = edge->to;
    path->length++;
    path->bottleneck = -1;  /* Invalidate cached bottleneck */

    return FF_SUCCESS;
}

void path_clear(Path* path) {
    if (!path) return;

    path->length = 0;
    path->bottleneck = -1;
    path->is_valid = 1;
}

/* Path properties */
int path_get_length(const Path* path) {
    return path ? path->length : 0;
}

int path_get_vertex(const Path* path, int index) {
    if (!path || index < 0 || index > path->length) return -1;
    return path->vertices[index];
}

Edge* path_get_edge(const Path* path, int index) {
    if (!path || index < 0 || index >= path->length) return NULL;
    return path->edges[index];
}

int path_is_empty(const Path* path) {
    return !path || path->length == 0;
}

/* Augmenting path finding */
Path* path_find_augmenting(const Graph* graph, int source, int sink, PathSearchType search_type) {
    switch (search_type) {
        case PATH_SEARCH_BFS:
        case PATH_SEARCH_SHORTEST:
            return path_find_bfs(graph, source, sink);
        case PATH_SEARCH_DFS:
            return path_find_dfs(graph, source, sink);
        default:
            return path_find_bfs(graph, source, sink);
    }
}

Path* path_find_bfs(const Graph* graph, int source, int sink) {
    if (!graph || source < 0 || source >= graph->vertices ||
        sink < 0 || sink >= graph->vertices) {
        return NULL;
    }

    int* parent = (int*)safe_calloc(graph->vertices, sizeof(int));
    Edge** parent_edge = (Edge**)safe_calloc(graph->vertices, sizeof(Edge*));
    int* visited = (int*)safe_calloc(graph->vertices, sizeof(int));

    if (!parent || !parent_edge || !visited) {
        safe_free(parent);
        safe_free(parent_edge);
        safe_free(visited);
        return NULL;
    }

    Queue* queue = queue_create();
    if (!queue) {
        safe_free(parent);
        safe_free(parent_edge);
        safe_free(visited);
        return NULL;
    }

    /* Initialize BFS */
    queue_enqueue(queue, source);
    visited[source] = 1;
    parent[source] = -1;

    int found = 0;
    while (!queue_is_empty(queue) && !found) {
        int current = queue_dequeue(queue);

        Edge* edge = graph->adj_list[current];
        while (edge && !found) {
            int next = edge->to;
            int residual_capacity = edge_get_residual_capacity(edge);

            if (!visited[next] && residual_capacity > 0) {
                visited[next] = 1;
                parent[next] = current;
                parent_edge[next] = edge;
                queue_enqueue(queue, next);

                if (next == sink) {
                    found = 1;
                }
            }
            edge = edge->next;
        }
    }

    Path* path = NULL;
    if (found) {
        /* Reconstruct path */
        path = path_create(graph->vertices);
        if (path) {
            /* Count path length */
            int path_length = 0;
            int current = sink;
            while (current != source) {
                path_length++;
                current = parent[current];
            }

            /* Build path from sink to source, then reverse */
            int* temp_vertices = (int*)safe_malloc((path_length + 1) * sizeof(int));
            Edge** temp_edges = (Edge**)safe_malloc(path_length * sizeof(Edge*));

            if (temp_vertices && temp_edges) {
                current = sink;
                int i = path_length;
                temp_vertices[i] = current;

                while (current != source) {
                    i--;
                    temp_edges[i] = parent_edge[current];
                    current = parent[current];
                    temp_vertices[i] = current;
                }

                /* Copy to path structure */
                for (i = 0; i <= path_length; i++) {
                    path->vertices[i] = temp_vertices[i];
                }
                for (i = 0; i < path_length; i++) {
                    path->edges[i] = temp_edges[i];
                }
                path->length = path_length;
            }

            safe_free(temp_vertices);
            safe_free(temp_edges);
        }
    }

    /* Cleanup */
    safe_free(parent);
    safe_free(parent_edge);
    safe_free(visited);
    queue_destroy(queue);

    return path;
}

static int dfs_helper(const Graph* graph, int current, int sink, int* visited,
                     int* path_vertices, Edge** path_edges, int* path_length) {
    if (current == sink) {
        return 1;  /* Found path to sink */
    }

    visited[current] = 1;

    Edge* edge = graph->adj_list[current];
    while (edge) {
        int next = edge->to;
        int residual_capacity = edge_get_residual_capacity(edge);

        if (!visited[next] && residual_capacity > 0) {
            path_vertices[*path_length + 1] = next;
            path_edges[*path_length] = edge;
            (*path_length)++;

            if (dfs_helper(graph, next, sink, visited, path_vertices, path_edges, path_length)) {
                return 1;  /* Found path */
            }

            /* Backtrack */
            (*path_length)--;
        }
        edge = edge->next;
    }

    return 0;  /* No path found */
}

Path* path_find_dfs(const Graph* graph, int source, int sink) {
    if (!graph || source < 0 || source >= graph->vertices ||
        sink < 0 || sink >= graph->vertices) {
        return NULL;
    }

    int* visited = (int*)safe_calloc(graph->vertices, sizeof(int));
    int* path_vertices = (int*)safe_malloc(graph->vertices * sizeof(int));
    Edge** path_edges = (Edge**)safe_malloc(graph->vertices * sizeof(Edge*));

    if (!visited || !path_vertices || !path_edges) {
        safe_free(visited);
        safe_free(path_vertices);
        safe_free(path_edges);
        return NULL;
    }

    path_vertices[0] = source;
    int path_length = 0;

    int found = dfs_helper(graph, source, sink, visited, path_vertices, path_edges, &path_length);

    Path* path = NULL;
    if (found) {
        path = path_create(path_length + 1);
        if (path) {
            for (int i = 0; i <= path_length; i++) {
                path->vertices[i] = path_vertices[i];
            }
            for (int i = 0; i < path_length; i++) {
                path->edges[i] = path_edges[i];
            }
            path->length = path_length;
        }
    }

    safe_free(visited);
    safe_free(path_vertices);
    safe_free(path_edges);

    return path;
}

/* Path operations */
int path_calculate_bottleneck(const Path* path) {
    if (!path || path->length == 0) return 0;

    /* Return cached value if available */
    if (path->bottleneck >= 0) {
        return path->bottleneck;
    }

    int bottleneck = INT_MAX;
    for (int i = 0; i < path->length; i++) {
        Edge* edge = path->edges[i];
        if (edge) {
            int residual = edge_get_residual_capacity(edge);
            if (residual < bottleneck) {
                bottleneck = residual;
            }
        }
    }

    /* Cache the result */
    ((Path*)path)->bottleneck = (bottleneck == INT_MAX) ? 0 : bottleneck;
    return ((Path*)path)->bottleneck;
}

FFResult path_apply_flow(const Path* path, int flow_value) {
    if (!path) return FF_ERROR_NULL_POINTER;
    if (flow_value <= 0) return FF_ERROR_INVALID_CAPACITY;

    for (int i = 0; i < path->length; i++) {
        Edge* edge = path->edges[i];
        if (!edge || !edge->reverse) return FF_ERROR_NULL_POINTER;

        /* Check if flow can be applied */
        if (edge_get_residual_capacity(edge) < flow_value) {
            return FF_ERROR_INVALID_CAPACITY;
        }

        /* Apply flow to forward edge */
        edge->flow += flow_value;

        /* Apply flow to reverse edge (increase reverse capacity) */
        edge->reverse->flow -= flow_value;
    }

    return FF_SUCCESS;
}

void path_print(const Path* path) {
    if (!path) {
        printf("Path is NULL\n");
        return;
    }

    if (path->length == 0) {
        printf("Empty path\n");
        return;
    }

    printf("Path (length %d): ", path->length);
    for (int i = 0; i <= path->length; i++) {
        printf("%d", path->vertices[i]);
        if (i < path->length) {
            Edge* edge = path->edges[i];
            printf(" --(%d/%d)--> ", edge ? edge->flow : 0, edge ? edge->capacity : 0);
        }
    }
    printf(" [bottleneck: %d]\n", path_calculate_bottleneck(path));
}

/* Path validation */
int path_is_valid_augmenting(const Path* path, const Graph* graph) {
    if (!path || !graph || path->length == 0) return 0;

    /* Check if all edges have positive residual capacity */
    for (int i = 0; i < path->length; i++) {
        Edge* edge = path->edges[i];
        if (!edge || edge_get_residual_capacity(edge) <= 0) {
            return 0;
        }
    }

    /* Check path connectivity */
    for (int i = 0; i < path->length; i++) {
        Edge* edge = path->edges[i];
        if (!edge || path->vertices[i + 1] != edge->to) {
            return 0;
        }
    }

    return 1;
}

FFResult path_validate(const Path* path) {
    if (!path) return FF_ERROR_NULL_POINTER;

    if (path->length < 0 || path->capacity <= 0) {
        return FF_ERROR_INVALID_VERTEX;
    }

    if (path->length > 0) {
        if (!path->vertices || !path->edges) {
            return FF_ERROR_NULL_POINTER;
        }
    }

    return FF_SUCCESS;
}

/* Path utilities */
Path* path_copy(const Path* path) {
    if (!path) return NULL;

    Path* new_path = path_create(path->capacity);
    if (!new_path) return NULL;

    for (int i = 0; i <= path->length; i++) {
        new_path->vertices[i] = path->vertices[i];
    }

    for (int i = 0; i < path->length; i++) {
        new_path->edges[i] = path->edges[i];
    }

    new_path->length = path->length;
    new_path->bottleneck = path->bottleneck;
    new_path->is_valid = path->is_valid;

    return new_path;
}

int path_contains_vertex(const Path* path, int vertex) {
    if (!path) return 0;

    for (int i = 0; i <= path->length; i++) {
        if (path->vertices[i] == vertex) {
            return 1;
        }
    }

    return 0;
}