#ifndef BANK_H
#define BANK_H

struct dane_banku {
    int obsluzeni;
    int kolejka1;
    int kolejka2;
    int biletomat1_otwarty;
    int biletomat2_otwarty;
    int N;
    int prog_kolejki; // prog otwarcia dodatkowego biletomatu
};

#endif