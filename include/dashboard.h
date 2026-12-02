#ifndef DASHBOARD_H
#define DASHBOARD_H

#include "graphics.h"

typedef struct game game_t;

typedef struct {
  button_t oxygen_pump;
  button_t pressure_valve;
  button_t steer_left;
  button_t steer_right;

  gauge_t oxygen;
  gauge_t pressure;
} dashboard_t;

void dashboard_init(game_t *game);
void dashboard_render(game_t *game);

#endif
