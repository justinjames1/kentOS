#define VGA_COLS 80
#define VGA_ROWS 25
#define VGA 0xB8000
#define END 0xBFFFF
#include "stdint.h"
extern int ddisable;


char vga_bin[]; //this is where we store all our vgas data in a array. like a bin of data.

int vga_scrape(void){


if(ddisable == 1){return 0;}



int *vga=(int32_t*)VGA;
for(int32_t*a=vga; a!=(int32_t)END;a++){

vga_bin[(int32_t)a - VGA] = *a; 
return 1;
}









}
