#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/msg.h>


int main(int argc, char *argv[]) {
    printf("Klient %d przychodzi przed bank\n", getpid());

    //printf("PID klienta: %d\n",getpid());
    //printf("PPID klienta: %d\n",getppid());

    if (argc != 3) {
        printf("Niepoprawna liczba argumentow");
        return 1;
    }
    int semid = atoi(argv[1]);
    int msgid = atoi(argv[2]);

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
    int los = rand() % 100;
    const char *stanowisko;
    if(los <60) {
        stanowisko = "K";
    }
    else if(los<80) {
        stanowisko = "DKI";
    }
    else if(los<90) {
        stanowisko = "DKZ";
    }
    else {
        stanowisko = "EKH";
    }

    printf("Klient %d chce udac sie do: %s\n",getpid(), stanowisko);
    printf("ID semafora klienta: %d\n", semid);



    sleep(10);

    struct sembuf wyjscie;

    wyjscie.sem_num = 0;
    wyjscie.sem_op = 1;
    wyjscie.sem_flg = 0;

    if (semop(semid, &wyjscie, 1) == -1) {
        perror("semop error");
        return 1;
    }

    printf("Klient %d opuszcza bank\n", getpid());


    return 0;
}