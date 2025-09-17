#include "utils.h"

/* Global memory pool */
static MemoryPool* global_pool = NULL;

/* Error message strings */
static const char* error_messages[] = {
    "Success",
    "Null pointer error",
    "Invalid vertex",
    "Invalid capacity",
    "Memory allocation failed",
    "File I/O error",
    "Graph is full"
};

/* Memory pool implementation */
MemoryPool* memory_pool_create(void) {
    MemoryPool* pool = (MemoryPool*)malloc(sizeof(MemoryPool));
    if (!pool) return NULL;

    pool->head = NULL;
    pool->total_blocks = 0;
    pool->total_allocated = 0;

    return pool;
}

void* memory_pool_alloc(MemoryPool* pool, size_t size) {
    if (!pool || size == 0) return NULL;

    /* Find available block */
    MemoryBlock* current = pool->head;
    while (current) {
        if (!current->in_use && current->size >= size) {
            current->in_use = 1;
            return current->memory;
        }
        current = current->next;
    }

    /* Allocate new block */
    MemoryBlock* new_block = (MemoryBlock*)malloc(sizeof(MemoryBlock));
    if (!new_block) return NULL;

    new_block->memory = malloc(size);
    if (!new_block->memory) {
        free(new_block);
        return NULL;
    }

    new_block->size = size;
    new_block->in_use = 1;
    new_block->next = pool->head;
    pool->head = new_block;
    pool->total_blocks++;
    pool->total_allocated += size;

    return new_block->memory;
}

void memory_pool_free(MemoryPool* pool, void* ptr) {
    if (!pool || !ptr) return;

    MemoryBlock* current = pool->head;
    while (current) {
        if (current->memory == ptr) {
            current->in_use = 0;
            return;
        }
        current = current->next;
    }
}

void memory_pool_destroy(MemoryPool* pool) {
    if (!pool) return;

    MemoryBlock* current = pool->head;
    while (current) {
        MemoryBlock* next = current->next;
        free(current->memory);
        free(current);
        current = next;
    }

    free(pool);
}

/* Error handling */
const char* ff_error_string(FFResult error) {
    if (error < 0 || error >= sizeof(error_messages) / sizeof(error_messages[0])) {
        return "Unknown error";
    }
    return error_messages[error];
}

void ff_log_error(FFResult error, const char* function, int line) {
    fprintf(stderr, "Error in %s:%d - %s\n", function, line, ff_error_string(error));
}

/* Queue implementation */
Queue* queue_create(void) {
    Queue* queue = (Queue*)safe_malloc(sizeof(Queue));
    if (!queue) return NULL;

    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;

    return queue;
}

void queue_destroy(Queue* queue) {
    if (!queue) return;

    while (!queue_is_empty(queue)) {
        queue_dequeue(queue);
    }

    safe_free(queue);
}

int queue_is_empty(const Queue* queue) {
    return queue == NULL || queue->front == NULL;
}

FFResult queue_enqueue(Queue* queue, int data) {
    if (!queue) return FF_ERROR_NULL_POINTER;

    QueueNode* new_node = (QueueNode*)safe_malloc(sizeof(QueueNode));
    if (!new_node) return FF_ERROR_MEMORY_ALLOCATION;

    new_node->data = data;
    new_node->next = NULL;

    if (queue->rear) {
        queue->rear->next = new_node;
    } else {
        queue->front = new_node;
    }

    queue->rear = new_node;
    queue->size++;

    return FF_SUCCESS;
}

int queue_dequeue(Queue* queue) {
    if (queue_is_empty(queue)) return -1;

    QueueNode* temp = queue->front;
    int data = temp->data;

    queue->front = queue->front->next;
    if (!queue->front) {
        queue->rear = NULL;
    }

    safe_free(temp);
    queue->size--;

    return data;
}

/* Utility functions */
double get_current_time(void) {
    return (double)clock() / CLOCKS_PER_SEC;
}

int min(int a, int b) {
    return (a < b) ? a : b;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

/* Safe memory allocation */
void* safe_malloc(size_t size) {
    if (global_pool) {
        return memory_pool_alloc(global_pool, size);
    }

    void* ptr = malloc(size);
    if (!ptr && size > 0) {
        fprintf(stderr, "Memory allocation failed for size %zu\n", size);
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void* safe_calloc(size_t count, size_t size) {
    void* ptr = calloc(count, size);
    if (!ptr && count > 0 && size > 0) {
        fprintf(stderr, "Memory allocation failed for %zu elements of size %zu\n", count, size);
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void safe_free(void* ptr) {
    if (global_pool) {
        memory_pool_free(global_pool, ptr);
    } else {
        free(ptr);
    }
}