#include <stdio.h>
#include <sys/prctl.h>
#include <sys/ptrace.h>
#include <sys/wait.h>
#include <signal.h>

int main(void)
{
    char buffer[32];        // esp+0x20
    int  status = 0;        // esp+0x1c
    int  eax_val;           // esp+0xa8
    pid_t pid;              // esp+0xac

    pid = fork();

    if (pid == 0) {
        // --- ENFANT ---
        prctl(PR_SET_PDEATHSIG, 1);       // prctl(1, 1)
        ptrace(PTRACE_TRACEME, 0, 0, 0);  // ptrace(0, 0, 0, 0)
        puts("Give me some shellcode, k");
        gets(buffer);                     // <-- débordement possible
    }
    else {
        // --- PARENT ---
        while (1) {
            wait(&status);

            // l'enfant s'est-il terminé (par un signal) ?
            if (WIFSIGNALED(status)) {
                puts("child is exiting...");
                break;
            }

            // l'enfant est stoppé : on lit son registre EAX
            eax_val = ptrace(PTRACE_PEEKUSER, pid, 0x2c /*EAX*/, 0);

            if (eax_val == 11) {                      // execve ?
                puts("no exec() for you");
                kill(pid, 9);
                break;
            }
            // sinon : retour en haut de la boucle -> wait()
        }
    }
    return 0;
}