#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>

/* Error codes for Ford-Fulkerson implementation */
typedef enum {
    FF_SUCCESS = 0,
    FF_ERROR_NULL_POINTER,
    FF_ERROR_INVALID_VERTEX,
    FF_ERROR_INVALID_CAPACITY,
    FF_ERROR_MEMORY_ALLOCATION,
    FF_ERROR_FILE_IO,
    FF_ERROR_GRAPH_FULL
} FFResult;

/* Memory pool for efficient memory management */
typedef struct MemoryBlock {
    void* memory;
    size_t size;
    int in_use;
    struct MemoryBlock* next;
} MemoryBlock;

typedef struct MemoryPool {
    MemoryBlock* head;
    int total_blocks;
    size_t total_allocated;
} MemoryPool;

/* Queue data structure for BFS */
typedef struct QueueNode {
    int data;
    struct QueueNode* next;
} QueueNode;

typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
    int size;
} Queue;

/* Memory management functions */
MemoryPool* memory_pool_create(void);
void* memory_pool_alloc(MemoryPool* pool, size_t size);
void memory_pool_free(MemoryPool* pool, void* ptr);
void memory_pool_destroy(MemoryPool* pool);

/* Error handling functions */
const char* ff_error_string(FFResult error);
void ff_log_error(FFResult error, const char* function, int line);

/* Queue operations */
Queue* queue_create(void);
void queue_destroy(Queue* queue);
int queue_is_empty(const Queue* queue);
FFResult queue_enqueue(Queue* queue, int data);
int queue_dequeue(Queue* queue);

/* Utility functions */
double get_current_time(void);
int min(int a, int b);
int max(int a, int b);

/* Safe memory allocation */
void* safe_malloc(size_t size);
void* safe_calloc(size_t count, size_t size);
void safe_free(void* ptr);

#endif /* UTILS_H */