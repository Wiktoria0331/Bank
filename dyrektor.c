#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <time.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/msg.h>
#include "komunikat.h"
#include <sys/shm.h>
#include "bank.h"

int main() {
    int blad = 0;

    srand(time(NULL));
    int liczba_klientow = 20;
    int N = 10;

    // semafory
    int semid = semget(IPC_PRIVATE, 2, IPC_CREAT | 0600);

    if (semid == -1) {
        perror("semget error");
        return 1;
    }

    if (semctl(semid, 0, SETVAL, N) == -1) {
        perror("semctl error");
        if (semctl(semid, 0, IPC_RMID) == -1) {
            perror("semctl IPC_RMID error");
        }
        return 1;
    }

    if (semctl(semid, 1, SETVAL, 1) == -1) {
        perror("semctl error");
        if (semctl(semid, 0, IPC_RMID) == -1) {
            perror("semctl IPC_RMID error");
        }
        return 1;
    }

    int dlugosc = snprintf(NULL, 0, "%d", semid);

    char *semid_str = malloc(dlugosc + 1);


    if (semid_str == NULL) {
        perror("malloc error");

        if (semctl(semid, 0, IPC_RMID) == -1) {
            perror("semctl error");
        }

        return 1;
    }

    snprintf(semid_str, dlugosc + 1, "%d", semid);



    //kolejki
    int msgid = msgget(IPC_PRIVATE, IPC_CREAT | 0600);

    if (msgid == -1){
        perror("msgid error");
        free(semid_str);
        if (semctl(semid, 0, IPC_RMID) == -1) {
            perror("semctl error");
        }
        exit(1);
    }


    int dlugosc_msg = snprintf(NULL, 0, "%d", msgid);
    char *msgid_str = malloc(dlugosc_msg + 1);

    if (msgid_str == NULL) {
        perror("malloc error");
        free(semid_str);
        if (semctl(semid, 0, IPC_RMID) == -1) {
            perror("semctl error");
        }
        if (msgctl(msgid, IPC_RMID, NULL) == -1) {
            perror("msgctl error");
        }
        exit(1);
    }
    snprintf(msgid_str, dlugosc_msg + 1, "%d", msgid);
    pid_t *pidy_klientow = malloc(liczba_klientow * sizeof(pid_t));

    if (pidy_klientow == NULL) {
        perror("malloc error");

        free(semid_str);
        free(msgid_str);

        if (semctl(semid, 0, IPC_RMID) == -1) {
            perror("semctl error");
        }

        if (msgctl(msgid, IPC_RMID, NULL) == -1) {
            perror("msgctl error");
        }

        return 1;
    }




    //pamiec dzielona
    int shmid=shmget(IPC_PRIVATE, sizeof(struct dane_banku), IPC_CREAT | 0600);


    if (shmid == -1) {
        perror("shmget error");
        free(semid_str);
        free(msgid_str);
        free(pidy_klientow);
        if (semctl(semid, 0, IPC_RMID) == -1) {
            perror("semctl error");
        }
        if (msgctl(msgid, IPC_RMID, NULL) == -1) {
            perror("msgctl error");
        }

        exit(1);
    }

    struct dane_banku *bank = shmat(shmid, NULL, 0);

    if (bank == (void *)-1 ) {
        perror("shmat error");
        free(semid_str);
        free(msgid_str);
        free(pidy_klientow);
        if (semctl(semid, 0, IPC_RMID) == -1) {
            perror("semctl error");
        }
        if (msgctl(msgid, IPC_RMID, NULL) == -1) {
            perror("msgctl error");
        }
        if (shmctl(shmid, IPC_RMID, NULL)==-1 ) {
            perror("shmctl error");
            blad= 1;
        }


        exit(1);
    }

    bank -> obsluzeni =0;
    bank -> kolejka1 = 0;
    bank -> kolejka2 = 0;
    bank -> biletomat1_otwarty = 1;
    bank -> biletomat2_otwarty = 0;
    bank->N = N;
    bank->prog_kolejki = (N + 1) / 2;



    int dlugosc_shm = snprintf(NULL, 0, "%d", shmid);
    char *shmid_str = malloc(dlugosc_shm + 1);

    if (shmid_str == NULL) {

        perror("malloc error");
        free(semid_str);
        free(msgid_str);
        free(pidy_klientow);

        if (semctl(semid, 0, IPC_RMID) == -1) {
            perror("semctl error");
        }
        if (msgctl(msgid, IPC_RMID, NULL) == -1) {
            perror("msgctl error");
        }


        if (shmdt(bank) == -1) {
            perror("shmdt error");
            blad = 1;
        }

        if (shmctl(shmid, IPC_RMID, NULL)==-1 ) {
            perror("shmctl error");
            blad= 1;
        }
        exit(1);

    }

    snprintf(shmid_str, dlugosc_shm + 1, "%d", shmid);

    //tworzenie dyrektora

    printf("Dyrektor otwiera bank\n");
    //printf("PID dyrektora: %d\n",getpid());


    const char *stanowiska[6] = {
        "K", "K", "DKI", "DKB", "EKH", "DKZ"
    };

    //biletomat

    for (int i=0 ; i<2; i++) {
        pid_t pid_biletomatu = fork();

        if (pid_biletomatu == -1) {
            perror("fork error");
            return 1;
        }
        char *numer;
        if (pid_biletomatu == 0) {
            if (i == 0) {
                numer = "1";
            }
            else {
                numer = "2";
            }

            execl("./biletomat","biletomat",numer,msgid_str,shmid_str,semid_str , (char *)NULL);
            perror("execl error");
            return 1;
        }
    }


    //generowanie pracownikow

    for (int i =0; i<6;i++) {
        pid_t pid=  fork();
        if (pid == -1 ) {
            perror("fork erro r");
            return 1;
        }
        if(pid == 0) {
            printf("Utworzono pracownika, PID: %d, stanowisko: %s\n",getpid(),stanowiska[i]);
            execl("./pracownik","pracownik",stanowiska[i],msgid_str,shmid_str,semid_str,(char *)NULL);
            perror("execl error");
            return 1;
        }


        //printf("PID utworzonego pracownika nr. %d: %d\n",(i+1) ,pid);

    }
    sleep(3);


    //printf("ID semafora dyrektora: %d\n", semid);


    //generowanie klientow



    for (int i =1; i<=liczba_klientow;i++) {
        pid_t pid_klient =  fork();
        if (pid_klient == -1 ) {
            perror("fork error");
            return 1;
        }
        if(pid_klient == 0) {
            printf("Utworzono %d klienta, PID: %d \n", i,getpid());
            execl("./klient","klient",semid_str,msgid_str,shmid_str, (char *)NULL);
            perror("execl error");
            return 1;
        }
        pidy_klientow[i-1] = pid_klient;

        //printf("PID utworzonego klienta: %d\n", pid_klient);
        sleep(1);

    }
    free(semid_str);
    free(msgid_str);
    free(shmid_str);







    for (int i =0; i<liczba_klientow;i++) {
        if (waitpid(pidy_klientow[i], NULL, 0) == -1) {
            perror("waitpid error");
            return 1;
        }
    }
    free(pidy_klientow);



    const long typ_procesow[] = {
        K,K,DKI,DKB,EKH,DKZ, BILETOMAT1, BILETOMAT2
    };

    struct komunikat kom;

    kom.pid_klienta = 0;

    for (int i =0; i<8; i++) {
        kom.mtype = typ_procesow[i];
        if (msgsnd(msgid, &kom, sizeof(kom.pid_klienta), IPC_NOWAIT) == -1) {
            perror("msgsnd error");
            blad =  1;
            if (msgctl(msgid, IPC_RMID, NULL) == -1) {
                perror("msgctl error");
            }
            else {
                msgid = -1;
            }

            break;

        }
    }


    for (int i = 0; i < 8; i++) {
        if (wait(NULL) == -1) {
            perror("wait error");
            blad = 1;
        }
    }


    printf("Liczba obsluzonych klientow: %d\n", bank->obsluzeni);
    printf("dlugosc kolejki nr 1: %d\n", bank->kolejka1);
    printf("dlugosc kolejki nr 2: %d\n", bank->kolejka2);


    if (semctl(semid, 0, IPC_RMID) == -1) {
        perror("semctl error");
        blad= 1;
    }
    if (msgid != -1) {
        if (msgctl(msgid, IPC_RMID, NULL) == -1) {
            perror("msgctl error");
            blad= 1;
        }
    }

    if (shmdt(bank) == -1) {
        perror("shmdt error");
        blad = 1;
    }

    if (shmctl(shmid, IPC_RMID, NULL)==-1 ) {
        perror("shmctl error");
        blad= 1;
    }
    printf("Dyrektor zamyka bank\n");

    return blad;
}