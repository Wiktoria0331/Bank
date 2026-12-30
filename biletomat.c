#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/msg.h>
#include "komunikat.h"
#include <sys/shm.h>
#include "bank.h"
#include <sys/sem.h>


int main (int argc, char *argv[]) {
    if (argc != 5) {
        printf("Podano zla liczbe argumentow\n");
        return 1;
    }
    int nr_biletomatu = atoi(argv[1]);
    int msgid = atoi(argv[2]);
    int shmid = atoi(argv[3]);
    int semid = atoi(argv[4]);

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
    struct dane_banku *bank =  shmat(shmid, NULL,0);

    if (bank == (void *) -1) {
        perror("shmat error");
        return 1;
    }

    printf("Biletomat %d zaczyna prace\n", nr_biletomatu);

    struct komunikat kom;

    struct sembuf zajmij;

    zajmij.sem_num = 1;
    zajmij.sem_op = -1;
    zajmij.sem_flg = SEM_UNDO;

    struct sembuf zwolnij;

    zwolnij.sem_num = 1;
    zwolnij.sem_op = 1;
    zwolnij.sem_flg = SEM_UNDO;





    while (1) {
        if (msgrcv(msgid, &kom,sizeof(kom.pid_klienta), typ, 0) == -1) {
            perror("msgrcv");
            return 1;
        }

        if (kom.pid_klienta ==0) {
            break;
        }

        if (semop(semid, &zajmij, 1) == -1) {
            perror("semop");
            return 1;
        }

        if (nr_biletomatu == 1) {
            bank ->kolejka1--;
            if (bank->biletomat1_otwarty == 1 && bank->biletomat2_otwarty == 1 && 2L * bank->kolejka1 < bank->N) {
                bank->biletomat1_otwarty = 0;
                printf("Zamknieto biletomat 1 dla nowych klientow\n");
            }
        }
        else if (nr_biletomatu == 2) {
            bank ->kolejka2--;

            if (bank->biletomat1_otwarty == 1 && bank->biletomat2_otwarty == 1 && 2L * bank->kolejka2 < bank->N) {
                bank->biletomat2_otwarty = 0;
                printf("Zamknieto biletomat 2 dla nowych klientow\n");
            }
        }


        if (semop(semid, &zwolnij, 1) == -1) {
            perror("semop");
            return 1;
        }


        printf("Biletomat %d, PID klienta: %d \n", nr_biletomatu,kom.pid_klienta);
        sleep(4);
        printf("Biletomat %d wydal bilet, PID klienta: %d \n", nr_biletomatu,kom.pid_klienta);

        kom.mtype = ODPOWIEDZ_BILETY + kom.pid_klienta;

        if (msgsnd(msgid, &kom, sizeof(kom.pid_klienta), 0) == -1) {
            perror("msgsnd");
            exit(1);
        }
    }
    printf("Biletomat %d konczy prace\n", nr_biletomatu);

    if (shmdt(bank) == -1) {
        perror("shmdt");
        return 1;
    }


    return 0;

}