#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "world.h"
#include "settings.h"
#include "submarine.h"
#include "dashboard.h"
#include "sonar.h"
#include "ui.h"

typedef struct game {
  bool running;
  bool paused;
  bool run_start;
  bool run_end;

  SDL_Window *window;
  SDL_Renderer *renderer;
  TTF_Font *font;
  TTF_Font *font_large;

  settings_t settings;
  ui_t ui;
  submarine_t sub;
  dashboard_t dashboard;
  sonar_t sonar;
  world_t world;
} game_t;

void game_reset(game_t *game);

#endif
