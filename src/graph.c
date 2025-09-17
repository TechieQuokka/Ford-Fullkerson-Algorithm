#include "graph.h"

/* Graph creation and destruction */
Graph* graph_create(int vertices) {
    if (vertices <= 0) return NULL;

    Graph* graph = (Graph*)safe_malloc(sizeof(Graph));
    if (!graph) return NULL;

    graph->vertices = vertices;
    graph->edge_count = 0;

    /* Allocate adjacency list array */
    graph->adj_list = (Edge**)safe_calloc(vertices, sizeof(Edge*));
    if (!graph->adj_list) {
        safe_free(graph);
        return NULL;
    }

    /* Allocate vertex labels (optional) */
    graph->vertex_labels = (int*)safe_calloc(vertices, sizeof(int));
    if (!graph->vertex_labels) {
        safe_free(graph->adj_list);
        safe_free(graph);
        return NULL;
    }

    /* Initialize vertex labels */
    for (int i = 0; i < vertices; i++) {
        graph->vertex_labels[i] = i;
    }

    return graph;
}

void graph_destroy(Graph* graph) {
    if (!graph) return;

    /* Free all edges in adjacency lists */
    for (int i = 0; i < graph->vertices; i++) {
        Edge* current = graph->adj_list[i];
        while (current) {
            Edge* next = current->next;
            safe_free(current);
            current = next;
        }
    }

    safe_free(graph->adj_list);
    safe_free(graph->vertex_labels);
    safe_free(graph);
}

/* Edge operations */
FFResult graph_add_edge(Graph* graph, int from, int to, int capacity) {
    if (!graph) return FF_ERROR_NULL_POINTER;
    if (from < 0 || from >= graph->vertices) return FF_ERROR_INVALID_VERTEX;
    if (to < 0 || to >= graph->vertices) return FF_ERROR_INVALID_VERTEX;
    if (capacity < 0) return FF_ERROR_INVALID_CAPACITY;

    /* Check if edge already exists */
    if (graph_has_edge(graph, from, to)) {
        /* Update capacity if edge exists */
        Edge* edge = graph_get_edge(graph, from, to);
        if (edge) {
            edge->capacity = capacity;
            return FF_SUCCESS;
        }
    }

    /* Create forward edge */
    Edge* forward_edge = edge_create(to, capacity);
    if (!forward_edge) return FF_ERROR_MEMORY_ALLOCATION;

    /* Create reverse edge with 0 capacity */
    Edge* reverse_edge = edge_create(from, 0);
    if (!reverse_edge) {
        safe_free(forward_edge);
        return FF_ERROR_MEMORY_ALLOCATION;
    }

    /* Link forward and reverse edges */
    forward_edge->reverse = reverse_edge;
    reverse_edge->reverse = forward_edge;

    /* Add forward edge to adjacency list */
    forward_edge->next = graph->adj_list[from];
    graph->adj_list[from] = forward_edge;

    /* Add reverse edge to adjacency list */
    reverse_edge->next = graph->adj_list[to];
    graph->adj_list[to] = reverse_edge;

    graph->edge_count++;
    return FF_SUCCESS;
}

Edge* graph_get_edge(const Graph* graph, int from, int to) {
    if (!graph) return NULL;
    if (from < 0 || from >= graph->vertices) return NULL;
    if (to < 0 || to >= graph->vertices) return NULL;

    Edge* current = graph->adj_list[from];
    while (current) {
        if (current->to == to) {
            return current;
        }
        current = current->next;
    }

    return NULL;
}

FFResult graph_remove_edge(Graph* graph, int from, int to) {
    if (!graph) return FF_ERROR_NULL_POINTER;
    if (from < 0 || from >= graph->vertices) return FF_ERROR_INVALID_VERTEX;
    if (to < 0 || to >= graph->vertices) return FF_ERROR_INVALID_VERTEX;

    /* Remove forward edge */
    Edge** current = &graph->adj_list[from];
    while (*current) {
        if ((*current)->to == to) {
            Edge* to_remove = *current;
            *current = (*current)->next;

            /* Remove reverse edge */
            Edge** reverse_current = &graph->adj_list[to];
            while (*reverse_current) {
                if ((*reverse_current)->to == from) {
                    Edge* reverse_to_remove = *reverse_current;
                    *reverse_current = (*reverse_current)->next;
                    safe_free(reverse_to_remove);
                    break;
                }
                reverse_current = &(*reverse_current)->next;
            }

            safe_free(to_remove);
            graph->edge_count--;
            return FF_SUCCESS;
        }
        current = &(*current)->next;
    }

    return FF_ERROR_INVALID_VERTEX;
}

/* Graph properties */
int graph_get_vertex_count(const Graph* graph) {
    return graph ? graph->vertices : 0;
}

int graph_get_edge_count(const Graph* graph) {
    return graph ? graph->edge_count : 0;
}

int graph_has_edge(const Graph* graph, int from, int to) {
    return graph_get_edge(graph, from, to) != NULL;
}

/* Graph utilities */
void graph_print(const Graph* graph) {
    if (!graph) {
        printf("Graph is NULL\n");
        return;
    }

    printf("Graph with %d vertices and %d edges:\n", graph->vertices, graph->edge_count);

    for (int i = 0; i < graph->vertices; i++) {
        printf("Vertex %d: ", i);
        Edge* current = graph->adj_list[i];

        if (!current) {
            printf("(no edges)");
        }

        while (current) {
            if (current->capacity > 0) {  /* Only print forward edges */
                printf("-> %d (cap:%d, flow:%d) ",
                       current->to, current->capacity, current->flow);
            }
            current = current->next;
        }
        printf("\n");
    }
}

void graph_reset_flows(Graph* graph) {
    if (!graph) return;

    for (int i = 0; i < graph->vertices; i++) {
        Edge* current = graph->adj_list[i];
        while (current) {
            current->flow = 0;
            current = current->next;
        }
    }
}

FFResult graph_validate(const Graph* graph) {
    if (!graph) return FF_ERROR_NULL_POINTER;
    if (graph->vertices <= 0) return FF_ERROR_INVALID_VERTEX;
    if (!graph->adj_list) return FF_ERROR_NULL_POINTER;

    /* Check flow conservation and capacity constraints */
    for (int i = 0; i < graph->vertices; i++) {
        Edge* current = graph->adj_list[i];
        while (current) {
            /* Check capacity constraint */
            if (current->flow > current->capacity || current->flow < 0) {
                return FF_ERROR_INVALID_CAPACITY;
            }
            current = current->next;
        }
    }

    return FF_SUCCESS;
}

/* Edge utilities */
Edge* edge_create(int to, int capacity) {
    Edge* edge = (Edge*)safe_malloc(sizeof(Edge));
    if (!edge) return NULL;

    edge->to = to;
    edge->capacity = capacity;
    edge->flow = 0;
    edge->next = NULL;
    edge->reverse = NULL;

    return edge;
}

void edge_destroy(Edge* edge) {
    safe_free(edge);
}

int edge_get_residual_capacity(const Edge* edge) {
    return edge ? (edge->capacity - edge->flow) : 0;
}

/* Graph analysis */
int graph_is_connected(const Graph* graph, int source, int sink) {
    if (!graph || source < 0 || source >= graph->vertices ||
        sink < 0 || sink >= graph->vertices) {
        return 0;
    }

    /* Simple BFS to check connectivity */
    int* visited = (int*)safe_calloc(graph->vertices, sizeof(int));
    if (!visited) return 0;

    Queue* queue = queue_create();
    if (!queue) {
        safe_free(visited);
        return 0;
    }

    queue_enqueue(queue, source);
    visited[source] = 1;

    while (!queue_is_empty(queue)) {
        int current = queue_dequeue(queue);

        if (current == sink) {
            queue_destroy(queue);
            safe_free(visited);
            return 1;  /* Connected */
        }

        Edge* edge = graph->adj_list[current];
        while (edge) {
            if (!visited[edge->to] && edge_get_residual_capacity(edge) > 0) {
                visited[edge->to] = 1;
                queue_enqueue(queue, edge->to);
            }
            edge = edge->next;
        }
    }

    queue_destroy(queue);
    safe_free(visited);
    return 0;  /* Not connected */
}

void graph_print_flows(const Graph* graph) {
    if (!graph) {
        printf("Graph is NULL\n");
        return;
    }

    printf("Flow information:\n");

    for (int i = 0; i < graph->vertices; i++) {
        Edge* current = graph->adj_list[i];
        while (current) {
            if (current->capacity > 0 && current->flow > 0) {  /* Only print forward edges with flow */
                printf("Edge %d -> %d: flow = %d/%d\n",
                       i, current->to, current->flow, current->capacity);
            }
            current = current->next;
        }
    }
}