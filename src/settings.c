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
    .vsync=true,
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
  static const char *const fps_options[] = {
    "30", "60", "120", "144"
  };

  static const char *const diff_options[] = {
    "1", "2", "3", "4", "5", "6"
  };

  selector_t base = {
    .bg = {16, 28, 36, 255},
    .hcolor = {41, 70, 87, 255},
    .border = {64, 88, 102, 255},
    .tcolor = {228, 237, 243, 255}
  };

  game->ui.setting.fps = base;
  game->ui.setting.fps.rect = (SDL_Rect){96, 220, 1080, 60};

  game->ui.setting.fps.text = "Frame Rate";
  game->ui.setting.fps.options = fps_options;
  game->ui.setting.fps.count = 4;

  if (game->settings.fps == 60) {
    game->ui.setting.fps.selected = 1;
  }
  else if (game->settings.fps == 120) {
    game->ui.setting.fps.selected = 2;
  }
  else if (game->settings.fps == 144) { 
    game->ui.setting.fps.selected = 3;
  }
  else {
    game->ui.setting.fps.selected = 0;
  }

  game->ui.setting.difficulty = base;
  game->ui.setting.difficulty.rect = (SDL_Rect){96, 340, 1080, 60};

  game->ui.setting.difficulty.text = "Difficulty";
  game->ui.setting.difficulty.options = diff_options;
  game->ui.setting.difficulty.count = 6;
  game->ui.setting.difficulty.selected = game->settings.difficulty - 1;

  selector_init(&game->ui.setting.fps);
  selector_init(&game->ui.setting.difficulty);

  game->ui.setting.vsync = (button_t){
    .rect = {876, 460, 300, 60},
    .text = "Enabled",
    .hovered = false,
    .texture = {0},
    .ncolor = {16, 28, 36, 255},
    .hcolor = {41, 70, 87, 255},
    .border = {64, 88, 102, 255},
    .tcolor = {145, 167, 184, 255}
  };
}

void settings_render(game_t *game) {
  SDL_Color background = {8, 15, 21, 255};
  SDL_Color panel = {25, 40, 50, 255};
  SDL_Color primary = {228, 237, 243, 255};
  SDL_Color secondary = {145, 167, 184, 255};
  SDL_Color divider = {48, 67, 79, 255};

  draw_rect(game, (SDL_Rect){0, 0, 1280, 720}, background);


  draw_text(game, game->font_large, "Settings",
            65, 33, primary);

  draw_text(game, game->font,
            "Configure your submarine experience.",
            70, 128, secondary);

  draw_rect(game, (SDL_Rect){70, 168, 1140, 2}, divider);

  draw_rect(game, (SDL_Rect){70, 200, 1140, 100}, panel);

  draw_selector(game, &game->ui.setting.fps, game->font);

  draw_rect(game, (SDL_Rect){70, 320, 1140, 100}, panel);

  draw_selector(game, &game->ui.setting.difficulty,
                game->font);

  draw_rect(game, (SDL_Rect){70, 440, 1140, 100}, panel);
  
  draw_text(game, game->font, "VSync", 96, 478, primary);

  draw_button(game, &game->ui.setting.vsync, game->font);


  draw_rect(game, (SDL_Rect){70, 624, 1140, 2}, divider);

  draw_text(game, game->font, "[ESC] Back", 70, 652, secondary);

}
