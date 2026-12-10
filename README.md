### 1. Opis projektu:
Menedżer Kolekcji to aplikacja konsolowa napisana w C++. Jej celem jest zarządzanie domową kolekcją książek, filmów, gier oraz albumów muzycznych.

Projekt jest realizowany w ramach przedmiotu Zaawansowane Programowanie Obiektowe w roku akademickim 2026/2027.

Głównym celem jest umożliwienie użytkownikowi wprowadzenia swojej kolekcji, zapisanie jej do pliku, zarządzanie ich dostępnością i przeszukiwanie ich.

---
W aktualnej wersji nie zostały jeszcze zaimplementowane zapis / odczyt z pliku. Wszystkie wprowadzone dane są utracone wyłączając program.
---

### 2. Funkcjonalność:
- menu obsługiwane z konsoli,
- dodawanie wpisów typu Książka, Gra, Film i Album oraz ich opisów podczas tworzenia,
- usuwanie wpisów,
- wyświetlanie wszystkich pozycji,
- wypożyczanie i zwrócanie pozycji.

### 3. Wykorzystane technologie:
- C++17
- CMake
- GoogleTest
- Git
- GitHub (w tym GitHub Actions)

### 4. Wymagania:
Do samodzielnej kompilacji projektu potrzebne są:
- Kompilator C++17 (np. gcc),
- CMake 3.20 lub nowszy,
- Połączenie z internetem w celu pobrania kodu źródłowego i GoogleTest.

### 5. Kompilacja i uruchamianie:

- **Pobranie repozytorium: **
    ```
    git clone https://github.com/JanFuksiewicz/MDK-ZPO2627.git
    cd MDK-ZPO2627
    ```

- **Konfiguracja przez CMake:**

    ```cmake -S . -B build```

- **Kompilacja:**

    ```cmake --build build --parallel```

- **Uruchomienie:**

    Windows:
        ```.\build\MenedzerKolekcji.exe```
        (lub inna lokalizacja, zależna od użytego generatora CMake)
        
    Linux:
        ```./build/MenedzerKolekcji```
        
### 6. Testy jednostkowe:
Projekt w celu przeprowadzenia testów jednostkowych wykorzystuje bibliotekę GoogleTest, która umożliwia automatyczne sprawdzenie poprawności działania klas.
Testy obejmują:
    -poprawność inicjalizacji i walidacji danych klasy Pozycja,
    -wypożyczanie i zwracanie pozycji, w tym obsługa nieprawidłowych operacji,
    -poprawność konstruktorów, getterów, opisów i typów klas Ksiazka, Film, Gra i Album,
    -walidacja dozwolonych formatów filmów i albumów oraz regionów gier,
    -polimorficzna obsługa różnych typów pozycji przez klasę bazową,
    -dodawanie pozycji do kolekcji, w tym obsługa pustych wskaźników i duplikatów ID,
    -wyszukiwanie pozycji po identyfikatorze, również dla nieistniejących elementów,
    -usuwanie pozycji, w tym z uwzględnieniem nieistniejących identyfikatorów,
    -pobieranie wszystkich pozycji i zachowanie kolejności dodawania,
    -obsługa kolekcji zawierającej różne typy pozycji oraz niezależność ich stanów.

- **Uruchomienie testów:**
Po kompilacji opisanej w punkcie 5 należy wykonać komendę:
    ```ctest --test-dir build/ --output-on-failure```

### 7. Mapa koncepcji OOP:

## 7. Mapa koncepcji obiektowych

| Koncepcja | Klasy i pliki | Uzasadnienie |
|---|---|---|
| **Enkapsulacja** | `Pozycja`, `Ksiazka`, `Film`, `Gra`, `Album` – pliki `.hpp` i `.cpp` | Prywatne pola klas oraz publiczne gettery i metody kontrolujące dostęp do danych. |
| **Abstrakcja** | `Pozycja` – `include/Pozycja.hpp`, `src/Pozycja.cpp` | Abstrakcyjna klasa bazowa definiuje wspólny interfejs dla wszystkich pozycji. |
| **Dziedziczenie** | `Pozycja`, `Ksiazka`, `Film`, `Gra`, `Album` – pliki `.hpp` i `.cpp` | Klasy pochodne dziedziczą wspólne właściwości i metody klasy `Pozycja`. |
| **Polimorfizm** | `Pozycja`, `Ksiazka`, `Film`, `Gra`, `Album`, `Kolekcja` – pliki `.hpp` i `.cpp` | Wirtualne metody `opis()` i `getTyp()` umożliwiają różną implementację zachowania przez klasy pochodne. |
| **Kompozycja** | `Kolekcja` – `include/Kolekcja.hpp`, `src/Kolekcja.cpp` | `Kolekcja` przechowuje obiekty przez `std::vector<std::unique_ptr<Pozycja>>` i zarządza ich czasem życia. |
| **Obsługa wyjątków** | `Pozycja`, `Film`, `Gra`, `Album`, `Kolekcja`, `main.cpp` | Wyjątki `std::invalid_argument` informują o błędnych danych i operacjach, a `main.cpp` przechwytuje je i obsługuje. |

### 8. Diagram klas:

```mermaid
%% Wygenerowano przez GPT-6, 2026-12-07
classDiagram
    class Pozycja {
        -int id
        -string tytul
        -int rokWydania
        -bool wypozyczona
        +Pozycja(int, string, int)
        +getId() int
        +getTitle() string
        +getRelease() int
        +isWypozyczona() bool
        +wypozycz()
        +zwroc()
        +opis() string*
        +getTyp() string*
    }

    class Ksiazka {
        -string autor
        -string isbn
        -int liczbaStron
        +getAutor() string
        +getISBN() string
        +getLiczbaStron() int
        +opis() string
        +getTyp() string
    }

    class Film {
        -string rezyser
        -string genre
        -string format
        +getRezyser() string
        +getGenre() string
        +getFormat() string
        +opis() string
        +getTyp() string
    }

    class Gra {
        -string platforma
        -string wydawca
        -string genre
        -string producent
        -string region
        -bool mp
        -int ageRating
        +getPlatforma() string
        +getProducent() string
        +getAgeRating() int
        +getWydawca() string
        +getGenre() string
        +getMP() bool
        +getRegion() string
        +opis() string
        +getTyp() string
    }

    class Album {
        -string format
        -string autor
        -string gatunek
        -string wydawca
        +getFormat() string
        +getAutor() string
        +getGatunek() string
        +getWydawca() string
        +opis() string
        +getTyp() string
    }

    class Kolekcja {
        -vector~unique_ptr~Pozycja~~ pozycje
        +dodaj(unique_ptr~Pozycja~)
        +usun(int)
        +znajdz(int) Pozycja*
        +rozmiar() size_t
        +pobierzWszystkie() vector~const Pozycja*~
    }

    Pozycja <|-- Ksiazka
    Pozycja <|-- Film
    Pozycja <|-- Gra
    Pozycja <|-- Album

    Kolekcja "1" *-- "0..*" Pozycja : przechowuje
```

### 9. Rejestr wykorzystania LLM:
GPT-6:
    - CMakeLists.txt - 19.11.2026
    - szkielet main.cpp (src/main.cpp)- 03.12.2026
    - testy jednostkowe (tests/KolekcjaTest.cpp tests/PozycjeTest.cpp)- 07.12.2026
    - pipeline'y (.github/workflows/build.yml .github/workflows/release.yml)- 07.12.2026
