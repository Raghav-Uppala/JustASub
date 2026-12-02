#include <stdio.h>

#include "dashboard.h"
#include "graphics.h"
#include "sonar.h"
#include "ui.h"
#include "game.h"

void dashboard_render(game_t *game) {
  SDL_Color panel = {25, 40, 50, 255};
  SDL_Color textc = {228, 237, 243, 255};
  SDL_Color muted = {145, 167, 184, 255};
  SDL_Color oxygen = {69, 217, 181, 255};
  SDL_Color pressure = {80, 169, 237, 255};
  SDL_Color hull = {69, 217, 181, 255};
  SDL_Color track = {48, 67, 79, 255};
  SDL_Color warning = {244, 185, 66, 255};
  SDL_Color critical = {239, 83, 80, 255};

  char text[64];
  int txtw = 0;
  int txth = 0;
  int supersample = game->settings.supersample;

  // Info bar
  draw_rect(game, (SDL_Rect){20, 20, 1240, 64}, panel);
  if (TTF_SizeText(game->font, "JUST A SUB", &txtw, &txth) == 0) {
    draw_text(game, game->font, "JUST A SUB", 30, 20 + (64 - txth / supersample) / 2, textc);
  }
  snprintf(text, sizeof(text), "%.2f km", game->sub.distance / 1000);
  if (TTF_SizeText(game->font, "Distance", &txtw, &txth) == 0) {
    draw_text(game, game->font, "Distance", 1000, 20 + (64 - txth / supersample) / 2, muted);
  }
  if (TTF_SizeText(game->font, text, &txtw, &txth) == 0) {
    draw_text(game, game->font, text, 1125, 20 + (64 - txth / supersample) / 2, textc);
  }

  // Sonar
  draw_rect(game, (SDL_Rect){20, 104, 590, 596}, panel);
  sonar_render(game);

  // Oxygen

  if (game->sub.oxygen < 20.0) {
    game->dashboard.oxygen.fg = critical;
  }
  else if (game->sub.oxygen < 40.0) {
    game->dashboard.oxygen.fg = warning;
  }
  else {
    game->dashboard.oxygen.fg = oxygen;
  }

  draw_rect(game, (SDL_Rect){632, 104, 306, 294}, panel);
  snprintf(text, sizeof(text), "%.2f", game->sub.oxygen);
  game->dashboard.oxygen.txt = textc;
  draw_gauge(game, &game->dashboard.oxygen, game->sub.oxygen / 100.0, text);

  if (TTF_SizeText(game->font, game->dashboard.oxygen.text, &txtw, &txth) == 0) {
    draw_text(game, game->font, game->dashboard.oxygen.text, 632 + (306 - txtw / supersample) / 2, 330, textc);
  }

  // Pressure
  if (game->sub.pressure < 0.5 ||
      game->sub.pressure > 2.0) {
    game->dashboard.pressure.fg = critical;
  }
  else if (game->sub.pressure < 0.75 ||
           game->sub.pressure > 1.75) {
    game->dashboard.pressure.fg = warning;
  }
  else {
    game->dashboard.pressure.fg = pressure;
  }

  draw_rect(game, (SDL_Rect){956, 104, 304, 294}, panel);
  snprintf(text, sizeof(text), "%.2f", game->sub.pressure);
  game->dashboard.pressure.txt = textc;
  draw_gauge(game, &game->dashboard.pressure, game->sub.pressure / 2.0, text);

  if (TTF_SizeText(game->font, game->dashboard.pressure.text, &txtw, &txth) == 0) {
    draw_text(game, game->font, game->dashboard.pressure.text, 956 + (304 - txtw / supersample) / 2, 330, game->dashboard.pressure.fg);
  }
  
  // Hull
  draw_rect(game, (SDL_Rect){632, 418, 628, 106}, panel);
  draw_progress_bar(game, (SDL_Rect){640, 470, 600, 35}, game->sub.hull, hull, track);
  draw_text(game, game->font, "Hull Integrity", 640, 430, textc);

  // Controls
  draw_rect(game, (SDL_Rect){632, 546, 628, 154}, panel);
  draw_button(game, &(game->dashboard.oxygen_pump), game->font);
  draw_button(game, &(game->dashboard.pressure_valve), game->font);

  if (game->run_end) {
    render_death_screen(game);
  }
  else if (game->paused) {
    render_pause_menu(game);
  }
}
