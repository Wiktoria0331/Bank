#include <stdio.h>
#include <stdlib.h>
#include "komunikat.h"


int main (int argc, char *argv[]) {
    if (argc != 3) {
        printf("Podano zla liczbe argumentow\n");
        return 1;
    }
    int nr_biletomatu = atoi(argv[1]);
    int msgid = atoi(argv[2]);
    long typ;

    if (nr_biletomatu == 1) {
        typ = BILETOMAT1;
    }
    else if (nr_biletomatu == 2) {
        typ = BILETOMAT2;
    }
    else {
        printf("Niepoprawny numer biletomatu\n");
    }

    printf("Biletomat %d zaczyna prace\n", nr_biletomatu);

    return 0;

}