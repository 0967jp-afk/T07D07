#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void print_array(int *arr, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d", arr[i]);
    if (i < n - 1) {
      printf(" ");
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

  int matrix[MAX_SIZE][MAX_SIZE];

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (scanf("%d", &matrix[i][j]) != 1) {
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
    printf("\n");
  }

  int max_in_rows[rows];
  int min_in_cols[cols];

  for (int i = 0; i < rows; i++) {
    max_in_rows[i] = matrix[i][0];
    for (int j = 1; j < cols; j++) {
      if (matrix[i][j] > max_in_rows[i]) {
        max_in_rows[i] = matrix[i][j];
      }
    }
  }

  for (int j = 0; j < cols; j++) {
    min_in_cols[j] = matrix[0][j];
    for (int i = 1; i < rows; i++) {
      if (matrix[i][j] < min_in_cols[j]) {
        min_in_cols[j] = matrix[i][j];
      }
    }
  }

  print_array(max_in_rows, rows);
  printf("\n");
  print_array(min_in_cols, cols);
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

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      printf("%d", matrix[i * cols + j]);
      if (j < cols - 1) {
        printf(" ");
      }
    }
    printf("\n");
  }

  int max_in_rows[rows];
  int min_in_cols[cols];

  for (int i = 0; i < rows; i++) {
    max_in_rows[i] = matrix[i * cols + 0];
    for (int j = 1; j < cols; j++) {
      if (matrix[i * cols + j] > max_in_rows[i]) {
        max_in_rows[i] = matrix[i * cols + j];
      }
    }
  }

  for (int j = 0; j < cols; j++) {
    min_in_cols[j] = matrix[0 * cols + j];
    for (int i = 1; i < rows; i++) {
      if (matrix[i * cols + j] < min_in_cols[j]) {
        min_in_cols[j] = matrix[i * cols + j];
      }
    }
  }

  print_array(max_in_rows, rows);
  printf("\n");
  print_array(min_in_cols, cols);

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
      printf("\n");
    }

    int max_in_rows[rows];
    int min_in_cols[cols];

    for (int i = 0; i < rows; i++) {
      max_in_rows[i] = matrix[i][0];
      for (int j = 1; j < cols; j++) {
        if (matrix[i][j] > max_in_rows[i]) {
          max_in_rows[i] = matrix[i][j];
        }
      }
    }

    for (int j = 0; j < cols; j++) {
      min_in_cols[j] = matrix[0][j];
      for (int i = 1; i < rows; i++) {
        if (matrix[i][j] < min_in_cols[j]) {
          min_in_cols[j] = matrix[i][j];
        }
      }
    }

    print_array(max_in_rows, rows);
    printf("\n");
    print_array(min_in_cols, cols);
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
    printf("\n");
  }

  int max_in_rows[rows];
  int min_in_cols[cols];

  for (int i = 0; i < rows; i++) {
    max_in_rows[i] = matrix[i][0];
    for (int j = 1; j < cols; j++) {
      if (matrix[i][j] > max_in_rows[i]) {
        max_in_rows[i] = matrix[i][j];
      }
    }
  }

  for (int j = 0; j < cols; j++) {
    min_in_cols[j] = matrix[0][j];
    for (int i = 1; i < rows; i++) {
      if (matrix[i][j] < min_in_cols[j]) {
        min_in_cols[j] = matrix[i][j];
      }
    }
  }

  print_array(max_in_rows, rows);
  printf("\n");
  print_array(min_in_cols, cols);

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