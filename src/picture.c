#include <stdio.h>

#define N 15
#define M 13

void transform(int *buf, int **matr, int n, int m);
void make_picture(int **picture, int n, int m);
void reset_picture(int **picture, int n, int m);

int main() {
   int picture_data[N][M];
   int *picture[N];
   transform((int *)picture_data, picture, N, M);

   make_picture(picture, N, M);
   return 0;
}

void make_picture(int **picture, int n, int m) {
   int frame_w[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
   int frame_h[] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
   int tree_trunk[] = { 7, 7, 7, 7 };
   int tree_foliage[] = { 3, 3, 3, 3 };
   int sun_data[6][5] = { { 0, 6, 6, 6, 6 }, 
                          { 0, 0, 6, 6, 6 }, 
                          { 0, 0, 6, 6, 6 },
                          { 0, 6, 0, 0, 6 },
                          { 0, 0, 0, 0, 0 },
                          { 0, 0, 0, 0, 0 } };

   reset_picture(picture, n, m);

   int length_frame_w = sizeof(frame_w) / sizeof(frame_w[0]);
   
   for (int i = 0; i < length_frame_w; i++) {
      picture[0][i] = frame_w[i];
      picture[n-1][i] = frame_w[i];
   }

   for (int i = 0; i < n; i++) {
      picture[i][0] = frame_h[i];
      picture[i][m-1] = frame_h[i];
   }

   for (int i = 0; i < n; i++) {
      picture[i][6] = 1;
   }

   // Используем tree_foliage для рисования листвы дерева
   int foliage_coords[12][2] = {
      {2,3}, {2,4},
      {3,2}, {3,3}, {3,4}, {3,5},
      {4,2}, {4,3}, {4,4}, {4,5},
      {5,3}, {5,4}
   };

   for (int i = 0; i < 12; i++) {
      int x = foliage_coords[i][0];
      int y = foliage_coords[i][1];
      picture[x][y] = tree_foliage[i % 4];
   }

   // Используем tree_trunk для рисования ствола дерева
   int trunk_coords[10][2] = {
      {6,3}, {6,4},
      {8,3}, {8,4},
      {9,3}, {9,4},
      {10,2}, {10,3}, {10,4}, {10,5}
   };

   for (int i = 0; i < 10; i++) {
      int x = trunk_coords[i][0];
      int y = trunk_coords[i][1];
      picture[x][y] = tree_trunk[i % 4];
   }

   // Рисуем солнце используя sun_data
   for (int i = 0; i < 6; i++) {
      for (int j = 0; j < 5; j++) {
         if (sun_data[i][j] != 0) {
            picture[1 + i][7 + j] = sun_data[i][j];
         }
      }
   }

   // Выводим картинку
   for (int i = 0; i < n; i++) {
      for (int j = 0; j < m; j++) {
         printf("%d", picture[i][j]);
         if (j < m - 1) {
            printf(" ");
         }
      }
      if (i < n - 1) {
         printf("\n");
      }
   }
}

void reset_picture(int **picture, int n, int m) {
   for (int i = 0; i < n; i++) {
      for (int j = 0; j < m; j++) {
         picture[i][j] = 0;
      }  
   }
}

void transform(int *buf, int **matr, int n, int m) {  
   for(int i = 0; i < n; i++) {
      matr[i] = buf + i * m;
   }
}