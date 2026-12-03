#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 200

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

  for (int side_length = 1; side_length < size; ++side_length) {
    for (int row_start = 0; row_start + side_length < size; ++row_start) {
      for (int col_start = 0; col_start + side_length < size; ++col_start) {
        uint8_t tl = board[row_start][col_start];
        uint8_t tr = board[row_start][col_start + side_length];
        uint8_t bl = board[row_start + side_length][col_start];
        uint8_t br = board[row_start + side_length][col_start + side_length];

        if (tl && tr && bl && br) {
          ++total;
        }
      }
    }
  }

  printf("%ld\n", total);

  fclose(file);
  return EXIT_SUCCESS;
}