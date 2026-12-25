#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/msg.h>
#include "komunikat.h"


int main (int argc, char *argv[]) {
    if (argc != 3) {
        printf("Podano zla liczbe argumentow\n");
        return 1;
    }
    int nr_biletomatu = atoi(argv[1]);
    int msgid = atoi(argv[2]);
    long typ;


    if (nr_biletomatu == 1) {
        typ = BILETOMAT1;
    }
    else if (nr_biletomatu == 2) {
        typ = BILETOMAT2;
    }
    else {
        printf("Niepoprawny numer biletomatu\n");
        return 1;
    }

    printf("Biletomat %d zaczyna prace\n", nr_biletomatu);

    struct komunikat kom;


    while (1) {
        if (msgrcv(msgid, &kom,sizeof(kom.pid_klienta), typ, 0) == -1) {
            perror("msgrcv");
            return 1;
        }

        if (kom.pid_klienta ==0) {
            break;
        }
        printf("Biletomat %d, PID klienta: %d \n", nr_biletomatu,kom.pid_klienta);
        sleep(1);
        printf("Biletomat %d wydal bilet, PID klienta: %d \n", nr_biletomatu,kom.pid_klienta);

        kom.mtype = ODPOWIEDZ_BILETY + kom.pid_klienta;

        if (msgsnd(msgid, &kom, sizeof(kom.pid_klienta), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }
    }
    printf("Biletomat %d konczy prace\n", nr_biletomatu);

    return 0;

}