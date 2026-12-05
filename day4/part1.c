#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

/**
 * Check the provided instructions against the barcode.
 *
 * Instructions are valid if they produce the barcode accurately,
 * where a '?' in the barcode may be matched as any color.
 *
 * If a '?' is present in the instructions, that position will not
 * be checked.
 */
bool check_instructions(char* barcode, char* instructions) {
  int barcode_length = strlen(barcode);
  int instructions_length = strlen(instructions);

  for (int i = 0; i < barcode_length; ++i) {
    char required = barcode[i];
    char printed = instructions[i % instructions_length];

    if (required != '?' && printed != '?' && required != printed) return false;
  }

  return true;
}

/**
 * Find the indices of '?' characters within the string.
 */
int find_wildcards(char* barcode, int limit, int positions[]) {
  int count = 0;

  for (int i = 0; i < limit; ++i) {
    if (barcode[i] == '?') {
      positions[count] = i;
      ++count;
    }
  }

  return count;
}

char colors[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

/**
 * Can instructions of the provided length produce the given barcode?
 *
 * This first tests if the first (length) characters of the barcode
 * can be used as instructions for the remaining parts, ignoring
 * any wildcards.
 *
 * Then, it tries to find a valid assignment of the wildcards in those
 * instructions that produces the barcode, assigning each in turn.
 */
bool check_instructions_length(char* barcode, int length) {
  int wildcard_posns[MAX_LEN] = {0};
  int num_wildcard = find_wildcards(barcode, length, wildcard_posns);

  char instructions[MAX_LEN] = {0};
  strncpy(instructions, barcode, length);

  if (!check_instructions(barcode, instructions)) {
    // instructions of this length cannot match,
    // regardless of the value of wildcards
    return false;
  }

  // in order, try to fill each wildcard in the instructions
  for (int wildcard = 0; wildcard < num_wildcard; ++wildcard) {
    bool filled = false;
    for (int candidate_color = 0; candidate_color < 6; ++candidate_color) {
      instructions[wildcard_posns[wildcard]] = colors[candidate_color];
      if (check_instructions(barcode, instructions)) {
        filled = true;
        break;
      }
    }

    if (!filled) {
      return false;
    }
  }

  return true;
}

/**
 * What is the smallest length of instructions that can produce
 * the provided barcode?
 */
int min_instructions_length(char* barcode) {
  for (int length = 1; length <= strlen(barcode); ++length) {
    if (check_instructions_length(barcode, length)) {
      return length;
    }
  }
}

int main(void) {
  FILE* file = fopen("input.txt", "r");

  long total = 0;

  char buffer[MAX_LEN];
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    // remove newline
    int len = strlen(buffer);
    buffer[len - 1] = '\0';
    total += min_instructions_length(buffer);
  }

  printf("%ld\n", total);

  fclose(file);
  return EXIT_SUCCESS;
}