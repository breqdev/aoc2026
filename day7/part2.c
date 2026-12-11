
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LINE 200
#define MAX_LOCATIONS 1000
#define MAX_EDGES 200

typedef enum {
  UNKNOWN,
  ABSOLUTE,
  RELATIVE,
  BETWEEN,
  BEYOND,
} LocationType;

typedef struct Location {
  int name;
  LocationType type;
  int x;
  int y;
  int ox;
  int oy;
  int depends1;
  int depends2;
  bool solved;
  struct Location* next;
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

void read_locations(char* name_mapping[], Location* locations[]) {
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

    if (strcmp(part2, "is") != 0) {
      exit(1);
    }

    Location* new = malloc(sizeof(Location));
    new->type = UNKNOWN;

    if (strcmp(part3, "at") == 0) {
      char* coords = part4;

      char* x = strtok(coords, ",");
      char* y = strtok(NULL, ",");

      *new = (Location){
        name : id,
        type : ABSOLUTE,
        x : atoi(x),
        y : atoi(y),
        ox : 0,
        oy : 0,
        depends1 : 0,
        depends2 : 0,
        solved : true,
        next : NULL,
      };
    } else if (strcmp(part3, "between") == 0) {
      char* depend1 = part4;

      if (strcmp(part5, "and") != 0) {
        exit(1);
      }

      char* depend2 = part6;

      *new = (Location){
        name : id,
        type : BETWEEN,
        x : 0,
        y : 0,
        ox : 0,
        oy : 0,
        depends1 : lookup_name(name_mapping, depend1),
        depends2 : lookup_name(name_mapping, depend2),
        solved : false,
        next : NULL,
      };
    } else {
      char* coords = part3;

      if (strcmp(part4, "from") != 0) {
        exit(1);
      }

      char* depend = part5;

      char* x = strtok(coords, ",");
      char* y = strtok(NULL, ",");

      *new = (Location){
        name : id,
        type : RELATIVE,
        x : 0,
        y : 0,
        ox : atoi(x),
        oy : atoi(y),
        depends1 : lookup_name(name_mapping, depend),
        depends2 : 0,
        solved : false,
        next : NULL,
      };
    }

    if (new->type != UNKNOWN) {
      if (locations[id] == NULL) {
        locations[id] = new;
      } else {
        Location* ptr = locations[id];
        while (ptr->next != NULL) ptr = ptr->next;
        ptr->next = new;
      }
    }
  }
  fclose(file);
}

int main(void) {
  char* name_mapping[MAX_LOCATIONS] = {0};
  Location* locations[MAX_LOCATIONS] = {0};

  int num_nodes = populate_name_mapping(name_mapping);

  read_locations(name_mapping, locations);

  printf("loaded locations\n");

  // double the relative ones
  for (int i = 0; i < num_nodes; ++i) {
    Location* work = locations[i];

    if (work == NULL) continue;

    while (true) {
      if (work->type == RELATIVE) {
        printf("inserting RELATIVE from %s to %s\n", name_mapping[work->name],
               name_mapping[work->depends1]);
        Location* new = malloc(sizeof(Location));
        *new = (Location){
          name : work->depends1,
          type : RELATIVE,
          x : 0,
          y : 0,
          ox : -work->ox,
          oy : -work->oy,
          depends1 : work->name,
          depends2 : 0,
          solved : false,
          next : NULL,
        };

        if (locations[work->depends1] == NULL) {
          locations[work->depends1] = new;
        } else {
          Location* ptr = locations[work->depends1];
          while (ptr->next != NULL) ptr = ptr->next;
          ptr->next = new;
        }
      }

      if (work->type == BETWEEN) {
        printf("inserting BEYOND from %s via %s to %s\n",
               name_mapping[work->depends1], name_mapping[work->name],
               name_mapping[work->depends2]);
        Location* new_left = malloc(sizeof(Location));
        *new_left = (Location){
          name : work->depends1,
          type : BEYOND,
          x : 0,
          y : 0,
          ox : 0,
          oy : 0,
          depends1 : work->depends2,
          depends2 : work->name,
          solved : false,
          next : NULL,
        };

        if (locations[work->depends1] == NULL) {
          locations[work->depends1] = new_left;
        } else {
          Location* ptr = locations[work->depends1];
          while (ptr->next != NULL) ptr = ptr->next;
          ptr->next = new_left;
        }

        printf("inserting BEYOND from %s via %s to %s\n",
               name_mapping[work->depends2], name_mapping[work->name],
               name_mapping[work->depends1]);
        Location* new_right = malloc(sizeof(Location));
        *new_right = (Location){
          name : work->depends2,
          type : BEYOND,
          x : 0,
          y : 0,
          ox : 0,
          oy : 0,
          depends1 : work->depends1,
          depends2 : work->name,
          solved : false,
          next : NULL,
        };

        if (locations[work->depends2] == NULL) {
          locations[work->depends2] = new_right;
        } else {
          Location* ptr = locations[work->depends2];
          while (ptr->next != NULL) ptr = ptr->next;
          ptr->next = new_right;
        }
      }

      if (work->next == NULL) {
        break;
      } else {
        work = work->next;
      }
    }
  }

  printf("doubled relative links\n");

  int target_id = lookup_name(name_mapping, "X");
  Location* target = locations[target_id];

  printf("found target\n");

  if (target == NULL) {
    printf("target is null\n");
    exit(1);
  }

  while (!target->solved) {
    int solved_this_iteration = 0;

    for (int i = 0; i < num_nodes; ++i) {
      Location* work = locations[i];

      if (work == NULL) {
        continue;
      }

      if (work->solved) {
        continue;
      }

      Location* ptr = work;

      while (true) {
        switch (ptr->type) {
          case ABSOLUTE:
            break;
          case RELATIVE:
            Location* dependent = locations[ptr->depends1];
            if (dependent != NULL && dependent->solved) {
              printf("solved %s (RELATIVE): defined relative to %s\n",
                     name_mapping[work->name], name_mapping[work->depends1]);
              work->x = ptr->ox + dependent->x;
              work->y = ptr->oy + dependent->y;
              work->solved = true;
              ++solved_this_iteration;
            }
            break;
          case BETWEEN:
            Location* left = locations[ptr->depends1];
            Location* right = locations[ptr->depends2];
            if (left != NULL && right != NULL && left->solved &&
                right->solved) {
              printf("solved %s (BETWEEN): defined relative to %s and %s\n",
                     name_mapping[work->name], name_mapping[work->depends1],
                     name_mapping[work->depends2]);
              work->x = (left->x + right->x) / 2;
              work->y = (left->y + right->y) / 2;
              work->solved = true;
              ++solved_this_iteration;
            }
            break;
          case BEYOND:
            Location* from = locations[ptr->depends1];
            Location* via = locations[ptr->depends2];
            if (from != NULL && via != NULL && from->solved && via->solved) {
              printf("solved %s (BEYOND): defined relative to %s and %s\n",
                     name_mapping[work->name], name_mapping[work->depends1],
                     name_mapping[work->depends2]);
              work->x = from->x + (via->x - from->x) * 2;
              work->y = from->y + (via->y - from->y) * 2;
              work->solved = true;
              ++solved_this_iteration;
            }
            break;
        }

        if (ptr->next == NULL) {
          break;
        } else {
          ptr = ptr->next;
        }
      }
    }

    if (solved_this_iteration == 0) {
      printf("failed to solve!\n");
      exit(1);
    }
  }

  printf("%d,%d\n", target->x, target->y);

  return EXIT_SUCCESS;
}