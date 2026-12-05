#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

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

char* matching_instructions(char* input, int* num) {
  int length = strlen(input);
  if (length == 0) {
    // return one result: empty string
    char* result = (char*)malloc(1 * sizeof(char));
    result[0] = '\0';
    *num = 1;
    return result;
  }

  int num_after;
  char* results_after = matching_instructions(input + 1, &num_after);
  char* results = NULL;

  int stride = length + 1;
  int stride_after = stride - 1;

  if (input[0] != '?') {
    results = (char*)malloc(stride * num_after * sizeof(char));

    for (int i = 0; i < num_after; ++i) {
      *(results + (i * stride)) = input[0];
      strcpy(results + (i * stride + 1), results_after + (i * stride_after));
    }

    *num = num_after;
  } else {
    // any valid
    results = (char*)malloc(stride * num_after * 6 * sizeof(char));

    for (int i = 0; i < num_after; ++i) {
      for (int j = 0; j < 6; ++j) {
        int result_position = i * 6 + j;
        *(results + result_position * stride) = colors[j];
        strcpy(results + (result_position * stride) + 1,
               results_after + (i * stride_after));
      }
    }

    *num = num_after * 6;
  }

  free(results_after);
  return results;
}

int min_instructions(char* barcode) {
  for (int instructions_length = 1; instructions_length <= strlen(barcode);
       ++instructions_length) {
    // printf("%s: checking candidates of length %d\n",
    // barcode,instructions_length);

    char start_segment[MAX_LEN] = {0};
    strncpy(start_segment, barcode, instructions_length);

    // printf("%s: finding instructions matching %s\n", barcode,
    // start_segment);

    int num_candidates;
    char* candidates = matching_instructions(start_segment, &num_candidates);
    // printf("%s: found %d candidates\n", start_segment, num_candidates);

    for (int i = 0; i < num_candidates; ++i) {
      char* candidate = candidates + i * (instructions_length + 1);
      //   printf("%s: checking %s\n", barcode, candidate);

      if (check_instructions(barcode, candidate)) {
        printf("%s -> %s (len %d)\n", barcode, candidate, instructions_length);
        free(candidates);
        return instructions_length;
      }
    }

    free(candidates);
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
    // printf("checking %s\n", buffer);
    total += min_instructions(buffer);
  }

  printf("%ld\n", total);

  fclose(file);
  return EXIT_SUCCESS;
}