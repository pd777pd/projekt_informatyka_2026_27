# Arkanoid (C++ / SFML 3)

Autor: \[Przemysław Długosz\]

Laboratorium informatyki 2026/27

Projekt gry zręcznościowej w stylu **Arkanoid**, zrealizowany w języku **C++17** z wykorzystaniem biblioteki graficznej **SFML 3**. Celem projektu jest zastosowanie zasad programowania obiektowego: podziału logiki na niezależne klasy, hermetyzacji stanu, obsługi zapisu/odczytu oraz automatycznego testowania jednostkowego.

## Funkcjonalności

* **Mechanika gry Arkanoid:** sterowanie paletką, odbijanie piłki od ścian, paletki i bloków, warunek przegranej (spadek piłki) oraz wygranej (zniszczenie wszystkich bloków).

* **System punktacji (zależny od początkowego koloru bloku):**

  * Czerwony (`HP = 1`) – **1 pkt**

  * Żółty (`HP = 2`) – **2 pkt**

  * Niebieski (`HP = 3`) – **5 pkt**

  * Bloki wielokrotnego trafienia zapamiętują swoją początkową wytrzymałość, więc np. niebieski blok po wcześniejszym uszkodzeniu nadal przyznaje 5 pkt po zniszczeniu.

* **3 poziomy trudności** (wybierane po wejściu w *Nowa gra*):

  * **Poziom 1** – układ bez niebieskich bloków.

  * **Poziom 2** – układ klasyczny (42 bloki: niebieskie, żółte, czerwone).

  * **Poziom 3** – układ z odstępami (co drugi rząd jest pusty / transparentny, 24 aktywne bloki).

* **Zapis i odczyt stanu gry (`zapis.txt`):** zapisuje pozycję paletki, pozycję i prędkość piłki, aktualny **poziom**, **wynik** oraz wszystkie pozostałe bloki wraz z ich bieżącym i początkowym `HP`.

* **Ostatnie wyniki (`wyniki.txt`):** zakładka w menu głównym przechowuje i wyświetla **3 ostatnie zakończone gry** (numer poziomu i zdobyte punkty). Działa poprawnie również po wczytaniu wcześniej zapisanej rozgrywki.

## Sterowanie

### Menu główne / wybór poziomu / ostatnie wyniki

* `Strzałka w górę` / `Strzałka w dół` – nawigacja po opcjach menu

* `Enter` – zatwierdzenie wyboru

* `Esc` – powrót do menu głównego

### W trakcie gry

* `A` / `D` lub `Strzałka w lewo` / `Strzałka w prawo` – ruch paletki

* `P` lub `Spacja` – pauza / wznowienie gry

* `F5` – zapisanie stanu gry do pliku `zapis.txt`

* `Esc` – powrót do menu głównego (niezakończona gra nie jest dopisywana do historii wyników)

## Struktura plików

| Plik | Rola w projekcie | 
| ----- | ----- | 
| `main.cpp` | Pętla główna aplikacji, zarządzanie stanami (`Menu`, `LevelSelect`, `Playing`, `Scores`, `Exiting`) oraz obsługa zdarzeń. | 
| `Game.h`, `Game.cpp` | Logika rozgrywki, generowanie poziomów 1–3, kolizje, naliczanie punktów, warunki wygranej/przegranej oraz integracja z zapisem/odczytem. | 
| `Stone.h` | Klasa bloku (`sf::RectangleShape`), tabela kolorów i punktów, obsługa trafień oraz zapamiętywanie początkowego `HP`. | 
| `Paletka.h` | Klasa paletki: ruch w poziomie i ograniczenie do szerokości ekranu. | 
| `Pilka.h` | Klasa piłki: ruch, odbicia od ścian i kolizja z paletką. | 
| `GameState.h` | Migawka stanu gry (`GameStateSnapshot`) – walidowana serializacja/deserializacja do pliku `zapis.txt`. | 
| `Menu.h`, `Menu.cpp` | Uniwersalne menu tekstowe (obsługuje menu główne oraz wybór poziomu trudności). | 
| `ScoreHistory.h` | Model historii 3 ostatnich wyników (niezależny od SFML), zapis/odczyt pliku `wyniki.txt`. | 
| `ScoresView.h` | Warstwa wyświetlania zakładki *Ostatnie wyniki*. | 
| `tests.cpp` | Testy jednostkowe i integracyjne oparte o `assert` (z możliwością selektywnego uruchamiania). | 

## Wymagania

* Kompilator obsługujący standard **C++17** (np. `g++` / MinGW)

* Biblioteka **SFML 3** (`graphics`, `window`, `system`)

* Opcjonalnie: czcionka `arial.ttf` w katalogu projektu lub `C:/Windows/Fonts/arial.ttf` (jej brak nie przerywa działania gry ani testów).

## Kompilacja i uruchomienie gry

Podmień `<SCIEZKA_DO_SFML>` na katalog, w którym znajduje się Twoja biblioteka SFML 3 (zawierający podkatalogi `include` oraz `lib`).

### Windows (MinGW / g++)

```bash
g++ -std=c++17 -Wall -Wextra main.cpp Game.cpp Menu.cpp -I"<SCIEZKA_DO_SFML>/include" -L"<SCIEZKA_DO_SFML>/lib" -lsfml-graphics -lsfml-window -lsfml-system -o sfml-app.exe
sfml-app.exe
```

*(Jeśli biblioteki SFML są zainstalowane systemowo lub w zmiennych środowiskowych, flagi `-I` i `-L` można pominąć.)*

### Linux / macOS

```bash
g++ -std=c++17 -Wall -Wextra main.cpp Game.cpp Menu.cpp -lsfml-graphics -lsfml-window -lsfml-system -o sfml-app
./sfml-app
```

> **Wskazówka (Windows):** powyższe polecenia można umieścić w lokalnym skrypcie `run.bat` (dla gry) oraz `run_test.bat` (dla testów), tak jak na zajęciach laboratoryjnych. Skrypty te nie są dołączane do repozytorium, ponieważ zawierają indywidualne ścieżki do kompilatora i biblioteki SFML.

## Testy

Plik `tests.cpp` sprawdza działanie poszczególnych klas (`Stone`, `Paletka`, `Pilka`, `Menu`, `ScoreHistory`, `GameStateSnapshot`) oraz integrację logiki gry (`Game`).

### Kompilacja i uruchomienie (Windows – MinGW / g++)

```bash
g++ -std=c++17 -Wall -Wextra tests.cpp Game.cpp Menu.cpp -I"<SCIEZKA_DO_SFML>/include" -L"<SCIEZKA_DO_SFML>/lib" -lsfml-graphics -lsfml-window -lsfml-system -o tests.exe
tests.exe
```

### Linux / macOS

```bash
g++ -std=c++17 -Wall -Wextra tests.cpp Game.cpp Menu.cpp -lsfml-graphics -lsfml-window -lsfml-system -o tests
./tests
```

### Selektywne uruchamianie wybranego zestawu testów

Program domyślnie uruchamia wszystkie testy. Można przekazać nazwę jednego zestawu jako argument:

```bash
tests.exe stone     # testy klasy Stone (kolory, HP, punktacja)
tests.exe paletka   # testy klasy Paletka
tests.exe pilka     # testy klasy Pilka
tests.exe menu      # testy klasy Menu
tests.exe wyniki    # testy ScoreHistory (limit 3 gier, walidacja, plik)
tests.exe zapis     # testy GameStateSnapshot (zapis/odczyt/błędne pliki)
tests.exe gra       # testy poziomów 1-3, punktacji, zapisu poziomu i wygranej/przegranej
```

> **Uwaga:** Nie dodawaj flagi `-DNDEBUG` podczas kompilacji testów, ponieważ wyłącza ona asercje `assert`.