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
    .hovered = false
  };

  game->ui.pause.settings = (button_t){
    .rect = (SDL_Rect){490, 320, 300, 60},
    .text = "Settings",
    .hovered = false
  };

  game->ui.pause.quit = (button_t){
    .rect = (SDL_Rect){490, 400, 300, 60},
    .text = "Quit to Menu",
    .hovered = false
  };
}
