#include "video.h"
#include "io.h"
#include <stdbool.h>
#include <stdint.h>

char* video_memory = (char*) 0xb8000;

int cursorX = 0;
int cursorY = 0;

unsigned char savedAttributes = 0x07;

void aputchar(int x, int y, char c, unsigned char attributes) {
    int memAddress = (x+(y*80))*2;
    *(video_memory+memAddress) = c;
    *(video_memory+memAddress+1) = attributes;
    return;
}

void kputchar(char c, unsigned char attributes) {
    if (c=='\n') {
        cursorX=0;
        cursorY++;
        return;
    }
    int memAddress = (cursorX+(cursorY*80))*2;
    *(video_memory+memAddress) = c;
    *(video_memory+memAddress+1) = attributes;
    cursorX++;
    if (cursorX>VGA_SCREEN_WIDTH-1) {
        cursorY++;
        cursorX = 0;
    }
    return;
}

void cursor_pos(int x, int y) {
    short pos = y * VGA_SCREEN_WIDTH + x;

    // Send the low byte of the cursor position
    outb(VGA_CTRL_PORT, 0x0F);
    outb(VGA_DATA_PORT, (unsigned char)(pos & 0xFF));

    // Send the high byte of the cursor position
    outb(VGA_CTRL_PORT, 0x0E);
    outb(VGA_DATA_PORT, (unsigned char)((pos >> 8) & 0xFF));
}

void putstr(char *c, unsigned char attributes) {
    bool printing = true;
    int i = 0;
    while (printing) {
        char *letter = c+i;
        if (*letter==0x00) {
            printing=false;
            break;
        }
        kputchar(*letter, attributes);
        i++;
    }
    return;
}

void clear(unsigned char attributes) {
    savedAttributes = attributes;
    for (int i=0; i<(VGA_SCREEN_WIDTH*VGA_SCREEN_HEIGHT); i++) {
        int memAddress = i*2;
        *(video_memory+memAddress) = 0x00;
        *(video_memory+memAddress+1) = attributes;
    }
    cursorX = 0;
    cursorY = 0;
    cursor_pos(0,0);
    return;
}

void putchar(char c) {
    kputchar(c, savedAttributes);
    cursor_pos(cursorX,cursorY);
    return;
}

void kprint(char *c) {
    putstr(c, savedAttributes);
    cursor_pos(cursorX,cursorY);
    return;
}

void set_attrib(unsigned char attributes) {
    savedAttributes = attributes;
    return;
}

void kprint_int(int32_t value) {
    char buf[12]; // enough for "-2147483648" + '\0'
    int idx = 0;

    if (value == 0) {
        kprint("0");
        return;
    }

    uint32_t uval;
    if (value < 0) {
        kprint("-");
        // Avoid undefined behavior on INT32_MIN (-2147483648)
        uval = (uint32_t)(-(value + 1)) + 1u;
    } else {
        uval = (uint32_t)value;
    }

    while (uval > 0) {
        buf[idx++] = (char)('0' + (uval % 10u));
        uval /= 10u;
    }

    while (idx > 0) {
        idx--;
        char out[2] = { buf[idx], '\0' };
        kprint(out);
    }
}

void kprint_hex(uint32_t value) {
    static const char hex_chars[] = "0123456789ABCDEF";
    char buf[11];
    buf[0] = '0';
    buf[1] = 'x';
    buf[10] = '\0';

    for (int i = 0; i < 8; i++) {
        uint8_t nibble = (uint8_t)((value >> ((7 - i) * 4)) & 0xFu);
        buf[2 + i] = hex_chars[nibble];
    }

    kprint(buf);
}