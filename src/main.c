#include "game.h"
#include "settings.h"
#include "events.h"
#include "render.h"
#include "update.h"
#include "graphics.h"
#include "menu.h"
#include "ui.h"
#include "world.h"
#include "submarine.h"
#include "font_regular.h"

#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(){  
  // Setting game state and initing all
  game_t game = (game_t){0};
  game.running = true;
  settings_default(&game.settings);

  game.ui.x = 0.0;
  game.ui.speed = 100.0;
  game.ui.screen = SCREEN_MAIN_MENU;
  menu_init(&game);
  settings_init(&game);
  submarine_init(&game, &(game.sub));
  pause_menu_init(&game);
  death_screen_init(&game);

  srand((unsigned int)time(NULL));
  world_init(&game);

  // Creating the initial window
  
  if (SDL_Init(SDL_INIT_VIDEO) < 0){
    printf("Couldn't initialize SDL: %s\n", SDL_GetError());
    return EXIT_FAILURE;
  }

  if (TTF_Init() < 0) {
    fprintf(stderr, "TTF Error: %s\n", TTF_GetError());
    SDL_Quit();
    return EXIT_FAILURE;
  }

  game.window = SDL_CreateWindow("Example: 0", SDL_WINDOWPOS_UNDEFINED,
					SDL_WINDOWPOS_UNDEFINED, game.settings.screen_width, game.settings.screen_height, 0);
  if (!game.window){
    printf("Failed to open %d x %d window: %s\n", game.settings.screen_width,
           game.settings.screen_height, SDL_GetError());
    TTF_Quit();
    return EXIT_FAILURE;
  }

  game.renderer = SDL_CreateRenderer(
      game.window,
      -1,
      SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
  );

  if (game.renderer == NULL) {
    SDL_DestroyWindow(game.window);
    SDL_Quit();
    return EXIT_FAILURE;
  }

  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
  SDL_RenderSetLogicalSize(game.renderer,game.settings.screen_width,
                           game.settings.screen_height);

  SDL_RenderSetVSync(game.renderer, 1);

  SDL_RWops *rw = SDL_RWFromConstMem(
    assets_fonts_regular_ttf,
    assets_fonts_regular_ttf_len
  );

  SDL_RWops *rw_l = SDL_RWFromConstMem(
    assets_fonts_regular_ttf,
    assets_fonts_regular_ttf_len
  );
  
  game.font = TTF_OpenFontRW(rw, 1, 24 * game.settings.supersample);
  game.font_large = TTF_OpenFontRW(rw_l, 1, 80 * game.settings.supersample);

  if (game.font == NULL) {
    SDL_DestroyRenderer(game.renderer);
    SDL_DestroyWindow(game.window);
    SDL_Quit();
    return EXIT_FAILURE;
  }

  // Game loop
 
  Uint64 previous = SDL_GetPerformanceCounter();

  while (game.running) {
    Uint32 start = SDL_GetTicks();

    // Calculating delta time for frame-rate independent movement
    
    Uint64 current = SDL_GetPerformanceCounter();
    double dt = (double)(current - previous) / SDL_GetPerformanceFrequency();
    previous = current;

    if (dt > 0.05) {
      dt = 0.05;
    }

    // Event handing
    
    handle_events(&game, dt);

    // Data updating
    
    ui_update(&(game.ui), dt, game.settings.screen_width);
    game_update(&game, dt);

    // Rendering
    
    render_game(&game, start);
  }

  SDL_DestroyRenderer(game.renderer);
  SDL_DestroyWindow(game.window);
  SDL_Quit();
  TTF_Quit();
  return EXIT_SUCCESS;
}
