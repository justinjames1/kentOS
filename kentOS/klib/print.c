#include "kernel/kernel.h"
#define VIDEO_MEMORY_ADDRESS 0xB8000

int printf(const char input[], const int line){

    volatile short* t = (volatile short*)(VIDEO_MEMORY_ADDRESS + (line * 160));

    for(int a = 0; input[a] != '\0'; a++){
        // 0x0F is white on black. Shifting it by 8 places it in the high attribute byte.
        *(t + a) = (0x0F << 8) | input[a];
    }

    return 0; // It's good practice to return a value since the function returns an int
}
