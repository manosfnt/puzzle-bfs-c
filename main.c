#include <stdio.h>
#include <stdbool.h>
#include "funcs.h"

int main(){
    Grid startingGrid1 = NewGrid(3, 4);
    char data1[] = {
        '-', '-', 'A', '|',
        '|', 'A', 'B', '-',
        '-', '-', '|', '-'
    };
    for (int i = 0; i < 12; i++) {
        startingGrid1.arr[i] = data1[i];
    }

    Grid startingGrid2 = NewGrid(2, 4);
    char data2[] = {
        'A', '-', 'A', '|',
        '|', 'B', '-', '-',
    };
    for (int i = 0; i < 8; i++) {
        startingGrid2.arr[i] = data2[i];
    }

    Grid startingGrid3 = NewGrid(4, 4);
    char data3[] = {
        '|', '-', '-', '|',
        '|', 'A', 'A', 'B',
        '|', 'A', 'B', '-',
        '-', 'A', '-', '-'
    };
    for (int i = 0; i < 16; i++) {
        startingGrid3.arr[i] = data3[i];
    }
    
    Grid startingGrid4 = NewGrid(3, 5);
    char data4[] = {
        '|', 'A', 'A', 'B','-',
        'B', 'B', 'B', 'A','B',
        'A', 'B', 'A', '|','-'
    };
    for (int i = 0; i < 15; i++) {
        startingGrid4.arr[i] = data4[i];
    }

    Grid UnsolvableGrid = NewGrid(3, 4);
    char data5[] = {
        '-', '|', '-', '-',
        '-', 'B', 'A', '|',
        '-', '|', '-', '-'
    };
    for (int i = 0; i < 12; i++) {
        UnsolvableGrid.arr[i] = data5[i];
    }

    printf("First Example:\n");
    BFSsolution(startingGrid1);
    printf("------------------------\n");

    printf("Second Example:\n");
    BFSsolution(startingGrid2);
    printf("------------------------\n");

    printf("Third Example\n");
    BFSsolution(startingGrid3);
    printf("------------------------\n");

    printf("Fourth Example\n");
    BFSsolution(startingGrid4);
    printf("------------------------\n");

    printf("Fifth Example\n");
    BFSsolution(UnsolvableGrid);
    printf("------------------------\n");

    freeGrid(&startingGrid1);
    freeGrid(&startingGrid2);
    freeGrid(&startingGrid3);
    freeGrid(&startingGrid4);
    freeGrid(&UnsolvableGrid);

    return 0;


    

}
