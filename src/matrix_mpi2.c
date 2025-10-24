#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define N 2000  // dimensione matrice (N x N)

void fill_matrix(double *mat, int n) {
    for (int i = 0; i < n * n; i++)
        mat[i] = rand() / (double)RAND_MAX;
}

int main(int argc, char *argv[]) {
    int rank, size;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int rows_per_proc = N / size;
    int start_row = rank * rows_per_proc;
    int end_row = (rank == size - 1) ? N : start_row + rows_per_proc;
    int local_rows = end_row - start_row;

    double *A = NULL;
    double *B = malloc(N * N * sizeof(double));
    double *C_local = malloc(local_rows * N * sizeof(double));
    double *A_local = malloc(local_rows * N * sizeof(double));

    double start_time = MPI_Wtime();

    if (rank == 0) {
        A = malloc(N * N * sizeof(double));
        fill_matrix(A, N);
        fill_matrix(B, N);
    }

    MPI_Bcast(B, N * N, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Scatter(A, local_rows * N, MPI_DOUBLE, A_local,
                local_rows * N, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    // Calcolo locale
    for (int i = 0; i < local_rows; i++) {
        for (int j = 0; j < N; j++) {
            double sum = 0.0;
            for (int k = 0; k < N; k++)
                sum += A_local[i * N + k] * B[k * N + j];
            C_local[i * N + j] = sum;
        }
    }

    double *C = NULL;
    if (rank == 0)
        C = malloc(N * N * sizeof(double));

    MPI_Gather(C_local, local_rows * N, MPI_DOUBLE,
               C, local_rows * N, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    double end_time = MPI_Wtime();

    if (rank == 0)
        printf("Tempo MPI con %d processi: %.3f secondi\n", size, end_time - start_time);

    free(B);
    free(C_local);
    free(A_local);
    if (rank == 0) {
        free(A);
        free(C);
    }

    MPI_Finalize();
    return 0;
}
