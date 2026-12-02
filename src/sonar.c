#include <math.h>

#include "sonar.h"
#include "game.h"

#define PI 3.14159265358979323846

void sonar_update(game_t *game, double dt) {
  sonar_t *sonar = &game->sonar;

  sonar->angle = fmod(
    sonar->angle + sonar->speed * dt,
    360.0
  );
}

void sonar_render(game_t *game) {
  sonar_t *sonar = &game->sonar;
  SDL_Renderer *renderer = game->renderer;

  int cx = sonar->center_x;
  int cy = sonar->center_y;
  int radius = sonar->radius;
  int size = radius * 2 + 2;

  if (sonar->background == NULL) {
    SDL_Texture *texture = SDL_CreateTexture(
      renderer,
      SDL_PIXELFORMAT_RGBA8888,
      SDL_TEXTUREACCESS_TARGET,
      size,
      size
    );

    if (texture == NULL) {
      return;
    }

    SDL_Texture *previous = SDL_GetRenderTarget(renderer);

    if (SDL_SetRenderTarget(renderer, texture) != 0) {
      SDL_DestroyTexture(texture);
      return;
    }

    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);

    int center = size / 2;

    SDL_SetRenderDrawColor(renderer, 5, 20, 15, 255);

    for (int y = -radius; y <= radius; y++) {
      int x = (int)sqrt(radius * radius - y * y);

      SDL_RenderDrawLine(
        renderer,
        center - x, center + y,
        center + x, center + y
      );
    }

    SDL_SetRenderDrawColor(renderer, 25, 85, 55, 255);

    for (int ring = 1; ring <= 4; ring++) {
      double r = radius * ring / 4.0;

      for (int a = 0; a < 360; a++) {
        double start = a * PI / 180.0;
        double end = (a + 1) * PI / 180.0;

        SDL_RenderDrawLine(
          renderer,
          center + (int)(r * cos(start)),
          center + (int)(r * sin(start)),
          center + (int)(r * cos(end)),
          center + (int)(r * sin(end))
        );
      }
    }

    for (int a = 0; a < 360; a += 45) {
      double rad = a * PI / 180.0;

      SDL_RenderDrawLine(
        renderer,
        center,
        center,
        center + (int)(radius * cos(rad)),
        center + (int)(radius * sin(rad))
      );
    }

    SDL_SetRenderTarget(renderer, previous);

    sonar->background = texture;
  }

  SDL_Rect bounds = {
    cx - size / 2,
    cy - size / 2,
    size,
    size
  };

  SDL_RenderCopy(renderer, sonar->background, NULL, &bounds);

  SDL_BlendMode previous_blend;
  SDL_GetRenderDrawBlendMode(renderer, &previous_blend);
  SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

  for (int i = 60; i >= 0; i--) {
    double rad = (sonar->angle - i) * PI / 180.0;
    int alpha = (int)(160.0 * (1.0 - i / 60.0));

    SDL_SetRenderDrawColor(renderer, 40, 255, 100, alpha);

    SDL_RenderDrawLine(
      renderer,
      cx, cy,
      cx + (int)(radius * cos(rad)),
      cy + (int)(radius * sin(rad))
    );
  }

  double rad = sonar->angle * PI / 180.0;

  SDL_SetRenderDrawColor(renderer, 100, 255, 150, 255);

  SDL_RenderDrawLine(
    renderer,
    cx, cy,
    cx + (int)(radius * cos(rad)),
    cy + (int)(radius * sin(rad))
  );

  SDL_Rect center = {cx - 3, cy - 3, 7, 7};
  SDL_RenderFillRect(renderer, &center);

  SDL_SetRenderDrawBlendMode(renderer, previous_blend);
}
