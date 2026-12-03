#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
  FILE* file = fopen("input.txt", "r");

  int c;

  int char_counts[256] = {0};

  while ((c = fgetc(file)) != EOF) {
    ++char_counts[c];
  }

  int counts[6] = {
      char_counts['r'], char_counts['o'], char_counts['y'],
      char_counts['g'], char_counts['b'], char_counts['v'],
  };

  int order[6] = {0, 5, 4, 3, 2, 1};

  // Program can be assembled as:
  //   for (int i = 0; i < counts[0]; ++i) {
  //     printf("r");
  //   }
  //   for (int i = 0; i < counts[5]; ++i) {
  //     printf("v");
  //   }
  //   for (int i = 0; i < counts[4]; ++i) {
  //     printf("b");
  //   }
  //   for (int i = 0; i < counts[3]; ++i) {
  //     printf("g");
  //   }
  //   for (int i = 0; i < counts[2]; ++i) {
  //     printf("y");
  //   }
  //   for (int i = 0; i < counts[1]; ++i) {
  //     printf("o");
  //   }
  //   printf("\n");

  int total = 0;
  int pos = 0;

  for (int i = 0; i < 6; ++i) {
    int next = order[i];
    if (counts[next]) {
      int distance = (next - pos);
      if (distance <= 0) distance += 6;

      // transition from previous letter to this letter
      total += distance;
      // loop as many times as we can on this letter
      total += (counts[next] - 1) * 6;

      pos = next;
    }
  }

  printf("%ld\n", total);

  fclose(file);
  return EXIT_SUCCESS;
}