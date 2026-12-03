#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>


int main() {
    printf("Dyrektor otwiera bank\n");
    printf("PID dyrektora: %d\n",getpid());

    pid_t pid=  fork();
    if (pid == -1 ) {
        perror("fork error");
        return 1;
    }
    if(pid == 0) {
        printf("Utworzono pracownika\n");
        execl("./pracownik","pracownik",(char *)NULL);
        perror("execl error");
        return 1;
    }


    printf("PID utworzonego pracownika: %d\n", pid);
    pid_t zakonczony_pid = wait(NULL);
    if (zakonczony_pid == -1) {
        perror("wait error");
        return 1;
    }
    printf("Dyrektor zamyka bank\n");

    return 0;
}