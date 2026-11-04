#include <stddef.h>
#include <stdint.h>
#define PCI_CONFIG_ADDRESS 0xCF8
#define PCI_CONFIG_DATA    0xCFC
extern int ddisable;

int scan_3dfx(){

if(ddisable == 1){return 0;}


Isolated_IO(PCI_CONFIG_ADDRESS,0x80000000,1);

uint32_t id_reg = Isolated_IO(PCI_CONFIG_DATA,NULL,0);

uint16_t vendor_id = id_reg & 0xFFFF;
uint16_t device_id = (id_reg >> 16) & 0xFFFF;

if (vendor_id == 0x121A) {
return 2512;}


}
