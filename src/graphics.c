#include "graphics.h"
#include "game.h"

#include <SDL2/SDL.h>

void draw_rect(game_t *game, SDL_Rect rect, SDL_Color color) {
  SDL_SetRenderDrawColor(game->renderer, color.r, color.g, color.b, color.a);

  SDL_RenderFillRect(game->renderer, &rect);
}

void draw_progress_bar(game_t *game, SDL_Rect bounds, double progress,
                       SDL_Color fg, SDL_Color bg) {
  if (progress < 0.0) {
    progress = 0.0;
  }
  if (progress > 1.0) {
    progress = 1.0;
  }

  draw_rect(game, bounds, bg);

  SDL_Rect fill = bounds;
  fill.w = (int)(bounds.w * progress);

  draw_rect(game, fill, fg);
}

void draw_button(game_t *game, button_t *button) {
  draw_rect(game, button->rect, (button->hovered == true) ? button->hcolor : button->ncolor);

  SDL_SetRenderDrawColor(game->renderer, button->border.r, button->border.g, button->border.b, button->border.a);
  SDL_RenderDrawRect(game->renderer, &(button->rect));
}


bool hover_button(game_t *game, button_t *button, int x, int y) {
  SDL_Point point = {x, y};

  return SDL_PointInRect(&point, &(button->rect));
}
