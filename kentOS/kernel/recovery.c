

int ddisable = 0;

int kdisable = 0;



static int drivershutdown(void){

ddisable = 1;

return 1;}

static int kernelshutdown(void){ 

kdisable = 1;

return 1;}

//these had to be static so a userspace program cant fuck shit up running those functions.

void recovery_init( int attr){
clear();
if(attr == 0){panic_recovery();}
if(attr == 1){recovery_menu();}


};

void panic_recovery(){
printf("KERNEL PANIC RECOVERY ENVIROMENT",0);
printf("--------------------------------------------------------------------------------",1);
printf("uh we havent coded this handle yet so gg we recommend entering recovery terminal",2);







printf("--------------------------------------------------------------------------------",23);
}






void recovery_menu(){
printf("Recovery enviroment",0);
printf("--------------------------------------------------------------------------------",1);
printf("1: system reboot",2);
printf("2: system repair",3);
printf("3: disk repair",4);
printf("4: install kentOS",5);
printf("5: recovery terminal",6);
printf("6: kernel shutdown",7);
printf("7: drivers shutdown",8);
printf("8: kernel panic recovery",9);
printf("9: trouble-shoot",10);
printf("10: memory test",11);

//man i FUCKING LOVE USING KLIB MAKES MY LIFE 500X EASIER


printf("use keys up and down to select option.",22);
printf("--------------------------------------------------------------------------------",23);
printf("note from dev: Please dont fuck with this or your OS is cooked",24);
}
