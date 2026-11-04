#include "kernel.h"
#define VIDEO_MEMORY_ADDRESS 0xB8000
void kernel_panic(char errorcode[10]){
clear();
printf("    Kernel Panic!   ",0);
printf("--------------------",1);
 printf(errorcode,2);


printf("GPR Dump------------",3);











printf("--------------------",10);
printf("entering recovery mode.",11);
clear();
recovery_init(0);

while(1){

__asm__
("cli\n"
"hlt\n");  //halt processes 

}}
