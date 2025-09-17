#include "../src/flow_network.h"

/* Test framework */
typedef struct TestCase {
    const char* name;
    int (*test_function)(void);
    int passed;
    double execution_time;
} TestCase;

typedef struct TestSuite {
    const char* name;
    TestCase* tests;
    int test_count;
    int passed_count;
    int failed_count;
} TestSuite;

/* Test assertion macros */
#define ASSERT_TRUE(condition) \
    do { \
        if (!(condition)) { \
            printf("ASSERTION FAILED: %s at %s:%d\n", #condition, __FILE__, __LINE__); \
            return 0; \
        } \
    } while(0)

#define ASSERT_FALSE(condition) \
    do { \
        if (condition) { \
            printf("ASSERTION FAILED: Expected false but got true: %s at %s:%d\n", #condition, __FILE__, __LINE__); \
            return 0; \
        } \
    } while(0)

#define ASSERT_EQUAL(expected, actual) \
    do { \
        if ((expected) != (actual)) { \
            printf("ASSERTION FAILED: Expected %d, got %d at %s:%d\n", \
                   (expected), (actual), __FILE__, __LINE__); \
            return 0; \
        } \
    } while(0)

#define ASSERT_NOT_NULL(ptr) \
    do { \
        if ((ptr) == NULL) { \
            printf("ASSERTION FAILED: Expected non-NULL pointer at %s:%d\n", __FILE__, __LINE__); \
            return 0; \
        } \
    } while(0)

#define ASSERT_NULL(ptr) \
    do { \
        if ((ptr) != NULL) { \
            printf("ASSERTION FAILED: Expected NULL pointer at %s:%d\n", __FILE__, __LINE__); \
            return 0; \
        } \
    } while(0)

/* Utils module tests */
int test_queue_operations(void) {
    Queue* queue = queue_create();
    ASSERT_NOT_NULL(queue);
    ASSERT_TRUE(queue_is_empty(queue));

    /* Test enqueue */
    ASSERT_EQUAL(FF_SUCCESS, queue_enqueue(queue, 10));
    ASSERT_EQUAL(FF_SUCCESS, queue_enqueue(queue, 20));
    ASSERT_EQUAL(FF_SUCCESS, queue_enqueue(queue, 30));
    ASSERT_FALSE(queue_is_empty(queue));

    /* Test dequeue */
    ASSERT_EQUAL(10, queue_dequeue(queue));
    ASSERT_EQUAL(20, queue_dequeue(queue));
    ASSERT_EQUAL(30, queue_dequeue(queue));
    ASSERT_TRUE(queue_is_empty(queue));

    /* Test dequeue from empty queue */
    ASSERT_EQUAL(-1, queue_dequeue(queue));

    queue_destroy(queue);
    return 1;
}

int test_error_handling(void) {
    /* Test error string function */
    ASSERT_TRUE(strcmp(ff_error_string(FF_SUCCESS), "Success") == 0);
    ASSERT_TRUE(strcmp(ff_error_string(FF_ERROR_NULL_POINTER), "Null pointer error") == 0);
    ASSERT_TRUE(strcmp(ff_error_string(FF_ERROR_MEMORY_ALLOCATION), "Memory allocation failed") == 0);

    return 1;
}

/* Graph module tests */
int test_graph_creation(void) {
    Graph* graph = graph_create(5);
    ASSERT_NOT_NULL(graph);
    ASSERT_EQUAL(5, graph_get_vertex_count(graph));
    ASSERT_EQUAL(0, graph_get_edge_count(graph));
    ASSERT_NOT_NULL(graph->adj_list);

    graph_destroy(graph);
    return 1;
}

int test_graph_add_edge(void) {
    Graph* graph = graph_create(3);
    ASSERT_NOT_NULL(graph);

    /* Add valid edge */
    FFResult result = graph_add_edge(graph, 0, 1, 10);
    ASSERT_EQUAL(FF_SUCCESS, result);
    ASSERT_EQUAL(1, graph_get_edge_count(graph));

    /* Check edge exists */
    ASSERT_TRUE(graph_has_edge(graph, 0, 1));
    Edge* edge = graph_get_edge(graph, 0, 1);
    ASSERT_NOT_NULL(edge);
    ASSERT_EQUAL(1, edge->to);
    ASSERT_EQUAL(10, edge->capacity);
    ASSERT_EQUAL(0, edge->flow);

    /* Check reverse edge exists */
    ASSERT_TRUE(graph_has_edge(graph, 1, 0));
    Edge* reverse_edge = graph_get_edge(graph, 1, 0);
    ASSERT_NOT_NULL(reverse_edge);
    ASSERT_EQUAL(0, reverse_edge->capacity);  /* Reverse edge should have 0 initial capacity */

    /* Test invalid parameters */
    ASSERT_EQUAL(FF_ERROR_INVALID_VERTEX, graph_add_edge(graph, -1, 1, 10));
    ASSERT_EQUAL(FF_ERROR_INVALID_VERTEX, graph_add_edge(graph, 0, 5, 10));
    ASSERT_EQUAL(FF_ERROR_INVALID_CAPACITY, graph_add_edge(graph, 0, 2, -5));

    graph_destroy(graph);
    return 1;
}

int test_graph_connectivity(void) {
    Graph* graph = graph_create(4);
    ASSERT_NOT_NULL(graph);

    /* Add edges: 0->1->2->3 */
    graph_add_edge(graph, 0, 1, 10);
    graph_add_edge(graph, 1, 2, 10);
    graph_add_edge(graph, 2, 3, 10);

    /* Test connectivity */
    ASSERT_TRUE(graph_is_connected(graph, 0, 3));
    ASSERT_FALSE(graph_is_connected(graph, 3, 0));  /* No reverse path with residual capacity */

    graph_destroy(graph);
    return 1;
}

/* Path module tests */
int test_path_creation(void) {
    Path* path = path_create(5);
    ASSERT_NOT_NULL(path);
    ASSERT_EQUAL(0, path_get_length(path));
    ASSERT_TRUE(path_is_empty(path));

    path_destroy(path);
    return 1;
}

int test_path_operations(void) {
    Path* path = path_create(3);
    ASSERT_NOT_NULL(path);

    /* Test adding vertices */
    ASSERT_EQUAL(FF_SUCCESS, path_add_vertex(path, 0));
    ASSERT_EQUAL(FF_SUCCESS, path_add_vertex(path, 1));
    ASSERT_EQUAL(FF_SUCCESS, path_add_vertex(path, 2));

    ASSERT_EQUAL(3, path_get_length(path));
    ASSERT_EQUAL(0, path_get_vertex(path, 0));
    ASSERT_EQUAL(1, path_get_vertex(path, 1));
    ASSERT_EQUAL(2, path_get_vertex(path, 2));

    /* Test path contains vertex */
    ASSERT_TRUE(path_contains_vertex(path, 1));
    ASSERT_FALSE(path_contains_vertex(path, 5));

    path_destroy(path);
    return 1;
}

int test_path_finding_bfs(void) {
    /* Create a simple graph: 0->1->2 */
    Graph* graph = graph_create(3);
    ASSERT_NOT_NULL(graph);

    graph_add_edge(graph, 0, 1, 10);
    graph_add_edge(graph, 1, 2, 5);

    /* Find path from 0 to 2 */
    Path* path = path_find_bfs(graph, 0, 2);
    ASSERT_NOT_NULL(path);
    ASSERT_EQUAL(2, path_get_length(path));

    /* Check path vertices: 0 -> 1 -> 2 */
    ASSERT_EQUAL(0, path_get_vertex(path, 0));
    ASSERT_EQUAL(1, path_get_vertex(path, 1));
    ASSERT_EQUAL(2, path_get_vertex(path, 2));

    /* Test bottleneck calculation */
    int bottleneck = path_calculate_bottleneck(path);
    ASSERT_EQUAL(5, bottleneck);  /* Min of 10 and 5 */

    path_destroy(path);

    /* Test no path case */
    Path* no_path = path_find_bfs(graph, 2, 0);
    ASSERT_NULL(no_path);

    graph_destroy(graph);
    return 1;
}

/* Flow network tests */
int test_flow_network_creation(void) {
    FlowNetwork* network = flow_network_create(4, 0, 3);
    ASSERT_NOT_NULL(network);
    ASSERT_EQUAL(4, flow_network_get_vertex_count(network));
    ASSERT_EQUAL(0, flow_network_get_source(network));
    ASSERT_EQUAL(3, flow_network_get_sink(network));

    flow_network_destroy(network);
    return 1;
}

int test_flow_network_simple(void) {
    /* Create simple network: 0 -> 1 -> 2 with capacities 10, 5 */
    FlowNetwork* network = flow_network_create(3, 0, 2);
    ASSERT_NOT_NULL(network);

    ASSERT_EQUAL(FF_SUCCESS, flow_network_add_edge(network, 0, 1, 10));
    ASSERT_EQUAL(FF_SUCCESS, flow_network_add_edge(network, 1, 2, 5));

    /* Compute max flow */
    FlowResult result = flow_network_compute_max_flow(network);
    ASSERT_EQUAL(5, result.max_flow);  /* Limited by second edge */
    ASSERT_TRUE(result.iterations > 0);
    ASSERT_TRUE(result.computation_time >= 0);

    /* Verify max flow */
    ASSERT_TRUE(flow_network_verify_max_flow_min_cut(network));

    flow_network_destroy(network);
    return 1;
}

int test_flow_network_complex(void) {
    /* Create the classic textbook example */
    FlowNetwork* network = flow_network_create(6, 0, 5);
    ASSERT_NOT_NULL(network);

    /* Add edges */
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

    /* Compute max flow */
    FlowResult result = flow_network_compute_max_flow(network);
    ASSERT_EQUAL(23, result.max_flow);  /* Known answer for this network */

    /* Verify result */
    ASSERT_TRUE(flow_network_verify_max_flow_min_cut(network));

    flow_network_destroy(network);
    return 1;
}

int test_flow_network_validation(void) {
    FlowNetwork* network = flow_network_create(3, 0, 2);
    ASSERT_NOT_NULL(network);

    /* Test invalid source/sink */
    ASSERT_EQUAL(FF_ERROR_INVALID_VERTEX, flow_network_set_source_sink(network, -1, 2));
    ASSERT_EQUAL(FF_ERROR_INVALID_VERTEX, flow_network_set_source_sink(network, 0, 5));
    ASSERT_EQUAL(FF_ERROR_INVALID_VERTEX, flow_network_set_source_sink(network, 1, 1));

    /* Test valid operations */
    ASSERT_EQUAL(FF_SUCCESS, flow_network_validate(network));

    flow_network_destroy(network);
    return 1;
}

int test_different_search_algorithms(void) {
    /* Create network and test both BFS and DFS */
    FlowNetwork* network = flow_network_create(4, 0, 3);
    ASSERT_NOT_NULL(network);

    flow_network_add_edge(network, 0, 1, 10);
    flow_network_add_edge(network, 0, 2, 10);
    flow_network_add_edge(network, 1, 3, 10);
    flow_network_add_edge(network, 2, 3, 10);

    /* Test BFS */
    flow_network_set_search_type(network, PATH_SEARCH_BFS);
    FlowResult bfs_result = flow_network_compute_max_flow(network);
    ASSERT_EQUAL(20, bfs_result.max_flow);

    /* Reset and test DFS */
    flow_network_reset(network);
    flow_network_set_search_type(network, PATH_SEARCH_DFS);
    FlowResult dfs_result = flow_network_compute_max_flow(network);
    ASSERT_EQUAL(20, dfs_result.max_flow);

    /* Both should give same result */
    ASSERT_EQUAL(bfs_result.max_flow, dfs_result.max_flow);

    flow_network_destroy(network);
    return 1;
}

/* Test suite runner */
void run_test_suite(TestSuite* suite) {
    printf("=== Running Test Suite: %s ===\n", suite->name);

    suite->passed_count = 0;
    suite->failed_count = 0;

    for (int i = 0; i < suite->test_count; i++) {
        printf("Running %s... ", suite->tests[i].name);
        fflush(stdout);

        double start_time = get_current_time();
        int result = suite->tests[i].test_function();
        double end_time = get_current_time();

        suite->tests[i].execution_time = end_time - start_time;
        suite->tests[i].passed = result;

        if (result) {
            printf("PASSED (%.6f sec)\n", suite->tests[i].execution_time);
            suite->passed_count++;
        } else {
            printf("FAILED (%.6f sec)\n", suite->tests[i].execution_time);
            suite->failed_count++;
        }
    }

    printf("\n=== Test Suite Results ===\n");
    printf("Total tests: %d\n", suite->test_count);
    printf("Passed: %d\n", suite->passed_count);
    printf("Failed: %d\n", suite->failed_count);
    printf("Success rate: %.1f%%\n",
           (suite->passed_count * 100.0) / suite->test_count);
    printf("\n");
}

int main(void) {
    printf("=== Ford-Fulkerson Algorithm Test Suite ===\n\n");

    /* Define all tests */
    TestCase all_tests[] = {
        {"Queue Operations", test_queue_operations, 0, 0.0},
        {"Error Handling", test_error_handling, 0, 0.0},
        {"Graph Creation", test_graph_creation, 0, 0.0},
        {"Graph Add Edge", test_graph_add_edge, 0, 0.0},
        {"Graph Connectivity", test_graph_connectivity, 0, 0.0},
        {"Path Creation", test_path_creation, 0, 0.0},
        {"Path Operations", test_path_operations, 0, 0.0},
        {"Path Finding BFS", test_path_finding_bfs, 0, 0.0},
        {"Flow Network Creation", test_flow_network_creation, 0, 0.0},
        {"Flow Network Simple", test_flow_network_simple, 0, 0.0},
        {"Flow Network Complex", test_flow_network_complex, 0, 0.0},
        {"Flow Network Validation", test_flow_network_validation, 0, 0.0},
        {"Different Search Algorithms", test_different_search_algorithms, 0, 0.0}
    };

    TestSuite suite = {
        "Ford-Fulkerson Implementation",
        all_tests,
        sizeof(all_tests) / sizeof(TestCase),
        0,
        0
    };

    run_test_suite(&suite);

    /* Return appropriate exit code */
    return (suite.failed_count == 0) ? 0 : 1;
}