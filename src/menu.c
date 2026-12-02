#include "menu.h"
#include "game.h"

#include <SDL2/SDL_ttf.h>

void menu_init(game_t *game) {
  button_t base = {
    .hovered = false,
    .texture = {0},
    .ncolor = {25, 40, 50, 255},
    .hcolor = {41, 70, 87, 255},
    .border = {64, 88, 102, 255},
    .tcolor = {228, 237, 243, 255}
  };

  game->ui.menu.play = base;
  game->ui.menu.play.rect = (SDL_Rect){70, 300, 454, 74};
  game->ui.menu.play.text = "Start Game";

  game->ui.menu.play.ncolor = (SDL_Color){32, 69, 63, 255};
  game->ui.menu.play.hcolor = (SDL_Color){48, 102, 90, 255};
  game->ui.menu.play.border = (SDL_Color){69, 217, 181, 255};
  game->ui.menu.play.tcolor = (SDL_Color){181, 245, 228, 255};

  game->ui.menu.settings = base;
  game->ui.menu.settings.rect = (SDL_Rect){70, 400, 454, 74};
  game->ui.menu.settings.text = "Settings";

  game->ui.menu.quit = base;
  game->ui.menu.quit.rect = (SDL_Rect){70, 500, 454, 74};
  game->ui.menu.quit.text = "Quit to Desktop";
}

void menu_render(game_t *game) {
  SDL_Color background = {8, 15, 21, 255};
  SDL_Color primary = {228, 237, 243, 255};
  SDL_Color secondary = {145, 167, 184, 255};
  SDL_Color divider = {48, 67, 79, 255};

  draw_rect(game, (SDL_Rect){0, 0, 1280, 720}, background);

  draw_text(game, game->font_large, "JUST A SUB", 70, 130, primary);

  draw_text(game, game->font, "Navigate. Manage. Survive.", 70, 220, secondary);

  draw_rect(game, (SDL_Rect){70, 260, 454, 2}, divider);

  draw_button(game, &game->ui.menu.play, game->font);
  draw_button(game, &game->ui.menu.settings, game->font);
  draw_button(game, &game->ui.menu.quit, game->font);
}

