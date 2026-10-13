#include <stdio.h>
#include <stdlib.h>

void clear_stdin() {}

void get_num(){}

void prog_timeout(){}

void store_number(){}

void read_number(){}


int main(int argc, char **argv) //464 octets
{
    char buffer2[32]; // esp + 24   0x18
    char *s = argv[0]; // esp + 28 0x1c
    char buffer1[100]; // esp + 36 0x24
    int i =0; // esp +
    memset(s, 0, strlen(argv[0])); // esp + 20 0x14
    s[4] = 0;
    if (s[4] == 0){

    }

    return 0;
}
eax = argv

eax = ebp + 16      // 0x10
esp + 24 = eax      // 0x18
esp + 436 = 0       // 0x1b4
esp + 440 = 0       // 0x1b8
esp + 444 = 0       // 0x1bc
esp + 448 = 0       // 0x1c0
esp + 452 = 0       // 0x1c4
esp + 456 = 0       // 0x1c8
esp +  460 = gs + 20       // 0x1cc stack canary 
ebx = esp + 36      // 0x24
eax = 0
edx = 100            //0x64

edi = ebx = esp + 36      // 0x24
ecx = edx = 100            //0x64
buffer[100]
eax = esp +28 = 0x1c = av
eax = av[0]
esp +20 = 0xffffffff    // 0x14
edx = av[0]
eax = 0
exc = esp +20 = 0xffffffff    // 0x14
edi = edx
edx = strlen(edi)
eax = av[0]
esp +8 = edx = strlen(edi)
esp +4 = 0
esp = eax = av[0]
memset()
esp + 20 += 4
eax = esp +0x1c = av[0]
esp +18 = 0

esp + 20 = 0xffffffff    // 0x14
edx = 0
eax = 0
exc = esp +20 = 0xffffffff    // 0x14






