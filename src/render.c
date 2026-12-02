#include "render.h"
#include "graphics.h"

#include <SDL2/SDL.h>

#define MILL (1000)

void render_game(game_t *game, Uint32 start) {
  SDL_SetRenderDrawColor(game->renderer, 255, 255, 255, 250);
  SDL_RenderClear(game->renderer);

  if (game->ui.screen == SCREEN_MAIN_MENU) {
    menu_render(game);
  }

  if (game->ui.screen == SCREEN_SETTINGS) {
    settings_render(game);
  }

  //if (game->ui.screen == SCREEN_GAME) {
  //  game_render(game);
  //}

  //draw_rect(game, (SDL_Rect){(int)game->ui.x, 300, 50, 50}, (SDL_Color){0, 0, 255, 255});
  
  //draw_progress_bar(game, (SDL_Rect){0, 0, 400, 30}, game->ui.x/game->settings.screen_width, (SDL_Color){50, 180, 100, 255}, (SDL_Color){50, 60, 70, 255});

  SDL_RenderPresent(game->renderer);

  Uint32 frame_time = MILL / game->settings.fps;

  Uint32 elapsed = SDL_GetTicks() - start;

  if (elapsed < frame_time) {
    SDL_Delay(frame_time - elapsed);
  }
}
