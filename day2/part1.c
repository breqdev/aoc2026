#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
  FILE* file = fopen("input.txt", "r");

  int c;

  uint8_t chars[256] = {[0 ... 255] = 255};

  chars['r'] = 0;
  chars['o'] = 1;
  chars['y'] = 2;
  chars['g'] = 3;
  chars['b'] = 4;
  chars['v'] = 5;

  int pos = 0;  // starting at R
  long total = 0;

  while ((c = fgetc(file)) != EOF) {
    // next instruction
    int next = chars[c];
    if (next == 255) continue;

    int distance = (next - pos);
    if (distance <= 0) distance += 6;

    pos = next;
    total += distance;
  }

  printf("%ld\n", total);

  fclose(file);
  return EXIT_SUCCESS;
}