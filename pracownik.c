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


    struct komunikat kom;

    while (1) {
        if (msgrcv(msgid,&kom, sizeof(kom.pid_klienta), typ,0) == -1) {
            perror("msgrcv error");
            return 1;
        }
        if (kom.pid_klienta == 0) {
            break;
        }
        printf("Klient %d przychodzi do stanowiska %s\n", kom.pid_klienta, argv[1]);
        sleep(2);
        printf("Pracownik %s zakonczyl obsluge klienta %d\n", argv[1],kom.pid_klienta);
        kom.mtype =ODPOWIEDZ+ kom.pid_klienta;
        if (msgsnd(msgid,&kom,sizeof(kom.pid_klienta),0) == -1) {
            perror("msgsnd error");
            return 1;
        };

    }


    printf("Pracownik %s konczy prace\n",argv[1]);

    return 0;
}
