#include "update.h"
#include "submarine.h"
#include "world.h"

void game_update(game_t *game, double dt) {
  if (game->ui.screen == SCREEN_GAME) {
    if (game->paused == false) {
      submarine_update(game, &(game->sub), dt);
      world_update(game, dt);
      sonar_update(game, dt);
      if (game->sub.hull == 0) {
        // gg
      }
    }

  }
  return;
}
