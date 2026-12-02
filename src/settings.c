#include "settings.h"
#include "game.h"

void settings_default(settings_t *settings) {
  *settings = (settings_t){
    .screen_width=1280,
    .screen_height=720,
    .max_width=1280,
    .max_height=720,
    .supersample=2,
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

void settings_init(game_t *game) {
  static const char *const fps_options[] = {"30", "60", "120", "144"};

  game->ui.setting.fps = (selector_t){
    .rect = {100, 100, 600, 50},
    .text = "FPS",
    .options = fps_options,
    .selected = 1,
    .count = 4,
    .bg = {70, 100, 120, 255},
    .hcolor = {30, 50, 65, 255},
    .border = {100, 130, 150, 255},
    .tcolor = {0, 255, 255, 255}
  };

  static const char *const supersamp_options[] = {"1", "2", "3", "4", "5", "6"};

  game->ui.setting.supersamp = (selector_t){
    .rect = {100, 200, 600, 50},
    .text = "Super-sampling Multiplier",
    .options = supersamp_options,
    .selected = 1,
    .count = 6,
    .bg = {70, 100, 120, 255},
    .hcolor = {30, 50, 65, 255},
    .border = {100, 130, 150, 255},
    .tcolor = {0, 255, 255, 255}
  };

  selector_init(&(game->ui.setting.supersamp));
  selector_init(&(game->ui.setting.fps));
}

void settings_render(game_t *game) {
  TTF_Font *font = TTF_OpenFont("assets/fonts/regular.ttf", 24 * game->settings.supersample);
  
  if (!font) {
    fprintf(stderr, "Font error: %s\n", TTF_GetError());
  }

  draw_selector(game, &(game->ui.setting.fps), font);
  draw_selector(game, &(game->ui.setting.supersamp), font);
}
