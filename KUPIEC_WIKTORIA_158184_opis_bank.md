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


# Opis testów 

## Test 1

W tym teście sprawdzamy poprawność podstawowego działania banku.

Przebieg: Uruchomienie symulacji banku gdy klienci przychodzą w losowych momentach i kolejno: pobierają bilety, ustawiają się w kolejkach, a następnie są obsługiwani przez pracowników.

Oczekiwany przebieg: Klienci są obsługiwani na właściwych stanowiskach.


## Test 2

W tym teście sprawdzamy, czy ograniczenie pojemności banku działa poprawnie.

Przebieg: Wygenerowanie większej liczby klientów, niż może jednocześnie znajdować się w budynku.

Oczekiwany przebieg: Klienci, dla których zabrakło miejsca, czekają przed wejściem do banku. Gdy zwolni się miejsce, kolejni klienci mogą wejść do środka.


## Test 3

W tym teście sprawdzamy działanie dwóch biletomatów.

Przebieg: Doprowadzenie do sytuacji, w której liczba klientów w kolejce do biletomatu przekracza ustalony próg, a następnie stopniowo się zmniejsza.

Oczekiwany przebieg: Po przekroczeniu ustalonego progu uruchamia się drugi biletomat, a klienci wybierają krótszą kolejkę. Gdy liczba klientów w jednej z kolejek spadnie poniżej połowy maksymalnej pojemności banku, jeden z biletomatów przestaje przyjmować nowych klientów i kończy pracę po obsłużeniu osób ze swojej kolejki. Zawsze działa przynajmniej jeden biletomat.


## Test 4

W tym teście sprawdzamy działanie wspólnej kolejki do kasy.

Przebieg: Skierowanie kilku klientów do kasy w krótkim odstępie czasu.

Oczekiwany przebieg: Obaj kasjerzy obsługują klientów z tej samej kolejki. Nie dochodzi do sytuacji, w której dwóch kasjerów obsługuje jednocześnie tego samego klienta.



## Test 5

W tym teście sprawdzamy, czy limity przyjęć na poszczególnych stanowiskach działają poprawnie.

Przebieg: Skierowanie do stanowisk DKB, DKZ i EKH większej liczby klientów, niż pracownicy mogą przyjąć w ciągu jednego dnia.

Oczekiwany przebieg: Po wyczerpaniu limitu kolejni klienci nie mogą pobrać biletu do danego stanowiska. Pozostałe stanowiska, które nie mają limitów, nadal przyjmują klientów.



## Test 6

W tym teście sprawdzamy obsługę klientów VIP.

Przebieg: Pojawienie się klienta VIP w momencie, gdy do danego stanowiska czekają już inni klienci.

Oczekiwany przebieg: Klient VIP zostaje obsłużony bez kolejki, po zakończeniu obsługi bieżącego klienta.



## Test 7

W tym teście sprawdzamy obsługę osób niepełnoletnich.

Przebieg: Pojawienie się w banku klientów w różnym wieku, zarówno z dorosłym opiekunem, jak i bez niego.

Oczekiwany przebieg: Osoby poniżej 16 roku życia nie są obsługiwane. Osoby w wieku 16 i 17 lat są obsługiwane tylko w obecności dorosłego opiekuna. Osoby pełnoletnie mogą korzystać z usług banku samodzielnie.



## Test 8

W tym teście sprawdzamy przekierowanie klienta przez pracownika DKI do innego stanowiska.

Przebieg: Przekierowanie klienta przez pracownika DKI do stanowiska, które ma jeszcze wolne terminy, oraz do stanowiska, na którym wyczerpano limit przyjęć.

Oczekiwany przebieg: Jeżeli są wolne terminy, pracownik DKI pobiera bilet dla klienta, a klient przechodzi do odpowiedniej kolejki. W przypadku braku wolnych terminów ID klienta, informacja o tym, gdzie został skierowany i kto wystawił skierowanie, zostają zapisane w raporcie dziennym.



## Test 9

W tym teście sprawdzamy powrót klienta do pracownika po dokonaniu opłaty w kasie.

Przebieg: Pracownik DKB, DKZ lub EKH kieruje klienta do kasy w celu dokonania opłaty.

Oczekiwany przebieg: Po dokonaniu opłaty klient wraca do tego samego pracownika i zostaje obsłużony bez kolejki, po wyjściu aktualnie obsługiwanego klienta.



## Test 10

W tym teście sprawdzamy działanie banku po zakończeniu godzin otwarcia.

Przebieg: Zamknięcie banku w momencie, gdy w kolejkach do stanowisk nadal znajdują się klienci.

Oczekiwany przebieg: Nowi klienci nie są wpuszczani do budynku. Klienci, którzy czekali w kolejkach do stanowisk w momencie zamknięcia banku, zostają obsłużeni, ale nie mogą już zostać skierowani do innych stanowisk.



## Test 11

W tym teście sprawdzamy reakcję pracownika na sygnał 1 od Dyrektora.

Przebieg: Wysłanie sygnału 1 do pracownika w momencie, gdy obsługuje klienta, a w kolejce do jego stanowiska czekają kolejne osoby.

Oczekiwany przebieg: Pracownik kończy obsługę bieżącego klienta, a następnie kończy pracę. Dane klientów, którzy nie zostali obsłużeni, zostają zapisane w raporcie dziennym.



## Test 12

W tym teście sprawdzamy reakcję na sygnał 2 od Dyrektora.

Przebieg: Wysłanie sygnału 2 podczas pracy banku, gdy w budynku znajdują się klienci.

Oczekiwany przebieg: Wszyscy klienci natychmiast opuszczają budynek, niezależnie od tego, czy są aktualnie obsługiwani, czy czekają w kolejkach.


## Test 13

W tym teście sprawdzamy działanie banku przy dużej liczbie klientów.

Przebieg: Wygenerowanie dużej liczby klientów przychodzących do banku w krótkim czasie.

Oczekiwany przebieg: Program działa bez zawieszania się, klienci są poprawnie obsługiwani, a ustalone ograniczenia i zasady działania banku nie są naruszane.
