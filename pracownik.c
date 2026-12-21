#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/msg.h>
#include "komunikat.h"
#include <string.h>

int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("Podano zla liczbe argumentow\n");
        return 1;
    }
    int msgid = atoi(argv[2]);

    long typ;
    if (strcmp(argv[1], "K") == 0 ) {
        typ = K;
    }
    else if (strcmp(argv[1], "DKI") == 0 ) {
        typ = DKI;
    }
    else if (strcmp(argv[1], "DKZ") == 0 ) {
        typ = DKZ;
    }
    else if (strcmp(argv[1], "EKH") == 0 ) {
        typ = EKH;
    }
    else if (strcmp(argv[1], "DKB") == 0 ) {
        typ = DKB;
    }
    else {
        printf("nie wykryto stanowiska\n");
        return 1;
    }

    printf("Pracownik rozpoczyna prace, Stanowisko: %s\n", argv[1]);
    //printf("PID pracownika: %d\n",getpid());
    //printf("PPID pracownika: %d\n",getppid());


    sleep(10);

    printf("Pracownik konczy prace\n");

    return 0;
}
