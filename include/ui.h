#ifndef UI_H
#define UI_H

#include <stdbool.h>
#include "menu.h"
#include "settings.h"
#include "dashboard.h"

typedef enum {
  SCREEN_MAIN_MENU,
  SCREEN_SETTINGS,
  SCREEN_GAME
} screen_t;

typedef struct {
  double x;
  double speed;

  screen_t screen;
  menu_t menu;
  settings_page_t setting;
  dashboard_t dashboard;
} ui_t;

void ui_update(ui_t *ui, double dt, int width);

#endif
