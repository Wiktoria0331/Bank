#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <time.h>


int main() {
    srand(time(NULL));
    int liczba_klientow = 5;

    printf("Dyrektor otwiera bank\n");
    //printf("PID dyrektora: %d\n",getpid());


    const char *stanowiska[6] = {
        "K", "K", "DKI", "DKB", "EKH", "DKZ"
    };

    //generowanie pracownikow

    for (int i =0; i<6;i++) {
        pid_t pid=  fork();
        if (pid == -1 ) {
            perror("fork error");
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





    //generowanie klientow

    for (int i =0; i<liczba_klientow;i++) {
        pid_t pid_klient =  fork();
        if (pid_klient == -1 ) {
            perror("fork error");
            return 1;
        }
        if(pid_klient == 0) {
            printf("Utworzono %d klienta\n", (i+1));
            execl("./klient","klient",(char *)NULL);
            perror("execl error");
            return 1;
        }
        //printf("PID utworzonego klienta: %d\n", pid_klient);
        sleep(rand()%3+1);

    }





    for (int i =0; i<6+liczba_klientow;i++) {
        pid_t zakonczony_pid = wait(NULL);
        if (zakonczony_pid == -1) {
            perror("wait error");
            return 1;
        }
    }
    printf("Dyrektor zamyka bank\n");

    return 0;
}