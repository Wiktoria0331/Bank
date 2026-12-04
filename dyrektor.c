#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>


int main() {
    printf("Dyrektor otwiera bank\n");
    printf("PID dyrektora: %d\n",getpid());


    const char *stanowiska[6] = {
        "K", "K", "DKI", "DKB", "EKH", "DKZ"
    };

    for (int i =0; i<6;i++) {
        pid_t pid=  fork();
        if (pid == -1 ) {
            perror("fork error");
            return 1;
        }
        if(pid == 0) {
            printf("Utworzono pracownika nr. %d\n, stanowisko: %s",(i+1),stanowiska[i]);
            execl("./pracownik","pracownik",stanowiska[i],(char *)NULL);
            perror("execl error");
            return 1;
        }


        printf("PID utworzonego pracownika nr. %d: %d\n",(i+1) ,pid);

    }
    sleep(3);




    pid_t pid_klient =  fork();
    if (pid_klient == -1 ) {
        perror("fork error");
        return 1;
    }
    if(pid_klient == 0) {
        printf("Utworzono klienta\n");
        execl("./klient","klient",(char *)NULL);
        perror("execl error");
        return 1;
    }




    printf("PID utworzonego klienta: %d\n", pid_klient);

    for (int i =0; i<7;i++) {
        pid_t zakonczony_pid = wait(NULL);
        if (zakonczony_pid == -1) {
            perror("wait error");
            return 1;
        }
    }
    printf("Dyrektor zamyka bank\n");

    return 0;
}