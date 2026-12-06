#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LINE 200
#define NUM_LIGHTS 2500
#define MAX_NEIGHBORS 4
#define MAX_GRID_SIZE 200

void add_neighbor(int adjacency[], int node, int neighbor) {
  for (int i = 0; i < MAX_NEIGHBORS; ++i) {
    if (adjacency[node * MAX_NEIGHBORS + i] == neighbor) {
      // already existed
      return;
    }

    if (adjacency[node * MAX_NEIGHBORS + i] == 0) {
      // found a spot to insert
      adjacency[node * MAX_NEIGHBORS + i] = neighbor;
      return;
    }
  }

  exit(1);
}

int count_unvisited(int adjacency[], bool visited[], int node) {
  int count = 0;

  for (int i = 0; i < MAX_NEIGHBORS; ++i) {
    int neighbor = adjacency[node * MAX_NEIGHBORS + i];
    if (neighbor && !visited[neighbor]) {
      ++count;
    }
  }

  return count;
}

void get_neighbors(int adjacency[], int node, int neighbors[4]) {
  for (int i = 0; i < MAX_NEIGHBORS; ++i) {
    neighbors[i] = adjacency[node * MAX_NEIGHBORS + i];
  }
}

bool has_neighbor(int adjacency[], int node, int neighbor) {
  for (int i = 0; i < MAX_NEIGHBORS; ++i) {
    if (adjacency[node * MAX_NEIGHBORS + i] == neighbor) {
      return true;
    }
  }
  return false;
}

void grid_put(int grid[], int gx, int gy, int node) {
  grid[gy * MAX_GRID_SIZE + gx] = node;
}

int main(void) {
  // build adjacency list from file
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
  fclose(file);

  // track visited lights
  bool visited[NUM_LIGHTS] = {0};

  // trace a spiral until we reach the center
  // start by finding a corner
  int ptr;
  for (ptr = 0; ptr < NUM_LIGHTS; ++ptr) {
    if (count_unvisited(adjacency, visited, ptr) == 2) {
      break;
    }
  }

  char direction = 'e';

  // keep track of our last two node IDs,
  // this helps us detect/avoid switchbacks/zigzags -- spirals only!
  int last = -1;
  int last2 = -1;

  // keep track of our position in the grid
  int gx = 0;
  int gy = 0;

  while (true) {
    visited[ptr] = true;
    grid_put(grid, gx, gy, ptr);

    // if (ptr == 1 || ptr == 2 || ptr == 3 || ptr == 2026) {
    printf("%d -> (%d, %d)\n", ptr, gx, gy);
    // }

    switch (direction) {
      case 'e':
        ++gx;
        break;
      case 's':
        ++gy;
        break;
      case 'w':
        --gx;
        break;
      case 'n':
        --gy;
        break;
    }

    int neighbors[4] = {0};
    get_neighbors(adjacency, ptr, neighbors);

    int next = 0;
    for (int i = 0; i < MAX_NEIGHBORS; ++i) {
      int candidate = neighbors[i];
      if (!candidate) {
        continue;
      }

      if (visited[candidate]) {
        continue;
      }

      // check if we're doing a switchback
      if (has_neighbor(adjacency, candidate, last2)) {
        continue;
      }

      int neighbor_count = count_unvisited(adjacency, visited, candidate);

      if (neighbor_count == 1 || neighbor_count == 2) {
        // corner or edge

        if (neighbor_count == 1) {
          // rotate!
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
        }

        next = candidate;
        break;
      }
    }
    if (!next) {
      // no valid moves -- we must be at the center
      break;
    }

    last2 = last;
    last = ptr;
    ptr = next;
  }

  // we're currently 1 away from the center
  // the center is the only unvisited node remaining
  int neighbors[4] = {0};
  get_neighbors(adjacency, ptr, neighbors);
  for (int i = 0; i < MAX_NEIGHBORS; ++i) {
    int candidate = neighbors[i];
    if (!candidate || visited[candidate]) {
      continue;
    }

    ptr = candidate;

    grid_put(grid, gx, gy, ptr);
    printf("%d -> (%d, %d)\n", ptr, gx, gy);
    break;
  }

  return EXIT_SUCCESS;
}