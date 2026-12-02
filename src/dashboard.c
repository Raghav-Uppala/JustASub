#include <stdio.h>

#include "dashboard.h"
#include "graphics.h"
#include "game.h"

void dashboard_init(game_t *game) {
  return;
}
void draw_centered_text(game_t *game, TTF_Font *font, const char *text,
                        SDL_Rect rect, SDL_Color color);

void dashboard_render(game_t *game) {
  SDL_Color panel = {25, 40, 50, 255};

  TTF_Font *font = TTF_OpenFont("assets/fonts/regular.ttf",
                                24 * game->settings.supersample);
  
  if (!font) {
    fprintf(stderr, "Font error: %s\n", TTF_GetError());
  }

  char text[32];

  // Info bar
  draw_rect(game, (SDL_Rect){20, 20, 1240, 64}, panel);

  //draw_arc(game, 300, 300, 100, 15, 135, 405, (SDL_Color){0, 10, 0, 255});
  //draw_arc(game, 300, 300, 100, 15, 135, 225, (SDL_Color){0, 100, 0, 255});

  // Sonar
  draw_rect(game, (SDL_Rect){20, 104, 590, 596}, panel);

  // Oxygen
  draw_rect(game, (SDL_Rect){632, 104, 306, 294}, panel);
  snprintf(text, sizeof(text), "%f", game->sub.oxygen);
  draw_centered_text(game, font, text, (SDL_Rect){632, 104, 306, 294}, (SDL_Color){10, 90, 100, 255});

  // Pressure
  draw_rect(game, (SDL_Rect){956, 104, 304, 294}, panel);
  snprintf(text, sizeof(text), "%f", game->sub.pressure);
  draw_centered_text(game, font, text, (SDL_Rect){956, 104, 304, 294}, (SDL_Color){10, 90, 100, 255});
  
  // Hull
  draw_rect(game, (SDL_Rect){632, 418, 628, 106}, panel);
  draw_progress_bar(game, (SDL_Rect){640, 470, 600, 35}, game->sub.hull, (SDL_Color){10, 90, 100, 255}, (SDL_Color){0, 0, 0, 255});

  // Controls
  draw_rect(game, (SDL_Rect){632, 546, 628, 154}, panel);
}
