#ifndef GRID_H
#define GRID_H

#include <stdint.h>
typedef struct {
      int width;
      int height;
      uint8_t *cells;
      uint8_t *back_buffer;
} Grid;

Grid *create_grid(int w, int h);

void destroy_grid(Grid *g);

void update_grid(Grid *g);

#endif
