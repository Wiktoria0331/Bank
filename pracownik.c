#include <stdio.h>
#include <unistd.h>


int main() {
    printf("Pracownik rozpoczyna prace\n");
    printf("PID pracownika: %d\n",getpid());
    printf("PPID pracownika: %d\n",getppid());


    sleep(5);

    printf("Pracownik konczy prace\n");

    return 0;
}