#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100000

bool check_instructions(char* barcode, char* instructions) {
  int barcode_length = strlen(barcode);
  int instructions_length = strlen(instructions);

  for (int i = 0; i < barcode_length; ++i) {
    char required = barcode[i];
    char printed = instructions[i % instructions_length];

    if (required != '?' && required != printed) return false;
  }

  return true;
}

char colors[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
int min_instructions(char* barcode) {
  for (int instructions_length = 1; instructions_length <= strlen(barcode);
       ++instructions_length) {
    int num_wildcard = 0;

    for (int i = 0; i < instructions_length; ++i) {
      if (barcode[i] == '?') {
        ++num_wildcard;
      }
    }

    char instructions[MAX_LEN] = {0};
    int num_permutations = pow(6, num_wildcard);

    for (int permutation = 0; permutation < num_permutations; ++permutation) {
      // fill in instruction
      int wildcard_pos = 0;
      for (int i = 0; i < instructions_length; ++i) {
        if (barcode[i] == '?') {
          int color_idx = (int)(permutation / pow(6, wildcard_pos)) % 6;
          instructions[i] = colors[color_idx];
          ++wildcard_pos;
        } else {
          instructions[i] = barcode[i];
        }
      }

      // test instruction
      if (check_instructions(barcode, instructions)) {
        return instructions_length;
      }
    }
  }
}

int main(void) {
  FILE* file = fopen("input.txt", "r");

  char buffer[MAX_LEN] = {0};

  int c;
  int pos = 0;
  while ((c = fgetc(file)) != EOF) {
    if (c != '\n') {
      buffer[pos] = c;
      ++pos;
    }
  }

  printf("%ld\n", min_instructions(buffer));

  fclose(file);
  return EXIT_SUCCESS;
}