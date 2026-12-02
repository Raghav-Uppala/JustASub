#include "graphics.h"
#include "game.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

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

void draw_button(game_t *game, button_t *button, TTF_Font *font) {
  draw_rect(game, button->rect, (button->hovered == true) ?
            button->hcolor : button->ncolor);

  draw_centered_text(game, font, button->text, button->rect, button->tcolor);

  SDL_SetRenderDrawColor(game->renderer, button->border.r, button->border.g, button->border.b, button->border.a);
  SDL_RenderDrawRect(game->renderer, &(button->rect));
}


bool hover_button(game_t *game, button_t *button, int x, int y) {
  SDL_Point point = {x, y};

  return SDL_PointInRect(&point, &(button->rect));
}

void draw_text(game_t *game, TTF_Font *font, const char *text, int x, int y, SDL_Color color) {
  SDL_Surface *surface = TTF_RenderText_Blended(font, text, color);

  if (surface == NULL) {
    return;
  }

  SDL_Texture *texture = SDL_CreateTextureFromSurface(game->renderer, surface);

  // surface width and height are div. by the supersample multiplier

  int supersample = game->settings.supersample;

  SDL_Rect rect = {x, y, surface->w / supersample, surface->h / supersample};

  SDL_FreeSurface(surface);

  if (texture == NULL) {
    return;
  }

  SDL_RenderCopy(game->renderer, texture, NULL, &rect);

  SDL_DestroyTexture(texture);
}

void draw_centered_text(game_t *game, TTF_Font *font, const char *text,
                        SDL_Rect rect, SDL_Color color) {
  int txtw = 0;
  int txth = 0;
  int supersample = game->settings.supersample;

  if (font == NULL || text == NULL || text[0] == '\0' ||
      supersample <= 0) {
    return;
  }

  if (TTF_SizeText(font, text, &txtw, &txth) != 0) {
    return;
  }

  int x = rect.x + (rect.w - txtw / supersample) / 2;
  int y = rect.y + (rect.h - txth / supersample) / 2;

  draw_text(game, font, text, x, y, color);
}

void selector_layout(selector_t *selector) {
  SDL_Rect rect = selector->rect;

  int arrow_w = rect.h;

  selector->left.rect = (SDL_Rect) {
    rect.x + rect.w / 2,
    rect.y,
    arrow_w,
    rect.h
  };

  selector->right.rect = (SDL_Rect) {
    rect.x + rect.w - arrow_w,
    rect.y,
    arrow_w,
    rect.h
  };
}

void draw_selector(game_t *game, selector_t *selector, TTF_Font *font) {
  SDL_Rect rect = selector->rect;

  SDL_Rect bounds = {
    rect.x + rect.w / 2,
    rect.y,
    rect.w - rect.w / 2,
    rect.h
  };

  draw_rect(game, bounds, selector->bg);
  
  if ((selector->text != NULL) &&
      (selector->text[0] != '\0') &&
      (font != NULL) &&
      game->settings.supersample > 0) {
    int txth = 0;

    if (TTF_SizeText(font, selector->text, NULL, &txth) == 0) {
      int y = rect.y + (rect.h - txth / game->settings.supersample) / 2;

      draw_text(game, font, selector->text, rect.x, y, selector->tcolor);
    }
  }

  SDL_Rect center = {
    selector->left.rect.x + selector->left.rect.w,
    rect.y,
    selector->right.rect.x - (selector->left.rect.x + selector->left.rect.w),
    rect.h
  };

  if ((selector->options != NULL) && (selector->selected >= 0) &&
      (selector->selected < selector->count)) {
    draw_centered_text(game, font, selector->options[selector->selected], center, selector->tcolor);
  }

  draw_button(game, &selector->left, font);
  draw_button(game, &selector->right, font);

  SDL_SetRenderDrawColor(game->renderer, selector->border.r, selector->border.g,
                      selector->border.b, selector->border.a);
  SDL_RenderDrawRect(game->renderer, &bounds);
}

void selector_init(selector_t *selector) {
  selector->left = (button_t){
    .text = "<",
    .hovered = false,
    .hcolor = selector->hcolor,
    .ncolor = selector->bg,
    .border = selector->border,
    .tcolor = selector->tcolor
  };

  selector->right = selector->left;
  selector->right.text = ">";

  selector_layout(selector);
}

void click_selector(game_t *game, selector_t *selector, int x, int y, int *option) {
  if (hover_button(game, &(selector->left), x, y) == true) {
    selector->selected -= 1;
    if (selector->selected < 0) {
      selector->selected = 0;
    }
  }
  
  if (hover_button(game, &(selector->right), x, y) == true) {
    selector->selected += 1;
    if (selector->selected >= selector->count) {
      selector->selected = selector->count - 1;
    }
  }

  *option = atoi(selector->options[selector->selected]);
}
