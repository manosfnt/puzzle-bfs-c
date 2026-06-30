#include <stdio.h>
#include <time.h>
#include "structures.h"

unsigned long long hashGrid(Grid g){
    unsigned long long hash = 0;
    unsigned long long a = 131;

    for (int i = 0; i < g.rows * g.cols; i++){
        hash = hash * a + (unsigned char)g.arr[i];
    }

    hash = hash * a + g.rows;
    hash = hash * a + g.cols;

    return hash;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

int equals(Grid G1 , Grid G2){
    if (G1.rows != G2.rows || G1.cols != G2.cols)
        return 0;

    for (int i = 0 ; i < G1.rows ; i++){
        for ( int j = 0 ; j < G1.cols ; j++){
            if (getCell(G1, i, j) != getCell(G2, i, j))
                return 0;
        }
    }
    return 1;
}


int InsertVisited(HashTable *table, Grid *visited, int index){
    unsigned long long hash = hashGrid(visited[index]);
    int bucket = (int)(hash % HASH_SIZE);
    HashNode *node = malloc(sizeof(HashNode));
    if (node == NULL)
        return 0;

    node->visitedIndex = index;
    node->next = table->buckets[bucket];
    table->buckets[bucket] = node;

    return 1;
}


int Visited(HashTable *table, Grid *visited, Grid G){
    int bucket = (int)(hashGrid(G) % HASH_SIZE);
    HashNode *current = table->buckets[bucket];

    while (current != NULL){
        if (equals(visited[current->visitedIndex], G))
            return 1;

        current = current->next;
    }

    return 0;
}

int FindVisitedIndex(HashTable *table, Grid *visited, Grid G){
    int bucket = (int)(hashGrid(G) % HASH_SIZE);
    HashNode *current = table->buckets[bucket];

    while (current != NULL){
        if (equals(visited[current->visitedIndex], G))
            return current->visitedIndex;

        current = current->next;
    }

    return -1;
}


int isClear(Grid g){
    for (int i =0; i < g.rows ; i++){
        for ( int j = 0 ; j < g.cols ; j++){
            char cell = getCell(g, i, j);
            if (cell == 'A' || cell == 'B')
                return 0;
        }
    }
    return 1;
}


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

int ExistsInNext(Grid Next[], int count, Grid G){
    for (int i = 0; i < count; i++){
        if (equals(Next[i], G))
            return 1;
    }
    return 0;
}

int AddNextGrid(Grid Next[], int *count, Grid NewG){
    if (*count >= MAX_NEXT_GRIDS) {
        freeGrid(&NewG);
        return 0;
    }

    if (ExistsInNext(Next, *count, NewG)) {
        freeGrid(&NewG);
        return 0;
    }

    Next[*count] = NewG;
    (*count)++;
    return 1;
}


int GetNextGrids(Grid grid,Grid Next[]){
    int count = 0;
    
    for (int i = 0 ; i < grid.rows ; i++){
        for (int j = 0 ; j < grid.cols ; j++){

            char v = getCell(grid, i, j);
             
            if (v == 'A'){
        
                int dr = j + 1;
                if (dr >= grid.cols){  
                    Grid NewG = CopyGrid(grid);
                    setCell(&NewG, i, j, '-');
                    AddNextGrid(Next, &count, NewG);
                }else if (getCell(grid, i, dr) == '-'){
                    Grid NewG = CopyGrid(grid);
                    setCell(&NewG, i, dr, 'A');
                    setCell(&NewG, i, j, '-');
                    AddNextGrid(Next, &count, NewG);
                }

            
                int dl = j - 1;
                if (dl < 0){  
                    Grid NewG = CopyGrid(grid);
                    setCell(&NewG, i, j, '-');
                    AddNextGrid(Next, &count, NewG);
                }else if (getCell(grid, i, dl) == '-'){
                    Grid NewG = CopyGrid(grid);
                    setCell(&NewG, i, dl, 'A');
                    setCell(&NewG, i, j, '-');
                    AddNextGrid(Next, &count, NewG);
                }
            }

            if (v == 'B'){
                
                int du = i + 1;
                if (du >= grid.rows){
                    Grid NewG = CopyGrid(grid);
                    setCell(&NewG, i, j, '-');
                    AddNextGrid(Next, &count, NewG);
                }else if (getCell(grid, du, j) == '-'){
                    Grid NewG = CopyGrid(grid);
                    setCell(&NewG, du, j, 'B');
                    setCell(&NewG, i, j, '-');
                    AddNextGrid(Next, &count, NewG);
                }

                
                int db = i - 1;
                if (db < 0){  
                    Grid NewG = CopyGrid(grid);
                    setCell(&NewG, i, j, '-');
                    AddNextGrid(Next, &count, NewG);
                }else if (getCell(grid, db, j) == '-'){
                    Grid NewG = CopyGrid(grid);
                    setCell(&NewG, db, j, 'B');
                    setCell(&NewG, i, j, '-');
                    AddNextGrid(Next, &count, NewG);
                }
            }
        }
    }
    return count;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


void printHelper(Grid g){
    for (int i = 0 ; i < g.rows ; i++){
        for (int j = 0; j < g.cols ; j++){
            printf("%c ", getCell(g, i, j));
        }
        printf("\n");
    }
    printf("\n");
}

void clear(Queue *q, HashTable *table){
    clearQueue(q);
    clearHashTable(table);
    free(q);
    free(table);
}
void clearVisited(Grid *visited,int count){
    for (int i = 0 ; i < count ; i++){
        freeGrid(&visited[i]);
    }
}
void printSolutionPath(Grid *visited, int *parent, int index, int step){
    if (index == -1)
        return;

    printSolutionPath(visited, parent, parent[index], step - 1);
    printf("Step %d:\n", step);
    printHelper(visited[index]);
}

void clearAll(Grid *visited, int *parent, int count, Queue *q, HashTable *table){
    clearVisited(visited, count);
    clear(q, table);
    free(parent);
    free(visited);
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

void BFSsolution(Grid startingGrid){
    clock_t startTime = clock();
    printf("Initial State is:\n");
    printHelper(startingGrid);

    Queue *q = malloc(sizeof(Queue));
    HashTable *table = malloc(sizeof(HashTable));
        if (q == NULL || table == NULL) {
            printf("Error,memory allocation failed!\n");
            free(q);
            free(table);
            return;
        }

        if (!startQueue(q)) {
            printf("Error,memory allocation failed!\n");
            free(q);
            free(table);
            return;
        }

    startHashTable(table);

        if (!enqueue(q,startingGrid)) {
            printf("Error,queue is full or memory allocation failed!\n");
            clear(q, table);
            return;
        }

    Grid *visited = malloc(MAX_STATES * sizeof(Grid));
        if (visited == NULL) {
            printf("Error,memory allocation failed!\n");
            clear(q, table);
            return;
        }

    int *parent = malloc(MAX_STATES * sizeof(int));
        if (parent == NULL) {
            printf("Error,memory allocation failed!\n");
            clear(q, table);
            free(visited);
            return;
        }

    int count = 0;
    visited[count++] = CopyGrid(startingGrid); 
        if (visited[0].arr == NULL) {
            printf("Error,memory allocation failed!\n");
            clearAll(visited, parent, count, q, table);
            return;
        }
        parent[0] = -1;
        if (!InsertVisited(table, visited, 0)) {
            printf("Error,memory allocation failed!\n");
            clearAll(visited, parent, count, q, table);
            return;
        }
        
    int steps = 0;
    int examinedStates = 0;

    while(!isEmpty(q)){
    
        int size  =  q->rear - q->front + 1;

        for (int t = 0 ; t < size ; t++){
            Grid grid = dequeue(q);
            examinedStates++;
            int currentIndex = FindVisitedIndex(table, visited, grid);

            if (currentIndex == -1){
                printf("Error: current state was not found in visited!\n");
                freeGrid(&grid);
                clearAll(visited, parent, count, q, table);
                return;
            }
              
            if (isClear(grid)){
                double Time = (double)(clock() - startTime) / CLOCKS_PER_SEC;
                printf("Minimum Number of steps: %d\n" , steps);
                printf("Examined states: %d\n", examinedStates);
                printf("Execution time: %.6f seconds\n", Time);
                printf("No cars left-All done! - Final state:\n");
                printHelper(grid);
                printf("Solution path:\n");
                printSolutionPath(visited, parent, currentIndex, steps);
                freeGrid(&grid);
                clearAll(visited, parent, count, q, table);
                return ;
            }

            Grid nextstage[MAX_NEXT_GRIDS];
            int n  = GetNextGrids(grid , nextstage);
            
            for (int i = 0; i < n ; i++){
                if (!Visited(table, visited, nextstage[i])){
                    
                    if (count >= MAX_STATES) {
                        printf("Error: visited state limit reached!\n");
                        freeGrid(&grid);
                        freeGrid(&nextstage[i]);
                        for (int j = i + 1; j < n; j++) {
                            freeGrid(&nextstage[j]);
                        }
                        clearAll(visited, parent, count, q, table);
                        return;
                    }

                    parent[count] = currentIndex;
                    visited[count++] = nextstage[i];
                    if (!InsertVisited(table, visited, count - 1)) {
                            printf("Error,memory allocation failed!");
                            freeGrid(&grid);
                            for (int j = i + 1; j < n; j++) {
                                freeGrid(&nextstage[j]);
                            }
                            clearAll(visited, parent, count, q, table);
                            return;
                        }

                    
                    if (!enqueue(q,nextstage[i])){
                        printf("Error,queue is full or memory allocation failed!");
                        freeGrid(&grid);
                        for (int j = i + 1; j < n; j++) {
                            freeGrid(&nextstage[j]);
                        }
                        clearAll(visited, parent, count, q, table);
                        return;
                    }
                } else {
                    freeGrid(&nextstage[i]);
                }
            }

            freeGrid(&grid);
        }

        
        steps++;
    }

    double elapsedTime = (double)(clock() - startTime) / CLOCKS_PER_SEC;
    printf("The problem is unsolvable!\n");
    printf("Examined states: %d\n", examinedStates);
    printf("Execution time: %.6f seconds\n", elapsedTime);
    clearAll(visited, parent, count, q, table);
    return;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
