// Wygenerowano przez GPT-6, 2026-12-03 - szkielet main.cpp
#include <iostream>
#include "Kolekcja.hpp"

int main()
{
    Kolekcja kolekcja;
    int wybor;

    do {
        std::cout << "\n===== MENEDZER KOLEKCJI =====\n";
        std::cout << "1. Dodaj pozycje\n";
        std::cout << "2. Wyswietl wszystkie pozycje\n";
        std::cout << "3. Wyszukaj po ID\n";
        std::cout << "4. Usun pozycje\n";
        std::cout << "5. Wypozycz pozycje\n";
        std::cout << "6. Zwroc pozycje\n";
        std::cout << "0. Zakoncz\n";
        std::cout << "Wybor: ";

        std::cin >> wybor;

        switch (wybor) {
            case 1:
                // Dodawanie pozycji
                break;

            case 2:
                // Wyswietlanie kolekcji
                break;

            case 3:
                // Wyszukiwanie pozycji
                break;

            case 4:
                // Usuwanie pozycji
                break;

            case 5:
                // Wypozyczanie pozycjic
                break;

            case 6:
                // Zwracanie pozycji
                break;

            case 0:
                std::cout << "Koniec programu.\n";
                break;

            default:
                std::cout << "Niepoprawny wybor.\n";
                break;
        }

    } while (wybor != 0);

    return 0;
}