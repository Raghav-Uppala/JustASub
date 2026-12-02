#ifndef SUBMARINE_H 
#define SUBMARINE_H

#include <stdbool.h>

typedef struct game game_t; 

typedef struct {
  double oxygen;
  double pressure;
  double hull;

  double distance;
  double speed;
  double heading;
  
  bool oxygen_pump;
  bool pressure_valve;
} submarine_t;


void submarine_init(game_t *game, submarine_t *sub);

void submarine_update(game_t *game, submarine_t *sub, double dt);

#endif
