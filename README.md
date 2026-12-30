# Arduino AI Operating Platform

Projekt edukacyjny na UNO R4 WiFi. Autor sam pisze firmware w C++, a Codex pomaga projektować obiekty, sprawdzać kod i interpretować pomiary. Docelowo urządzenie ma rejestrować sygnały, sterować silnikiem i rozpoznawać gesty lokalnie. MATLAB na Macu posłuży do weryfikacji wyników i trenowania modeli.

**Aktualny etap 1.2** • Trzy niezależnie migające diody. Zacznij od [stanu prac i testów](PROGRESS.md). Wersja robocza zawiera rozpoczęty moduł czasu.

| Dokument | Kiedy go otworzyć |
|---|---|
| [Kontekst](CONTEXT.md) | Pierwsza rozmowa w nowym czacie |
| [Zasady współpracy](AGENTS.md) | Przed przeglądem lub zmianami |
| [Plan 00–16](ROADMAP.md) | Cele, wymagania, eksperymenty i listy zadań |
| [Architektura i OOP](docs/architecture.md) | Projektowanie interfejsów, czasu życia i testów |
| [Sprzęt](docs/hardware.md) | Piny, części i ograniczenia stanowiska |
| [Historia przeglądów](docs/code-reviews/README.md) | Ustalenia, wyniki i otwarte uwagi |
| [Konfiguracja Maca](docs/etap-00.md) | Ponowna konfiguracja stanowiska |

## Praca lokalna

Otwórz katalog repozytorium w CLion. Wybierz szkic w firmware/01_gpio i użyj narzędzia Compile. W Terminalu z katalogu projektu odpowiednikiem jest

```bash
./scripts/arduino ports
"/Applications/Arduino IDE.app/Contents/Resources/app/lib/backend/resources/arduino-cli" compile --fqbn arduino:renesas_uno:unor4wifi firmware/01_gpio
```

Polecenia nie wgrywają programu. `./scripts/arduino build` kompiluje wyłącznie 00_start. Sprawdź port ponownie przed Upload. Monitor szeregowy i MATLAB nie powinny jednocześnie zajmować tego samego portu.

## Mapa repozytorium

- `firmware/` mieści szkice etapów i katalog platform/ do późniejszej integracji.
- `hardware/` zawiera miejsce na schematy, listy części i [mapę etapu 00](hardware/pinout/00.md).
- `matlab/` obejmuje [pierwszą próbę](matlab/etap00.m), analizę, filtry, FFT, ML i dashboard.
- `datasets/raw/` służy do lokalnego przechowywania pomiarów, `datasets/processed/` do wyników obróbki.
- `tests/` i `experiments/` służą do testów i protokołów. [Pierwszy protokół](experiments/00.md) zawiera wyniki etapu 00.
- `scripts/` zawiera narzędzia CLI i obsługę indeksu CLion.

Przed zapisaniem zmian sprawdź osobno `git diff` i `git diff --cached`. Projekt ma skonfigurowaną gałąź śledzoną origin/main.
