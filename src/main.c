#include "flow_network.h"

/* Function prototypes */
void print_usage(const char* program_name);
void demo_simple_network(void);
void demo_complex_network(void);
void interactive_mode(void);
void file_mode(const char* filename);
void benchmark_mode(void);

/* Main function */
int main(int argc, char* argv[]) {
    printf("=== Ford-Fulkerson Algorithm Implementation ===\n");
    printf("A modularized C implementation for maximum flow problems\n\n");

    if (argc == 1) {
        /* No arguments - run demo */
        printf("Running demonstration mode...\n\n");
        demo_simple_network();
        demo_complex_network();
        return 0;
    }

    /* Parse command line arguments */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            print_usage(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "--interactive") == 0 || strcmp(argv[i], "-i") == 0) {
            interactive_mode();
            return 0;
        } else if (strcmp(argv[i], "--file") == 0 || strcmp(argv[i], "-f") == 0) {
            if (i + 1 < argc) {
                file_mode(argv[i + 1]);
                return 0;
            } else {
                printf("Error: --file option requires a filename\n");
                print_usage(argv[0]);
                return 1;
            }
        } else if (strcmp(argv[i], "--benchmark") == 0 || strcmp(argv[i], "-b") == 0) {
            benchmark_mode();
            return 0;
        } else if (strcmp(argv[i], "--demo") == 0 || strcmp(argv[i], "-d") == 0) {
            demo_simple_network();
            demo_complex_network();
            return 0;
        } else {
            printf("Unknown option: %s\n", argv[i]);
            print_usage(argv[0]);
            return 1;
        }
    }

    return 0;
}

void print_usage(const char* program_name) {
    printf("Usage: %s [OPTIONS]\n\n", program_name);
    printf("OPTIONS:\n");
    printf("  -h, --help          Show this help message\n");
    printf("  -d, --demo          Run demonstration with sample networks\n");
    printf("  -i, --interactive   Run interactive mode\n");
    printf("  -f, --file FILE     Load network from file\n");
    printf("  -b, --benchmark     Run performance benchmarks\n");
    printf("\n");
    printf("File format for --file option:\n");
    printf("  Line 1: vertices edges source sink\n");
    printf("  Next lines: from to capacity\n");
    printf("\n");
    printf("Example file content:\n");
    printf("  6 10 0 5\n");
    printf("  0 1 16\n");
    printf("  0 2 13\n");
    printf("  1 2 10\n");
    printf("  ...\n");
}

void demo_simple_network(void) {
    printf("=== Demo 1: Simple Network ===\n");

    /* Create a simple 4-vertex network */
    FlowNetwork* network = flow_network_create(4, 0, 3);
    if (!network) {
        printf("Error: Failed to create network\n");
        return;
    }

    /* Add edges: 0->1 (capacity 20), 0->2 (capacity 10), 1->3 (capacity 10), 2->3 (capacity 20) */
    flow_network_add_edge(network, 0, 1, 20);
    flow_network_add_edge(network, 0, 2, 10);
    flow_network_add_edge(network, 1, 3, 10);
    flow_network_add_edge(network, 2, 3, 20);
    flow_network_add_edge(network, 1, 2, 5);  /* Cross edge */

    printf("Network structure:\n");
    flow_network_print(network);

    /* Compute maximum flow using BFS (Edmonds-Karp) */
    FlowResult result = flow_network_compute_max_flow(network);

    printf("Results:\n");
    flow_network_print_result(&result);

    printf("Final flow state:\n");
    flow_network_print_flows(network);

    /* Verify the result */
    if (flow_network_verify_max_flow_min_cut(network)) {
        printf("✓ Maximum flow verified (no augmenting paths found)\n");
    } else {
        printf("✗ Maximum flow verification failed\n");
    }

    flow_network_destroy(network);
    printf("\n");
}

void demo_complex_network(void) {
    printf("=== Demo 2: Complex Network (Classic Example) ===\n");

    /* Create the classic 6-vertex network from textbooks */
    FlowNetwork* network = flow_network_create(6, 0, 5);
    if (!network) {
        printf("Error: Failed to create network\n");
        return;
    }

    /* Add edges for the classic max flow example */
    flow_network_add_edge(network, 0, 1, 16);
    flow_network_add_edge(network, 0, 2, 13);
    flow_network_add_edge(network, 1, 2, 10);
    flow_network_add_edge(network, 1, 3, 12);
    flow_network_add_edge(network, 2, 1, 4);
    flow_network_add_edge(network, 2, 4, 14);
    flow_network_add_edge(network, 3, 2, 9);
    flow_network_add_edge(network, 3, 5, 20);
    flow_network_add_edge(network, 4, 3, 7);
    flow_network_add_edge(network, 4, 5, 4);

    printf("Network structure:\n");
    flow_network_print(network);

    /* Test different search algorithms */
    PathSearchType algorithms[] = {PATH_SEARCH_BFS, PATH_SEARCH_DFS};
    const char* algorithm_names[] = {"BFS (Edmonds-Karp)", "DFS"};

    for (int i = 0; i < 2; i++) {
        printf("--- Using %s ---\n", algorithm_names[i]);

        flow_network_reset(network);
        flow_network_set_search_type(network, algorithms[i]);

        FlowResult result = flow_network_compute_max_flow(network);
        flow_network_print_result(&result);

        if (flow_network_verify_max_flow_min_cut(network)) {
            printf("✓ Maximum flow verified\n");
        } else {
            printf("✗ Maximum flow verification failed\n");
        }
        printf("\n");
    }

    flow_network_destroy(network);
    printf("\n");
}

void interactive_mode(void) {
    printf("=== Interactive Mode ===\n");
    printf("Enter network parameters and edges interactively.\n\n");

    int vertices, source, sink;
    printf("Enter number of vertices: ");
    if (scanf("%d", &vertices) != 1 || vertices <= 0) {
        printf("Invalid number of vertices\n");
        return;
    }

    printf("Enter source vertex (0 to %d): ", vertices - 1);
    if (scanf("%d", &source) != 1 || source < 0 || source >= vertices) {
        printf("Invalid source vertex\n");
        return;
    }

    printf("Enter sink vertex (0 to %d): ", vertices - 1);
    if (scanf("%d", &sink) != 1 || sink < 0 || sink >= vertices || sink == source) {
        printf("Invalid sink vertex\n");
        return;
    }

    FlowNetwork* network = flow_network_create(vertices, source, sink);
    if (!network) {
        printf("Error: Failed to create network\n");
        return;
    }

    printf("\nEnter edges (from to capacity). Enter -1 -1 -1 to finish:\n");
    int from, to, capacity;
    while (1) {
        printf("Edge: ");
        if (scanf("%d %d %d", &from, &to, &capacity) != 3) {
            printf("Invalid input format\n");
            continue;
        }

        if (from == -1 && to == -1 && capacity == -1) {
            break;
        }

        if (from < 0 || from >= vertices || to < 0 || to >= vertices || capacity < 0) {
            printf("Invalid edge parameters\n");
            continue;
        }

        FFResult result = flow_network_add_edge(network, from, to, capacity);
        if (result == FF_SUCCESS) {
            printf("Edge %d -> %d (capacity %d) added\n", from, to, capacity);
        } else {
            printf("Failed to add edge: %s\n", ff_error_string(result));
        }
    }

    printf("\nNetwork created:\n");
    flow_network_print(network);

    printf("Computing maximum flow...\n");
    FlowResult result = flow_network_compute_max_flow(network);

    flow_network_print_result(&result);
    printf("\nFinal flow state:\n");
    flow_network_print_flows(network);

    /* Save option */
    printf("\nSave results to file? (y/n): ");
    char choice;
    if (scanf(" %c", &choice) == 1 && (choice == 'y' || choice == 'Y')) {
        printf("Enter filename: ");
        char filename[256];
        if (scanf("%255s", filename) == 1) {
            if (flow_network_save_result_to_file(&result, filename) == FF_SUCCESS) {
                printf("Results saved to %s\n", filename);
            } else {
                printf("Failed to save results\n");
            }
        }
    }

    flow_network_destroy(network);
}

void file_mode(const char* filename) {
    printf("=== File Mode ===\n");
    printf("Loading network from file: %s\n", filename);

    FlowNetwork* network;
    FFResult load_result = flow_network_load_from_file(filename, &network);

    if (load_result != FF_SUCCESS) {
        printf("Error loading file: %s\n", ff_error_string(load_result));
        return;
    }

    printf("Network loaded successfully:\n");
    flow_network_print(network);

    printf("Computing maximum flow...\n");
    FlowResult result = flow_network_compute_max_flow(network);

    flow_network_print_result(&result);
    flow_network_print_performance_stats(&result);

    printf("\nFinal flow state:\n");
    flow_network_print_flows(network);

    /* Save results */
    char result_filename[512];
    snprintf(result_filename, sizeof(result_filename), "%s.result", filename);
    if (flow_network_save_result_to_file(&result, result_filename) == FF_SUCCESS) {
        printf("Results saved to %s\n", result_filename);
    }

    flow_network_destroy(network);
}

void benchmark_mode(void) {
    printf("=== Benchmark Mode ===\n");
    printf("Testing performance with various network sizes...\n\n");

    int test_sizes[] = {10, 20, 50, 100};
    int num_tests = sizeof(test_sizes) / sizeof(test_sizes[0]);

    printf("%-10s %-12s %-15s %-12s %-15s\n",
           "Vertices", "Edges", "Max Flow", "Time (sec)", "Iterations");
    printf("%-10s %-12s %-15s %-12s %-15s\n",
           "--------", "-----", "--------", "---------", "----------");

    for (int t = 0; t < num_tests; t++) {
        int n = test_sizes[t];

        /* Create a grid-like network for testing */
        FlowNetwork* network = flow_network_create(n, 0, n - 1);
        if (!network) continue;

        /* Add edges to create a reasonably connected graph */
        int edge_count = 0;
        for (int i = 0; i < n - 1; i++) {
            /* Linear chain */
            flow_network_add_edge(network, i, i + 1, 10 + (i % 5));
            edge_count++;

            /* Add some cross connections */
            if (i + 2 < n) {
                flow_network_add_edge(network, i, i + 2, 5 + (i % 3));
                edge_count++;
            }

            /* Add backward connections occasionally */
            if (i > 0 && i % 3 == 0) {
                flow_network_add_edge(network, i, i - 1, 2);
                edge_count++;
            }
        }

        FlowResult result = flow_network_compute_max_flow(network);

        printf("%-10d %-12d %-15d %-12.6f %-15d\n",
               n, edge_count, result.max_flow, result.computation_time, result.iterations);

        flow_network_destroy(network);
    }

    printf("\nBenchmark completed.\n");
}