#define VIDEO_MEMORY_ADDRESS 0xB8000
#include "kernel.h"
char result[256];
int i5 = 0;
int key_track = 0;
int key_char;
void clear(){
    short *b = (short*)VIDEO_MEMORY_ADDRESS;
    for(int c = 0; c!=80*25; c++){
        *b = 0x0000| ' ';
        b++;
    }
}






short *t = (short*)VIDEO_MEMORY_ADDRESS;
short *n = (short*)(VIDEO_MEMORY_ADDRESS + 640);
short *d = (short*)VIDEO_MEMORY_ADDRESS;


void keyboard(void) {
    for (; result[key_track] != '\0'; key_track++) {
        n[key_track] = 0x0F20 | (unsigned char)result[key_track];
    }
log("Kernel: Key detected.\n");}



void kernel_main() {
clear();
int e = start();
IDT();
MCE_init();
pic();
clear();

printf("IDT loaded..",i5); i5++;


printf("MCE loaded..",i5); i5++;

printf("PIC loaded..",i5); i5++;

printf("Welcome To KentOS",i5); i5++;


recovery_init(1);

    while(1){
        char key = PS2();
        if (key != -1) {
            result[key_char] = key;
            key_char++;    
            result[key_char] = '\0';
            if (e == 1) { 
                keyboard(); 
            }
        }
        log("Kernel: no errors reported.\n");
    }
}
