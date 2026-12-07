#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LINE 200
#define NUM_LIGHTS 2500
#define MAX_NEIGHBORS 4
#define MAX_GRID_SIZE 200

typedef struct {
  int x;
  int y;
} Point;

void move_point(Point* p, char direction) {
  switch (direction) {
    case 'e':
      ++p->x;
      break;
    case 's':
      ++p->y;
      break;
    case 'w':
      --p->x;
      break;
    case 'n':
      --p->y;
      break;
  }
}

void rotate(char* direction) {
  switch (*direction) {
    case 'e':
      *direction = 's';
      break;
    case 's':
      *direction = 'w';
      break;
    case 'w':
      *direction = 'n';
      break;
    case 'n':
      *direction = 'e';
      break;
  }
}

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

void grid_put(int grid[], Point p, int node) {
  grid[p.y * MAX_GRID_SIZE + p.x] = node;
}

int grid_get(int grid[], Point p) { return grid[p.y * MAX_GRID_SIZE + p.x]; }

Point grid_find(int grid[], int node) {
  for (int x = 0; x < MAX_GRID_SIZE; ++x) {
    for (int y = 0; y < MAX_GRID_SIZE; ++y) {
      Point p = {x : x, y : y};
      if (grid_get(grid, p) == node) {
        return p;
      }
    }
  }
}

int grid_size(int grid[]) {
  for (int x = 0; x < MAX_GRID_SIZE; ++x) {
    Point p = {x : x, y : 0};
    if (grid_get(grid, p) == 0) {
      return x;
    }
  }
}

void grid_transpose(int grid[]) {
  int size = grid_size(grid);
  for (int x = 0; x < size; ++x) {
    for (int y = x + 1; y < size; ++y) {
      Point p_a = {x : x, y : y};
      Point p_b = {x : y, y : x};
      int a = grid_get(grid, p_a);
      int b = grid_get(grid, p_b);
      grid_put(grid, p_a, b);
      grid_put(grid, p_b, a);
    }
  }
}

void grid_flip_x(int grid[]) {
  int size = grid_size(grid);
  for (int y = 0; y < size; ++y) {
    for (int x = 0; x < size / 2; ++x) {
      Point p_a = {x : x, y : y};
      Point p_b = {x : size - x - 1, y : y};
      int a = grid_get(grid, p_a);
      int b = grid_get(grid, p_b);
      grid_put(grid, p_a, b);
      grid_put(grid, p_b, a);
    }
  }
}

void grid_rotate_right(int grid[]) {
  grid_transpose(grid);
  grid_flip_x(grid);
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
  Point p = {x : 0, y : 0};

  while (true) {
    visited[ptr] = true;
    grid_put(grid, p, ptr);

    printf("%d -> (%d, %d)\n", ptr, p.x, p.y);

    move_point(&p, direction);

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
          rotate(&direction);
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

    grid_put(grid, p, ptr);
    printf("%d -> (%d, %d)\n", ptr, p.x, p.y);
    break;
  }

  // check each of 8 possible orientations, to find the correct one
  for (int i = 0; i < 8; ++i) {
    Point p1 = grid_find(grid, 1);
    Point p2 = grid_find(grid, 2);
    Point p3 = grid_find(grid, 3);

    // check if it works
    if (p1.x - p2.x == 47 - 29 && p1.y - p2.y == 30 - 59 &&
        p1.x - p3.x == 47 - 56 && p1.y - p3.y == 30 - 35) {
      break;
    }

    grid_rotate_right(grid);

    if (i == 3) {
      grid_flip_x(grid);
    }
  }

  // apply translation as needed
  // (no need to actually apply it into our grid)
  Point p1 = grid_find(grid, 1);
  int offset_x = 47 - p1.x;
  int offset_y = 30 - p1.y;

  Point p2026 = grid_find(grid, 2026);
  printf("%d,%d\n", p2026.x + offset_x, p2026.y + offset_y);

  return EXIT_SUCCESS;
}