#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 10000

int main(void) {
  FILE* file = fopen("input.txt", "r");

  char* seed;
  int password_start;
  int password_length;

  char buffer[128];
  fgets(buffer, sizeof(buffer), file);
  seed = strdup(buffer + 6);
  fgets(buffer, sizeof(buffer), file);
  password_start = atoi(buffer + 16);
  fgets(buffer, sizeof(buffer), file);
  password_length = atoi(buffer + 17);

  int required_length = password_start + password_length;
  char scratchpad[MAX_LEN] = {0};
  strcpy(scratchpad, seed);

  int last = strlen(scratchpad) - 1;
  scratchpad[last] = '\0';  // strip trailing newline

  printf("%s\n", scratchpad);

  int n = 1;
  while (strlen(scratchpad) < required_length) {
    int length = strlen(scratchpad);

    for (int i = 0; i < n; ++i) {
      int from = n + i - 1;
      int to = length + (n - i - 1);
      scratchpad[to] = scratchpad[from];
    }

    printf("%s\n", scratchpad);

    ++n;
  }

  char result[MAX_LEN] = {0};

  for (int i = 0; i < password_length; ++i) {
    result[i] = scratchpad[i + password_start - 1];
  }

  printf("%s\n", result);

  fclose(file);
  return EXIT_SUCCESS;
}