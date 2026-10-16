


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct profile {
    char msg[140];       // 0x00 (dest du strncpy)
    char username[40];   // 0x8c 140
    int  msg_size;       // 0xb4 180
};


void secret_backdoor(void) // 0x55555555488c
{
    char buf[128];  //0x00
    fgets(buf, 128, stdin);
    system(buf);
}

void set_username(struct profile *prof)
{
    char buf[128];
    int  i;

    puts(">: Enter your username");
    printf(">>: ");
    fgets(buf, 128, stdin);

    i = 0;
    while (i <= 40 && buf[i] != '\0') {
        prof->username[i] = buf[i];   // prof + 140 + i | 0x8c(%rdx,%rax,1)
        i++;
    }

    printf(">: Welcome, %s", prof->username);
}

void set_msg(struct profile *prof)
{
    char buf[1024];

    puts(">: Msg @Unix-Dude");
    printf(">>: ");
    fgets(buf, 1024, stdin);

    strncpy(prof->msg, buf, prof->msg_size);
}

void handle_msg(void)
{
    struct profile prof;

    prof.msg_size = 140;

    set_username(&prof);
    set_msg(&prof);

    puts(">: Msg sent!");
}

int main(void)
{
    puts("--------------------------------------------\n\
        |   ~Welcome to l33t-m$n ~    v1337        |\n\
        --------------------------------------------");
    handle_msg();
    return 0;
}