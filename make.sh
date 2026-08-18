#!/bin/bash
gcc -Wall -g main.c fmidi.c fgui_util.c fmidiin.c fgraphics.c faudio.c fgui_piano.c fgui_waveview.c fgui_levelview.c fpixelfont.c -o fsampler -lportmidi -lportaudio -lSDL2 -lSDL2_image -lSDL2_ttf -I/opt/local/include/SDL2 -L/opt/local/lib -I/opt/local/include -I/usr/include/SDL2
