#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdbool.h>

typedef struct game game_t; 

typedef struct {
  SDL_Texture *texture;
  int width;
  int height;
} texture_t;

typedef struct {
  SDL_Rect rect;
  const char *text;
  texture_t texture;
  bool hovered;
  SDL_Color hcolor; // color when highlighted
  SDL_Color ncolor; // color when not highlighted
  SDL_Color border; // color of border
  SDL_Color tcolor; // color of text 
} button_t;

typedef struct {
  SDL_Rect rect;

  button_t left;
  button_t right;

  const char *const *options;
  char *text;
  int count;
  int selected;

  SDL_Color bg;
  SDL_Color border;
  SDL_Color tcolor;
  SDL_Color hcolor;
  SDL_Color ncolor;
} selector_t;

typedef struct {
  SDL_Rect rect;
  const char *text;
  texture_t ttexture;
  texture_t texture;

  SDL_Color bg;
  SDL_Color fg;
  SDL_Color txt;

  int cx;
  int cy;
  double radius;
  double thickness;
} gauge_t;

void draw_text(game_t *game, TTF_Font *font, const char *text, int x,
               int y, SDL_Color color);

void draw_centered_text(game_t *game, TTF_Font *font, const char *text,
                        SDL_Rect rect, SDL_Color color);

void draw_rect(game_t *game, SDL_Rect rect, SDL_Color color);

void draw_progress_bar(game_t *game, SDL_Rect bounds, double progress,
                       SDL_Color fg, SDL_Color bg);

void draw_button(game_t *game, button_t *button, TTF_Font *font);

// Checks if the given coords are in the button or not

bool hover_button(game_t *game, button_t *button, int x, int y);

void selector_init(selector_t *selector);

void selector_layout(selector_t *selector);

void draw_selector(game_t *game, selector_t *selector, TTF_Font *font);

void click_selector(game_t *game, selector_t *setting, int x, int y,
                    int *option);

void draw_circle(game_t *game, int cx, int cy, int radius, SDL_Color color);

void draw_arc(game_t *game, int cx, int cy, float radius, float thickness,
              double start, double end, SDL_Color color);

void draw_centered_texture(game_t *game, button_t *button);

texture_t create_text_texture(game_t *game, TTF_Font *font, const char *text,
                         SDL_Color color);

void draw_gauge(game_t *game, gauge_t *gauge, double progress,
                const char *text);

#endif
