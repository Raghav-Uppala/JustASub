#include <stdlib.h>
#include <math.h>

#include "world.h"
#include "game.h"

#define PI (3.14159265358979323846)

double random_range(double min, double max) {
  return min + (max - min) * ((double)rand() / RAND_MAX);
}

void spawn_obstacle(game_t *game, obstacle_t *obstacle, double min_dist,
                    double max_dist) {
  double angle = random_range(0.0, 2.0 * PI);

  double distance = sqrt(random_range(
    min_dist * min_dist,
    max_dist * max_dist
  ));

  double mult = fmin(1.0 + ((game->sub.distance * 2 * game->settings.difficulty) / 1000), 5.0 + game->settings.difficulty);

  *obstacle = (obstacle_t){
    .x = game->sub.x + distance * cos(angle),
    .y = game->sub.y + distance * sin(angle),

    .vx = random_range(-10, 10),
    .vy = random_range(10 + mult, 50 + mult) * mult,

    .radius = random_range(2.0, 7.0),
    .type = OBSTACLE_ROCK,
    .active = true
  };
}

void world_init(game_t *game) {
  double spawn_min = game->sonar.range * 1;
  double spawn_max = game->sonar.range * 2;
  for (int i = 0; i < (int)(MAX_OBSTACLES * (0.5 + 0.25 * game->settings.difficulty)); i++) {
    spawn_obstacle( game, &game->world.obstacles[i], spawn_min, spawn_max);
  }
}

void world_update(game_t *game, double dt) {
  double spawn_min = game->sonar.range * 1;
  double spawn_max = game->sonar.range * 2;
  double despawn = game->sonar.range * 2.1;
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    obstacle_t *obstacle = &game->world.obstacles[i];

    if (!obstacle->active) {
      continue;
    }

    obstacle->x += obstacle->vx * dt;
    obstacle->y += obstacle->vy * dt;

    double dx = obstacle->x - game->sub.x;
    double dy = obstacle->y - game->sub.y;

    double distance_sq = dx * dx + dy * dy;

    double collision_radius = game->sub.col_radius + obstacle->radius;

    if (distance_sq <= collision_radius * collision_radius) {
      game->sub.hull -= 0.15;

      if (game->sub.hull < 0.0) {
        game->sub.hull = 0.0;
      }
      spawn_obstacle(game, obstacle, spawn_min, spawn_max);
    }

    if (distance_sq > despawn * despawn) {
      spawn_obstacle(game, obstacle, spawn_min, spawn_max);
    }
  }
}
