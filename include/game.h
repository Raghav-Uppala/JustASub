#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

#include "settings.h"
#include "submarine.h"
#include "dashboard.h"
#include "sonar.h"
#include "ui.h"

typedef struct game {
  bool running;

  SDL_Window *window;
  SDL_Renderer *renderer;
  TTF_Font *font;

  settings_t settings;
  ui_t ui;
  submarine_t sub;
  dashboard_t dashboard;
  sonar_t sonar;
} game_t;

#endif
