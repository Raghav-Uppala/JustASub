#ifndef DASHBOARD_H
#define DASHBOARD_H

#include "graphics.h"

typedef struct game game_t;

typedef struct {
  button_t oxygen_pump;
  button_t pressure_valve;

  gauge_t oxygen;
  gauge_t pressure;
} dashboard_t;

void dashboard_render(game_t *game);

#endif
