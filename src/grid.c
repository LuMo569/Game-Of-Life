#include "grid.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// helper for array indexing
static int get_index(Grid *g, int x, int y) {
      return y * g->width + x;
}

Grid *create_grid(int w, int h) {
      Grid *grid = (Grid *)malloc(sizeof(Grid));
      if (grid == NULL)
            return NULL; // safety check

      grid->width = w;
      grid->height = h;

      int total_size = w * h;

      grid->cells = calloc(total_size, sizeof(uint8_t));
      grid->back_buffer = calloc(total_size, sizeof(uint8_t));

      // ------ SAFETY CHECK -------

      if (grid->cells == NULL || grid->back_buffer == NULL) {
            fprintf(stderr, "ERROR: could not allocate grid buffers\n");
            free(grid->cells);
            free(grid->back_buffer);
            free(grid);
            return NULL;
      }

      return grid;
}

void destroy_grid(Grid *g) {
      if (g == NULL)
            return; // extra safety
      free(g->back_buffer);
      free(g->cells);
      free(g);
}

void update_grid(Grid *g) {
      // LOGIC:
      // 1. any live cell with 2 or 3 neibours survives
      // 2. any dead cell with 3 neighbors becomes a live cell
      // 3. all other live cells die

      for (int y = 0; y < g->height; y++) {
            for (int x = 0; x < g->width; x++) {
                  int neighbor_count = 0;

                  // check the 3x3 "subgrid" around the cell
                  for (int dy = -1; dy <= 1; dy++) {
                        for (int dx = -1; dx <= 1; dx++) {
                              // skip the own cell
                              if (dx == 0 && dy == 0)
                                    continue;

                              int nx = x + dx; // neighbor x
                              int ny = y + dy; // neighbor y

                              // boundary check
                              if (nx >= 0 && nx < g->width && ny >= 0 && ny < g->height) {

                                    // looat up the neighbor and increment counter if alive
                                    if (g->cells[get_index(g, nx, ny)]) {
                                          neighbor_count++;
                                    }
                              }
                        }
                  }

                  // applying GoL rules/logic as defined above
                  int idx = get_index(g, x, y);
                  int is_alive = g->cells[idx];

                  if (is_alive) {
                        // rule 1
                        if (neighbor_count == 2 || neighbor_count == 3) {
                              g->back_buffer[idx] = 1;
                        } else {
                              g->back_buffer[idx] = 0;
                        }
                  } else { // rule 2
                        if (neighbor_count == 3) {
                              g->back_buffer[idx] = 1;
                        } else {
                              g->back_buffer[idx] = 0;
                        }
                  }
            }
      }

      // now swap the pointers -> make back_buffer -> cells (performance)
      uint8_t *temp = g->cells;
      g->cells = g->back_buffer;
      g->back_buffer = temp;
}
