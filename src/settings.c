#include "settings.h"
#include "game.h"

void settings_default(settings_t *settings) {
  *settings = (settings_t){
    .screen_width=1280,
    .screen_height=720,
    .max_width=1280,
    .max_height=720,
    .fps=30,
    .vsync=false,
    .fullscreen=false,
    .volume=1.0,
    .difficulty=1
  };
}

void set_max_resolution(game_t *game, int width, int height) {
  if ((width < 0) || (height < 0)) {
    return;
  }

  game->settings.max_width = width;
  game->settings.max_height = height;
  //SDL_RenderSetLogicalSize(game->renderer, width, height);
}

void set_resolution(game_t *game, int width, int height) {
  if ((width < 0) || (height < 0)) {
    return;
  }

  SDL_SetWindowSize(game->window, width, height);
  //SDL_RenderSetLogicalSize(game->renderer, width, height);

  game->settings.screen_width = width;
  game->settings.screen_height = height;
}

void set_fullscreen(game_t *game, bool fullscreen) {
  game->settings.fullscreen = fullscreen;
  
  if (fullscreen == true) {
    SDL_SetWindowFullscreen(game->window, SDL_WINDOW_FULLSCREEN_DESKTOP);
  }

  if (fullscreen == false) {
    SDL_SetWindowFullscreen(game->window, 0);
  }
}
