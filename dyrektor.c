#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <time.h>
#include <sys/ipc.h>
#include <sys/sem.h>


int main() {
    srand(time(NULL));
    int liczba_klientow = 5;
    int N = 3;

    int semid = semget(IPC_PRIVATE, 1, IPC_CREAT | 0600);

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



    //tworzenie dyrektora

    printf("Dyrektor otwiera bank\n");
    //printf("PID dyrektora: %d\n",getpid());


    const char *stanowiska[6] = {
        "K", "K", "DKI", "DKB", "EKH", "DKZ"
    };

    //generowanie pracownikow

    for (int i =0; i<6;i++) {
        pid_t pid=  fork();
        if (pid == -1 ) {
            perror("fork erro r");
            return 1;
        }
        if(pid == 0) {
            printf("Utworzono pracownika nr. %d, stanowisko: %s",(i+1),stanowiska[i]);
            execl("./pracownik","pracownik",stanowiska[i],(char *)NULL);
            perror("execl error");
            return 1;
        }


        //printf("PID utworzonego pracownika nr. %d: %d\n",(i+1) ,pid);

    }
    sleep(3);


    printf("ID semafora dyrektora: %d\n", semid);


    //generowanie klientow

    for (int i =1; i<=liczba_klientow;i++) {
        pid_t pid_klient =  fork();
        if (pid_klient == -1 ) {
            perror("fork error");
            return 1;
        }
        if(pid_klient == 0) {
            printf("Utworzono %d klienta\n", i);
            execl("./klient","klient",semid_str,(char *)NULL);
            perror("execl error");
            return 1;
        }
        //printf("PID utworzonego klienta: %d\n", pid_klient);
        sleep(rand()%3+1);

    }
    free(semid_str);





    for (int i =0; i<6+liczba_klientow;i++) {
        pid_t zakonczony_pid = wait(NULL);
        if (zakonczony_pid == -1) {
            perror("wait error");
            return 1;
        }
    }

    if (semctl(semid, 0, IPC_RMID) == -1) {
        perror("semctl error");
        return 1;
    }
    printf("Dyrektor zamyka bank\n");

    return 0;
}