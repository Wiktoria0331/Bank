# Opis testów - Bank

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
