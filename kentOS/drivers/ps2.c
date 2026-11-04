#include "kernel/kernel.h"
extern int ddisable;
int shift_pressed = 0;
int caps_lock = 0;


int respond = 0;
char key[];
int key_2;

const char uppercase[128] = {
    0,  27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',  
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',      
    0, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~', 0,         
    '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0, '*', 0, ' ', 0  
};



const char lowercase[256] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',  
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',      
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0,         
    '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' ', 0  
};

static inline int8_t inb(int16_t port,int8_t value){
__asm__ volatile (
"inb %1,%0"
:"=a"(value)
:"nd"(port));
return value;
}



static inline void outb(int16_t port, int8_t value){


__asm__ volatile (
"outb %%al,%%dx"
:
:"a"(value),"d"(port) );
//return value;
}



int PS2(void) {

if(ddisable == 1){return 0;}

    // Check Status Port 0x64 (Bit 0 must be 1 to read data)
    if (!(inb(0x64, 0) & 1)) {
        return -1;
    }

    uint8_t scancode = (uint8_t)inb(0x60, 0);

    // 1. Catch Shift RELEASES (Break codes)
    // In Set 1, releasing a key flips bit 7 high (+ 0x80)
    // Left Shift release is 0xAA (0x2A + 0x80)
    // Right Shift release is 0xB6 (0x36 + 0x80)
    if (scancode == 0xAAU || scancode == 0xB6U) {
        shift_pressed = 0;
        return -1; 
    }

    // 2. Drop all other generic key releases
    if (scancode & 0x80U) {
        return -1;
    }

    // 3. Catch Shift PRESSES (Make codes)
    if (scancode == 0x2AU || scancode == 0x36U) {
        shift_pressed = 1;
        return -1; 
    }

    // 4. Catch Caps Lock Toggle
    if (scancode == 0x3AU) {
        caps_lock = !caps_lock;
        return -1; 
    }

    // 5. Guard array bounds
    if (scancode >= 128) {
        return -1;
    }

    // 6. Select base character layout based on Shift state
    char letter = 0;
    if (shift_pressed == 1) {
        letter = uppercase[scancode];
    } else {
        letter = lowercase[scancode];
    }

    // 7. Handle Caps Lock adjustments (Only invert alphabetical letters)
    if (caps_lock == 1) {
        if (letter >= 'a' && letter <= 'z') {
            letter -= 32; // Drop to upper case
        } else if (letter >= 'A' && letter <= 'Z' && shift_pressed == 1) {
            letter += 32; // Shift + Caps Lock active reverses back to lower case
        }
    }

    return (int)letter;
}
