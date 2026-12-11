
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LINE 200
#define MAX_LOCATIONS 1000
#define MAX_EDGES 1000

typedef enum {
  UNKNOWN,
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
  bool solved;
} Location;

int lookup_name(char* mapping[], char* name) {
  for (int i = 0; i < MAX_LOCATIONS; ++i) {
    if (mapping[i] && strcmp(mapping[i], name) == 0) {
      return i;
    }
  }
  return -1;
}

int populate_name_mapping(char* mapping[]) {
  FILE* file = fopen("input.txt", "r");

  char buffer[MAX_INPUT_LINE];

  int num_locations = 0;
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    char* token = strtok(buffer, " \n");

    while (token != NULL) {
      if ('A' <= token[0] && token[0] <= 'Z') {
        if (lookup_name(mapping, token) == -1) {
          char* name = strdup(token);
          mapping[num_locations] = name;
          ++num_locations;
        }
      }

      token = strtok(NULL, " \n");
    }
  }
  fclose(file);

  return num_locations;
}

void print_location(Location* l, char* mapping[]) {
  switch (l->type) {
    case ABSOLUTE:
      printf("%d (%s) -> (%d, %d)\n", l->name, mapping[l->name], l->x, l->y);
      break;
    case RELATIVE:
      printf("%d (%s) -> %d (%s) + (%d, %d)\n", l->name, mapping[l->name],
             l->depends1, mapping[l->depends1], l->ox, l->oy);
      break;
    case BETWEEN:
      printf("%d (%s) -> %d (%s) and %d (%s)\n", l->name, mapping[l->name],
             l->depends1, mapping[l->depends1], l->depends2,
             mapping[l->depends2]);
  }
}

void read_locations(char* name_mapping[], Location locations[]) {
  FILE* file = fopen("input.txt", "r");

  char buffer[MAX_INPUT_LINE];
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    char* part1 = strtok(buffer, " \n");
    char* part2 = strtok(NULL, " \n");
    char* part3 = strtok(NULL, " \n");
    char* part4 = strtok(NULL, " \n");
    char* part5 = strtok(NULL, " \n");
    char* part6 = strtok(NULL, " \n");

    char* name = part1;
    int id = lookup_name(name_mapping, name);

    if (locations[id].type != UNKNOWN) {
      printf("Location %s already exists!\n", name);
      exit(1);
    }

    if (strcmp(part2, "is") != 0) {
      exit(1);
    }

    if (strcmp(part3, "at") == 0) {
      char* coords = part4;

      char* x = strtok(coords, ",");
      char* y = strtok(NULL, ",");

      locations[id] = (Location){
        name : id,
        type : ABSOLUTE,
        x : atoi(x),
        y : atoi(y),
        ox : 0,
        oy : 0,
        depends1 : 0,
        depends2 : 0,
        solved : true,
      };

    } else if (strcmp(part3, "between") == 0) {
      char* depend1 = part4;

      if (strcmp(part5, "and") != 0) {
        exit(1);
      }

      char* depend2 = part6;

      locations[id] = (Location){
        name : id,
        type : BETWEEN,
        x : 0,
        y : 0,
        ox : 0,
        oy : 0,
        depends1 : lookup_name(name_mapping, depend1),
        depends2 : lookup_name(name_mapping, depend2),
        solved : false,
      };
    } else {
      char* coords = part3;

      if (strcmp(part4, "from") != 0) {
        exit(1);
      }

      char* depend = part5;

      char* x = strtok(coords, ",");
      char* y = strtok(NULL, ",");

      locations[id] = (Location){
        name : id,
        type : RELATIVE,
        x : 0,
        y : 0,
        ox : atoi(x),
        oy : atoi(y),
        depends1 : lookup_name(name_mapping, depend),
        depends2 : 0,
        solved : false,
      };
    }
  }
  fclose(file);
}

void depends_on(int dependencies[], int dependent, int node) {
  for (int i = 0; i < MAX_EDGES; ++i) {
    if (dependencies[dependent * MAX_EDGES + i] == node) {
      // already existed
      return;
    }

    if (dependencies[dependent * MAX_EDGES + i] == 0) {
      // found a spot to insert
      dependencies[dependent * MAX_EDGES + i] = node;
      return;
    }
  }

  exit(1);
}

int main(void) {
  char* name_mapping[MAX_LOCATIONS] = {0};
  Location locations[MAX_LOCATIONS] = {0};

  int num_nodes = populate_name_mapping(name_mapping);

  read_locations(name_mapping, locations);

  for (int i = 0; i < num_nodes; ++i) {
    print_location(&locations[i], name_mapping);
  }

  int dependencies[MAX_LOCATIONS * MAX_LOCATIONS] = {0};

  for (int i = 0; i < num_nodes; ++i) {
    Location* work = &locations[i];

    switch (work->type) {
      case ABSOLUTE:
        continue;
      case RELATIVE:
        Location* neighbor = &locations[work->depends1];
        depends_on(dependencies, work->name, neighbor->name);
        depends_on(dependencies, neighbor->name, work->name);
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

  int target_id = lookup_name(name_mapping, "X");
  Location* target = &locations[target_id];

  while (!target->solved) {
    for (int i = 0; i < num_nodes; ++i) {
      Location* work = &locations[i];

      if (work->solved) {
        continue;
      }

      for (int j = 0; j < MAX_EDGES; ++j) {
        int candidate_id = dependencies[i * MAX_EDGES + j];
        Location* candidate = &locations[candidate_id];

        if (candidate->solved) {
          // we can solve ours based on candidate!
          if (work->type == RELATIVE && work->depends1 == candidate->name) {
            // we depend on it
            work->x = work->ox + candidate->x;
            work->y = work->oy + candidate->y;
            work->solved = true;
          }

          if (candidate->type == RELATIVE &&
              candidate->depends1 == work->name) {
            // it depends on us
            work->x = candidate->x - candidate->ox;
            work->y = candidate->y - candidate->oy;
            work->solved = true;
          }
        }
      }

      if (work->solved) {
        continue;
      }

      switch (work->type) {
        case ABSOLUTE:
          continue;
        case RELATIVE:
          Location* dependent = &locations[work->depends1];
          if (dependent->solved) {
            work->x = work->ox + dependent->x;
            work->y = work->oy + dependent->y;
            work->solved = true;
          }
          break;
        case BETWEEN:
          Location* left = &locations[work->depends1];
          Location* right = &locations[work->depends2];
          if (left->solved && right->solved) {
            work->x = (left->x + right->x) / 2;
            work->y = (left->y + right->y) / 2;
            work->solved = true;
          }
      }
    }
  }

  printf("%d,%d\n", target->x, target->y);

  return EXIT_SUCCESS;
}