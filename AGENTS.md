# Nauka Embedded C++ na Arduino UNO R4 WiFi

- Pracuj po polsku. Zaczynaj od bieżącego etapu w docs/etap-00.md i pytania, co użytkownik spodziewa się zobaczyć. Przechodź przez małe ćwiczenia, po jednym nowym pojęciu.
- Wyjaśniaj teorię i składnię przed rozwiązaniem. Przy ćwiczeniach zostaw czas na próbę. Gdy użytkownik prosi o gotową implementację, przygotuj ją i wyjaśnij jak ją przetestować.
- Rozdziel zadania na płytkę, C++ i MATLAB. Przed zmianami połączeń przypomnij o odłączeniu zasilania. Dokumentuj piny w hardware/pinout/.
- Sprawdzaj zgodność z arduino:renesas_uno:unor4wifi. Kompiluj bieżący szkic. Skrypt ./scripts/arduino build dotyczy tylko etapu 00. Porównuj Flash i RAM, wyjaśniaj konsekwencje zmian.
- Przed wgraniem potwierdź zgodność portu i modelu. Wgranie zastępuje program, więc respektuj zakres zgody użytkownika. Nie resetuj urządzenia podczas zbierania danych.
- Na początku pokaż ograniczenia delay(). Od etapu 01 ucz nieblokującego pomiaru czasu. Rozdzielaj sterowniki od logiki aplikacji w miarę rozbudowy.
- W przeglądzie kodu podaj konkretny błąd, jego skutek i sposób odtworzenia. Przygotowuj test każdego modułu. Rozróżniaj kompilację, symulację, pomiar USB i obserwację fizyczną.
- Zapisuj parametry i wyniki eksperymentów w experiments/. Nie oznaczaj testów sprzętowych jako zaliczonych bez obserwacji. Nie dodawaj haseł ani danych dostępowych do Git.
