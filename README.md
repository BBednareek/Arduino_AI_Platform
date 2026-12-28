# Arduino AI Operating Platform

Stanowisko do nauki Embedded C++, pomiarów, przetwarzania sygnałów i TinyML na Macu z UNO R4 WiFi. Zacznij od [lekcji 00](docs/etap-00.md). Pełny [plan PDF](../Arduino-AI-Platform.pdf) leży obok projektu.

## Uruchomienie

Otwórz Terminal w katalogu zawierającym ten plik. Wpisz kolejno:

```bash
./scripts/arduino ports
./scripts/arduino build
git status --short --branch
```

Pierwsze polecenie wyszukuje płytkę, drugie kompiluje etap 00 bez wgrywania. Skrypt korzysta z Arduino CLI dostarczanego z Arduino IDE na Macu lub z CLI w PATH. Wynik kompilacji trafia do .build/. Nie potrzeba PlatformIO, Pythona ani pakietu Arduino dla MATLAB-a, aby zacząć.

## Katalogi

- firmware/ — osobne szkice 00–06 i platform/ na późniejszą integrację.
- matlab/ — etap00.m, akwizycja, analiza, filtry, FFT, uczenie maszynowe i panel.
- hardware/ — części, schematy i [przypisania pinów](hardware/pinout/00.md).
- datasets/ — surowe pomiary lokalnie w raw/, przetworzone w processed/.
- tests/ — testy modułów. experiments/ — protokoły i wyniki. docs/ — lekcje.
- scripts/ — narzędzia terminalowe. AGENTS.md — zasady współpracy z Codexem.

Do pracy z Codexem otwórz folder Arduino-AI-Platform jako projekt. Przykładowe polecenie: „Przeprowadź mnie przez etap 00. Zacznij od setup() i loop(). Sprawdź moją odpowiedź, zanim pokażesz rozwiązanie ćwiczenia”.

Po każdej lekcji obejrzyj zmiany przez `git diff`, dodaj wybrane pliki przez `git add` i zapisz lokalny punkt kontrolny przez `git commit -m "Opis ćwiczenia"`. Repozytorium jest lokalne.
