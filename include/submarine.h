#ifndef SUBMARINE_H 
#define SUBMARINE_H

#include <stdbool.h>

typedef struct game game_t; 

typedef struct {
  double oxygen;
  double pressure;
  double hull;

  
  bool oxygen_pump;
  bool pressure_valve;

  double x;
  double y;
  
  double col_radius;
  double distance;
  double speed;
  double heading;
} submarine_t;


void submarine_init(game_t *game, submarine_t *sub);

void submarine_update(game_t *game, submarine_t *sub, double dt);

#endif
