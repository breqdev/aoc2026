#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUTTONS 100
#define MAX_INPUT_LENGTH 1000
#define BUTTON_MAX_DIGITS \
  10  // extra headroom for null terminator, octal, whatever
#define MAX_RESULTS 10000  // 0 to 9999

typedef enum {
  APPEND,
  MULTIPLY,
  DIVIDE,
  REPLACE,
  OCTAL,
  BACKSPACE,
} ButtonType;

typedef struct {
  ButtonType type;
  int arg1;
  int arg2;
} Button;

int apply_button(int input, Button button) {
  char str[BUTTON_MAX_DIGITS];  // scratch buffer for replace and octal

  switch (button.type) {
    case APPEND:
      return input * 10 + button.arg1;
    case MULTIPLY:
      return input * button.arg1;
    case DIVIDE:
      return input / button.arg1;
    case REPLACE:
      sprintf(str, "%d", input);
      for (int i = 0; i < BUTTON_MAX_DIGITS; ++i) {
        if (str[i] == button.arg1 + '0') {
          str[i] = button.arg2 + '0';
        }
      }
      return atoi(str);
    case OCTAL:
      sprintf(str, "%o", input);
      return atoi(str);
    case BACKSPACE:
      return input / 10;
    default:
      return -1;
  }
}

int parse_input(char* buffer, Button buttons[]) {
  int count = 0;

  const char* delims = "[] ";

  char* token = strtok(buffer, delims);

  while (token != NULL) {
    if ('0' <= token[0] && token[0] <= '9' && token[1] == '\0') {
      buttons[count].arg1 = token[0] - '0';
      buttons[count].type = APPEND;
      ++count;
    } else if (token[0] == '*' && '0' <= token[1] && token[1] <= '9' &&
               token[2] == '\0') {
      buttons[count].arg1 = token[1] - '0';
      buttons[count].type = MULTIPLY;
      ++count;
    } else if (token[0] == '/' && '0' <= token[1] && token[1] <= '9' &&
               token[2] == '\0') {
      buttons[count].arg1 = token[1] - '0';
      buttons[count].type = DIVIDE;
      ++count;
    } else if ('0' <= token[0] && token[0] <= '9' && token[1] == '-' &&
               token[2] == '>' && '0' <= token[3] && token[3] <= '9') {
      buttons[count].arg1 = token[0] - '0';
      buttons[count].arg2 = token[3] - '0';
      buttons[count].type = REPLACE;
      ++count;
    } else if (strcmp(token, "oct") == 0) {
      buttons[count].type = OCTAL;
      ++count;
    } else if (strcmp(token, "bksp") == 0) {
      buttons[count].type = BACKSPACE;
      ++count;
    } else if (token[0] == '\0' || (token[0] == '\n' && token[1] == '\0')) {
      // ignore
    } else {
      printf("failed to parse: %s\n", token);
    }

    token = strtok(NULL, delims);
  }

  return count;
}

int main(void) {
  FILE* file = fopen("input.txt", "r");

  Button buttons[MAX_BUTTONS] = {0};

  char buffer[MAX_INPUT_LENGTH];
  fgets(buffer, sizeof(buffer), file);
  int num_buttons = parse_input(buffer, buttons);

  int num_values_found = 1;  // start with a '0'
  int found_values[MAX_RESULTS] = {0};

  int num_to_explore = 1;  // start with a '0'
  int to_explore[MAX_RESULTS] = {0};

  while (num_to_explore > 0) {
    // pop a value off
    int exploring = to_explore[num_to_explore - 1];
    --num_to_explore;

    for (int btn = 0; btn < num_buttons; ++btn) {
      int result = apply_button(exploring, buttons[btn]);

      if (result > 9999) {
        continue;  // not valid
      }

      // do we already have this?
      bool found = false;
      for (int i = 0; i < num_values_found; ++i) {
        if (found_values[i] == result) {
          found = true;
          break;
        }
      }

      if (!found) {
        // look what we just found!
        found_values[num_values_found] = result;
        ++num_values_found;

        // let's explore it later
        to_explore[num_to_explore] = result;
        ++num_to_explore;
      }
    }
  }

  int total = 0;
  for (int i = 0; i < num_values_found; ++i) {
    total += found_values[i];
  }

  printf("%ld\n", total);

  fclose(file);
  return EXIT_SUCCESS;
}