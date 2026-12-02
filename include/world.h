#ifndef WORLD_H
#define WORLD_H

#include <stdbool.h>

#define MAX_OBSTACLES 128

typedef struct game game_t;

typedef enum {
  OBSTACLE_ROCK,
  OBSTACLE_WRECK,
  OBSTACLE_DEBRIS
} obstacle_type_t;

typedef struct {
  double x;
  double y;

  double vx;
  double vy;

  double radius;

  obstacle_type_t type;
  bool active;
} obstacle_t;

typedef struct {
  obstacle_t obstacles[MAX_OBSTACLES];
} world_t;

void world_init(game_t *game);
void spawn_obstacle(game_t *game, obstacle_t *obstacle, double min_dist,
                    double max_dist);
void world_update(game_t *game, double dt);
double random_range(double min, double max);

#endif
