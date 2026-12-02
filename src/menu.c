#include "menu.h"
#include "game.h"

#include <SDL2/SDL_ttf.h>

void menu_init(game_t *game) {
  game->ui.menu.play = (button_t) {
    .rect = (SDL_Rect){100, 100, 200, 50},
    .text = "Start Game",
    .hovered = false,
    .hcolor = (SDL_Color){30, 50, 65, 255},
    .ncolor = (SDL_Color){70, 100, 120, 255},
    .border = (SDL_Color){100, 130, 150, 255},
    .tcolor = (SDL_Color){255, 255, 255, 255}
  };

  game->ui.menu.quit = (button_t) {
    .rect = (SDL_Rect){100, 300, 200, 50},
    .text = "Quit to Desktop",
    .hovered = false,
    .hcolor = (SDL_Color){30, 50, 65, 255},
    .ncolor = (SDL_Color){70, 100, 120, 255},
    .border = (SDL_Color){100, 130, 150, 255},
    .tcolor = (SDL_Color){255, 255, 255, 255}
  };

  game->ui.menu.settings = (button_t) {
    .rect = (SDL_Rect){100, 200, 200, 50},
    .text = "Settings",
    .hovered = false,
    .hcolor = (SDL_Color){30, 50, 65, 255},
    .ncolor = (SDL_Color){70, 100, 120, 255},
    .border = (SDL_Color){100, 130, 150, 255},
    .tcolor = (SDL_Color){255, 255, 255, 255}
  };
}

void menu_render(game_t *game) {
  TTF_Font *font = TTF_OpenFont("assets/fonts/regular.ttf",
                                24 * game->settings.supersample);
  
  if (!font) {
    fprintf(stderr, "Font error: %s\n", TTF_GetError());
  }

  draw_button(game, &(game->ui.menu.play), font);
  draw_button(game, &(game->ui.menu.settings), font);
  draw_button(game, &(game->ui.menu.quit), font);
}
