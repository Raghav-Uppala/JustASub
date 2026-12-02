#ifndef UI_H
#define UI_H

#include <stdbool.h>
#include "menu.h"
#include "settings.h"
#include "dashboard.h"
#include "graphics.h"

typedef enum {
  SCREEN_MAIN_MENU,
  SCREEN_SETTINGS,
  SCREEN_GAME
} screen_t;

typedef struct {
  button_t resume;
  button_t settings;
  button_t quit;
} pause_menu_t;

typedef struct {
  button_t quit;
} death_t;

typedef struct {
  double x;
  double speed;

  pause_menu_t pause;
  death_t death;

  screen_t screen;
  menu_t menu;
  settings_page_t setting;
} ui_t;

void ui_update(ui_t *ui, double dt, int width);

void pause_menu_init(game_t *game);

void render_pause_menu(game_t *game);

void death_screen_init(game_t *game);

void render_death_screen(game_t *game);

#endif

