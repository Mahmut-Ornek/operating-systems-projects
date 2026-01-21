#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>


#define NUM_THREAD 4
#define ROW_A 2
#define COL_A 3
#define ROW_B 3
#define COL_B 2


int **A, **B, **Cs, **Cp;

void initialize_matrix() {
    A = (int **)malloc(ROW_A * sizeof(int *));
    for (int i = 0; i < ROW_A; i++){
        A[i] = (int *)malloc(COL_A * sizeof(int));
    }

    FILE *fileA = fopen("matrixA.txt", "r");

    for (int i = 0; i < ROW_A; i++){
        for (int j = 0; j < COL_A; j++){
            fscanf(fileA, "%d", &A[i][j]);
        }
    }
    fclose(fileA);


    B = (int **)malloc(ROW_B * sizeof(int *));
    for (int i = 0; i < ROW_B; i++){
        B[i] = (int *)malloc(COL_B * sizeof(int));
    }

    FILE *fileB = fopen("matrixB.txt", "r");

    for (int i = 0; i < ROW_B; i++){
        for (int j = 0; j < COL_B; j++){
            fscanf(fileB, "%d", &B[i][j]);
        }
    }
    fclose(fileB);
}

void save_matrix() {
    FILE *fileC = fopen("matrixC.txt", "w");

    for (int i = 0; i < ROW_A; i++){
        for (int j = 0; j < COL_B; j++){
            fprintf(fileC, "%d", Cs[i][j]);
        }
        fprintf(fileC, "\n");
    }
    fclose(fileC);
}

void print_matrix(int **matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            printf("%d", matrix[i][j]);
            printf("\t");
        }
        printf("\n");
    }
}

void dot_serial() {
    Cs = (int **)malloc(ROW_A * sizeof(int *));
    for (int i = 0; i < ROW_A; i++){
        Cs[i] = (int *)malloc(COL_B * sizeof(int));
    }

    for (int i = 0; i < ROW_A; i++){
        for (int j = 0; j < COL_B; j++){
            Cs[i][j] = 0; //initialize
            for (int k = 0; k < COL_A; k++){
                Cs[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

typedef struct {
    int r;
    int c;
} thread_arg;

void *dot_worker(void *arg) {
    thread_arg *data = (thread_arg *)arg;
    int r = data->r;
    int c = data->c;

    int sum = 0;
    for (int k = 0; k < COL_A; k++){
        sum += A[r][k] * B[k][c];
    }

    Cp[r][c] = sum;
    pthread_exit(NULL);
}

double get_time_diff(struct timespec start, struct timespec end) {
    return (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
}


int main(){
    struct timespec start, end;
    double ts, tp;

    initialize_matrix();
    printf("Matrix A:\n");
    print_matrix(A, ROW_A, COL_A);
    printf("Matrix B:\n");
    print_matrix(B, ROW_B, COL_B);

    clock_gettime(CLOCK_MONOTONIC, &start);
    dot_serial();
    clock_gettime(CLOCK_MONOTONIC, &end);
    ts = get_time_diff(start, end);
    printf("Serial dot product Matrix C:\n");
    print_matrix(Cs, ROW_A, COL_B);
    printf("Serial dot product time: %f seconds\n\n", ts);

    Cp = (int **)malloc(ROW_A * sizeof(int *));
    for (int i = 0; i < ROW_A; i++){
        Cp[i] = (int *)malloc(COL_B * sizeof(int));
    }

    clock_gettime(CLOCK_MONOTONIC, &start);
    pthread_t dotProduct_threads[NUM_THREAD];
    thread_arg args[NUM_THREAD];

    int idx = 0;
    for (int i = 0; i < ROW_A; i++){
        for (int j = 0; j < COL_B; j++){
            args[idx].r = i;
            args[idx].c = j;
            pthread_create(&dotProduct_threads[idx], NULL, dot_worker, &args[idx]);
            idx++;
        }
    }

    for (int i = 0; i < idx; i++){
        pthread_join(dotProduct_threads[i], NULL);
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    tp = get_time_diff(start, end);
    printf("Multithreaded dot product Matrix C:\n");
    print_matrix(Cp, ROW_A, COL_B);
    printf("Multithreaded dot product time: %f seconds\n", tp);
    save_matrix();

    return 0;
}