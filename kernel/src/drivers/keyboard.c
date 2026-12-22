#include "keyboard.h"
#include "io.h"
#include "video.h"

uint8_t keyBuffer[KEY_KEYBUF_LENGTH] = { 0 };
uint8_t keyBufferIdx = 0;

static const uint8_t scancodeMappingLowercase[128] = {
    [0x01] = 27,   // Esc
    [0x02] = '1',  [0x03] = '2',  [0x04] = '3',  [0x05] = '4',
    [0x06] = '5',  [0x07] = '6',  [0x08] = '7',  [0x09] = '8',
    [0x0A] = '9',  [0x0B] = '0',  [0x0C] = '-',  [0x0D] = '=',
    [0x0E] = '\b', [0x0F] = '\t',
    [0x10] = 'q',  [0x11] = 'w',  [0x12] = 'e',  [0x13] = 'r',
    [0x14] = 't',  [0x15] = 'y',  [0x16] = 'u',  [0x17] = 'i',
    [0x18] = 'o',  [0x19] = 'p',  [0x1A] = '[',  [0x1B] = ']',
    [0x1C] = '\n',
    [0x1E] = 'a',  [0x1F] = 's',  [0x20] = 'd',  [0x21] = 'f',
    [0x22] = 'g',  [0x23] = 'h',  [0x24] = 'j',  [0x25] = 'k',
    [0x26] = 'l',  [0x27] = ';',  [0x28] = '\'', [0x29] = '`',
    [0x2B] = '\\',
    [0x2C] = 'z',  [0x2D] = 'x',  [0x2E] = 'c',  [0x2F] = 'v',
    [0x30] = 'b',  [0x31] = 'n',  [0x32] = 'm',  [0x33] = ',',
    [0x34] = '.',  [0x35] = '/',  [0x37] = '*',  [0x39] = ' ',
};

static const uint8_t scancodeMappingUppercase[128] = {
    [0x01] = 27,   // Esc
    [0x02] = '!',  [0x03] = '@',  [0x04] = '#',  [0x05] = '$',
    [0x06] = '%',  [0x07] = '^',  [0x08] = '&',  [0x09] = '*',
    [0x0A] = '(',  [0x0B] = ')',  [0x0C] = '_',  [0x0D] = '+',
    [0x0E] = '\b', [0x0F] = '\t',
    [0x10] = 'Q',  [0x11] = 'W',  [0x12] = 'E',  [0x13] = 'R',
    [0x14] = 'T',  [0x15] = 'Y',  [0x16] = 'U',  [0x17] = 'I',
    [0x18] = 'O',  [0x19] = 'P',  [0x1A] = '{',  [0x1B] = '}',
    [0x1C] = '\n',
    [0x1E] = 'A',  [0x1F] = 'S',  [0x20] = 'D',  [0x21] = 'F',
    [0x22] = 'G',  [0x23] = 'H',  [0x24] = 'J',  [0x25] = 'K',
    [0x26] = 'L',  [0x27] = ':',  [0x28] = '"', [0x29] = '~',
    [0x2B] = '\\',
    [0x2C] = 'Z',  [0x2D] = 'X',  [0x2E] = 'C',  [0x2F] = 'V',
    [0x30] = 'B',  [0x31] = 'N',  [0x32] = 'M',  [0x33] = '<',
    [0x34] = '>',  [0x35] = '?',  [0x37] = '*',  [0x39] = ' ',
};

int isShifted = 0;

void KB_intHandler(void) {
  uint8_t scancode = inb(0x60);
  uint8_t isBreak = scancode&0x80;
  uint8_t key = scancode&0x7F;
  if (key == 0x2A || key == 0x36) {
    isShifted = isBreak ? 0 : 1;
    return;
  }
  if (keyBufferIdx<KEY_KEYBUF_LENGTH && !isBreak) {
    keyBuffer[keyBufferIdx] = isShifted ? scancodeMappingUppercase[key] : scancodeMappingLowercase[key];
    keyBufferIdx = (uint8_t)(keyBufferIdx + 1);
  }
}

uint8_t getLatestKeyAscii() {
  if (keyBufferIdx>0) {
    keyBufferIdx--;
    return keyBuffer[keyBufferIdx];
  } else {
    return 0xFF; // no key
  }
}