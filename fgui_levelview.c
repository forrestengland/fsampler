#include "fgui_levelview.h"
#include <stdlib.h>
#include <math.h>

fgui_levelview* fgui_levelview_create(void) {
  fgui_levelview* levelview = malloc(sizeof(*levelview));
  levelview->x = 0;
  levelview->y = 0;
  levelview->width = 0;
  levelview->height = 0;
  levelview->value = 0.0;
  return levelview;
}

void fgui_levelview_setx(fgui_levelview* levelview, int x) {
  levelview->x = x;
}

void fgui_levelview_sety(fgui_levelview* levelview, int y) {
  levelview->y = y;
}

void fgui_levelview_setwidth(fgui_levelview* levelview, int width) {
  levelview->width = width;
}

void fgui_levelview_setheight(fgui_levelview* levelview, int height) {
  levelview->height = height;
}

void fgui_levelview_setvalue(fgui_levelview* levelview, float value) {
  levelview->value = value;
}

void fgui_levelview_draw(fgui_levelview* levelview, fgraphics* gui) {
  
  /* draw border */
  fgraphics_rectangle_draw(gui, fgraphics_color_highlight2, levelview->x, levelview->y, levelview->width, levelview->height);

  /* find out height in pixels of current value */
  int lheight = fabsf(levelview->value) * levelview->height;

  /* draw level bar graph */
  fgraphics_rectangle_drawfilled(gui, fgraphics_color_highlight2, levelview->x, levelview->y + (levelview->height - lheight),
				 levelview->width, lheight);
}

void fgui_levelview_free(fgui_levelview* levelview) {
  free(levelview);
}
