#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/msg.h>
#include "komunikat.h"
#include <sys/shm.h>
#include "bank.h"


int main(int argc, char *argv[]) {
    printf("Klient %d przychodzi przed bank\n", getpid());

    //printf("PID klienta: %d\n",getpid());
    //printf("PPID klienta: %d\n",getppid());

    if (argc != 4) {
        printf("Niepoprawna liczba argumentow");
        return 1;
    }
    int semid = atoi(argv[1]);
    int msgid = atoi(argv[2]);
    int shmid = atoi(argv[3]);


    struct dane_banku *bank = shmat(shmid, NULL, 0);

    if (bank == (void *) -1) {
        perror("shmat error");
        return 1;
    }


    struct sembuf wejscie;

    wejscie.sem_num = 0;
    wejscie.sem_op = -1;
    wejscie.sem_flg = 0;

    if (semop(semid, &wejscie, 1) == -1) {
        perror("semop error");
        return 1;
    }



    printf("Klient %d wchodzi do banku\n", getpid());

    srand(time(NULL) + getpid());
    int los = rand() % 10;
    const char *stanowisko;
    long typ;
    if(los <6) {
        stanowisko = "K";
        typ = K;
    }
    else if(los<8) {
        stanowisko = "DKI";
        typ = DKI;

    }
    else if(los<9) {
        stanowisko = "DKZ";
        typ = DKZ;

    }
    else {
        stanowisko = "EKH";
        typ = EKH;

    }

    printf("Klient %d chce udac sie do: %s\n",getpid(), stanowisko);
    //printf("ID semafora klienta: %d\n", semid);



    struct sembuf wyjscie;

    wyjscie.sem_num = 0;
    wyjscie.sem_op = 1;
    wyjscie.sem_flg = 0;




    struct komunikat kom;

    kom.pid_klienta = getpid();


    struct sembuf zajmij;

    zajmij.sem_num = 1;
    zajmij.sem_op = -1;
    zajmij.sem_flg = SEM_UNDO;

    struct sembuf zwolnij;

    zwolnij.sem_num = 1;
    zwolnij.sem_op = 1;
    zwolnij.sem_flg = SEM_UNDO;




    if (semop(semid, &zajmij, 1) == -1) {
        perror("semop error");
        if (semop(semid, &wyjscie, 1) == -1) {
            perror("semop error");
        }
        return 1;
    }





    if (bank -> biletomat1_otwarty == 1 && (bank -> kolejka1 <= bank -> kolejka2 || bank -> biletomat2_otwarty == 0 ) ) {
        kom.mtype = BILETOMAT1;
        bank -> kolejka1 ++;
    }
    else {
        kom.mtype = BILETOMAT2;
        bank -> kolejka2 ++;
    }

    if (bank->biletomat1_otwarty == 1 && bank->biletomat2_otwarty == 0 && bank->kolejka1 > bank->prog_kolejki) {
        bank->biletomat2_otwarty = 1;
        printf("Otwarto biletomat 2\n");
        }
    else if (bank->biletomat1_otwarty == 0 && bank->biletomat2_otwarty == 1 && bank->kolejka2 > bank->prog_kolejki) {

        bank->biletomat1_otwarty = 1;
        printf("Otwarto biletomat 1\n");
    }




    if (semop(semid, &zwolnij, 1) == -1) {
        perror("semop");
        if (semop(semid, &wyjscie, 1) == -1) {
            perror("semop error");
        }
        return 1;
    }


    if (msgsnd(msgid, &kom, sizeof(kom.pid_klienta), 0 ) == -1) {
        perror("msgsnd error");

        if (semop(semid, &zajmij, 1) == -1) {
            perror("semop error");
        }
        else {
            if (kom.mtype == BILETOMAT1) {
                bank -> kolejka1 --;
            }

            else {
                bank -> kolejka2 --;

            }

            if (semop(semid, &zwolnij, 1) == -1) {
                perror("semop error");
            }
        }
        if (semop(semid, &wyjscie, 1) == -1) {
            perror("semop error");

        }
        return 1;
    }

    if (msgrcv(msgid,&kom,sizeof(kom.pid_klienta), ODPOWIEDZ_BILETY + getpid(),0 ) == -1) {
        perror("msgrcv error");

        if (semop(semid, &wyjscie, 1) == -1) {
            perror("semop error");
        }

        return 1;
    }
    printf("Klient %d otrzymal bilet\n", getpid());






    kom.mtype = typ;
    kom.pid_klienta = getpid();


    if (msgsnd(msgid, &kom, sizeof(kom.pid_klienta), 0) == -1) {
        perror("msgsnd error");
        if (semop(semid, &wyjscie, 1) == -1) {
            perror("semop error");
            return 1;
        }
        return 1;
    }

    printf("Klient %d wyslal wiadomosc do stanowiska %s\n", getpid(), stanowisko);

    if (msgrcv(msgid, &kom, sizeof(kom.pid_klienta), ODPOWIEDZ + getpid(), 0) == -1) {
        perror("msgrcv error");

        if (semop(semid, &wyjscie, 1) == -1) {
            perror("semop error");
        }
        return 1;

    }
    printf("Klient %d otrzymal potwierdzenie zakonczenia obslugi\n",getpid());

    if (semop(semid, &wyjscie, 1) == -1) {
        perror("semop error");
        return 1;
    }


    printf("Klient %d opuszcza bank\n", getpid());

    if (shmdt(bank) == -1) {
        perror("shmdt error");
        return 1;
    }


    return 0;
}