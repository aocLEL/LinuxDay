// Square Matrix Multiplication, Single Core
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <errno.h>
#include "mpi.h"

#define N 2000


void print_matrix(int **mat) {
  for(size_t i = 0; i < N; i++) {
    printf("| ");
    for(size_t j = 0; j < N; j++)
      printf("%d ", mat[i][j]);
    puts("|");
  }
}

void fill_matrix(int **mat) {
  for(size_t i = 0; i < N; i++)
    for(size_t j = 0; j < N; j++)
      mat[i][j] = rand() % N + 1;
}



MPI_Status status;

int main(int argc, char **argv) {
  srand(time(NULL));
  int **mat1, **mat2, **matr;
  // create matrices (each process has to do it)
  mat1 = (int**)malloc(sizeof(int*) * N);
  mat2 = (int**)malloc(sizeof(int*) * N);
  matr = (int**)malloc(sizeof(int*) * N);
  if(!mat1 || !mat2 || !matr) {
    fprintf(stderr, "Memory allocation error: %s\n", strerror(errno));
    exit(EXIT_FAILURE);
  }
  for(size_t i = 0; i < N; i++) {
    mat1[i] = (int*)malloc(sizeof(int) * N);
    mat2[i] = (int*)malloc(sizeof(int) * N);
    matr[i] = (int*)malloc(sizeof(int) * N);
    if(!mat1[i] || !mat2[i] || !matr[i]) {
      fprintf(stderr, "Memory allocation error: %s\n", strerror(errno));
      exit(EXIT_FAILURE);
    }
    memset(matr[i], 0, sizeof(int) * N);
  }
  // MPI vars
  int p_count, p_id, slave_off, slave_rows;
  MPI_Init(&argc, &argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &p_id);
  MPI_Comm_size(MPI_COMM_WORLD, &p_count);

  // if process is master(rank 0)
  if(p_id == 0) {
    fill_matrix(mat1);
    fill_matrix(mat2);
    puts("Processing...");
    // rows for slave
    slave_rows = N / (p_count - 1);
    // row offset for slave
    slave_off = 0;
    for(size_t slave = 1; slave <= (size_t)(p_count - 1); slave++) {
      // send offset and rows num to slave
      MPI_Send(&slave_off, 1, MPI_INT, slave, 1, MPI_COMM_WORLD);
      MPI_Send(&slave_rows, 1, MPI_INT, slave, 1, MPI_COMM_WORLD);
      // send part of matrix 1 and all matrix b
      MPI_Send(&mat1[slave_off][0], slave_rows * N, MPI_INT, slave, 1, MPI_COMM_WORLD);
      MPI_Send(&mat2[0][0], N*N, MPI_INT, slave, 1, MPI_COMM_WORLD);
      slave_off += slave_rows;
    }
    // start the timer
    clock_t start = clock();
    // wait for the slaves to compute their parts
    for (size_t src = 1; src <= (size_t)(p_count - 1); src++) {
      // Receive the offset of particular slave process
      MPI_Recv(&slave_off, 1, MPI_INT, src, 2, MPI_COMM_WORLD, &status);
      // Receive the number of rows that each slave process processed
      MPI_Recv(&slave_rows, 1, MPI_INT, src, 2, MPI_COMM_WORLD, &status);
      // Store computed part of the matrix in master process result matrix
      MPI_Recv(&matr[slave_off][0], slave_rows*N, MPI_INT, src, 2, MPI_COMM_WORLD, &status);
    }
    /*
    puts("MAT 1:");
    print_matrix(mat1);
    puts("MAT 2:");
    print_matrix(mat2);
    puts("RESULT:");
    print_matrix(matr);
    */
    clock_t end = clock();
    printf("Time elapsed for single core matrix multiplication of %d elements: %.3lfs\n", N, (double)(end - start) / CLOCKS_PER_SEC);
  }

  // Slave processes
  if(p_id > 0) {
    size_t src = 0;
    // slave recives its part from master
    MPI_Recv(&slave_off, 1, MPI_INT, src, 1, MPI_COMM_WORLD, &status);
    MPI_Recv(&slave_rows, 1, MPI_INT, src, 1, MPI_COMM_WORLD, &status);
    MPI_Recv(&mat1[0][0], slave_rows*N, MPI_INT, src, 1, MPI_COMM_WORLD, &status);
    MPI_Recv(&mat2[0][0], N*N, MPI_INT, src, 1, MPI_COMM_WORLD, &status);
    // slave multiply 
    for(size_t i = 0; i < (size_t)slave_rows; i++) { 
      for(size_t j = 0; j < N; j++) {
        matr[i][j] = 0;
        for(size_t k = 0; k < N; k++)
          matr[i][j] += mat1[i][k] * mat2[k][j];
      }
    }
    // send back calculated parts
    MPI_Send(&slave_off, 1, MPI_INT, 0, 2, MPI_COMM_WORLD);
    // Number of rows the process calculated will be sent to root process
    MPI_Send(&slave_rows, 1, MPI_INT, 0, 2, MPI_COMM_WORLD);
    // Resulting matrix with calculated rows will be sent to root process
    MPI_Send(&matr[0][0], slave_rows*N, MPI_INT, 0, 2, MPI_COMM_WORLD);
  }
  MPI_Finalize();
  return 0;
}


