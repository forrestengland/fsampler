#ifndef H_FGUI_LEVELVIEW
#define H_FGUI_LEVELVIEW

#include "fgraphics.h"

typedef struct {
  int x;
  int y;
  int width;
  int height;
  float value;
} fgui_levelview;

fgui_levelview* fgui_levelview_create(void);
void fgui_levelview_setx(fgui_levelview* levelview, int x);
void fgui_levelview_sety(fgui_levelview* levelview, int y);
void fgui_levelview_setwidth(fgui_levelview* levelview, int width);
void fgui_levelview_setheight(fgui_levelview* levelview, int height);
void fgui_levelview_setvalue(fgui_levelview* levelview, float value);
void fgui_levelview_draw(fgui_levelview* levelview, fgraphics* gui);
void fgui_levelview_free(fgui_levelview* levelview);

#endif
