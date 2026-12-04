#include <stdio.h>
#include <unistd.h>


int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Nie podano stanowiska pracownika\n");
        return 1;
    }

    printf("Pracownik rozpoczyna prace\n");
    printf("Stanowisko: %s\n", argv[1]);
    printf("PID pracownika: %d\n",getpid());
    printf("PPID pracownika: %d\n",getppid());


    sleep(10);

    printf("Pracownik konczy prace\n");

    return 0;
}