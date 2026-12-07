// Wygenerowano przez GPT-6, 2026-12-03 - szkielet main.cpp

#include <iostream>
#include <string>
#include <memory>
#include <algorithm>
#include <cctype>

#include "Kolekcja.hpp"
#include "Ksiazka.hpp"
#include "Film.hpp"
#include "Gra.hpp"
#include "Album.hpp"

int wczytajLiczbe(const std::string& komunikat)
{
    std::string wejscie;

    while (true) {
        std::cout << komunikat;
        if (!std::getline(std::cin, wejscie)) {
            return 0;
        }

        bool poprawne = !wejscie.empty() &&
            std::all_of(wejscie.begin(), wejscie.end(),
                [](unsigned char znak) {
                    return std::isdigit(znak);
                });

        if (!poprawne) {
            std::cout << "Podaj poprawna liczbe.\n";
            continue;
        }

        try {
            return std::stoi(wejscie);
        }
        catch (const std::out_of_range&) {
            std::cout << "Podana liczba jest za duza.\n";
        }
    }
}

std::string wczytajTekst(const std::string& komunikat)
{
    std::string tekst;

    std::cout << komunikat;
    std::getline(std::cin, tekst);

    return tekst;
}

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

        wybor = wczytajLiczbe("Wybor: ");

        switch (wybor) {

            case 1: {
                std::cout << "\nWybierz typ pozycji:\n";
                std::cout << "1. Ksiazka\n";
                std::cout << "2. Film\n";
                std::cout << "3. Gra\n";
                std::cout << "4. Album\n";

                int typ = wczytajLiczbe("Wybor: ");

                if (typ < 1 || typ > 4) {
                    std::cout << "Niepoprawny typ pozycji.\n";
                    break;
                }

                int id = wczytajLiczbe("ID: ");
                std::string tytul = wczytajTekst("Tytul: ");
                int rok = wczytajLiczbe("Rok wydania: ");

                std::unique_ptr<Pozycja> pozycja;

                try {
                    switch (typ) {
                        case 1: {
                            std::string autor = wczytajTekst("Autor: ");
                            std::string isbn = wczytajTekst("ISBN: ");
                            int strony = wczytajLiczbe("Liczba stron: ");

                            pozycja = std::make_unique<Ksiazka>(
                                id, tytul, rok, autor, isbn, strony
                            );
                            break;
                        }

                        case 2: {
                            std::string rezyser = wczytajTekst("Rezyser: ");
                            std::string genre = wczytajTekst("Gatunek: ");
                            std::string format = wczytajTekst("Format: ");

                            pozycja = std::make_unique<Film>(
                                id, tytul, rok, rezyser, genre, format
                            );
                            break;
                        }

                        case 3: {
                            std::string platforma = wczytajTekst("Platforma: ");
                            std::string wydawca = wczytajTekst("Wydawca: ");
                            std::string genre = wczytajTekst("Gatunek: ");

                            int mpInput = wczytajLiczbe(
                                "Tryb multiplayer? (1 - tak, 0 - nie): "
                            );

                            if (mpInput != 0 && mpInput != 1) {
                                std::cout << "Niepoprawna wartosc multiplayer.\n";
                                break;
                            }

                            int ageRating = wczytajLiczbe("Kategoria wiekowa: ");
                            std::string producent = wczytajTekst("Producent: ");
                            std::string region = wczytajTekst("Region: ");

                            pozycja = std::make_unique<Gra>(
                                id, tytul, rok, platforma, wydawca,
                                genre, mpInput == 1, ageRating,
                                producent, region
                            );
                            break;
                        }

                        case 4: {
                            std::string format = wczytajTekst("Format: ");
                            std::string autor = wczytajTekst("Wykonawca: ");
                            std::string gatunek = wczytajTekst("Gatunek: ");
                            std::string wydawca = wczytajTekst("Wydawca: ");

                            pozycja = std::make_unique<Album>(
                                id, tytul, rok, format, autor,
                                gatunek, wydawca
                            );
                            break;
                        }
                    }

                    if (pozycja) {
                        kolekcja.dodaj(std::move(pozycja));
                        std::cout << "Dodano pozycje.\n";
                    }
                }
                catch (const std::exception& e) {
                    std::cout << "Blad: " << e.what() << '\n';
                }

                break;
            }

            case 2: {
                if (kolekcja.rozmiar() == 0) {
                    std::cout << "Kolekcja jest pusta.\n";
                    break;
                }

                for (const Pozycja* pozycja : kolekcja.pobierzWszystkie()) {
                    std::cout << "\nID: " << pozycja->getId();
                    std::cout << "\nTyp: " << pozycja->getTyp();
                    std::cout << "\nOpis: " << pozycja->opis();
                    std::cout << "\nStatus: "
                              << (pozycja->isWypozyczona()
                                  ? "Wypozyczona" : "Dostepna");
                    std::cout << "\n";
                }

                break;
            }

            case 3: {
                int id = wczytajLiczbe("Podaj ID: ");

                const Pozycja* pozycja = kolekcja.znajdz(id);

                if (pozycja == nullptr) {
                    std::cout << "Nie znaleziono pozycji.\n";
                }
                else {
                    std::cout << "ID: " << pozycja->getId() << '\n';
                    std::cout << "Typ: " << pozycja->getTyp() << '\n';
                    std::cout << "Opis: " << pozycja->opis() << '\n';
                    std::cout << "Status: "
                              << (pozycja->isWypozyczona()
                                  ? "Wypozyczona" : "Dostepna") << '\n';
                }

                break;
            }

            case 4: {
                int id = wczytajLiczbe("Podaj ID pozycji do usuniecia: ");

                if (kolekcja.znajdz(id) == nullptr) {
                    std::cout << "Nie znaleziono pozycji.\n";
                }
                else {
                    kolekcja.usun(id);
                    std::cout << "Usunieto pozycje.\n";
                }

                break;
            }

            case 5: {
                int id = wczytajLiczbe("Podaj ID pozycji do wypozyczenia: ");

                Pozycja* pozycja = kolekcja.znajdz(id);

                if (pozycja == nullptr) {
                    std::cout << "Nie znaleziono pozycji.\n";
                    break;
                }

                try {
                    pozycja->wypozycz();
                    std::cout << "Wypozyczono pozycje.\n";
                }
                catch (const std::exception& e) {
                    std::cout << "Blad: " << e.what() << '\n';
                }

                break;
            }

            case 6: {
                int id = wczytajLiczbe("Podaj ID pozycji do zwrotu: ");

                Pozycja* pozycja = kolekcja.znajdz(id);

                if (pozycja == nullptr) {
                    std::cout << "Nie znaleziono pozycji.\n";
                    break;
                }

                try {
                    pozycja->zwroc();
                    std::cout << "Zwrocono pozycje.\n";
                }
                catch (const std::exception& e) {
                    std::cout << "Blad: " << e.what() << '\n';
                }

                break;
            }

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
