#ifndef FLOW_NETWORK_H
#define FLOW_NETWORK_H

#include "path.h"

/* Flow result structure containing detailed statistics */
typedef struct FlowResult {
    int max_flow;              /* Maximum flow value */
    int iterations;            /* Number of iterations performed */
    double computation_time;   /* Computation time in seconds */
    int paths_found;           /* Number of augmenting paths found */
    int total_edges_processed; /* Total edges processed during computation */
} FlowResult;

/* Flow network structure */
typedef struct FlowNetwork {
    Graph* graph;              /* Underlying graph structure */
    int source;                /* Source vertex */
    int sink;                  /* Sink vertex */
    int max_flow;              /* Computed maximum flow */
    PathSearchType search_type; /* Path search algorithm type */
    int is_computed;           /* Flag indicating if max flow is computed */
} FlowNetwork;

/* Network creation and destruction */
FlowNetwork* flow_network_create(int vertices, int source, int sink);
void flow_network_destroy(FlowNetwork* network);

/* Network configuration */
FFResult flow_network_add_edge(FlowNetwork* network, int from, int to, int capacity);
FFResult flow_network_set_search_type(FlowNetwork* network, PathSearchType search_type);
FFResult flow_network_set_source_sink(FlowNetwork* network, int source, int sink);

/* Core algorithm */
FlowResult flow_network_compute_max_flow(FlowNetwork* network);
int flow_network_get_max_flow(const FlowNetwork* network);

/* Network operations */
void flow_network_reset(FlowNetwork* network);
FFResult flow_network_validate(const FlowNetwork* network);

/* Network properties */
int flow_network_get_vertex_count(const FlowNetwork* network);
int flow_network_get_edge_count(const FlowNetwork* network);
int flow_network_get_source(const FlowNetwork* network);
int flow_network_get_sink(const FlowNetwork* network);

/* Network analysis */
int flow_network_is_valid_flow(const FlowNetwork* network);
int flow_network_verify_max_flow_min_cut(const FlowNetwork* network);

/* Network utilities */
void flow_network_print(const FlowNetwork* network);
void flow_network_print_result(const FlowResult* result);
void flow_network_print_flows(const FlowNetwork* network);

/* File I/O operations */
FFResult flow_network_load_from_file(const char* filename, FlowNetwork** network);
FFResult flow_network_save_to_file(const FlowNetwork* network, const char* filename);
FFResult flow_network_save_result_to_file(const FlowResult* result, const char* filename);

/* Performance analysis */
void flow_network_print_performance_stats(const FlowResult* result);

#endif /* FLOW_NETWORK_H */