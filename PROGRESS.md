# Postęp • aktywny etap 1.2

Sprawdzona rewizja firmware to `a647d3b`. [Szkic 01_gpio](firmware/01_gpio/01_gpio.ino) steruje trzema niezależnymi kanałami LED i zapisuje zmiany stanów w RAM. Numery etapów oznaczają zakres nauki, nie tagi Git.

## Co potwierdzono

- [x] 00 • Mac rozpoznał UNO R4 WiFi, szkic startowy skompilowano. CLion zaimportował bazę i rozpoznał symbole w nowym szkicu testowym.
- [ ] 00 • Potwierdzić na stanowisku diodę L, USB i wykres MATLAB-a. Szczegóły w [protokole](experiments/00.md).
- [x] 1.1 • Poprzednia wersja z D11 przeszła kompilację i symulację 10 cykli. [Wyniki](docs/code-reviews/01-gpio.md).
- [ ] 1.1 • Potwierdzić fizyczne kolory, zachowanie po resecie i rzeczywiste czasy.
- [x] 1.2 • Kopia szkicu skompilowała się dla `arduino:renesas_uno:unor4wifi`. Arduino CLI podało 52 292 B Flash (19%) i 14 768 B RAM na zmienne globalne (45%). Pozostaje 18 000 B RAM. To wynik kompilacji, bez pomiaru stosu w trakcie pracy.
- [ ] 1.2 • Do potwierdzenia pozostają symulacja bieżącej rewizji, odczyt danych przez USB i obserwacja fizyczna.

## Przebieg eksperymentu

Po starcie każdy obiekt `BlinkChannel` ustawia wyjście na LOW i zeruje własny licznik. Pętla wykonuje 1200 kroków z blokującym `delay(50)`. Nominalny czas to 60 s. Rzeczywisty czas obejmuje też obsługę kanałów i zapis danych.

Po każdej zmianie stanu `updateAndRecord()` odczytuje `micros()` i przekazuje czas, numer pinu i nowy stan do `MeasurementRecorder`. Po ostatnim kroku pętla przestaje aktualizować kanały. Gałąź USB zawiera jedynie komentarz. Reset usuwa dane z RAM i rozpoczyna nową serię.

## Oczekiwane wyniki

Poniższe wartości wynikają z konfiguracji. Liczymy zmiany od pierwszego kroku do końca wskazanego przedziału włącznie.

| Kanał | GPIO | Hz | Półokres | Ticków na zmianę | Zmian w 2 s | Zmian w 60 s |
|---|---|---:|---:|---:|---:|---:|
| Czerwony | D13 | 5 | 100 ms | 2 | 20 | 600 |
| Żółty | D8 | 2 | 250 ms | 5 | 8 | 240 |
| Zielony | D12 | 1 | 500 ms | 10 | 4 | 120 |

## Najbliższe sprawdzenia

1. **Symulacja kanałów.** W kroku 10 (nominalnie 500 ms) oczekuj trzech wpisów w kolejności D13 HIGH, D8 LOW, D12 HIGH. Znaczniki czasu mogą się różnić, bo szkic obsługuje kanały kolejno. W kroku 20 wszystkie wyjścia powinny wrócić do LOW.
2. **Koniec serii.** Po kroku 1200 sprawdź 960 wpisów, 40 wolnych miejsc, brak przepełnienia i trzy wyjścia LOW. Kolejne wywołania `loop()` nie powinny zmieniać bufora ani wyjść.
3. **Granica bufora.** W osobnym teście rejestratora sprawdź przyjęcie wpisu nr 1000 i odrzucenie wpisu nr 1001 z ustawieniem flagi przepełnienia. Asercja konfiguracji wymaga liczby zmian ściśle mniejszej od pojemności.
4. **Sprzęt i USB.** Przy odłączonym zasilaniu potwierdź podłączenie żółtej LED do D8. Po wdrożeniu eksportu porównaj odstępy między wpisami każdego kanału z jego półokresem. Obserwacje fizyczne zapisz oddzielnie od danych USB. Zachowanie po resecie sprawdź po zakończeniu i odczytaniu serii.

## Dalej

1.3 czas nieblokujący → 1.4 pauza i wznowienie przez D2 → 1.5 eliminacja drgań styków → 1.6 raportowanie zmian przez USB → 1.7 analiza częstotliwości w MATLAB-ie. [Pełna lista](ROADMAP.md).
