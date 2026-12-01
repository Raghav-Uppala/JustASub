#include "menu.h"
#include "game.h"

void menu_init(game_t *game) {
  game->ui.menu.play = (button_t) {
    .rect = (SDL_Rect){100, 100, 200, 50},
    .label = "Hello",
    .hovered = false,
    .hcolor = (SDL_Color){30, 50, 65, 255},
    .ncolor = (SDL_Color){70, 100, 120, 255},
    .border = (SDL_Color){100, 130, 150, 255}
  };
}

void menu_render(game_t *game) {
  draw_button(game, &(game->ui.menu.play));
}
