#include <SDL2/SDL.h>

#include "events.h"
#include "settings.h"
#include "graphics.h"

void handle_menu_events(game_t *game, SDL_Event *event) {
  menu_t *menu = &(game->ui.menu);
  if (event->type == SDL_MOUSEMOTION) {
    int x = event->motion.x;
    int y = event->motion.y;

    menu->play.hovered = hover_button(game, &(menu->play), x, y);
  }
}

void handle_events(game_t *game) {
  SDL_Event event;

  while (SDL_PollEvent(&event)) {
    if (event.type == SDL_QUIT) {
      game->running = false;
    }

    if (event.type == SDL_KEYDOWN) {
      if ((event.key.keysym.sym == SDLK_F11) && (event.key.repeat == 0)) {
        set_fullscreen(game, !(game->settings.fullscreen));
      }
    }

    if (event.type == SDL_MOUSEMOTION) {
      if (game->ui.screen == SCREEN_MAIN_MENU) {
        handle_menu_events(game, &event);
      }
    }
  }
}
