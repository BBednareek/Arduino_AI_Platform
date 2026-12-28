# Etap 00 • od podłączenia do pierwszego wykresu

## 1. Sprawdź płytkę

- [ ] Podłącz samą płytkę kablem USB z transmisją danych. Sprawdź diodę ON.
- [ ] Znajdź złącza i obejrzyj płytkę stykową według [mapy](../hardware/pinout/00.md).
- [ ] W katalogu projektu uruchom `./scripts/arduino ports`. Wybierz wiersz Arduino UNO R4 WiFi. Port może się zmienić po ponownym podłączeniu.

## 2. Przeczytaj pierwszy szkic

Otwórz [00_start.ino](../firmware/00_start/00_start.ino) w Arduino IDE. W selektorze płytki wybierz UNO R4 WiFi i port USB z kroku 1. Kliknij ikonę zaznaczenia (Verify). Można też wykonać `./scripts/arduino build`.

- [ ] Znajdź setup(). Jest wywoływane raz po starcie lub resecie. pinMode ustawia pin jako wyjście, a Serial.begin uruchamia komunikację. void oznacza brak wartości zwracanej.
- [ ] Znajdź loop(). Po dojściu do końca Arduino uruchamia tę funkcję ponownie. HIGH i LOW zmieniają stan wyjścia, a Serial.println wysyła linię tekstu.
- [ ] Policz czas cyklu. delay(500) wstrzymuje wykonywanie tej części programu na pół sekundy. Dwa takie oczekiwania dają około jednej sekundy na cykl.
- [ ] Odczytaj raport kompilacji. Flash przechowuje program, RAM służy danym podczas pracy. Raport zmiennych globalnych nie obejmuje całego późniejszego zużycia RAM.

## 3. Test na urządzeniu

- [ ] Jeżeli chcesz zastąpić obecny szkic i nie ma zewnętrznych połączeń, kliknij strzałkę Upload. Gdy test już wgrano, wystarczy obserwacja.
- [ ] Sprawdź, czy dioda L miga mniej więcej raz na sekundę. Otwórz Tools → Serial Monitor, wybierz 115200. Oczekuj naprzemiennych linii ETAP 0 | LED ON oraz ETAP 0 | LED OFF.
- [ ] Zamknij monitor przed użyciem portu w innym programie. Gdy port jest zajęty, zamknij drugi monitor i ponownie wyświetl listę portów.

## 4. MATLAB na Macu

- [ ] Jeśli nie masz MATLAB-a, pobierz instalator z [MathWorks](https://www.mathworks.com/downloads/), zaloguj się na konto z licencją i wybierz macOS Apple silicon. Na początek wystarczy MATLAB. [Instrukcja instalacji](https://www.mathworks.com/help/install/ug/install-products-with-internet-connection.html).
- [ ] W lokalnym MATLAB-ie otwórz [etap00.m](../matlab/etap00.m). Kliknij Run. Jeśli pojawi się pytanie o folder, wybierz Change Folder.
- [ ] Sprawdź wynik ver w Command Window. Wykres ma pięć okresów w ciągu sekundy. To sygnał obliczony na Macu. Nie pochodzi z czujnika.
- [ ] Sprawdź wynik serialportlist("available"). Jeśli nie ma portu płytki, zamknij Serial Monitor i ponów polecenie. Wykres działa także bez Arduino.

## 5. Pierwsze ćwiczenie

Przewidź, jak zmieni się okres, jeśli oba delay(500) zastąpisz delay(250). Następnie sam zmodyfikuj szkic, skompiluj i porównaj przewidywanie z obserwacją po wgraniu. W MATLAB-ie zmień f tak, aby liczba okresów w sekundzie odpowiadała miganiu. Wpisz wyniki do [dziennika](../experiments/00.md).

Zamknij etap w PDF po potwierdzeniu rozpoznania płytki, wgrania programu, wykresu MATLAB i struktury projektu.
