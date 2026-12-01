#ifndef SETTINGS_H
#define SETTINGS_H

#include <stdbool.h>
#include <SDL2/SDL.h>

typedef struct game game_t; 

typedef struct {
  int screen_width;
  int screen_height;
  int max_width;
  int max_height;
  int fps;
  bool vsync;
  bool fullscreen;
  double volume;
  int difficulty;
} settings_t;

// Adds default settings for every field

void settings_default(settings_t *settings);

// Sets the resolution for the screen

void set_resolution(game_t *game, int width, int height);

// Sets the max resolution for the screen (prolly deprecated atp lmao)

void set_max_resolution(game_t *game, int width, int height);

// toggles fullscreen using SDL2

void set_fullscreen(game_t *game, bool fullscreen);

#endif
