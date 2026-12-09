#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]){
    if(argc < 3){
        printf("Error");
        return 0;
    }

    int rows = atoi(argv[1]);
    int cols = atoi(argv[2]);

    if(cols <= 0 || rows <= 0){
        printf("Error: Value must be > 0");
        return 0;
    }

    int *matrix = (int*)malloc(rows*cols*sizeof(int));
    if(!matrix){
        printf("Error");
        return 0;
    }

    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            matrix[i * cols + j] = 1 + rand() % 100;
            printf("%d ", matrix[i * cols +j]);
        }
        printf("\n");
    }

    int targetCol;
    printf("Enter what col you want to add(1 - %d): ", cols);
    scanf("%d", &targetCol);

    int targetColIndx = targetCol - 1;
    int sum = 0;

    for(int i = 0; i < rows; i++){
        sum += matrix[i * cols + targetColIndx];
    }

    printf("Sum of %d-th col is: %d", targetCol, sum);

    free(matrix);

    return 0;
}
