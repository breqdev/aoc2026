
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
  int name;
  LocationType type;
  int x;
  int y;
  int ox;
  int oy;
  int depends1;
  int depends2;
} Location;

int populate_name_mapping(char* mapping[]) {
  FILE* file = fopen("input.txt", "r");

  char buffer[MAX_INPUT_LINE];

  int num_locations = 0;
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    char* name = strdup(strtok(buffer, " \n"));
    mapping[num_locations] = name;
    ++num_locations;
  }
  fclose(file);

  return num_locations;
}

int lookup_name(char* mapping[], char* name) {
  for (int i = 0; i < MAX_LOCATIONS; ++i) {
    if (mapping[i] && strcmp(mapping[i], name) == 0) {
      return i;
    }
  }
  return -1;
}

void print_location(Location* l, char* mapping[]) {
  switch (l->type) {
    case ABSOLUTE:
      printf("%d (%s) -> (%d, %d)\n", l->name, mapping[l->name], l->x, l->y);
      break;
    case RELATIVE:
      printf("%d (%s) -> %d (%s) + (%d, %d)\n", l->name, mapping[l->name],
             l->depends1, mapping[l->depends1], l->x, l->y);
      break;
    case BETWEEN:
      printf("%d (%s) -> %d (%s) and %d (%s)\n", l->name, mapping[l->name],
             l->depends1, mapping[l->depends1], l->depends2,
             mapping[l->depends2]);
  }
}

int read_locations(char* name_mapping[], Location locations[]) {
  FILE* file = fopen("input.txt", "r");

  char buffer[MAX_INPUT_LINE];
  int num_locations = 0;

  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    char* part1 = strtok(buffer, " \n");
    char* part2 = strtok(NULL, " \n");
    char* part3 = strtok(NULL, " \n");
    char* part4 = strtok(NULL, " \n");
    char* part5 = strtok(NULL, " \n");
    char* part6 = strtok(NULL, " \n");

    char* name = part1;

    if (strcmp(part2, "is") != 0) {
      exit(1);
    }

    if (strcmp(part3, "at") == 0) {
      char* coords = part4;

      char* x = strtok(coords, ",");
      char* y = strtok(NULL, ",");

      locations[num_locations] = (Location){
        name : lookup_name(name_mapping, name),
        type : ABSOLUTE,
        x : atoi(x),
        y : atoi(y),
        ox : 0,
        oy : 0,
        depends1 : 0,
        depends2 : 0,
      };
      ++num_locations;

    } else if (strcmp(part3, "between") == 0) {
      char* depend1 = part4;

      if (strcmp(part5, "and") != 0) {
        exit(1);
      }

      char* depend2 = part6;

      locations[num_locations] = (Location){
        name : lookup_name(name_mapping, name),
        type : BETWEEN,
        x : 0,
        y : 0,
        ox : 0,
        oy : 0,
        depends1 : lookup_name(name_mapping, depend1),
        depends2 : lookup_name(name_mapping, depend2),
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
        name : lookup_name(name_mapping, name),
        type : RELATIVE,
        x : 0,
        y : 0,
        ox : atoi(x),
        oy : atoi(y),
        depends1 : lookup_name(name_mapping, depend),
        depends2 : 0,
      };
      ++num_locations;
    }
  }
  fclose(file);

  return num_locations;
}

int main(void) {
  char* name_mapping[MAX_LOCATIONS] = {0};
  Location locations[MAX_LOCATIONS] = {0};

  int num_nodes = populate_name_mapping(name_mapping);

  int num_locations = read_locations(name_mapping, locations);

  for (int i = 0; i < num_locations; ++i) {
    print_location(&locations[i], name_mapping);
  }

  int target_id = lookup_name(name_mapping, "SHOVEL");
  Location* target = &locations[target_id];

  while (target->type != ABSOLUTE) {
    for (int i = 0; i < num_locations; ++i) {
      Location* work = &locations[i];

      switch (work->type) {
        case ABSOLUTE:
          continue;
        case RELATIVE:
          Location* dependent = &locations[work->depends1];
          if (dependent->type == ABSOLUTE) {
            work->x = work->ox + dependent->x;
            work->y = work->oy + dependent->y;
            work->type = ABSOLUTE;
          }
          break;
        case BETWEEN:
          Location* left = &locations[work->depends1];
          Location* right = &locations[work->depends2];
          if (left->type == ABSOLUTE && right->type == ABSOLUTE) {
            work->x = (left->x + right->x) / 2;
            work->y = (left->y + right->y) / 2;
            work->type = ABSOLUTE;
          }
      }
    }
  }

  //   print_location(target, name_mapping);
  printf("%d,%d\n", target->x, target->y);

  return EXIT_SUCCESS;
}