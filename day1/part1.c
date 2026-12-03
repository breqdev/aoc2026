#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
  FILE* file = fopen("input.txt", "r");

  uint16_t counts[1000] = {0};

  char buffer[1024];
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    uint16_t id = atoi(buffer);
    ++counts[id];
  }

  uint16_t largest_ids[3] = {0, 1, 2};

  for (uint16_t candidate_id = 0; candidate_id < 1000; ++candidate_id) {
    uint16_t candidate_count = counts[candidate_id];

    if (candidate_count > counts[largest_ids[0]]) {
      largest_ids[2] = largest_ids[1];
      largest_ids[1] = largest_ids[0];
      largest_ids[0] = candidate_id;
    } else if (candidate_count > counts[largest_ids[1]]) {
      largest_ids[2] = largest_ids[1];
      largest_ids[1] = candidate_id;
    } else if (candidate_count > counts[largest_ids[2]]) {
      largest_ids[2] = candidate_id;
    }
  }

  uint32_t result = largest_ids[0] * largest_ids[1] * largest_ids[2];

  printf("%ld\n", result);

  fclose(file);
  return EXIT_SUCCESS;
}