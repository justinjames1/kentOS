#include "kernel.h"

#define VIDEO_MEMORY_ADDRESS 0xB8000

//char gpud[15] = { 'n','o','n','e',' ','u','s','i','n','g',' ','v','g','a','\0' };

char nonic[] = "no NIC detected";
char nice[] = "E1000";

char gpud[] = "no gpu detected (3dfx) reverting to vga....";

char nic_name[] = "NIC: ";

char os_name[7] = "KENTOS";

char cpu_name[6] = "CPU: ";

char ram_name[6] = "RAM: ";

char gpu[6] = "3DFX";

char gpu_name[6] = "GPU: ";


int start(uint32_t leaf, char out_vendor[13]) {

int gpuc = 1;


char ven[13];
    cpuid(0,ven); 
    ven[12] = '\0';

    volatile short *t = (volatile short*)VIDEO_MEMORY_ADDRESS;

short *b = (short*)VIDEO_MEMORY_ADDRESS;
for(int a = 0; a!=80*25; a++){
*b++ = 0x1F00;}


    for (int i = 0; os_name[i] != '\0' && i < 12; i++) {
        t[i] = 0x1F00 | (unsigned char)os_name[i];
    }


t = (short*)VIDEO_MEMORY_ADDRESS + 80;

    // Print "cpu:"
    int k = 0;
    while (cpu_name[k] != '\0') {
        t[k] = 0x1F00 | (unsigned char)cpu_name[k]; // White on black
        k++;
    }

    // Print vendor string after cpu_name
    int offset = k;
    for (int i = 0; ven[i] != '\0' && i < 12; i++) {
        t[offset + i] = 0x1F00 | (unsigned char)ven[i];
    }

t = (short*)VIDEO_MEMORY_ADDRESS + 160;

    for (int i = 0; ram_name[i] != '\0' && i < 12; i++) {
        t[i] = 0x1F00 | (unsigned char)ram_name[i];
    }


t = (short*)VIDEO_MEMORY_ADDRESS + 240;

    for (int i = 0; gpu_name[i] != '\0' && i < 12; i++) {
        t[i] = 0x1F00 | (unsigned char)gpu_name[i];
    }


if(gpuc == 2512){
t = (short*)VIDEO_MEMORY_ADDRESS + 245;

    for (int i = 0; gpu[i] != '\0' && i < 12; i++) {
        t[i] = 0x1F00 | (unsigned char)gpu[i];
    }

}else{t = (short*)VIDEO_MEMORY_ADDRESS + 245; for(int i = 0; gpud[i] != '\0';  i++) {t[i] = 0x1F00 | (unsigned char)gpud[i];}}


t = (short*)VIDEO_MEMORY_ADDRESS + 320;

    for (int i = 0; nic_name[i] != '\0' && i < 12; i++) {
        t[i] = 0x1F00 | (unsigned char)nic_name[i];
    }




int nic = 1;

if(nic==1){

t = (short*)VIDEO_MEMORY_ADDRESS + 327;

    for (int i = 0; nice[i] != '\0' && i < 12; i++) {
        t[i] = 0x1F00 | (unsigned char)nice[i];
    }



} else{



t = (short*)VIDEO_MEMORY_ADDRESS + 325;

    for (int i = 0; nonic[i] != '\0' && i < 12; i++) {
        t[i] = 0x1F00 | (unsigned char)nonic[i];
   }


 }

printf("press enter to enter recovery menu                                              ",24);


 run_ramdisk_test();



delay(600000000);


return 1;





}
