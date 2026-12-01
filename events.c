#include <SDL2/SDL.h>

#include "events.h"

void handle_events(game_t *game) {
  SDL_Event event;

  while (SDL_PollEvent(&event)) {
    if (event.type == SDL_QUIT) {
      game->running = false;
    }
  }
}
