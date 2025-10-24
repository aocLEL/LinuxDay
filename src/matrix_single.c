// Square Matrix Multiplication, Single Core
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <errno.h>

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

void multiply(int **mat1, int **mat2, int **matr) {
  for(size_t i = 0; i < N; i++) 
    for(size_t j = 0; j < N; j++)
      for(size_t k = 0; k < N; k++)
        matr[i][j] += mat1[i][k] * mat2[k][j]; 
}


int main(void) {
  srand(time(NULL));
  int **mat1, **mat2, **matr;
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
  fill_matrix(mat1);
  fill_matrix(mat2);
  puts("Processing...");
  clock_t start = clock();
  multiply(mat1, mat2, matr);
  clock_t end = clock();
  /*
  puts("MAT 1:");
  print_matrix(mat1);
  puts("MAT 2:");
  print_matrix(mat2);
  puts("RESULT:");
  print_matrix(matr);
  */
  printf("Time elapsed for single core matrix multiplication of %d elements: %.3lfs\n", N, (double)(end - start) / CLOCKS_PER_SEC);
  return 0;
}

