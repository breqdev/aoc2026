#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 200

int main(void) {
  FILE* file = fopen("input.txt", "r");

  char board[MAX_SIZE][MAX_SIZE] = {0};

  char buffer[MAX_SIZE] = {0};

  int row = 0;
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    for (int col = 0; col < MAX_SIZE; ++col) {
      if (buffer[col] == '\0' || buffer[col] == '\n') {
        break;
      }
      board[row][col] = buffer[col];
    }
    ++row;
  }

  int grid_size = row;

  bool filled = true;
  while (filled) {
    filled = false;

    for (int row = 0; row < grid_size; ++row) {
      for (int col = 0; col < grid_size; ++col) {
        if (board[row][col] == '.') {
          // unknown! try to fill it in

          bool might_connect_up =
              (row > 0) &&
              (board[row - 1][col] != '#' && board[row - 1][col] != '-' &&
               board[row - 1][col] != 'L' && board[row - 1][col] != 'J');
          bool connects_up = (row > 0) && (board[row - 1][col] == '|' ||
                                           board[row - 1][col] == 'F' ||
                                           board[row - 1][col] == '7');

          bool might_connect_left =
              (col > 0) &&
              (board[row][col - 1] != '#' && board[row][col - 1] != '|' &&
               board[row][col - 1] != '7' && board[row][col - 1] != 'J');
          bool connects_left = (col > 0) && (board[row][col - 1] == '-' ||
                                             board[row][col - 1] == 'F' ||
                                             board[row][col - 1] == 'L');

          bool might_connect_down =
              (row < grid_size - 1) &&
              (board[row + 1][col] != '#' && board[row + 1][col] != '-' &&
               board[row + 1][col] != 'F' && board[row + 1][col] != '7');
          bool connects_down =
              (row < grid_size - 1) &&
              (board[row + 1][col] == '|' || board[row + 1][col] == 'L' ||
               board[row + 1][col] == 'J');

          bool might_connect_right =
              (col < grid_size - 1) &&
              (board[row][col + 1] != '#' && board[row][col + 1] != '|' &&
               board[row][col + 1] != 'F' && board[row][col + 1] != 'L');
          bool connects_right =
              (col < grid_size - 1) &&
              (board[row][col + 1] == '-' || board[row][col + 1] == '7' ||
               board[row][col + 1] == 'J');

          if ((!might_connect_left && !might_connect_right) ||
              (connects_up && connects_down)) {
            board[row][col] = '|';
          }

          if ((!might_connect_up && !might_connect_down) ||
              (connects_left && connects_right)) {
            board[row][col] = '-';
          }

          if ((!might_connect_up && !might_connect_left) ||
              (connects_down && connects_right)) {
            board[row][col] = 'F';
          }

          if ((!might_connect_up && !might_connect_right) ||
              (connects_down && connects_left)) {
            board[row][col] = '7';
          }

          if ((!might_connect_down && !might_connect_left) ||
              (connects_up && connects_right)) {
            board[row][col] = 'L';
          }

          if ((!might_connect_down && !might_connect_right) ||
              (connects_up && connects_left)) {
            board[row][col] = 'J';
          }

          if (board[row][col] != '.') {
            filled = true;
          }
        }
      }
    }
  }

  for (int row = 0; row < grid_size; ++row) {
    for (int col = 0; col < grid_size; ++col) {
      printf("%c", board[row][col]);
    }
    printf("\n");
  }

  long long total = 0;

  for (int row = 0; row < grid_size; ++row) {
    for (int col = 0; col < grid_size; ++col) {
      int posn_factor = 1 + row + 1000 * col;

      int value = 0;
      switch (board[row][col]) {
        case '|':
          value = 2;
          break;
        case '-':
          value = 3;
          break;
        case 'F':
          value = 5;
          break;
        case '7':
          value = 7;
          break;
        case 'L':
          value = 11;
          break;
        case 'J':
          value = 13;
          break;
      }

      total += posn_factor * value;
    }
  }

  printf("%ld\n", total);

  fclose(file);
  return EXIT_SUCCESS;
}