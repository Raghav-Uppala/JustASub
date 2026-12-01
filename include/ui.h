#ifndef UI_H
#define UI_H

#include <stdbool.h>
#include "menu.h"

typedef enum {
  SCREEN_MAIN_MENU
} screen_t;

typedef struct {
  double x;
  double speed;

  screen_t screen;
  menu_t menu;
} ui_t;

void ui_update(ui_t *ui, double dt, int width);

#endif
