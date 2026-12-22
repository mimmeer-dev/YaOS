#ifndef _YAOS_K_KEY
#define _YAOS_K_KEY

#include <stdint.h>

#define KEY_KEYBUF_LENGTH 64

extern uint8_t keyBuffer[KEY_KEYBUF_LENGTH];

void KB_intHandler(void);

uint8_t getLatestKeyAscii();

#endif