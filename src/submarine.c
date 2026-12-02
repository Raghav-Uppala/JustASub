#include "submarine.h"
#include "game.h"
#include "graphics.h"

void submarine_init(game_t *game, submarine_t *sub) {
  *sub = (submarine_t) {
    .oxygen = 100.0,
    .pressure = 1.0,
    .hull = 1.0,
    .distance = 1.0,
    .speed = 15.0,
    .heading = 1.0,
    .oxygen_pump = false,
    .pressure_valve = false,
    .col_radius = 5.0
  };

  game->dashboard.oxygen = (gauge_t){
    .cx = 785,
    .cy = 251,
    .radius = 100,
    .thickness = 15,
    .bg = {0, 10, 0, 255},
    .fg = {0, 100, 0, 255},
    .texture = {0},
    .ttexture = {0},
    .text = "Oxygen"
  };

  game->dashboard.pressure = (gauge_t){
    .cx = 1108,
    .cy = 251,
    .radius = 100,
    .thickness = 15,
    .bg = {0, 10, 0, 255},
    .fg = {0, 100, 0, 255},
    .texture = {0},
    .ttexture = {0},
    .text = "Pressure"
  };

  game->dashboard.oxygen_pump = (button_t) {
    .rect = (SDL_Rect){700, 600, 200, 50},
    .text = "Pump Oxygen",
    .hovered = false,
    .texture = {0}, 
    .hcolor = (SDL_Color){30, 50, 65, 255},
    .ncolor = (SDL_Color){70, 100, 120, 255},
    .border = (SDL_Color){100, 130, 150, 255},
    .tcolor = (SDL_Color){255, 255, 255, 255}
  };

  game->dashboard.pressure_valve = (button_t) {
    .rect = (SDL_Rect){950, 600, 200, 50},
    .text = "Release Pressure",
    .hovered = false,
    .texture = {0}, 
    .hcolor = (SDL_Color){30, 50, 65, 255},
    .ncolor = (SDL_Color){70, 100, 120, 255},
    .border = (SDL_Color){100, 130, 150, 255},
    .tcolor = (SDL_Color){255, 255, 255, 255}
  };

  game->sonar = (sonar_t){
    .angle = 0.0,
    .speed = 90.0,
    .range = 200.0,
    .fade_time = 4.0,

    .center_x = 315,
    .center_y = 402,
    .radius = 260,

    .background = NULL
  };
}

void submarine_update(game_t *game, submarine_t *sub, double dt) {
  // Natural system changes

  sub->distance += sub->speed * dt;
  sub->pressure += 0.02 * (1.0 + 4.0 * pow(sub->oxygen / 100.0, 3)) * dt;
  sub->oxygen -= 3 * dt;

  // Player-controlled systems

  if (sub->oxygen_pump) {
    sub->oxygen += 4.0 * dt;
    sub->pressure += 0.08 * dt;
  }

  if (sub->pressure_valve) {
    sub->pressure -= 0.15 * dt;
    sub->oxygen -= 5.0 * dt;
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
    sub->hull -= 0.05 * dt;
  }

  if (sub->pressure > 2.0 ||
      sub->pressure < 0.5) {
    sub->hull -= 0.01 * (1 + sub->pressure) * dt;
  }

  if (sub->hull < 0.0) {
    sub->hull = 0.0;
    game->run_end = true;
    game->paused = true;
  }
  sub->distance += sub->speed * dt;
}
