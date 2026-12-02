#include <SDL2/SDL.h>

#include "events.h"
#include "settings.h"
#include "graphics.h"
#include "game.h"

#include <time.h>

void handle_game_events(game_t *game, SDL_Event *event, double dt) {
  if (event->type == SDL_KEYDOWN) {
    if (game->paused == false) {
      if ((event->key.keysym.sym == SDLK_a) || (event->key.keysym.sym == SDLK_LEFT)) {
        game->sub.x -= game->sub.speed * dt;
      }

      if ((event->key.keysym.sym == SDLK_d) || (event->key.keysym.sym == SDLK_RIGHT)) {
        game->sub.x += game->sub.speed * dt;
      }
    }
    if ((event->key.keysym.sym == SDLK_ESCAPE) && (game->run_end == false)) {
      game->paused = !game->paused;
    }
  }

  if (event->type == SDL_MOUSEMOTION) {
    int x = event->motion.x;
    int y = event->motion.y;
    if (game->run_end == true) {
      game->ui.death.quit.hovered = hover_button(game, &(game->ui.death.quit), x, y);
    }
    else if (game->paused == false) {
      game->dashboard.oxygen_pump.hovered = hover_button(game, &(game->dashboard.oxygen_pump), x, y);
      game->dashboard.pressure_valve.hovered = hover_button(game, &(game->dashboard.pressure_valve), x, y);
    }
    else if (game->run_end == false) {
      game->ui.pause.settings.hovered = hover_button(game, &(game->ui.pause.settings), x, y);
      game->ui.pause.resume.hovered = hover_button(game, &(game->ui.pause.resume), x, y);
      game->ui.pause.quit.hovered = hover_button(game, &(game->ui.pause.quit), x, y);
    }
  }

  if ((event->type == SDL_MOUSEBUTTONDOWN) &&
      (event->button.button == SDL_BUTTON_LEFT)) {
    int x = event->motion.x;
    int y = event->motion.y;
    if (game->run_end == true) {
      if (hover_button(game, &game->ui.death.quit, x, y) == true) {
        game_reset(game);
        game->paused = false;
        game->ui.screen = SCREEN_MAIN_MENU;
      }
    }
    if (game->paused == false) {
      if (hover_button(game, &game->dashboard.oxygen_pump, x, y) == true) {
        game->sub.oxygen_pump = !game->sub.oxygen_pump;
        if (game->sub.oxygen_pump == true) {
          game->dashboard.oxygen_pump.ncolor = game->dashboard.oxygen_pump.hcolor;
        }
        if (game->sub.oxygen_pump == false) {
          game->dashboard.oxygen_pump.ncolor = (SDL_Color){32, 69, 63, 255};
        }
      }
      if (hover_button(game, &game->dashboard.pressure_valve, x, y) == true) {
        game->sub.pressure_valve = !game->sub.pressure_valve;
        if (game->sub.pressure_valve == true) {
          game->dashboard.pressure_valve.ncolor = game->dashboard.pressure_valve.hcolor;
        }
        if (game->sub.pressure_valve == false) {
          game->dashboard.pressure_valve.ncolor = (SDL_Color){35, 63, 85, 255};
        }
      }
    }
    else if (game->run_end == false) {
      if (hover_button(game, &game->ui.pause.settings, x, y) == true) {
        game->ui.screen = SCREEN_SETTINGS;
      }
      if (hover_button(game, &game->ui.pause.quit, x, y) == true) {
        game->ui.screen = SCREEN_MAIN_MENU;
      }
      if (hover_button(game, &game->ui.pause.resume, x, y) == true) {
        game->paused = false;
      }
    }
  }
}

void handle_menu_events(game_t *game, SDL_Event *event) {
  menu_t *menu = &(game->ui.menu);
  if (event->type == SDL_MOUSEMOTION) {
    int x = event->motion.x;
    int y = event->motion.y;

    menu->play.hovered = hover_button(game, &(menu->play), x, y);
    menu->quit.hovered = hover_button(game, &(menu->quit), x, y);
    menu->settings.hovered = hover_button(game, &(menu->settings), x, y);
  }

  if ((event->type == SDL_MOUSEBUTTONDOWN) &&
      (event->button.button == SDL_BUTTON_LEFT)) {
    int x = event->motion.x;
    int y = event->motion.y;
    if (hover_button(game, &menu->play, x, y) == true) {
      game->ui.screen = SCREEN_GAME;
      game->run_start = true;
    }
    
    if (hover_button(game, &menu->settings, x, y) == true) {
      game->ui.screen = SCREEN_SETTINGS;
    }

    if (hover_button(game, &menu->quit, x, y) == true) {
      game->running = false;
    }
  }
  
  if (event->type == SDL_KEYDOWN) {
    if (event->key.keysym.sym == SDLK_ESCAPE) {
      game->running = false;
    }
  }
}

void handle_settings_events(game_t *game, SDL_Event *event) {
  settings_page_t *setting = &(game->ui.setting);
  if (event->type == SDL_MOUSEMOTION) {
    int x = event->motion.x;
    int y = event->motion.y;

    setting->fps.left.hovered = hover_button(game, &(setting->fps.left), x, y);
    setting->fps.right.hovered = hover_button(game, &(setting->fps.right), x, y);
    setting->difficulty.left.hovered = hover_button(game, &(setting->difficulty.left), x, y);
    setting->difficulty.right.hovered = hover_button(game, &(setting->difficulty.right), x, y);
    setting->vsync.hovered = hover_button(game, &(setting->vsync), x, y);
  }

  if ((event->type == SDL_MOUSEBUTTONDOWN) &&
      (event->button.button == SDL_BUTTON_LEFT)) {
    int x = event->motion.x;
    int y = event->motion.y;

    click_selector(game, &(setting->fps), x, y, &(game->settings.fps));
    click_selector(game, &(setting->difficulty), x, y, &(game->settings.difficulty));
    if (hover_button(game, &setting->vsync, x, y) == true) {
      if (game->settings.vsync == false) {
        SDL_RenderSetVSync(game->renderer, 1);
        game->settings.vsync = true;
        SDL_DestroyTexture(setting->vsync.texture.texture);
        setting->vsync.texture.texture = NULL;
        setting->vsync.text = "Enabled";
      }
      else if (game->settings.vsync == true) {
        SDL_RenderSetVSync(game->renderer, 0);
        game->settings.vsync = false;
        SDL_DestroyTexture(setting->vsync.texture.texture);
        setting->vsync.texture.texture = NULL;
        setting->vsync.text = "Disabled";
      }
    }
  }
  
  if (event->type == SDL_KEYDOWN) {
    if (event->key.keysym.sym == SDLK_ESCAPE) {
      if (game->run_start == true) {
        game->ui.screen = SCREEN_GAME;
        game->paused = true;
      }
      else {
        game->ui.screen = SCREEN_MAIN_MENU;
      }
    }
  }
}

void handle_events(game_t *game, double dt) {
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

    if (game->ui.screen == SCREEN_MAIN_MENU) {
      handle_menu_events(game, &event);
    }
    else if (game->ui.screen == SCREEN_SETTINGS) {
      handle_settings_events(game, &event);
    }
    else if (game->ui.screen == SCREEN_GAME) {
      handle_game_events(game, &event, dt);
    }
  }
}
