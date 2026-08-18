/* fmusic 2023 */

#include "fgui_piano.h"
#include "fgui_util.h"
#include <stdlib.h>
#include <stdio.h>

#define FGUI_PIANO_KEYBOARD_TRANSPOSE 0

int fgui_piano_cf[] = {
1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,3,3,3,3,3,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,3,3,3,3,3,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,3,3,3,3,3,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,3,3,3,3,3,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,3,3,3,3,3,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,3,3,3,3,3,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,3,3,3,3,3,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,3,3,3,3,3,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,3,3,3,3,3,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,3,3,3,3,3,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,3,3,3,3,3,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,3,3,3,3,3,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,0,3,3,3,3,
1,0,2,2,2,2,2,2,2,2,2,2,0,0,1,0,0,0,0,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,0,0,1,1,1,1,1,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,0,0,0,0,0,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,
0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0
};

int fgui_piano_dga[] = {
1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,4,4,4,4,4,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,4,4,4,4,4,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,4,4,4,4,4,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,4,4,4,4,4,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,4,4,4,4,4,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,4,4,4,4,4,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,4,4,4,4,4,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,4,4,4,4,4,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,4,4,4,4,4,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,4,4,4,4,4,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,4,4,4,4,4,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,4,4,4,4,4,
3,3,3,3,0,0,1,0,2,2,2,2,2,2,2,2,2,2,0,1,0,0,4,4,4,4,
0,0,0,0,0,1,0,0,2,2,2,2,2,2,2,2,2,2,0,0,1,0,0,0,0,0,
1,1,1,1,1,0,0,2,2,2,2,2,2,2,2,2,2,2,2,0,0,1,1,1,1,1,
1,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,0,0,0,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,
0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0
};

int fgui_piano_eb[] = {
1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,
3,3,3,3,3,0,1,0,2,2,2,2,2,2,2,2,2,2,0,
3,3,3,3,0,0,1,0,2,2,2,2,2,2,2,2,2,2,0,
0,0,0,0,0,1,0,0,2,2,2,2,2,2,2,2,2,2,0,
1,1,1,1,1,0,0,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,
1,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,
0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0
};

int fgui_piano_hic[] = {
1,1,1,1,1,1,1,1,1,1,1,1,1,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,2,2,2,2,2,2,2,2,2,2,0,1,
1,0,0,2,2,2,2,2,2,2,2,0,0,1,
0,1,0,0,0,0,0,0,0,0,0,0,1,0,
0,0,1,1,1,1,1,1,1,1,1,1,0,0
};

int fgui_piano_cf_w = 20;
int fgui_piano_dga_w = 26;
int fgui_piano_eb_w = 19;
int fgui_piano_hic_w = 14;
int fgui_piano_k_h = 26;

int fgui_piano_acc_hw = 7;
int fgui_piano_acc_h = 16;

fgui_piano* fgui_piano_create(int debug) {
  
  fgui_piano *fgp = malloc(sizeof(*fgp));

  fgp->debug = debug;
  fgp->needrefresh = 1;

  fgp->x = 0;
  fgp->y = 0;

  fgp->octaves = FGUI_PIANO_OCTAVES;
  //  fgp->octaves = 4;

  fgp->height = fgui_piano_k_h;

  fgp->octavewidth = fgui_piano_cf_w * 2;
  fgp->octavewidth += fgui_piano_dga_w * 3;
  fgp->octavewidth +=fgui_piano_eb_w * 2;

  fgp->width = fgp->octavewidth * fgp->octaves;

  fgp->width += fgui_piano_hic_w;

  fgp->on_noteon = 0;
  fgp->on_noteoff = 0;
  fgp->note_func_data = 0;

  fgp->last_mouse_note = 0;

  fgp->midi = 0;

  //  for (int i=0; i<FMIDI_NOTECOUNT; i++) {
    //    fgp->notes[i] = 0;
  //  }

  return fgp;
}

void fgui_piano_free(fgui_piano *fgp) {
  free(fgp);
}

void fgui_piano_sety(fgui_piano *fgp, int y) {
  fgp->y = y;
}

void fgui_piano_setx(fgui_piano *fgp, int x) {
  fgp->x = x;
}

int fgui_piano_mouseisinside(fgui_piano *fgp, int x, int y) {

  int xmin = fgp->x;
  int xmax = fgp->x + fgp->width;
  int ymin = fgp->y;
  int ymax = fgp->y + fgp->height;

  if (x > xmin && x < xmax && y > ymin && y < ymax) {

    printf("checking if mouse is on piano\n");
    printf("mouse: x=%d, y=%d\n", x, y);
    printf("piano rect: xmin=%d, xmax=%d, ymin=%d, ymax=%d\n", xmin, xmax, ymin, ymax);
    printf("returning true\n");

    return 1;

  } else {

    printf("returning false\n");

    return 0;

  }
}

void fgui_piano_mousedown(fgui_piano *fgp, int x, int y) {

  fgp->mouseisdown = 1;

  fgp->mousedownx = x;
  fgp->mousedowny = y;

  // relative x and y positions within the piano view
  int rx = x - fgp->x;
  int ry = y - fgp->y;

  // figure out what key was pressed
  // first get the octave
  int octave = rx / fgp->octavewidth;

  // get the offset into the octave
  int oox = rx % fgp->octavewidth;

  // get the key char name within the octave
  char key;
  char acc = ' ';

  if (oox < fgui_piano_cf_w) {

    key = 'C';

    if (oox > fgui_piano_cf_w - fgui_piano_acc_hw && ry < fgui_piano_acc_h) {
      acc = '#';
    }

  } else if (oox > fgui_piano_cf_w && oox < fgui_piano_cf_w + fgui_piano_dga_w) {

    key = 'D';

    if (oox < fgui_piano_cf_w + fgui_piano_acc_hw && ry < fgui_piano_acc_h) {

      acc = 'b';

    } else if (oox > fgui_piano_cf_w + fgui_piano_dga_w - fgui_piano_acc_hw && 
	       ry < fgui_piano_acc_h) {

      acc = '#';

    }

  } else if (oox > fgui_piano_cf_w + fgui_piano_dga_w && 
	     oox < fgui_piano_cf_w + fgui_piano_dga_w + fgui_piano_eb_w) {

    key = 'E';

    if (oox < fgui_piano_cf_w + fgui_piano_dga_w + fgui_piano_acc_hw && ry < fgui_piano_acc_h) {

      acc = 'b';

    }

  } else if (oox > fgui_piano_cf_w + fgui_piano_dga_w + fgui_piano_eb_w && 
	     oox < fgui_piano_cf_w * 2 + fgui_piano_dga_w + fgui_piano_eb_w) {

    key = 'F';

    if (oox > fgui_piano_cf_w * 2 + fgui_piano_dga_w + fgui_piano_eb_w - fgui_piano_acc_hw && 
	ry < fgui_piano_acc_h) {

      acc = '#';

    }

  } else if (oox > fgui_piano_cf_w * 2 + fgui_piano_dga_w + fgui_piano_eb_w && 
	     oox < fgui_piano_cf_w * 2 + fgui_piano_dga_w * 2 + fgui_piano_eb_w) {

    key = 'G';

    if (oox < fgui_piano_cf_w * 2 + fgui_piano_dga_w + fgui_piano_eb_w + fgui_piano_acc_hw && 
	ry < fgui_piano_acc_h) {

      acc = 'b';

    } else if (oox > fgui_piano_cf_w * 2 + fgui_piano_dga_w * 2 + 
	       fgui_piano_eb_w - fgui_piano_acc_hw && ry < fgui_piano_acc_h) {

      acc = '#';

    }

  } else if (oox > fgui_piano_cf_w * 2 + fgui_piano_dga_w * 2 + fgui_piano_eb_w && 
	     oox < fgui_piano_cf_w * 2 + fgui_piano_dga_w * 3 + fgui_piano_eb_w) {

    key = 'A';

    if (oox < fgui_piano_cf_w * 2 + fgui_piano_dga_w * 2 + fgui_piano_eb_w + fgui_piano_acc_hw && 
	ry < fgui_piano_acc_h) {

      acc = 'b';

    } else if (oox > fgui_piano_cf_w * 2 + fgui_piano_dga_w * 3 + fgui_piano_eb_w - 
	       fgui_piano_acc_hw) {

      acc = '#';

    }

  } else if (oox > fgui_piano_cf_w * 2 + fgui_piano_dga_w * 3 + fgui_piano_eb_w && 
	     oox < fgui_piano_cf_w * 2 + fgui_piano_dga_w * 3 + fgui_piano_eb_w * 2) {

    key = 'B';

    if (oox < fgui_piano_cf_w * 2 + fgui_piano_dga_w * 3 + fgui_piano_eb_w + fgui_piano_acc_hw) {

      acc = 'b';

    }

  } else {

    key = 'C';

  }

  printf("piano key pressed: %c %c %d\n", key, acc, octave);

  // translate note to midi number and call the user defined callback if set
  // first get the note number for the lowest octave, we can then transpose
  // the number to the proper octave by adding multiples of 12

  int note = 0;

  switch (key) {
  case 'C':

    note = 0;

    break;

  case 'D':

    note = 2;

    break;

  case 'E':

    note = 4;

    break;

  case 'F':

    note = 5;

    break;

  case 'G':

    note = 7;

    break;

  case 'A':

    note = 9;

    break;

  case 'B':

    note = 11;

    break;

  default:

    break;

  }

  if (acc == 'b') note -= 1;

  if (acc == '#') note += 1;

  note += 12 * octave;
  note += FGUI_PIANO_KEYBOARD_TRANSPOSE;

  fgp->last_mouse_note = note;

  printf("fgui_piano: setting note %d to 1\n", note);

  //  fgp->notes[note] = 1;

    if (fgp->on_noteon) {

      fgp->on_noteon(fgp->note_func_data, note);

  }

}

void fgui_piano_mouseup(fgui_piano *fgp) {

  fgp->mouseisdown = 0;

  printf("fgui_piano: setting note %d to 0\n", fgp->last_mouse_note);

  //  fgp->notes[fgp->last_mouse_note] = 0;

  if (fgp->on_noteoff) {

    fgp->on_noteoff(fgp->note_func_data, fgp->last_mouse_note);

  }

}

void fgui_piano_draw(fgui_piano *fgp, fgraphics *fg) {

  /*  fgraphics_rectangle_drawfilled(fg, fgraphics_gc_foreground, 
      fgp->x, fgp->y, fgp->width, fgp->height); */

  int octave;
  int dx = 0;
  int dy = 0;
  int sx;
  int sy;

  for (octave = 0; octave<fgp->octaves; octave++) {

    int note = octave * 12 + FGUI_PIANO_KEYBOARD_TRANSPOSE;
    int notepxo = 0;

    /* draw the 'c' keys */
    for (sx = 0; sx<fgui_piano_cf_w; sx++) {

      for (sy = 0; sy<fgui_piano_k_h; sy++) {

	notepxo = sy * fgui_piano_cf_w + sx;

	dx = fgp->x + (fgp->octavewidth * octave) + sx;
	dy = fgp->y + sy;

	if (fgui_piano_cf[notepxo] == 1) {

	  fgraphics_point_draw(fg, fgraphics_color_foreground, dx, dy);

	} else if (fgui_piano_cf[notepxo] == 2) {

	  /* if the note is down draw the key filled in */
	  if (fgp->midi->notes[note]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	} else if (fgui_piano_cf[notepxo] == 3) {

	  /* if c# is pressed draw it filled in */
	  if (fgp->midi->notes[note+1]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	}

      }

    }

    note += 2;

    /* draw the 'd' keys */
    for (sx = 0; sx<fgui_piano_dga_w; sx++) {

      for (sy = 0; sy<fgui_piano_k_h; sy++) {

	notepxo = sy * fgui_piano_dga_w + sx;

	dx = fgp->x + (fgp->octavewidth * octave) + fgui_piano_cf_w + sx;
	dy = fgp->y + sy;

	if (fgui_piano_dga[notepxo] == 1) {

	  fgraphics_point_draw(fg, fgraphics_color_foreground, dx, dy);

	} else if (fgui_piano_dga[notepxo] == 2) {

	  if (fgp->midi->notes[note]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	} else if (fgui_piano_dga[notepxo] == 3) {

	  if (fgp->midi->notes[note-1]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	} else if (fgui_piano_dga[notepxo] == 4) {

	  if (fgp->midi->notes[note+1]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	}

      } 

    }

    note += 2;

    /* draw the 'e' keys */
    for (sx = 0; sx<fgui_piano_eb_w; sx++) {

      for (sy = 0; sy<fgui_piano_k_h; sy++) {

	notepxo = sy * fgui_piano_eb_w + sx;

	dx = fgp->x + (fgp->octavewidth * octave) + fgui_piano_cf_w + fgui_piano_dga_w + sx;
	dy = fgp->y + sy;

	if (fgui_piano_eb[notepxo] == 1) {

	  fgraphics_point_draw(fg, fgraphics_color_foreground, dx, dy);

	} else if (fgui_piano_eb[notepxo] == 2) {

	  if (fgp->midi->notes[note]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	} else if (fgui_piano_eb[notepxo] == 3) {

	  if (fgp->midi->notes[note-1]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	}

      }

    }

    note += 1;

    /* draw the 'f' keys */

    for (sx = 0; sx<fgui_piano_cf_w; sx++) {

      for (sy = 0; sy<fgui_piano_k_h; sy++) {

	notepxo = sy * fgui_piano_cf_w + sx;

	dx = fgp->x + (fgp->octavewidth * octave) + fgui_piano_cf_w + fgui_piano_dga_w + 
	  fgui_piano_eb_w + sx;
	dy = fgp->y + sy;

	if (fgui_piano_cf[notepxo] == 1) {

	  fgraphics_point_draw(fg, fgraphics_color_foreground, dx, dy);

	} else if (fgui_piano_cf[notepxo] == 2) {

	  if (fgp->midi->notes[note]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	} else if (fgui_piano_cf[notepxo] == 3) {

	  if (fgp->midi->notes[note+1]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	}

      }

    }

    note += 2;

    /* draw the 'g' keys */

    for (sx = 0; sx<fgui_piano_dga_w; sx++) {

      for (sy = 0; sy<fgui_piano_k_h; sy++) {

	notepxo = sy * fgui_piano_dga_w + sx;

	dx = fgp->x + (fgp->octavewidth * octave) + (fgui_piano_cf_w * 2) + 
	  fgui_piano_dga_w + fgui_piano_eb_w + sx;
	dy = fgp->y + sy;

	if (fgui_piano_dga[notepxo] == 1) {

	  fgraphics_point_draw(fg, fgraphics_color_foreground, dx, dy);

	} else if (fgui_piano_dga[notepxo] == 2) {

	  if (fgp->midi->notes[note]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	} else if (fgui_piano_dga[notepxo] == 3) {

	  if (fgp->midi->notes[note-1]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	} else if (fgui_piano_dga[notepxo] == 4) {

	  if (fgp->midi->notes[note+1]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	}

      }

    }

    note += 2;

    /* draw the 'a' keys */

    for (sx = 0; sx<fgui_piano_dga_w; sx++) {

      for (sy = 0; sy<fgui_piano_k_h; sy++) {

	notepxo = sy * fgui_piano_dga_w + sx;

	dx = fgp->x + (fgp->octavewidth * octave) + (fgui_piano_cf_w * 2) + 
	  (fgui_piano_dga_w * 2) + fgui_piano_eb_w + sx;
	dy = fgp->y + sy;

	if (fgui_piano_dga[notepxo] == 1) {

	  fgraphics_point_draw(fg, fgraphics_color_foreground, dx, dy);

	} else if (fgui_piano_dga[notepxo] == 2) {

	  if (fgp->midi->notes[note]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	} else if (fgui_piano_dga[notepxo] == 3) {

	  if (fgp->midi->notes[note-1]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	} else if (fgui_piano_dga[notepxo] == 4) {

	  if (fgp->midi->notes[note+1]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	}

      }

    }

    note += 2;

    /* draw the 'b' keys */

    for (sx = 0; sx<fgui_piano_eb_w; sx++) {

      for (sy = 0; sy<fgui_piano_k_h; sy++) {

	notepxo = sy * fgui_piano_eb_w + sx;

	dx = fgp->x + (fgp->octavewidth * octave) + (fgui_piano_cf_w * 2) + 
	  (fgui_piano_dga_w * 3) + fgui_piano_eb_w + sx;
	dy = fgp->y + sy;

	if (fgui_piano_eb[notepxo] == 1) {

	  fgraphics_point_draw(fg, fgraphics_color_foreground, dx, dy);

	} else if (fgui_piano_eb[notepxo] == 2) {

	  if (fgp->midi->notes[note]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	} else if (fgui_piano_eb[notepxo] == 3) {

	  if (fgp->midi->notes[note-1]) {

	    fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	  }

	}

      }

    }

  }

  /* draw final 'c' key */
  for (sx = 0; sx<fgui_piano_hic_w; sx++) {

    for (sy = 0; sy<fgui_piano_k_h; sy++) {

      int hicpxo = sy * fgui_piano_hic_w + sx;

      dx = fgp->x + fgp->width - fgui_piano_hic_w;
      dy = fgp->y + sy;

      if (fgui_piano_hic[hicpxo] == 1) {

	fgraphics_point_draw(fg, fgraphics_color_foreground, dx, dy);

      } else if (fgui_piano_hic[hicpxo] == 2) {

	if (fgp->midi->notes[108]) {

	  fgraphics_point_draw(fg, fgraphics_color_highlight2, dx, dy);

	}

      }

    } 

  } 

  //  fgraphics_flush(fg);

  if (fgp->debug) printf("resetting piano needrefresh\n");
  fgp->needrefresh = 0;
}

void fgui_piano_setnoteonfunc(fgui_piano *fgp, fgui_piano_note_func on_noteon) {

  fgp->on_noteon = on_noteon;

}

void fgui_piano_setnoteofffunc(fgui_piano *fgp, fgui_piano_note_func on_noteoff) {

  fgp->on_noteoff = on_noteoff;

}

void fgui_piano_setnotefuncdata(fgui_piano *fgp, void *note_func_data) {

  fgp->note_func_data = note_func_data;

}

void fgui_piano_keydown(fgui_piano *fgp, char c) {

  int note = -1;

  switch (c) {
  case 'z':

    note = 0;

    break;

  case 's':

    note = 1;

    break;

  case 'x':

    note = 2;

    break;

  case 'd':

    note = 3;

    break;

  case 'c':

    note = 4;

    break;

  case 'v':

    note = 5;

    break;

  case 'g':

    note = 6;

    break;

  case 'b':

    note = 7;

    break;

  case 'h':

    note = 8;

    break;

  case 'n':

    note = 9;

    break;

  case 'j':

    note = 10;

    break;

  case 'm':

    note = 11;

    break;

  case 'q':

    note = 12;

    break;

  case '2':

    note = 13;

    break;

  case 'w':

    note = 14;

    break;

  case '3':

    note = 15;

    break;

  case 'e':

    note = 16;

    break;

  case 'r':

    note = 17;

    break;

  case '5':

    note = 18;

    break;

  case 't':

    note = 19;

    break;

  case '6':

    note = 20;

    break;

  case 'y':

    note = 21;

    break;

  case '7':

    note = 22;

    break;

  case 'u':

    note = 23;

    break;

  default:

    break;

  }

  if (note > -1) {

    note += FGUI_PIANO_KEYBOARD_TRANSPOSE;

    if (fgp->on_noteon) fgp->on_noteon(fgp->note_func_data, note);

  }

}

void fgui_piano_keyup(fgui_piano *fgp, char c) {

  int note = -1;

  switch (c) {
  case 'z':
    note = 0;
    break;
  case 's':
    note = 1;
    break;
  case 'x':
    note = 2;
    break;
  case 'd':
    note = 3;
    break;
  case 'c':
    note = 4;
    break;
  case 'v':
    note = 5;
    break;
  case 'g':
    note = 6;
    break;
  case 'b':
    note = 7;
    break;
  case 'h':
    note = 8;
    break;
  case 'n':
    note = 9;
    break;
  case 'j':
    note = 10;
    break;
  case 'm':
    note = 11;
    break;
  case 'q':
    note = 12;
    break;
  case '2':
    note = 13;
    break;
  case 'w':
    note = 14;
    break;
  case '3':
    note = 15;
    break;
  case 'e':
    note = 16;
    break;
  case 'r':
    note = 17;
    break;
  case '5':
    note = 18;
    break;
  case 't':
    note = 19;
    break;
  case '6':
    note = 20;
    break;
  case 'y':
    note = 21;
    break;
  case '7':
    note = 22;
    break;
  case 'u':
    note = 23;
    break;
  default:
    break;
  }

  if (note > -1) {
    note += FGUI_PIANO_KEYBOARD_TRANSPOSE;
    if (fgp->on_noteoff) fgp->on_noteoff(fgp->note_func_data, note);
  }
}

void fgui_piano_set_midi(fgui_piano *fgp, fmidi *midi) {
  fgp->midi = midi;
}
