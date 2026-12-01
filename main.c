#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

int main(){  
  // Creating the initial window

  if (SDL_Init(SDL_INIT_VIDEO) < 0){
    printf("Couldn't initialize SDL: %s\n", SDL_GetError());
    return EXIT_FAILURE;
  }

  SDL_Window *window = SDL_CreateWindow("Example: 0", SDL_WINDOWPOS_UNDEFINED,
					SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
  if (!window){
    printf("Failed to open %d x %d window: %s\n", SCREEN_WIDTH, SCREEN_HEIGHT, SDL_GetError());
    return EXIT_FAILURE;
  }

  SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

  // Setting up the game loop

  bool running = true;
  double x = 0.0;
  double speed = 100.0;
  
  Uint64 previous = SDL_GetPerformanceCounter();

  SDL_Event event;

  while (running) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      }
    }

    Uint64 current = SDL_GetPerformanceCounter();

    double dt = (double)(current - previous) / SDL_GetPerformanceFrequency();

    previous = current;

    x += speed * dt;

    if (x >= SCREEN_WIDTH) {
      x = 0;
    }

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 250);
    SDL_RenderClear(renderer);

    SDL_Rect rect = {x, 300, 50, 50};

    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    SDL_RenderFillRect(renderer, &rect);

    SDL_RenderPresent(renderer);
    SDL_Delay(16);
  }

  SDL_DestroyWindow(window);
  SDL_DestroyRenderer(renderer);
  SDL_Quit();
  return EXIT_SUCCESS;
}
