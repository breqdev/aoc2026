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

int count_neighbors(int adjacency[], int node) {
  for (int i = 0; i < MAX_NEIGHBORS; ++i) {
    if (adjacency[node * MAX_NEIGHBORS + i] == 0) {
      return i;
    }
  }

  return 4;  // full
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

int main(void) {
  FILE* file = fopen("input.txt", "r");

  int adjacency[NUM_LIGHTS * MAX_NEIGHBORS] = {0};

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
  // find a corner
  for (ptr = 0; ptr < NUM_LIGHTS; ++ptr) {
    if (count_neighbors(adjacency, ptr) == 2) {
      break;
    }
  }

  bool visited[NUM_LIGHTS] = {0};

  int last = -1;
  int last2 = -1;

  // advance along an edge until you find another corner
  while (true) {
    printf("visiting %d\n", ptr);
    visited[ptr] = true;

    int neighbors[4] = {0};
    get_neighbors(adjacency, ptr, neighbors);

    int next = 0;
    for (int i = 0; i < MAX_NEIGHBORS; ++i) {
      int candidate = neighbors[i];
      if (!candidate) {
        continue;
      }

      //   printf("looking at neighbor %d\n", candidate);
      if (visited[candidate]) {
        continue;
      }

      // check if we're doing a switchback
      int temp[4] = {0};
      bool is_switchback = false;
      get_neighbors(adjacency, candidate, temp);
      for (int j = 0; j < MAX_NEIGHBORS; ++j) {
        if (temp[j] == last2) {
          is_switchback = true;
        }
      }
      if (is_switchback) {
        printf("ignoring %d, switchback\n", candidate);
        continue;
      }

      int neighbor_count = count_unvisited(adjacency, visited, candidate);

      //   if (neighbor_count == 0) {
      //     // center???
      //     printf("%d\n", candidate);
      //     exit(0);
      //   }

      if (neighbor_count == 1) {
        // corner, rotate!

        next = candidate;
        break;  // always pick the corner
      }

      if (neighbor_count == 2) {
        // edge
        next = candidate;
      }
    }
    if (!next) {
      printf("%d\n", candidate);
      exit(0);
    }

    last2 = last;
    last = ptr;
    ptr = next;
  }

  fclose(file);
  return EXIT_SUCCESS;
}