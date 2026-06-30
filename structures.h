#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STATES 5000000
#define HASH_SIZE 131071
#define MAX_NEXT_GRIDS 300

typedef struct {
    int rows;
    int cols;
    char *arr;
} Grid;

Grid NewGrid(int rows, int cols) {
    Grid g;

    g.rows = rows;
    g.cols = cols;
    g.arr = malloc(rows * cols * sizeof(char));

    return g;
}

Grid CopyGrid(Grid source) {
    Grid copy = NewGrid(source.rows, source.cols);

    if (copy.arr != NULL && source.arr != NULL) {
        memcpy(copy.arr, source.arr, source.rows * source.cols * sizeof(char));
    }

    return copy;
}

void freeGrid(Grid *g) {
    if (g->arr != NULL) {
        free(g->arr);
        g->arr = NULL;
    }

    g->rows = 0;
    g->cols = 0;
}

char getCell(Grid g, int row, int col) {
    return g.arr[row * g.cols + col];
}

void setCell(Grid *g, int row, int col, char value) {
    g->arr[row * g->cols + col] = value;
}


/*_____________________________________________________*/
typedef struct {
    Grid *arr;
    int front;
    int rear;
} Queue;


int isQueueFull(Queue *q) {
    return q->rear == MAX_STATES - 1;
}

int startQueue(Queue *q) {
    q->arr = malloc(MAX_STATES * sizeof(Grid));
    if (q->arr == NULL)
        return 0;

    q->front = -1;
    q->rear = -1;
    return 1;
}


int enqueue(Queue *q, Grid value) {
    Grid copy;

    if (isQueueFull(q))
        return 0;

    if (q->front == -1)
        q->front = 0;

    copy = CopyGrid(value);
    if (copy.arr == NULL)
        return 0;

    q->rear++;
    q->arr[q->rear] = copy;
    return 1;
}

Grid dequeue(Queue *q) {
    Grid empty = {0};

    if (q->front == -1)
        return empty;

    Grid value = q->arr[q->front++];

    if (q->front > q->rear)
        q->front = q->rear = -1;

    return value;
}

int isEmpty(Queue *q) {
    return q->front == -1;
}

void clearQueue(Queue *q) {
    if (q->front != -1) {
        for (int i = q->front; i <= q->rear; i++) {
            freeGrid(&q->arr[i]);
        }
    }

    free(q->arr);
    q->arr = NULL;
    q->front = -1;
    q->rear = -1;
}


/*_________________________________________________________________*/

typedef struct HashNode {
    int visitedIndex;
    struct HashNode *next;
} HashNode;

typedef struct {
    HashNode *buckets[HASH_SIZE];
} HashTable;

void startHashTable(HashTable *table) {
    for (int i = 0; i < HASH_SIZE; i++) {
        table->buckets[i] = NULL;
    }
}

void clearHashTable(HashTable *table) {
    for (int i = 0; i < HASH_SIZE; i++) {
        HashNode *current = table->buckets[i];

        while (current != NULL) {
            HashNode *next = current->next;
            free(current);
            current = next;
        }

        table->buckets[i] = NULL;
    }
}
