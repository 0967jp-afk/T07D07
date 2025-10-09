#include <stdio.h>
#include <stdlib.h>

int read_matrix(int ***matrix, int *rows, int *cols) {
  // Пропускаем первое число (1)
  int dummy;
  if (scanf("%d", &dummy) != 1) {
    return 0;
  }

  // Читаем размеры матрицы
  if (scanf("%d %d", rows, cols) != 2 || *rows <= 0 || *cols <= 0) {
    return 0;
  }

  *matrix = (int **)malloc(*rows * sizeof(int *));
  if (*matrix == NULL) {
    return 0;
  }

  for (int i = 0; i < *rows; i++) {
    (*matrix)[i] = (int *)malloc(*cols * sizeof(int));
    if ((*matrix)[i] == NULL) {
      for (int j = 0; j < i; j++) {
        free((*matrix)[j]);
      }
      free(*matrix);
      return 0;
    }
  }

  for (int i = 0; i < *rows; i++) {
    for (int j = 0; j < *cols; j++) {
      if (scanf("%d", &(*matrix)[i][j]) != 1) {
        for (int k = 0; k < *rows; k++) {
          free((*matrix)[k]);
        }
        free(*matrix);
        return 0;
      }
    }
  }

  return 1;
}

int *calculate_row_sums(int **matrix, int rows, int cols) {
  int *row_sums = (int *)malloc(rows * sizeof(int));
  if (row_sums == NULL) {
    return NULL;
  }

  for (int i = 0; i < rows; i++) {
    row_sums[i] = 0;
    for (int j = 0; j < cols; j++) {
      row_sums[i] += matrix[i][j];
    }
  }

  return row_sums;
}

void sort_matrix_by_row_sums(int **matrix, int *row_sums, int rows) {
  for (int i = 0; i < rows - 1; i++) {
    for (int j = 0; j < rows - i - 1; j++) {
      if (row_sums[j] > row_sums[j + 1]) {
        int temp_sum = row_sums[j];
        row_sums[j] = row_sums[j + 1];
        row_sums[j + 1] = temp_sum;

        int *temp_row = matrix[j];
        matrix[j] = matrix[j + 1];
        matrix[j + 1] = temp_row;
      }
    }
  }
}

void print_matrix(int **matrix, int rows, int cols) {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      printf("%d", matrix[i][j]);
      if (j < cols - 1) {
        printf(" ");
      }
    }
    if (i < rows - 1) {
      printf("\n");
    }
  }
}

void free_matrix(int **matrix, int rows) {
  for (int i = 0; i < rows; i++) {
    free(matrix[i]);
  }
  free(matrix);
}

void matrix_sort() {
  int rows, cols;
  int **matrix = NULL;
  int *row_sums = NULL;

  if (!read_matrix(&matrix, &rows, &cols)) {
    printf("n/a");
    return;
  }

  row_sums = calculate_row_sums(matrix, rows, cols);
  if (row_sums == NULL) {
    free_matrix(matrix, rows);
    printf("n/a");
    return;
  }

  sort_matrix_by_row_sums(matrix, row_sums, rows);
  print_matrix(matrix, rows, cols);

  free(row_sums);
  free_matrix(matrix, rows);
}

int main() {
  matrix_sort();
  return 0;
}