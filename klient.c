#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>


int main() {
    printf("Klient przychodzi do banku\n");
    //printf("PID klienta: %d\n",getpid());
    //printf("PPID klienta: %d\n",getppid());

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

    printf("Klient chce udac sie do: %s\n", stanowisko);



    sleep(3);

    printf("Klient opuszcza bank\n");

    return 0;
}