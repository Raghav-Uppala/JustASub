#ifndef EVENTS_H
#define EVENTS_H

#include "game.h"

void handle_settings_events(game_t *game, SDL_Event *event);

void handle_menu_events(game_t *game, SDL_Event *event);

void handle_game_events(game_t *game, SDL_Event *event, double dt);

void handle_events(game_t *game, double dt);

#endif

