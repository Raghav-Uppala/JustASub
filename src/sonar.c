#include <math.h>

#include "sonar.h"
#include "game.h"

#define PI (3.14159265358979323846)
#define SWEEP_SEGMENTS (120)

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

  if (sonar->sweep == NULL) {
    int center = size / 2;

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

    SDL_BlendMode previous_blend;
    SDL_GetRenderDrawBlendMode(renderer, &previous_blend);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    SDL_RenderClear(renderer);

    SDL_Vertex vertices[SWEEP_SEGMENTS * 3];
    double trail = 60.0;

    for (int i = 0; i < SWEEP_SEGMENTS; i++) {
      double t0 = (double)i / SWEEP_SEGMENTS;
      double t1 = (double)(i + 1) / SWEEP_SEGMENTS;
    
      double a0 = (-trail + trail * t0) * PI / 180.0;
      double a1 = (-trail + trail * t1) * PI / 180.0;
    
      Uint8 alpha = (Uint8)(160.0 * (t0 + t1) / 2.0);
      SDL_Color color = {40, 255, 100, alpha};
    
      vertices[i * 3] = (SDL_Vertex){
        .position = {center, center},
        .color = color
      };
    
      vertices[i * 3 + 1] = (SDL_Vertex){
        .position = {
          center + radius * cos(a0),
          center + radius * sin(a0)
        },
        .color = color
      };
    
      vertices[i * 3 + 2] = (SDL_Vertex){
        .position = {
          center + radius * cos(a1),
          center + radius * sin(a1)
        },
        .color = color
      };
    }

    SDL_RenderGeometry(
      renderer,
      NULL,
      vertices,
      SWEEP_SEGMENTS * 3,
      NULL,
      0
    );

    SDL_SetRenderDrawColor(renderer, 100, 255, 150, 255);

    SDL_RenderDrawLine(
      renderer,
      center, center,
      center + radius, center
    );

    SDL_SetRenderTarget(renderer, previous);
    SDL_SetRenderDrawBlendMode(renderer, previous_blend);

    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
    SDL_SetTextureScaleMode(texture, SDL_ScaleModeLinear);

    sonar->sweep = texture;
  }

  SDL_RenderCopyEx(
    renderer,
    sonar->sweep,
    NULL,
    &bounds,
    sonar->angle,
    NULL,
    SDL_FLIP_NONE
  );
  double scale = sonar->radius / sonar->range;
  
  SDL_SetRenderDrawColor(renderer, 100, 255, 150, 255);
  
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    obstacle_t *obstacle = &game->world.obstacles[i];
  
    if (!obstacle->active) {
      continue;
    }
  
    double dx = obstacle->x - game->sub.x;
    double dy = obstacle->y - game->sub.y;
  
    if (dx * dx + dy * dy > sonar->range * sonar->range) {
      continue;
    }
  
    int x = cx + (int)(dx * scale);
    int y = cy + (int)(dy * scale);
  
    int obstacle_radius = (int)ceil(obstacle->radius * scale);
    
    draw_circle(game, x, y, obstacle_radius, (SDL_Color){100, 255, 150, 255});
  }

  int sub_radius = (int)ceil(
    game->sub.col_radius * sonar->radius / sonar->range
  );

  draw_circle(game, cx, cy, sub_radius, (SDL_Color){150, 255, 180, 255});
}
