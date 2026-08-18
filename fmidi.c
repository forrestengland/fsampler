#include "fmidi.h"
#include <stdlib.h>
#include <stdio.h>

/* 
midi info from
https://www.cs.cmu.edu/~music/cmsip/readings/MIDI%20tutorial%20for%20programmers.html

first byte - status byte
additional bytes - data bytes

status bytes - bit 7 set to 1
data bytes - bit 7 set to 0

status byte contains the midi channel number from 0 to 15
midi running status
status can be omitted - you can send one status byte
then all data bytes following are assumed to be the same type defined
in the last recieved status byte

note on and note off messages
note on is sent when the performer presses a key
note off is sent to stop a note when the performer releases a key

note on message
status byte: 1001 cccc - 'cccc' is midi channel
data byte 1: 0ppp pppp - 'ppp pppp' is pitch value from 0 to 127
data byte 2: 0vvv vvvv - 'vvv'vvvv' is velocity value from 0 to 127
pitch value determines frequency of the note to be played. it goes from 0 to 127
middle c is represented by midi note 60
value is represented in half steps
to transpose an octave higher, add 12 to its pitch value
if velocity is set to zero the note on message has the same meaning as a note off message

note off message
status byte: 1000 cccc
data byte 1: 0ppp pppp
data byte 2: 0vvv vvvv
cccc and ppp pppp have the same meaning as for the note on message format
vvv vvvv is the release velocity which is rarely used
*/

fmidi* fmidi_create(void) {

  fmidi* fm = malloc(sizeof(*fm));

  for (int i=0; i<FMIDI_NOTECOUNT; i++) {
    fm->notes[i] = 0;
  }

  fm->on_cc = 0;
  fm->on_cc_data = 0;

  return fm;
}

void fmidi_noteon(fmidi *fm, int note) {
  fm->notes[note] = 1;
}

void fmidi_noteoff(fmidi *fm, int note) {
  fm->notes[note] = 0;
}

void fmidi_free(fmidi *fm) {
  free(fm);
}

void fmidi_setoncc(fmidi *fm, fmidi_cc_func oncc, void *onccdata) {
  fm->on_cc = oncc;
  fm->on_cc_data = onccdata;
}

void fmidi_controlchange(fmidi *fm, int number, int value) {
  if (fm->on_cc) {
    fm->on_cc(fm, number, value);
  }
}
