#include "submarine.h"
#include "game.h"

void submarine_init(game_t *game, submarine_t *sub) {
  *sub = (submarine_t) {
    .oxygen = 100.0,
    .pressure = 1.0,
    .hull = 1.0,
    .distance = 1.0,
    .speed = 1.0,
    .heading = 1.0,
    .oxygen_pump = false,
    .pressure_valve = false
  };
}

void submarine_update(game_t *game, submarine_t *sub, double dt) {
  // Natural system changes

  sub->oxygen -= 0.8 * dt;
  sub->pressure += 0.02 * dt;

  // Player-controlled systems

  if (sub->oxygen_pump) {
    sub->oxygen += 4.0 * dt;
    sub->pressure += 0.08 * dt;
  }
  if (sub->pressure_valve) {
    sub->pressure -= 0.15 * dt;
    sub->oxygen -= 2.0 * dt;
  }
  if (sub->oxygen > 100.0) {
    sub->oxygen = 100.0;
  }
  if (sub->oxygen < 0.0) {
    sub->oxygen = 0.0;
  }

  if (sub->pressure < 0.0) {
    sub->pressure = 0.0;
  }

  if (sub->oxygen < 20.0) {
    sub->hull -= 3.0 * dt;
  }

  if (sub->pressure > 2.0 ||
      sub->pressure < 0.5) {
    sub->hull -= 5.0 * dt;
  }

  if (sub->hull < 0.0) {
    sub->hull = 0.0;
  }
  sub->distance += sub->speed * dt;
}
