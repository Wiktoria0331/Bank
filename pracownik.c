#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/msg.h>

int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("Podano zla liczbe argumentow\n");
        return 1;
    }
    int msgid = atoi(argv[2]);

    printf("Pracownik rozpoczyna prace, Stanowisko: %s\n", argv[1]);
    //printf("PID pracownika: %d\n",getpid());
    //printf("PPID pracownika: %d\n",getppid());


    sleep(10);

    printf("Pracownik konczy prace\n");

    return 0;
}
