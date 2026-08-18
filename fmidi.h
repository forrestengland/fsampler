/* fmusic
   2023 */

#ifndef H_FMIDI
#define H_FMIDI

#define FMIDI_NOTECOUNT 128

typedef void (*fmidi_cc_func)(void *, int, int);

typedef struct fmidi_s {

  int notes[FMIDI_NOTECOUNT];

  fmidi_cc_func on_cc;
  void *on_cc_data;
  
} fmidi;

fmidi* fmidi_create(void);
void fmidi_noteon(fmidi *fm, int note);
void fmidi_noteoff(fmidi *fm, int note);
void fmidi_free(fmidi *fm);
void fmidi_setoncc(fmidi *fm, fmidi_cc_func oncc, void *onccdata);
void fmidi_controlchange(fmidi *fm, int number, int value);

#endif
