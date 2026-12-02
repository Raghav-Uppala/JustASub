#include "update.h"
#include "submarine.h"

void game_update(game_t *game, double dt) {
  if (game->ui.screen == SCREEN_GAME) {
    submarine_update(game, &(game->sub), dt);
    sonar_update(game, dt);

    if (game->sub.hull == 0) {
      // gg
    }
  }
  return;
}
