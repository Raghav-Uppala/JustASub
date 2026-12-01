#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <SDL2/SDL.h>
#include <stdbool.h>

typedef struct game game_t; 

typedef struct {
  SDL_Rect rect;
  const char *label;
  bool hovered;
  SDL_Color hcolor; // color when highlighted
  SDL_Color ncolor; // color when not highlighted
  SDL_Color border; // color of border
} button_t;


void draw_rect(game_t *game, SDL_Rect rect, SDL_Color color);

void draw_progress_bar(game_t *game, SDL_Rect bounds, double progress,
                       SDL_Color fg, SDL_Color bg);

void draw_button(game_t *game, button_t *button);

// Checks if the given coords are in the button or not

bool hover_button(game_t *game, button_t *button, int x, int y);

#endif

