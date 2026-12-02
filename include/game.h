#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <SDL2/SDL.h>

#include "settings.h"
#include "submarine.h"
#include "ui.h"

typedef struct game {
  bool running;

  SDL_Window *window;
  SDL_Renderer *renderer;

  settings_t settings;
  ui_t ui;
  submarine_t sub;
} game_t;

#endif
