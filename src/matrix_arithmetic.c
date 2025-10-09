#include <stdio.h>
#include <stdlib.h>

int input(int **matrix, int *n, int *m) {
  if (scanf("%d %d", n, m) != 2 || *n <= 0 || *m <= 0) {
    return 0;
  }

  for (int i = 0; i < *n; i++) {
    for (int j = 0; j < *m; j++) {
      if (scanf("%d", &matrix[i][j]) != 1) {
        return 0;
      }
    }
  }
  return 1;
}

void output(int **matrix, int n, int m) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      printf("%d", matrix[i][j]);
      if (j < m - 1) {
        printf(" ");
      }
    }
    if (i < n - 1) {
      printf("\n");
    }
  }
}

int sum(int **matrix_first, int n_first, int m_first, int **matrix_second,
        int n_second, int m_second, int **matrix_result, int *n_result,
        int *m_result) {
  if (n_first != n_second || m_first != m_second) {
    return 0;
  }

  *n_result = n_first;
  *m_result = m_first;

  for (int i = 0; i < n_first; i++) {
    for (int j = 0; j < m_first; j++) {
      matrix_result[i][j] = matrix_first[i][j] + matrix_second[i][j];
    }
  }
  return 1;
}

int transpose(int **matrix, int n, int m, int **matrix_result, int *n_result,
              int *m_result) {
  *n_result = m;
  *m_result = n;

  for (int i = 0; i < m; i++) {
    for (int j = 0; j < n; j++) {
      matrix_result[i][j] = matrix[j][i];
    }
  }
  return 1;
}

int mul(int **matrix_first, int n_first, int m_first, int **matrix_second,
        int n_second, int m_second, int **matrix_result, int *n_result,
        int *m_result) {
  if (m_first != n_second) {
    return 0;
  }

  *n_result = n_first;
  *m_result = m_second;

  for (int i = 0; i < n_first; i++) {
    for (int j = 0; j < m_second; j++) {
      matrix_result[i][j] = 0;
      for (int k = 0; k < m_first; k++) {
        matrix_result[i][j] += matrix_first[i][k] * matrix_second[k][j];
      }
    }
  }
  return 1;
}

int **allocate_matrix(int n, int m) {
  int **matrix = (int **)malloc(n * sizeof(int *));
  if (matrix == NULL) {
    return NULL;
  }

  for (int i = 0; i < n; i++) {
    matrix[i] = (int *)malloc(m * sizeof(int));
    if (matrix[i] == NULL) {
      for (int j = 0; j < i; j++) {
        free(matrix[j]);
      }
      free(matrix);
      return NULL;
    }
  }
  return matrix;
}

void free_matrix(int **matrix, int n) {
  for (int i = 0; i < n; i++) {
    free(matrix[i]);
  }
  free(matrix);
}

int main() {
  int operation;
  if (scanf("%d", &operation) != 1 || operation < 1 || operation > 3) {
    printf("n/a");
    return 0;
  }

  if (operation == 1 || operation == 2) {
    // Operations with two matrices
    int n1, m1, n2, m2;

    // Read first matrix
    int **matrix1 = allocate_matrix(100, 100); // Temporary large allocation
    if (matrix1 == NULL) {
      printf("n/a");
      return 0;
    }

    if (!input(matrix1, &n1, &m1)) {
      free_matrix(matrix1, 100);
      printf("n/a");
      return 0;
    }

    // Reallocate to correct size
    int **temp1 = allocate_matrix(n1, m1);
    if (temp1 == NULL) {
      free_matrix(matrix1, 100);
      printf("n/a");
      return 0;
    }

    for (int i = 0; i < n1; i++) {
      for (int j = 0; j < m1; j++) {
        temp1[i][j] = matrix1[i][j];
      }
    }
    free_matrix(matrix1, 100);
    matrix1 = temp1;

    // Read second matrix
    int **matrix2 = allocate_matrix(100, 100);
    if (matrix2 == NULL) {
      free_matrix(matrix1, n1);
      printf("n/a");
      return 0;
    }

    if (!input(matrix2, &n2, &m2)) {
      free_matrix(matrix1, n1);
      free_matrix(matrix2, 100);
      printf("n/a");
      return 0;
    }

    // Reallocate to correct size
    int **temp2 = allocate_matrix(n2, m2);
    if (temp2 == NULL) {
      free_matrix(matrix1, n1);
      free_matrix(matrix2, 100);
      printf("n/a");
      return 0;
    }

    for (int i = 0; i < n2; i++) {
      for (int j = 0; j < m2; j++) {
        temp2[i][j] = matrix2[i][j];
      }
    }
    free_matrix(matrix2, 100);
    matrix2 = temp2;

    // Allocate result matrix
    int n_result, m_result;
    int **result = allocate_matrix(100, 100);
    if (result == NULL) {
      free_matrix(matrix1, n1);
      free_matrix(matrix2, n2);
      printf("n/a");
      return 0;
    }

    int success;
    if (operation == 1) {
      success =
          sum(matrix1, n1, m1, matrix2, n2, m2, result, &n_result, &m_result);
    } else {
      success =
          mul(matrix1, n1, m1, matrix2, n2, m2, result, &n_result, &m_result);
    }

    if (!success) {
      free_matrix(matrix1, n1);
      free_matrix(matrix2, n2);
      free_matrix(result, 100);
      printf("n/a");
      return 0;
    }

    // Reallocate result to correct size
    int **temp_result = allocate_matrix(n_result, m_result);
    if (temp_result == NULL) {
      free_matrix(matrix1, n1);
      free_matrix(matrix2, n2);
      free_matrix(result, 100);
      printf("n/a");
      return 0;
    }

    for (int i = 0; i < n_result; i++) {
      for (int j = 0; j < m_result; j++) {
        temp_result[i][j] = result[i][j];
      }
    }
    free_matrix(result, 100);
    result = temp_result;

    output(result, n_result, m_result);

    free_matrix(matrix1, n1);
    free_matrix(matrix2, n2);
    free_matrix(result, n_result);

  } else if (operation == 3) {
    // Transpose operation with one matrix
    int n, m;

    int **matrix = allocate_matrix(100, 100);
    if (matrix == NULL) {
      printf("n/a");
      return 0;
    }

    if (!input(matrix, &n, &m)) {
      free_matrix(matrix, 100);
      printf("n/a");
      return 0;
    }

    // Reallocate to correct size
    int **temp = allocate_matrix(n, m);
    if (temp == NULL) {
      free_matrix(matrix, 100);
      printf("n/a");
      return 0;
    }

    for (int i = 0; i < n; i++) {
      for (int j = 0; j < m; j++) {
        temp[i][j] = matrix[i][j];
      }
    }
    free_matrix(matrix, 100);
    matrix = temp;

    int n_result, m_result;
    int **result = allocate_matrix(m, n); // Transposed dimensions
    if (result == NULL) {
      free_matrix(matrix, n);
      printf("n/a");
      return 0;
    }

    transpose(matrix, n, m, result, &n_result, &m_result);
    output(result, n_result, m_result);

    free_matrix(matrix, n);
    free_matrix(result, n_result);
  }

  return 0;
}