#include <stdio.h>

#include "dashboard.h"
#include "graphics.h"
#include "sonar.h"
#include "game.h"

void dashboard_init(game_t *game) {
  return;
}

void dashboard_render(game_t *game) {
  SDL_Color panel = {25, 40, 50, 255};

  TTF_Font *font = TTF_OpenFont("assets/fonts/regular.ttf",
                                24 * game->settings.supersample);
  
  if (!font) {
    fprintf(stderr, "Font error: %s\n", TTF_GetError());
  }

  char text[64];

  // Info bar
  draw_rect(game, (SDL_Rect){20, 20, 1240, 64}, panel);

  // Sonar
  draw_rect(game, (SDL_Rect){20, 104, 590, 596}, panel);
  sonar_render(game);

  // Oxygen
  draw_rect(game, (SDL_Rect){632, 104, 306, 294}, panel);
  snprintf(text, sizeof(text), "%.2f", game->sub.oxygen);
  draw_gauge(game, &game->dashboard.oxygen, game->sub.oxygen / 100.0, text);

  int txtw = 0;
  int txth = 0;
  int supersample = game->settings.supersample;

  if (TTF_SizeText(game->font, game->dashboard.oxygen.text, &txtw, &txth) == 0) {
    draw_text(game, game->font, game->dashboard.oxygen.text, 632 + (306 - txtw / supersample) / 2, 330, game->dashboard.oxygen.fg);
  }

  // Pressure
  draw_rect(game, (SDL_Rect){956, 104, 304, 294}, panel);
  snprintf(text, sizeof(text), "%.2f", game->sub.pressure);
  draw_gauge(game, &game->dashboard.pressure, game->sub.pressure / 2.0, text);

  if (TTF_SizeText(game->font, game->dashboard.pressure.text, &txtw, &txth) == 0) {
    draw_text(game, game->font, game->dashboard.pressure.text, 956 + (304 - txtw / supersample) / 2, 330, game->dashboard.pressure.fg);
  }
  
  // Hull
  draw_rect(game, (SDL_Rect){632, 418, 628, 106}, panel);
  draw_progress_bar(game, (SDL_Rect){640, 470, 600, 35}, game->sub.hull, (SDL_Color){10, 90, 100, 255}, (SDL_Color){0, 0, 0, 255});
  draw_text(game, game->font, "Hull Integrity", 640, 430, game->dashboard.pressure.fg);

  // Controls
  draw_rect(game, (SDL_Rect){632, 546, 628, 154}, panel);
}
