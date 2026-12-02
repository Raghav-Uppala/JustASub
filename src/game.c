#include "game.h"

void game_reset(game_t *game) {
  submarine_init(game, &game->sub);
  world_init(game);

  game->paused = false;
  game->run_start = false;
  game->run_end = false;
  game->ui.screen = SCREEN_GAME;
}
