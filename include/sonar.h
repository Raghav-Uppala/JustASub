#ifndef SONAR_H
#define SONAR_H

#include <SDL2/SDL.h>
#include <stdbool.h>

#define MAX_CONTACTS 128

typedef struct game game_t;

typedef struct {
  double x;
  double y;
  double intensity;
  bool active;
} sonar_contact_t;

typedef struct {
  double angle;
  double speed;
  double range;
  double fade_time;

  int center_x;
  int center_y;
  int radius;

  sonar_contact_t contacts[MAX_CONTACTS];

  SDL_Texture *background;
  SDL_Texture *sweep;
} sonar_t;

void sonar_update(game_t *game, double dt);

void sonar_render(game_t *game);

#endif
