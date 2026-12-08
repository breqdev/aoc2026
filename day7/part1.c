
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LINE 200
#define MAX_LOCATIONS 1000

typedef enum {
  ABSOLUTE,
  RELATIVE,
  BETWEEN,
} LocationType;

typedef struct {
  char* name;
  LocationType type;
  int x;
  int y;
  char* depends1;
  char* depends2;
} Location;

int main(void) {
  FILE* file = fopen("input.txt", "r");

  char buffer[MAX_INPUT_LINE];

  Location locations[MAX_LOCATIONS] = {0};
  int num_locations = 0;

  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    char* part1 = strtok(buffer, " \n");
    char* part2 = strtok(NULL, " \n");
    char* part3 = strtok(NULL, " \n");
    char* part4 = strtok(NULL, " \n");
    char* part5 = strtok(NULL, " \n");
    char* part6 = strtok(NULL, " \n");

    char* name = strdup(part1);

    if (strcmp(part2, "is") != 0) {
      exit(1);
    }

    if (strcmp(part3, "at") == 0) {
      char* coords = part4;

      char* x = strtok(coords, ",");
      char* y = strtok(NULL, ",");

      locations[num_locations] = (Location){
        name : name,
        type : ABSOLUTE,
        x : atoi(x),
        y : atoi(y),
        depends1 : NULL,
        depends2 : NULL,
      };
      ++num_locations;

    } else if (strcmp(part3, "between") == 0) {
      char* depend1 = part4;

      if (strcmp(part5, "and") != 0) {
        exit(1);
      }

      char* depend2 = part6;

      locations[num_locations] = (Location){
        name : name,
        type : BETWEEN,
        x : 0,
        y : 0,
        depends1 : strdup(depend1),
        depends2 : strdup(depend2),
      };
      ++num_locations;
    } else {
      char* coords = part3;

      if (strcmp(part4, "from") != 0) {
        exit(1);
      }

      char* depend = part5;

      char* x = strtok(coords, ",");
      char* y = strtok(NULL, ",");

      locations[num_locations] = (Location){
        name : name,
        type : RELATIVE,
        x : atoi(x),
        y : atoi(y),
        depends1 : strdup(depend),
        depends2 : NULL,
      };
      ++num_locations;
    }
  }
  fclose(file);

  for (int i = 0; i < num_locations; ++i) {
    printf("Location: %s\n", locations[i].name);
  }

  return EXIT_SUCCESS;
}