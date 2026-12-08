#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>


int main(int argc, char *argv[]) {
    printf("Klient przychodzi do banku\n");
    //printf("PID klienta: %d\n",getpid());
    //printf("PPID klienta: %d\n",getppid());

    if (argc != 2) {
        printf("Niepoprawna liczba argumentow");
        return 1;
    }
    int semid = atoi(argv[1]);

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
    printf("ID semafora klienta: %d\n", semid);



    sleep(3);

    printf("Klient opuszcza bank\n");

    return 0;
}