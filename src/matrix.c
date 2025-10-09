#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void print_matrix_general(int *data, int rows, int cols, int is_static) {
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (is_static) {
        printf("%d", *((int *)data + i * MAX_SIZE + j));
      } else {
        printf("%d", data[i * cols + j]);
      }
      if (j < cols - 1) {
        printf(" ");
      }
    }
    if (i < rows - 1) {
      printf("\n");
    }
  }
}

void static_allocation() {
  int rows, cols;
  if (scanf("%d %d", &rows, &cols) != 2 || rows <= 0 || cols <= 0 ||
      rows > MAX_SIZE || cols > MAX_SIZE) {
    printf("n/a");
    return;
  }

  static int matrix[MAX_SIZE][MAX_SIZE];

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (scanf("%d", &matrix[i][j]) != 1) {
        printf("n/a");
        return;
      }
    }
  }

  print_matrix_general((int *)matrix, rows, cols, 1);
}

void dynamic_allocation_single_array() {
  int rows, cols;
  if (scanf("%d %d", &rows, &cols) != 2 || rows <= 0 || cols <= 0) {
    printf("n/a");
    return;
  }

  int *matrix = (int *)malloc(rows * cols * sizeof(int));
  if (matrix == NULL) {
    printf("n/a");
    return;
  }

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (scanf("%d", &matrix[i * cols + j]) != 1) {
        free(matrix);
        printf("n/a");
        return;
      }
    }
  }

  print_matrix_general(matrix, rows, cols, 0);
  free(matrix);
}

void dynamic_allocation_array_of_pointers() {
  int rows, cols;
  int **matrix = NULL;
  int success = 1;

  if (scanf("%d %d", &rows, &cols) != 2 || rows <= 0 || cols <= 0) {
    printf("n/a");
    return;
  }

  matrix = (int **)malloc(rows * sizeof(int *));
  if (matrix == NULL) {
    printf("n/a");
    return;
  }

  for (int i = 0; i < rows && success; i++) {
    matrix[i] = (int *)malloc(cols * sizeof(int));
    if (matrix[i] == NULL) {
      success = 0;
    }
  }

  if (success) {
    for (int i = 0; i < rows && success; i++) {
      for (int j = 0; j < cols && success; j++) {
        if (scanf("%d", &matrix[i][j]) != 1) {
          success = 0;
        }
      }
    }
  }

  if (!success) {
    printf("n/a");
  } else {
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

  if (matrix != NULL) {
    for (int i = 0; i < rows; i++) {
      if (matrix[i] != NULL) {
        free(matrix[i]);
      }
    }
    free(matrix);
  }
}

void dynamic_allocation_pointer_to_array() {
  int rows, cols;
  if (scanf("%d %d", &rows, &cols) != 2 || rows <= 0 || cols <= 0) {
    printf("n/a");
    return;
  }

  int(*matrix)[cols] = (int(*)[cols])malloc(rows * sizeof(*matrix));
  if (matrix == NULL) {
    printf("n/a");
    return;
  }

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (scanf("%d", &matrix[i][j]) != 1) {
        free(matrix);
        printf("n/a");
        return;
      }
    }
  }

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

  free(matrix);
}

int main() {
  int choice;

  if (scanf("%d", &choice) != 1 || choice < 1 || choice > 4) {
    printf("n/a");
    return 0;
  }

  switch (choice) {
  case 1:
    static_allocation();
    break;
  case 2:
    dynamic_allocation_single_array();
    break;
  case 3:
    dynamic_allocation_array_of_pointers();
    break;
  case 4:
    dynamic_allocation_pointer_to_array();
    break;
  }

  return 0;
}