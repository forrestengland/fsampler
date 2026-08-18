/* fmusic 2023 */
#ifndef H_FGUI_PIANO
#define H_FGUI_PIANO

#include "fgraphics.h"
#include "fmidi.h"

#define FGUI_PIANO_DEBUG 1
#define FGUI_PIANO_OCTAVES 9

/* function pointer - callback function type when piano key is clicked on */
typedef void (*fgui_piano_note_func)(void*, int);

typedef struct fgui_piano_s {

  int debug;
  int needrefresh;

  int x;
  int y;

  int octaves;

  int octavewidth;

  int height;
  int width;

  int mouseisdown;
  int mousedownx;
  int mousedowny;

  fgui_piano_note_func on_noteon;
  fgui_piano_note_func on_noteoff;
  void *note_func_data;

  int last_mouse_note;

  fmidi *midi;

} fgui_piano;

fgui_piano* fgui_piano_create(int debug);
void fgui_piano_free(fgui_piano *fgp);
void fgui_piano_setx(fgui_piano *fgp, int x);
void fgui_piano_sety(fgui_piano *fgp, int y);
int fgui_piano_mouseisinside(fgui_piano *fgp, int x, int y);
void fgui_piano_mousedown(fgui_piano *fgp, int x, int y);
void fgui_piano_mouseup(fgui_piano *fgp);
void fgui_piano_draw(fgui_piano *fgp, fgraphics *fg);
void fgui_piano_setnoteonfunc(fgui_piano *fgp, fgui_piano_note_func on_noteon);
void fgui_piano_setnoteofffunc(fgui_piano *fgp, fgui_piano_note_func on_noteoff);
void fgui_piano_setnotefuncdata(fgui_piano *fgp, void *note_func_data);
void fgui_piano_keydown(fgui_piano *fgp, char c);
void fgui_piano_keyup(fgui_piano *fgp, char c);
void fgui_piano_set_midi(fgui_piano *fgp, fmidi *midi);

#endif
