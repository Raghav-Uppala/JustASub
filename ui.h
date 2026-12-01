#ifndef UI_H
#define UI_H

#include <stdbool.h>

typedef struct {
  double x;
  double speed;
} ui_t;

void ui_update(ui_t *ui, double dt, int width);

#endif
