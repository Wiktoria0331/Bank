# Bank.

## W banku do obsługi klientów znajdują się następujące stanowiska:

− Doradca Klienta Indywidualnego (DKI): Obsługuje klientów detalicznych w oddziale. Zakłada
konta, sprzedaje karty kredytowe i proste pożyczki gotówkowe.

− Doradca Klienta Biznesowego / Korporacyjnego (DKB): Opiekuje się firmami i
przedsiębiorstwami. Konstruuje dla nich skomplikowane pakiety finansowe, finansowanie
inwestycji czy faktoring.

− Ekspert ds. Kredytów Hipotecznych (EKH): Specjalista, który przeprowadza klientów przez
cały, skomplikowany proces zakupu nieruchomości na kredyt.

− Private Banker (Doradca Klienta Zamożnego - DKZ): Zarządza majątkiem najbogatszych
klientów banku, oferując im spersonalizowane produkty inwestycyjne i doradztwo podatkowe.

− Kasjer / Dysponent (K): Osoba odpowiedzialna za bezpośrednie operacje gotówkowe w
oddziale banku.

W kasie pracują dwie osoby na pozostałych stanowiskach po jednej osobie. DKB ,DKZ i EKH w
danym dniu może przyjąć określoną liczbę osób: DKB może przyjąć L1 osób, DKZ może przyjąć L2
osób, EKH może przyjąć L3 osób. Pozostałe stanowiska nie mają limitu przyjęć. Do kasy jest jedna
wspólna kolejka klientów, do pozostałych stanowisk kolejki są indywidualne.

Klienci przychodzą do banku w losowych momentach czasu. Kasa przyjmuje ok. 60% wszystkich
klientów, DKI ok. 20%, DKZ oraz EKH po ok. 10% wszystkich klientów (wartość losowa).

Pracownik DKI część klientów (ok. 10%) kieruje do innych stanowisk (DKB, EKH, DKZ, K) - – bilet do
danego stanowiska jest pobierany przez pracownika DKI i „wręczany” danemu klientowi, jeżeli dany
pracownik (DKB, EKH, DKZ) nie ma już wolnych terminów dane petenta (id – skierowanie do .. -
wystawił) powinny zostać zapisane w raporcie dziennym.

Pracownicy DKB, EKH, DKZ dodatkowo mogą skierować klienta do kasy (ok. 10%) celem uiszczenia
opłaty, po dokonaniu której klient wraca do danego urzędnika i wchodzi do gabinetu bez kolejki (po
uprzednim wyjściu innego klienta).

## Zasady działania banku ustalone przez Dyrektora są następujące:

− bank jest czynny w godzinach od Tp do Tk;

− W budynku w danej chwili może się znajdować co najwyżej N klientów (pozostali, jeżeli są
czekają przed wejściem);

− Dzieci w wieku poniżej 18 lat do banku przychodzą pod opieką osoby dorosłej, bank obsługuje
dzieci w wieku 16 - 18 lat;

− Każdy klient przed wizytą na konkretnym stanowisku musi pobrać bilet z systemu
kolejkowego;

− W urzędzie są 2 automaty biletowe, zawsze działa min. 1 stanowisko;

− Jeżeli w kolejce po bilet stoi więcej niż K klientów (K>=N/2) uruchamia się drugi automat
biletowy. Automat (1 lub 2) zamyka się jeżeli liczba klientów w danej kolejce jest mniejsza niż
N/2;

− Klienci ustawiają się w danej kolejce wg zasady „najkrótszej kolejki”;

− Automat, który się zamyka ma obsłużyć ustawionych w kolejce klientów;

− Osoby uprawnione VIP (ok. 0,5%) podchodzą do danego stanowiska bez kolejki;

− Jeżeli zostaną wyczerpane limity przyjęć do danego stanowiska, klienci nie są przyjmowani
(nie mogą pobrać biletu po wyczerpaniu limitu);

− Jeżeli zostaną wyczerpane limity przyjęć w danym dniu do wszystkich urzędników, klienci nie
są wpuszczani do budynku;

− Jeśli w chwili zamknięcia banku w kolejce do stanowiska czekali klienci to te osoby zostaną
przyjęte w tym dniu, ale nie mogą zostać skierowani do innych stanowisk.

Na polecenie Dyrektora (sygnał 1) dany pracownik obsługuje bieżącego klienta i kończy pracę przed
zamknięciem urzędu. Dane klientów (id - skierowanie do …. - wystawił), którzy nie zostali przyjęci
powinny zostać zapisane w raporcie dziennym.

Na polecenie Dyrektora (sygnał 2) wszyscy klienci natychmiast opuszczają budynek.
Napisz procedury Dyrektor, Rejestracja/biletomat, Pracownik i Klient symulujące działanie banku.
Raport z przebiegu symulacji (logi) zapisać w pliku (plikach) tekstowym.


## Testy

Szczegółowy opis testów znajduje się
w pliku [TESTY.md](TESTY.md).
