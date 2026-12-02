#include "ui.h"
#include "game.h"

void ui_update(ui_t *ui, double dt, int width) {
  ui->x += ui->speed * dt;
  if (ui->x > width) {
    ui->x = 0;
  }
}

void pause_menu_init(game_t *game) {
  game->ui.pause.resume = (button_t){
    .rect = (SDL_Rect){490, 240, 300, 60},
    .text = "Resume",
    .hovered = false,
    .texture = {0}, 
    .hcolor = (SDL_Color){30, 50, 65, 255},
    .ncolor = (SDL_Color){70, 100, 120, 255},
    .border = (SDL_Color){100, 130, 150, 255},
    .tcolor = (SDL_Color){255, 255, 255, 255}
  };

  game->ui.pause.settings = (button_t){
    .rect = (SDL_Rect){490, 320, 300, 60},
    .text = "Settings",
    .hovered = false,
    .texture = {0}, 
    .hcolor = (SDL_Color){30, 50, 65, 255},
    .ncolor = (SDL_Color){70, 100, 120, 255},
    .border = (SDL_Color){100, 130, 150, 255},
    .tcolor = (SDL_Color){255, 255, 255, 255}
  };

  game->ui.pause.quit = (button_t){
    .rect = (SDL_Rect){490, 400, 300, 60},
    .text = "Quit to Menu",
    .hovered = false,
    .texture = {0}, 
    .hcolor = (SDL_Color){30, 50, 65, 255},
    .ncolor = (SDL_Color){70, 100, 120, 255},
    .border = (SDL_Color){100, 130, 150, 255},
    .tcolor = (SDL_Color){255, 255, 255, 255}
  };
}

void render_pause_menu(game_t *game) {
  pause_menu_t *menu = &game->ui.pause;

  SDL_SetRenderDrawBlendMode(game->renderer, SDL_BLENDMODE_BLEND);

  draw_rect(game, (SDL_Rect){0, 0, 1280, 720},
            (SDL_Color){0, 0, 0, 160});

  draw_centered_text(game, game->font, "PAUSED",
                     (SDL_Rect){0, 140, 1280, 60},
                     (SDL_Color){255, 255, 255, 255});

  draw_button(game, &menu->resume, game->font);
  draw_button(game, &menu->settings, game->font);
  draw_button(game, &menu->quit, game->font);
}

void death_screen_init(game_t *game) {
  game->ui.death.quit = (button_t){
    .rect = (SDL_Rect){490, 300, 300, 60},
    .text = "Quit to Menu",
    .hovered = false,
    .texture = {0}, 
    .hcolor = (SDL_Color){30, 50, 65, 255},
    .ncolor = (SDL_Color){70, 100, 120, 255},
    .border = (SDL_Color){100, 130, 150, 255},
    .tcolor = (SDL_Color){255, 255, 255, 255}
  };
}

void render_death_screen(game_t *game) {
  death_t *menu = &game->ui.death;

  SDL_SetRenderDrawBlendMode(game->renderer, SDL_BLENDMODE_BLEND);

  draw_rect(game, (SDL_Rect){0, 0, 1280, 720},
            (SDL_Color){0, 0, 0, 160});

  draw_centered_text(game, game->font, "Game Over",
                     (SDL_Rect){0, 140, 1280, 60},
                     (SDL_Color){255, 255, 255, 255});

  char text[64];
  snprintf(text, sizeof(text), "%.2f km", game->sub.distance / 1000);

  draw_centered_text(game, game->font, text,
                     (SDL_Rect){0, 220, 1280, 60},
                     (SDL_Color){255, 255, 255, 255});


  draw_button(game, &menu->quit, game->font);
}
