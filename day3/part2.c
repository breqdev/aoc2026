#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 200

bool get_board(uint8_t board[][MAX_SIZE], int size, int x, int y) {
  if (x < 0 || y < 0 || x >= size || y >= size) {
    return false;
  }

  return board[y][x];
}

int main(void) {
  FILE* file = fopen("input.txt", "r");

  uint8_t board[MAX_SIZE][MAX_SIZE] = {0};

  char buffer[MAX_SIZE] = {0};

  int row = 0;
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    for (int col = 0; col < MAX_SIZE; ++col) {
      if (buffer[col] == '#') {
        board[row][col] = 1;
      }
    }
    ++row;
  }

  int size = row;
  int total = 0;

  for (int y = 0; y < size; ++y) {
    for (int x = 0; x < size; ++x) {
      for (int a = 1; a < size; ++a) {
        for (int b = 0; b < size; ++b) {
          uint8_t tl = get_board(board, size, x, y);
          uint8_t tr = get_board(board, size, x + a, y + b);
          uint8_t bl = get_board(board, size, x - b, y + a);
          uint8_t br = get_board(board, size, x + a - b, y + a + b);

          if (tl && tr && bl && br) {
            // printf("x: %d, y: %d, a: %d, b: %d\n", x, y, a, b);
            ++total;
          }
        }
      }
    }
  }

  printf("%ld\n", total);

  fclose(file);
  return EXIT_SUCCESS;
}