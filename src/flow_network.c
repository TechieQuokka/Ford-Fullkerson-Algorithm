#include "flow_network.h"

/* Network creation and destruction */
FlowNetwork* flow_network_create(int vertices, int source, int sink) {
    if (vertices <= 0 || source < 0 || source >= vertices ||
        sink < 0 || sink >= vertices || source == sink) {
        return NULL;
    }

    FlowNetwork* network = (FlowNetwork*)safe_malloc(sizeof(FlowNetwork));
    if (!network) return NULL;

    network->graph = graph_create(vertices);
    if (!network->graph) {
        safe_free(network);
        return NULL;
    }

    network->source = source;
    network->sink = sink;
    network->max_flow = 0;
    network->search_type = PATH_SEARCH_BFS;  /* Default to BFS (Edmonds-Karp) */
    network->is_computed = 0;

    return network;
}

void flow_network_destroy(FlowNetwork* network) {
    if (!network) return;

    graph_destroy(network->graph);
    safe_free(network);
}

/* Network configuration */
FFResult flow_network_add_edge(FlowNetwork* network, int from, int to, int capacity) {
    if (!network) return FF_ERROR_NULL_POINTER;

    network->is_computed = 0;  /* Invalidate previous computation */
    return graph_add_edge(network->graph, from, to, capacity);
}

FFResult flow_network_set_search_type(FlowNetwork* network, PathSearchType search_type) {
    if (!network) return FF_ERROR_NULL_POINTER;

    network->search_type = search_type;
    network->is_computed = 0;  /* Invalidate previous computation */
    return FF_SUCCESS;
}

FFResult flow_network_set_source_sink(FlowNetwork* network, int source, int sink) {
    if (!network) return FF_ERROR_NULL_POINTER;
    if (source < 0 || source >= network->graph->vertices) return FF_ERROR_INVALID_VERTEX;
    if (sink < 0 || sink >= network->graph->vertices) return FF_ERROR_INVALID_VERTEX;
    if (source == sink) return FF_ERROR_INVALID_VERTEX;

    network->source = source;
    network->sink = sink;
    network->is_computed = 0;  /* Invalidate previous computation */
    return FF_SUCCESS;
}

/* Core Ford-Fulkerson algorithm implementation */
FlowResult flow_network_compute_max_flow(FlowNetwork* network) {
    FlowResult result = {0, 0, 0.0, 0, 0};

    if (!network || !network->graph) {
        return result;
    }

    /* Validate network */
    if (flow_network_validate(network) != FF_SUCCESS) {
        return result;
    }

    double start_time = get_current_time();

    /* Reset all flows to 0 */
    graph_reset_flows(network->graph);

    Path* augmenting_path;
    while ((augmenting_path = path_find_augmenting(
        network->graph, network->source, network->sink, network->search_type)) != NULL) {

        /* Calculate bottleneck capacity */
        int bottleneck = path_calculate_bottleneck(augmenting_path);

        if (bottleneck <= 0) {
            path_destroy(augmenting_path);
            break;  /* No more flow can be pushed */
        }

        /* Apply flow along the path */
        FFResult apply_result = path_apply_flow(augmenting_path, bottleneck);
        if (apply_result != FF_SUCCESS) {
            path_destroy(augmenting_path);
            break;
        }

        /* Update statistics */
        result.max_flow += bottleneck;
        result.iterations++;
        result.paths_found++;
        result.total_edges_processed += path_get_length(augmenting_path);

        path_destroy(augmenting_path);

        /* Safety check to prevent infinite loops */
        if (result.iterations > 1000000) {
            printf("Warning: Maximum iterations reached. Breaking to prevent infinite loop.\n");
            break;
        }
    }

    result.computation_time = get_current_time() - start_time;

    /* Update network state */
    network->max_flow = result.max_flow;
    network->is_computed = 1;

    return result;
}

int flow_network_get_max_flow(const FlowNetwork* network) {
    if (!network) return -1;
    return network->max_flow;
}

/* Network operations */
void flow_network_reset(FlowNetwork* network) {
    if (!network) return;

    graph_reset_flows(network->graph);
    network->max_flow = 0;
    network->is_computed = 0;
}

FFResult flow_network_validate(const FlowNetwork* network) {
    if (!network) return FF_ERROR_NULL_POINTER;
    if (!network->graph) return FF_ERROR_NULL_POINTER;

    /* Validate source and sink */
    if (network->source < 0 || network->source >= network->graph->vertices) {
        return FF_ERROR_INVALID_VERTEX;
    }
    if (network->sink < 0 || network->sink >= network->graph->vertices) {
        return FF_ERROR_INVALID_VERTEX;
    }
    if (network->source == network->sink) {
        return FF_ERROR_INVALID_VERTEX;
    }

    /* Validate graph */
    return graph_validate(network->graph);
}

/* Network properties */
int flow_network_get_vertex_count(const FlowNetwork* network) {
    return network ? graph_get_vertex_count(network->graph) : 0;
}

int flow_network_get_edge_count(const FlowNetwork* network) {
    return network ? graph_get_edge_count(network->graph) : 0;
}

int flow_network_get_source(const FlowNetwork* network) {
    return network ? network->source : -1;
}

int flow_network_get_sink(const FlowNetwork* network) {
    return network ? network->sink : -1;
}

/* Network analysis */
int flow_network_is_valid_flow(const FlowNetwork* network) {
    if (!network || !network->graph) return 0;

    /* Check flow conservation for all vertices except source and sink */
    for (int v = 0; v < network->graph->vertices; v++) {
        if (v == network->source || v == network->sink) continue;

        int flow_in = 0, flow_out = 0;

        /* Calculate flow in */
        for (int u = 0; u < network->graph->vertices; u++) {
            Edge* edge = graph_get_edge(network->graph, u, v);
            if (edge) {
                flow_in += edge->flow;
            }
        }

        /* Calculate flow out */
        Edge* edge = network->graph->adj_list[v];
        while (edge) {
            if (edge->capacity > 0) {  /* Only count forward edges */
                flow_out += edge->flow;
            }
            edge = edge->next;
        }

        /* Flow conservation check */
        if (flow_in != flow_out) {
            return 0;
        }
    }

    return 1;
}

int flow_network_verify_max_flow_min_cut(const FlowNetwork* network) {
    if (!network || !network->is_computed) return 0;

    /* Simple verification: check if there's any augmenting path */
    Path* path = path_find_augmenting(network->graph, network->source, network->sink,
                                     network->search_type);
    if (path) {
        path_destroy(path);
        return 0;  /* Found augmenting path, so not maximum flow */
    }

    return 1;  /* No augmenting path found, maximum flow verified */
}

/* Network utilities */
void flow_network_print(const FlowNetwork* network) {
    if (!network) {
        printf("FlowNetwork is NULL\n");
        return;
    }

    printf("=== Flow Network ===\n");
    printf("Vertices: %d\n", flow_network_get_vertex_count(network));
    printf("Edges: %d\n", flow_network_get_edge_count(network));
    printf("Source: %d\n", network->source);
    printf("Sink: %d\n", network->sink);
    printf("Search Type: %s\n",
           network->search_type == PATH_SEARCH_BFS ? "BFS" :
           network->search_type == PATH_SEARCH_DFS ? "DFS" : "Shortest");
    printf("Max Flow: %d %s\n", network->max_flow,
           network->is_computed ? "(computed)" : "(not computed)");
    printf("\n");

    graph_print(network->graph);
}

void flow_network_print_result(const FlowResult* result) {
    if (!result) {
        printf("FlowResult is NULL\n");
        return;
    }

    printf("=== Flow Computation Result ===\n");
    printf("Maximum Flow: %d\n", result->max_flow);
    printf("Iterations: %d\n", result->iterations);
    printf("Computation Time: %.6f seconds\n", result->computation_time);
    printf("Paths Found: %d\n", result->paths_found);
    printf("Total Edges Processed: %d\n", result->total_edges_processed);
    if (result->iterations > 0) {
        printf("Average Edges per Iteration: %.2f\n",
               (double)result->total_edges_processed / result->iterations);
    }
    printf("\n");
}

void flow_network_print_flows(const FlowNetwork* network) {
    if (!network) {
        printf("FlowNetwork is NULL\n");
        return;
    }

    printf("=== Current Flow State ===\n");
    graph_print_flows(network->graph);
    printf("\n");
}

/* File I/O operations */
FFResult flow_network_load_from_file(const char* filename, FlowNetwork** network) {
    if (!filename || !network) return FF_ERROR_NULL_POINTER;

    FILE* file = fopen(filename, "r");
    if (!file) return FF_ERROR_FILE_IO;

    int vertices, edges, source, sink;
    if (fscanf(file, "%d %d %d %d", &vertices, &edges, &source, &sink) != 4) {
        fclose(file);
        return FF_ERROR_FILE_IO;
    }

    *network = flow_network_create(vertices, source, sink);
    if (!*network) {
        fclose(file);
        return FF_ERROR_MEMORY_ALLOCATION;
    }

    for (int i = 0; i < edges; i++) {
        int from, to, capacity;
        if (fscanf(file, "%d %d %d", &from, &to, &capacity) != 3) {
            flow_network_destroy(*network);
            *network = NULL;
            fclose(file);
            return FF_ERROR_FILE_IO;
        }

        FFResult result = flow_network_add_edge(*network, from, to, capacity);
        if (result != FF_SUCCESS) {
            flow_network_destroy(*network);
            *network = NULL;
            fclose(file);
            return result;
        }
    }

    fclose(file);
    return FF_SUCCESS;
}

FFResult flow_network_save_to_file(const FlowNetwork* network, const char* filename) {
    if (!network || !filename) return FF_ERROR_NULL_POINTER;

    FILE* file = fopen(filename, "w");
    if (!file) return FF_ERROR_FILE_IO;

    fprintf(file, "%d %d %d %d\n",
            flow_network_get_vertex_count(network),
            flow_network_get_edge_count(network),
            network->source, network->sink);

    /* Write edges */
    for (int i = 0; i < network->graph->vertices; i++) {
        Edge* edge = network->graph->adj_list[i];
        while (edge) {
            if (edge->capacity > 0) {  /* Only write forward edges */
                fprintf(file, "%d %d %d\n", i, edge->to, edge->capacity);
            }
            edge = edge->next;
        }
    }

    fclose(file);
    return FF_SUCCESS;
}

FFResult flow_network_save_result_to_file(const FlowResult* result, const char* filename) {
    if (!result || !filename) return FF_ERROR_NULL_POINTER;

    FILE* file = fopen(filename, "w");
    if (!file) return FF_ERROR_FILE_IO;

    fprintf(file, "Maximum Flow: %d\n", result->max_flow);
    fprintf(file, "Iterations: %d\n", result->iterations);
    fprintf(file, "Computation Time: %.6f seconds\n", result->computation_time);
    fprintf(file, "Paths Found: %d\n", result->paths_found);
    fprintf(file, "Total Edges Processed: %d\n", result->total_edges_processed);

    fclose(file);
    return FF_SUCCESS;
}

/* Performance analysis */
void flow_network_print_performance_stats(const FlowResult* result) {
    if (!result) {
        printf("FlowResult is NULL\n");
        return;
    }

    printf("=== Performance Statistics ===\n");
    printf("Total Runtime: %.6f seconds\n", result->computation_time);
    printf("Iterations: %d\n", result->iterations);

    if (result->computation_time > 0) {
        printf("Iterations per second: %.2f\n", result->iterations / result->computation_time);
    }

    if (result->iterations > 0) {
        printf("Average time per iteration: %.6f seconds\n",
               result->computation_time / result->iterations);
        printf("Average edges per iteration: %.2f\n",
               (double)result->total_edges_processed / result->iterations);
    }

    printf("Total edge traversals: %d\n", result->total_edges_processed);
    printf("\n");
}