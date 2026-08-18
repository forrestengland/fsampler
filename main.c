#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <signal.h>
#include <string.h>
#include <assert.h>
#include "fgraphics.h"
#include "faudio.h"
#include "fmidiin.h"
#include "fgui_waveview.h"
#include "fgui_levelview.h"
#include "fpixelfont.h"

#define SCREENW 800
#define SCREENH 480
#define FULLSCREEN 0

#define PADDING 10

#define LEVELVIEWW 25
#define LEVELVIEWH 100

#define FONTW 8
#define FONTH 8

#define SPACEBARKEYCODE 32
#define PKEYCODE 112
#define ONEKEYCODE 49
#define TWOKEYCODE 50
#define THREEKEYCODE 51
#define FOURKEYCODE 52
#define FIVEKEYCODE 53
#define SIXKEYCODE 54
#define SEVENKEYCODE 55
#define EIGHTKEYCODE 56

#define RECORDINGLENGTH 10 /* maximum recording length in seconds */

#define LABELSTR "FSAMPLER"
#define RECORDSTR "RECORD"
#define PLAYSTR "PLAY"
#define STOPSTR "STOP"

#define PADCOUNT 8

#define PADAMP 0.5

int quit = 0;
int update = 1;
float level = 0.0;
float outlevel = 0.0;
unsigned long maxreclength = RECORDINGLENGTH * FAUDIO_SAMPLERATE;
unsigned long reclength = 0;
int playing = 0;
float playindex = 0.0;
int recording = 0;
float* recbuffer = 0;
fgui_waveview* waveview = 0;
int padactive[PADCOUNT] = {0,0,0,0,0,0,0,0};
unsigned long startsample[PADCOUNT] = {0,0,0,0,0,0,0,0};
unsigned long endsample[PADCOUNT] = {0,0,0,0,0,0,0,0};
unsigned long padplaypos[PADCOUNT] = {0,0,0,0,0,0,0,0};

fmidiin* midiin = 0;
int midiinputindex = 0;

faudio* audio = 0;
int audioinputindex = 0;

int configview = 0;
int loadview = 0;

/* signal handler function for force quit */
void catch_int(int sig_num) {
  signal(SIGINT, catch_int);
  printf("caught interrupt, quitting\n");
  fflush(stdout);
  quit = 1;
}

void audioprocess(void* data, float* insamples, float* outsamples) {

  for (int s=0; s<FAUDIO_SAMPLESPERBUFFER; s++) {

    /* update level monitor value */
    if (!configview && !loadview) update = 1;
    level = insamples[s];

    /* handle recording */
    if (recording) {
      if (reclength >= maxreclength) {
	reclength = maxreclength - 1;
	recording = 0;
      } else {
	recbuffer[reclength] = insamples[s];
	reclength++;
      }
    }

    /* set output sample */
    float out = 0.0;

    if (playing) {
      int playint = playindex;
      if (playint >= reclength) {
	playint = reclength;
	playing = 0;
	playindex = 0.0;
      } else {
	out = recbuffer[playint];
	playindex += 1.0;
      }
    } else { /* play pads */
      for (int p=0; p<PADCOUNT; p++) {
	if (padactive[p]) {
	  if (padplaypos[p] >= endsample[p]) {
	    padplaypos[p] = startsample[p];
	    padactive[p] = 0;
	  } else {
	    out += PADAMP * recbuffer[padplaypos[p]];
	    padplaypos[p]++;
	  }
	}
      }
    }

    outsamples[s] = out;
    outlevel = out;
  }
}

void onmidiin(void* data, int status, int data1, int data2) {

  printf("got midi: %02x %02x %02x\n", status, data1, data2);

  if (status == 0x99) {
    if (data1 == 0x1e) {
      padplaypos[0] = startsample[0];
      padactive[0] = 1;
    } else if (data1 == 0x1f) {
      padplaypos[1] = startsample[1];
      padactive[1] = 1;
    } else if (data1 == 0x20) {
      padplaypos[2] = startsample[2];
      padactive[2] = 1;
    } else if (data1 == 0x21) {
      padplaypos[3] = startsample[3];
      padactive[3] = 1;
    } else if (data1 == 0x22) {
      padplaypos[4] = startsample[4];
      padactive[4] = 1;
    } else if (data1 == 0x23) {
      padplaypos[5] = startsample[5];
      padactive[5] = 1;
    } else if (data1 == 0x24) {
      padplaypos[6] = startsample[6];
      padactive[6] = 1;
    } else if (data1 == 0x25) {
      padplaypos[7] = startsample[7];
      padactive[7] = 1;
    }
  }

}

void keypress(void* data, int keycode) {
  printf("key press: %d\n", keycode);
  if (keycode == SPACEBARKEYCODE) { /* spacebar */
    recording = !recording;
    if (recording) {
      reclength = 0; /* record over any old recording for now */
    }
  } else if (keycode == PKEYCODE) { /* p key */
    playing = !playing;
    if (playing) {
      playindex = 0.0;
    }
  } else if (keycode == ONEKEYCODE) {
    padplaypos[0] = startsample[0];
    padactive[0] = 1;
  } else if (keycode == TWOKEYCODE) {
    padplaypos[1] = startsample[1];
    padactive[1] = 1;
  } else if (keycode == THREEKEYCODE) {
    padplaypos[2] = startsample[2];
    padactive[2] = 1;
  } else if (keycode == FOURKEYCODE) {
    padplaypos[3] = startsample[3];
    padactive[3] = 1;
  } else if (keycode == FIVEKEYCODE) {
    padplaypos[4] = startsample[4];
    padactive[4] = 1;
  } else if (keycode == SIXKEYCODE) {
    padplaypos[5] = startsample[5];
    padactive[5] = 1;
  } else if (keycode == SEVENKEYCODE) {
    padplaypos[6] = startsample[6];
    padactive[6] = 1;
  } else if (keycode == EIGHTKEYCODE) {
    padplaypos[7] = startsample[7];
    padactive[7] = 1;
  }
}

void keyrelease(void* data, int keycode) {

  printf("key release: %d\n", keycode);

  if (keycode == ONEKEYCODE) {
    padactive[0] = 0;
  } else if (keycode == TWOKEYCODE) {
    padactive[1] = 0;
  } else if (keycode == THREEKEYCODE) {
    padactive[2] = 0;
  } else if (keycode == FOURKEYCODE) {
    padactive[3] = 0;
  } else if (keycode == FIVEKEYCODE) {
    padactive[4] = 0;
  } else if (keycode == SIXKEYCODE) {
    padactive[5] = 0;
  } else if (keycode == SEVENKEYCODE) {
    padactive[6] = 0;
  } else if (keycode == EIGHTKEYCODE) {
    padactive[7] = 0;
  }
}

void draw(fgraphics* gui,
	  fgui_levelview* levelview, fgui_levelview* outlevelview, 
	  fpixelfont* font) {

  assert(waveview);

  /* erase screen */
  fgraphics_rectangle_drawfilled_custom(gui,0,0,
					SCREENW,SCREENH,
					0,0,0);

  if (configview) {

    /* draw control to exit back to main screen */
    fpixelfont_print(font, gui, PADDING, PADDING, "exit");

    /* here we allow the user to choose the midi input device */
    fpixelfont_print(font, gui, PADDING, PADDING*2 + FONTH, "midi input:");

    int mididevicecount = fmidiin_getdevicecount(midiin);
    int inputdc = 0;
    const char* name = 0;
    int isinput;
    /* find out how many midi input devices there are */
    for (int id=0; id<mididevicecount; id++) {
      name = fmidiin_getdeviceinfo(midiin, id, &isinput);
      if (isinput) inputdc++;
    }

    /* show a box with enough height to hold all the midi input names */
    int namelenmax = 40;
    int mx = PADDING;
    int my = PADDING * 2 + FONTH * 2;
    int mw = namelenmax * FONTW;
    int mh = FONTH * inputdc;
    fgraphics_rectangle_draw(gui, fgraphics_color_highlight2, mx, my, mw, mh);

    /* highlight the selected midi input device */
    int nmx = mx;
    int nmy = my + (midiinputindex * FONTH);
    int nmw = mw;
    int nmh = FONTH;
    fgraphics_rectangle_drawfilled(gui, fgraphics_color_highlight, nmx, nmy, nmw, nmh);

    /* draw the midi input device names */
    int inputindex = 0;
    for (int id=0; id<mididevicecount; id++) {
      name = fmidiin_getdeviceinfo(midiin, id, &isinput);
      if (!isinput) continue;
      printf("printing midi input id %d, name %s\n", id, name);
      fpixelfont_print(font, gui, PADDING, (PADDING * 2) + (FONTH * 2) + (inputindex * FONTH), name);
      inputindex++;
    }

    /* allow selection of audio input device */
    fpixelfont_print(font, gui, PADDING, (PADDING * 3) + (FONTH * 2) + inputindex * FONTH, "audio input:");

    int audiodevicecount = faudio_getdevicecount(audio);
    printf("got %d audio devices\n", audiodevicecount);

    /* find out how many audio input devices there are */
    int ainputdc = faudio_getinputdevicecount(audio);
    
    /* show a box with enough height to hold all the midi input names */    
    int anamelenmax = 40;
    int amx = PADDING;
    int amy = (PADDING * 3) + (FONTH * 3) + inputindex * FONTH;
    int amw = anamelenmax * FONTW;
    int amh = FONTH * ainputdc;
    fgraphics_rectangle_draw(gui, fgraphics_color_highlight2, amx, amy, amw, amh);

    /* highlight the selected audio input device */
    int anmx = amx;
    int anmy = amy + (audioinputindex * FONTH);
    int anmw = amw;
    int anmh = FONTH;
    fgraphics_rectangle_drawfilled(gui, fgraphics_color_highlight, anmx, anmy, anmw, anmh);

    /* draw the audio input device names */
    int ainputindex = 0;
    const char* aname = 0;
    int aisinput;
    for (int aid=0; aid<audiodevicecount; aid++) {
      aname = faudio_getdeviceinfo(audio, aid, &aisinput);
      if (!aisinput) continue;
      printf("printing audio input id %d, name %s\n", aid, aname);
      fpixelfont_print(font, gui, PADDING, (PADDING * 3) + (FONTH * 3) + (inputindex * FONTH) +
		       (ainputindex * FONTH), aname);
      ainputindex++;
    }
  } else if (loadview) {

    /* draw the screen to allow loading of an audio file */

    /* draw control to exit back to main screen */
    fpixelfont_print(font, gui, PADDING, PADDING, "exit");

    /* here we allow the user to choose a file */
    fpixelfont_print(font, gui, PADDING, PADDING*2 + FONTH, "choose audio file:");

    
  } else {

    fpixelfont_print(font, gui, PADDING, PADDING, LABELSTR);
    if (recording) {
      fpixelfont_setcolor(font, 255, 0, 0);
    } else {
      fpixelfont_setcolor(font, 0, 255, 0);
    }
    fpixelfont_print(font, gui, PADDING * 2 + FONTW * strlen(LABELSTR),
		     PADDING,  RECORDSTR);
    if (playing) {
      fpixelfont_setcolor(font, 255, 0, 0);
    } else {
      fpixelfont_setcolor(font, 0, 255, 0);
    }
    fpixelfont_print(font, gui,
		     PADDING * 3 + FONTW * strlen(LABELSTR) +
		     FONTW * strlen(RECORDSTR), 
		     PADDING, PLAYSTR);
    fpixelfont_setcolor(font, 0, 255, 0);
    fpixelfont_print(font, gui,
		     PADDING * 4 + FONTW * strlen(LABELSTR) +
		     FONTW * strlen(RECORDSTR) +
		     FONTW * strlen(PLAYSTR), PADDING, STOPSTR);

    fpixelfont_print(font, gui,
		     PADDING * 5 + FONTW * strlen(LABELSTR) +
		     FONTW * strlen(RECORDSTR) + 
		     FONTW * strlen(PLAYSTR) +
		     FONTW * strlen(STOPSTR), PADDING, "SAVE");

    fpixelfont_print(font, gui,
		     PADDING * 6 + FONTW * strlen(LABELSTR) +
		     FONTW * strlen(RECORDSTR) + 
		     FONTW * strlen(PLAYSTR) +
		     FONTW * strlen(STOPSTR) +
		     FONTW * strlen("SAVE"), PADDING, "LOAD");

    fpixelfont_print(font, gui,
		     PADDING * 7 + FONTW * strlen(LABELSTR) +
		     FONTW * strlen(RECORDSTR) + 
		     FONTW * strlen(PLAYSTR) +
		     FONTW * strlen(STOPSTR) +
		     FONTW * strlen("SAVE") +
		     FONTW * strlen("LOAD"), PADDING, "CONFIG");  

    fgui_levelview_setvalue(levelview, level);
    fgui_levelview_draw(levelview, gui);

    fgui_waveview_draw(waveview, gui);

    fgui_levelview_setvalue(outlevelview, outlevel);
    fgui_levelview_draw(outlevelview, gui);

    /* draw pad info */
    for (int p=0; p<PADCOUNT; p++) {
      if (padactive[p]) {
	fpixelfont_setcolor(font, 255, 0, 0);
      } else {
	fpixelfont_setcolor(font, 0, 255, 0);
      }
      char* padstr = "PAD";
      fpixelfont_print(font, gui, PADDING, (PADDING * 3) +
		       (p * PADDING) + FONTH + (FONTH * p) +
		       levelview->height, padstr);
      int padnumstrlen = 2;
      char padnumstr[padnumstrlen];
      int dy = (PADDING * 3) + (p * PADDING) +
	FONTH + (FONTH * p) + levelview->height;
      snprintf(padnumstr, padnumstrlen, "%1d", p);
      fpixelfont_print(font, gui, PADDING + (FONTW * strlen(padstr)), 
		       dy, padnumstr);
      fpixelfont_setcolor(font, 0, 255, 0);

      /* startsample */
      int samplestrlen = 9;
      char samplestr[samplestrlen];
      snprintf(samplestr, samplestrlen, "%08lx", startsample[p]);
      fpixelfont_print(font, gui, (PADDING * 2) +
		       (FONTW * (strlen(padstr) + 1)),
		       dy, samplestr);
      char* rangestr = "->";
      fpixelfont_print(font, gui, (PADDING * 2) +
		       (FONTW * (strlen(padstr) + 1)) +
		       (FONTW * (samplestrlen - 1)),
		       dy, rangestr);
      /* endsample */
      snprintf(samplestr, samplestrlen, "%08lx", endsample[p]);
      fpixelfont_print(font, gui, (PADDING * 2) +
		       (FONTW * (strlen(padstr) + 1)) +
		       (FONTW * (samplestrlen - 1)) +
		       (FONTW * strlen(rangestr)),
		       dy, samplestr);

      /* setstart */
      char* setstartstr = "SETSTART";
      fpixelfont_print(font, gui, 
		       (PADDING * 3) + (FONTW * (strlen(padstr) + 1)) +
		       (FONTW * (samplestrlen - 1) * 2) +
		       (FONTW * strlen(rangestr)),
		       dy, setstartstr);

      /* setend */
      char* setendstr = "SETEND";
      fpixelfont_print(font, gui, 
		       (PADDING * 4) + (FONTW * (strlen(padstr) + 1)) +
		       (FONTW * (samplestrlen - 1) * 2) +
		       (FONTW * strlen(rangestr)) +
		       (FONTW * strlen(setstartstr)),
		       dy, setendstr);
    } 
  }
  
  fgraphics_flush(gui);
}

void midiindeviceclicked(int mindex) {
  printf("midi input device clicked: %d\n", mindex);
  /* set the midi input device */
  fmidiin_setinputdevice(midiin, mindex);
  midiinputindex = mindex;
  update = 1;
}

void audioindeviceclicked(int aindex) {
  printf("audio input device clicked: %d\n", aindex);
  /* set the audio input device */
  faudio_setinputdevice(audio, aindex);
  audioinputindex = aindex;
  update = 1;
}

void mousedown(void* data, int x, int y) {

  printf("mouse down at %d, %d\n", x, y);

  assert(waveview);

  int miny = PADDING;
  int maxy = PADDING + FONTH;

  if (configview) {

    int exitminx = PADDING;
    int exitmaxx = exitminx + FONTW * strlen("EXIT");

    /* find out if exit config was clicked */
    if (x >= exitminx && x < exitmaxx && y >= miny && y < maxy) {
      configview = 0;
      update = 1;
    } else {
      /* find out if midi input device was clicked */
      /* find out the midi input device count */
      int midc = fmidiin_getinputdevicecount(midiin);
      int midix = PADDING;
      int midiy = PADDING * 2 + FONTH * 2;
      int midiw = FONTW * 40;
      int midih = FONTH;
      for (int midi = 0; midi < midc; midi++) {
	if (x >= midix && x < midix + midiw && y >= midiy && y < midiy + midih) {
	  midiindeviceclicked(midi);
	}
	midiy += FONTH;
      }

      /* find out if audio input device was clicked*/
      int aidc = faudio_getinputdevicecount(audio);
      int ax = PADDING;
      int ay = PADDING * 3 + FONTH * 3 + midc * FONTH;
      int aw = FONTW * 40;
      int ah = FONTH;
      for (int ad=0; ad<aidc; ad++) {
	if (x >= ax && x < ax + aw && y >= ay && y < ay + ah) {
	  audioindeviceclicked(ad);
	}
	ay += FONTH;
      }
    }

  } else {

    int recminx = PADDING * 2 + FONTW * strlen(LABELSTR);
    int recmaxx = recminx + FONTW * strlen(RECORDSTR);
    int playminx = PADDING * 3 + FONTW * strlen(LABELSTR) +
      FONTW * strlen(RECORDSTR);
    int playmaxx = playminx + FONTW * strlen(PLAYSTR);
    int stopminx = PADDING * 4 + FONTW * strlen(LABELSTR) +
      FONTW * strlen(RECORDSTR) + FONTW * strlen(PLAYSTR);
    int stopmaxx = stopminx + FONTW * strlen(STOPSTR);
    int saveminx = PADDING * 5 + FONTW * strlen(LABELSTR) +
      FONTW * strlen(RECORDSTR) + FONTW * strlen(PLAYSTR) + 
      FONTW * strlen(STOPSTR);
    int savemaxx = saveminx + FONTW * strlen("SAVE");
    int loadminx = saveminx + PADDING + FONTW * strlen("SAVE");
    int loadmaxx = loadminx + FONTW * strlen("LOAD");
    int configminx = loadmaxx + PADDING;
    int configmaxx = configminx + FONTW * strlen("CONFIG");
    if (x >= recminx && x < recmaxx && y >= miny && y < maxy) {
      /* record clicked */
      reclength = 0;
      recording = 1;
    } else if (x >= playminx && x < playmaxx && y >= miny && y < maxy) {
      /* play clicked */
      playing = 1;
    } else if (x >= stopminx && x < stopmaxx && y >= miny && y < maxy) {
      /* stop clicked */
      recording = 0;
      playing = 0;
    } else if (x >= saveminx && x < savemaxx && y >= miny && y < maxy) {
      /* save clicked */
      printf("save clicked\n");
    } else if (x >= loadminx && x < loadmaxx && y >= miny && y < maxy) {
      /* load clicked */
      printf("load clicked\n");
      /* this triggers sample loading screen to open a sound file */
      loadview = 1;
      update = 1;
    } else if (x >= configminx && x < configmaxx && y >= miny && y < maxy) {
      /* config clicked */
      printf("config clicked\n");
      configview = 1;
      update = 1;
    } else if (fgui_waveview_mouseisinside(waveview, x, y)) {
      /* waveview clicked */
      fgui_waveview_mousedown(waveview, x, y);
    }

    for (int p=0; p<PADCOUNT; p++) {
      int padssminx = (PADDING * 3) + (FONTW * strlen("PAD0")) + (FONTW * 18);
      int padssmaxx = padssminx + (strlen("SETSTART") * FONTW);
      int padseminx = padssmaxx + PADDING;
      int padsemaxx = padseminx + (strlen("SETEND") * FONTW);
      int padminy = (PADDING * 3) + FONTH + LEVELVIEWH + (PADDING * p) +
	(FONTH * p);
      int padmaxy = padminy + FONTH;
      if (x >= padssminx && x < padssmaxx && y >= padminy && y < padmaxy) {
	/* setstart */
	startsample[p] = (int)playindex;
	printf("setstart clicked\n");
      } else if (x >= padseminx && x < padsemaxx &&
		 y >= padminy && y < padmaxy) {
	/* setend */
	endsample[p] = (int)playindex;
	printf("setend clicked\n");
      }
    }
  }
}

int main(int argc, char* argv[]) {

  //  printf("sizeof unsigned long %lu\n", sizeof(unsigned long));

  recbuffer = malloc(maxreclength * sizeof(float));

  midiin = fmidiin_create();
  fmidiin_setfunc(midiin, onmidiin);
  fmidiin_init(midiin);

  audio = faudio_create();
  faudio_setprocesscallback(audio, audioprocess, 0);
  faudio_init(audio);

  fgraphics* gui = fgraphics_create();
  fgraphics_init(gui, SCREENW, SCREENH, "fsampler", FULLSCREEN);
  fgraphics_setonkeypress(gui, keypress);
  fgraphics_setonkeyrelease(gui, keyrelease);
  fgraphics_setonmousedown(gui, mousedown);

  fpixelfont* font = fpixelfont_create();
  fpixelfont_load(font, gui, "anarchistheavy.png");
  fpixelfont_setcolor(font, 0, 255, 0);

  fgui_levelview* levelview = fgui_levelview_create();
  fgui_levelview_setx(levelview, PADDING);
  fgui_levelview_sety(levelview, PADDING * 2 + font->height);
  fgui_levelview_setwidth(levelview, LEVELVIEWW);
  fgui_levelview_setheight(levelview, LEVELVIEWH);

  waveview = fgui_waveview_create(0);
  fgui_waveview_setx(waveview, PADDING * 2 + LEVELVIEWW);
  fgui_waveview_sety(waveview, PADDING * 2 + font->height);
  fgui_waveview_setwidth(waveview, SCREENW - (PADDING * 4 + LEVELVIEWW * 2));
  fgui_waveview_setheight(waveview, LEVELVIEWH);
  fgui_waveview_setbuffer(waveview, recbuffer, &reclength);
  fgui_waveview_setplayindex(waveview, &playindex);  

  fgui_levelview* outlevelview = fgui_levelview_create();
  fgui_levelview_setx(outlevelview, SCREENW - PADDING - LEVELVIEWW);
  fgui_levelview_sety(outlevelview, PADDING * 2 + font->height);
  fgui_levelview_setwidth(outlevelview, LEVELVIEWW);
  fgui_levelview_setheight(outlevelview, LEVELVIEWH);

  signal(SIGINT, catch_int);

  while (!quit) {
    
    fmidiin_process(midiin);

    quit = fgraphics_processevents(gui);

    if (update) {
      draw(gui, levelview, outlevelview, font);
      update = 0;
    }
  }
  fgraphics_screenshot(gui);

  fgui_levelview_free(outlevelview);
  fgui_waveview_free(waveview);
  fgui_levelview_free(levelview);

  fpixelfont_free(font);

  fgraphics_free(gui);

  faudio_shutdown(audio);
  faudio_free(audio); 

  fmidiin_shutdown(midiin);
  fmidiin_free(midiin);

  free(recbuffer);

  return 0;
}
