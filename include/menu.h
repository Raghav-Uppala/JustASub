#ifndef MENU_H
#define MENU_H

#include "graphics.h"

typedef struct game game_t; 

typedef struct {
  button_t play;
} menu_t;

void menu_init(game_t *game);

void menu_render(game_t *game);

#endif
