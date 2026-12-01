#include "ui.h"

void ui_update(ui_t *ui, double dt, int width) {
  ui->x += ui->speed * dt;
  if (ui->x > width) {
    ui->x = 0;
  }
}
