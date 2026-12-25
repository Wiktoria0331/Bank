#ifndef KOMUNIKAT_H
#define KOMUNIKAT_H

#include <sys/types.h>

#define K 1
#define DKI 2
#define DKB 3
#define EKH 4
#define DKZ 5
#define ODPOWIEDZ 100L
#define ODPOWIEDZ_BILETY 1000000000L

#define BILETOMAT1 10
#define BILETOMAT2 11


struct komunikat {
    long mtype;
    pid_t pid_klienta;
};


#endif