#include "../../kernel/kernel.h"
#define SECTOR_SIZE 512

volatile uint32_t* ramdisk_mmio_base = (volatile uint32_t*)0x02000000;

char ramdisk_read(int offset) {
    return ((volatile char*)ramdisk_mmio_base)[offset];
}

void ramdisk_write(char offset, char data) {
    volatile char* local_ptr = (volatile char*)ramdisk_mmio_base;
    local_ptr = local_ptr + offset;
    *local_ptr = data;
}

void run_ramdisk_test(void) {
   ramdisk_write(0, 'r');
   ramdisk_write(1, 'a');
   ramdisk_write(2, 'm');
   ramdisk_write(3, ' ');
   ramdisk_write(4, 'd');
   ramdisk_write(5, 'i');
   ramdisk_write(6, 's');
   ramdisk_write(7, 'k');
   ramdisk_write(8, '\0'); 

    printf((char*)ramdisk_mmio_base, 10);

for(int a = 0; a!=8; a++){ramdisk_write(a,0);} //erase the data


    printf((char*)ramdisk_mmio_base, 11);






}

