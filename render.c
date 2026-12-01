#include "render.h"

#include <SDL2/SDL.h>

#define MILL (1000)

void render_game(game_t *game, Uint32 start) {
  SDL_SetRenderDrawColor(game->renderer, 255, 255, 255, 250);
  SDL_RenderClear(game->renderer);

  SDL_Rect rect = {(int)game->ui.x, 300, 50, 50};

  SDL_SetRenderDrawColor(game->renderer, 0, 0, 255, 255);
  SDL_RenderFillRect(game->renderer, &rect);

  SDL_RenderPresent(game->renderer);

  Uint32 frame_time = MILL / game->settings.fps;

  Uint32 elapsed = SDL_GetTicks() - start;

  if (elapsed < frame_time) {
    SDL_Delay(frame_time - elapsed);
  }
}
