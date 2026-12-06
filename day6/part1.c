#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LINE 100
#define NUM_LIGHTS 2000
#define MAX_NEIGHBORS 4
#define MAX_GRID_SIZE 100

bool add_neighbor(int adjacency[], int node, int neighbor) {
  for (int i = 0; i < MAX_NEIGHBORS; ++i) {
    if (adjacency[node * MAX_NEIGHBORS + i] == neighbor) {
      // already existed
      return true;
    }

    if (adjacency[node * MAX_NEIGHBORS + i] == 0) {
      // found a spot to insert
      adjacency[node * MAX_NEIGHBORS + i] = neighbor;
      return true;
    }
  }

  return false;  // failure
}

int count_neighbors(int adjacency[], int node) {
  for (int i = 0; i < MAX_NEIGHBORS; ++i) {
    if (adjacency[node * MAX_NEIGHBORS + i] == 0) {
      return i;
    }
  }

  return 4;  // full
}

void get_neighbors(int adjacency[], int node, int neighbors[4]) {
  for (int i = 0; i < MAX_NEIGHBORS; ++i) {
    neighbors[i] = adjacency[node * MAX_NEIGHBORS + i];
  }
}

void grid_put(int grid[], int gx, int gy, int node) {
  grid[gy * MAX_GRID_SIZE + gx] = node;
}

int grid_get(int grid[], int gx, int gy) {
  return grid[gy * MAX_GRID_SIZE + gx];
}

int main(void) {
  FILE* file = fopen("input.txt", "r");

  int adjacency[NUM_LIGHTS * MAX_NEIGHBORS] = {0};

  int grid[MAX_GRID_SIZE * MAX_GRID_SIZE] = {0};

  char buffer[MAX_INPUT_LINE];
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    char* token = strtok(buffer, "-");

    int node = atoi(token);

    token = strtok(NULL, ",");

    while (token != NULL) {
      int neighbor = atoi(token);

      add_neighbor(adjacency, node, neighbor);
      add_neighbor(adjacency, neighbor, node);

      token = strtok(NULL, ",");
    }
  }

  int ptr;
  int last = -1;
  // find a corner
  for (ptr = 0; ptr < NUM_LIGHTS; ++ptr) {
    if (count_neighbors(adjacency, ptr) == 2) {
      break;
    }
  }

  int start = ptr;

  // grid position tracking
  int gx = 0;
  int gy = 0;
  char direction = 'e';

  int steps = 1;
  int side_length = -1;

  // advance along an edge until you find another corner
  while (true) {
    grid_put(grid, gx, gy, ptr);

    // printf("%d -> (%d, %d)\n", ptr, gx, gy);

    switch (direction) {
      case 'e':
        gx += 1;
        break;
      case 's':
        gy += 1;
        break;
      case 'w':
        gx -= 1;
        break;
      case 'n':
        gy -= 1;
        break;
    }

    int neighbors[4];
    get_neighbors(adjacency, ptr, neighbors);
    int next;

    for (next = 0; next < MAX_NEIGHBORS; ++next) {
      if (neighbors[next] == last) {
        continue;  // don't backtrack
      }

      int neighbor_count = count_neighbors(adjacency, neighbors[next]);
      if (neighbor_count == 2) {
        // corner, rotate!

        if (side_length == -1) {
          side_length = steps + 1;
        }

        switch (direction) {
          case 'e':
            direction = 's';
            break;
          case 's':
            direction = 'w';
            break;
          case 'w':
            direction = 'n';
            break;
          case 'n':
            direction = 'e';
            break;
        }

        break;
      }

      if (neighbor_count == 3) {
        // edge
        break;
      }
    }

    last = ptr;
    ptr = neighbors[next];
    ++steps;

    if (ptr == start) {
      break;
    }
  }

  for (int x = 0; x < side_length; ++x) {
    for (int y = 0; y < side_length; ++y) {
      int value = grid_get(grid, x, y);
      printf("%d ", value);
    }
    printf("\n");
  }

  fclose(file);
  return EXIT_SUCCESS;
}