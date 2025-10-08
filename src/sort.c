#include <stdio.h>
#include <stdlib.h>

int read_array(int *arr, int n) {
  for (int i = 0; i < n; i++) {
    if (scanf("%d", &arr[i]) != 1) {
      return 0;
    }
  }
  return 1;
}

void sort_array(int *arr, int n) {
  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        int temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
      }
    }
  }
}

void print_array(int *arr, int n) {
  for (int i = 0; i < n; i++) {св
    printf("%d", arr[i]);
    if (i < n - 1) {
      printf(" ");
    }
  }
}

int main() {
  int n;

  if (scanf("%d", &n) != 1 || n <= 0) {
    printf("n/a");
    return 0;
  }

  int *arr = (int *)malloc(n * sizeof(int));
  if (arr == NULL) {
    printf("n/a");
    return 0;
  }

  if (!read_array(arr, n)) {
    printf("n/a");
    free(arr);
    return 0;
  }

  sort_array(arr, n);
  print_array(arr, n);

  free(arr);

  return 0;
}