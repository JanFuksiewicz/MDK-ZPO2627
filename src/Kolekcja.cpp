#include "Kolekcja.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

void Kolekcja::dodaj(std::unique_ptr<Pozycja> pozycja) {
    if(!pozycja) {
        throw std::invalid_argument("Nie mozna dodac pustej pozycji");
    }
    
    if(znajdz(pozycja->getId())) {
        throw std::invalid_argument("Pozycja o podanym ID juz istnieje");
    }

    pozycje.push_back(std::move(pozycja));
}

void Kolekcja::usun(int id) {
    auto it = std::remove_if(pozycje.begin(), pozycje.end(), [id](const std::unique_ptr<Pozycja>& p) {
    return p->getId() == id;});

    pozycje.erase(it, pozycje.end());
}

const Pozycja* Kolekcja::znajdz(int id) const {
    auto it = std::find_if(pozycje.begin(), pozycje.end(), [id](const std::unique_ptr<Pozycja>& p) {
        return p->getId() == id;
    });

    if(it != pozycje.end()) {
        return it->get();
    }

    return nullptr;
}

Pozycja* Kolekcja::znajdz(int id) {
    auto it = std::find_if(pozycje.begin(), pozycje.end(), [id](const std::unique_ptr<Pozycja>& p) {
        return p->getId() == id;
    });

    if(it != pozycje.end()) {
        return it->get();
    }

    return nullptr;
}

std::size_t Kolekcja::rozmiar() const {
    return pozycje.size();
}

std::vector<const Pozycja*> Kolekcja::pobierzWszystkie() const {
    std::vector<const Pozycja*> wynik;
    wynik.reserve(pozycje.size());

    for (const auto& pozycja : pozycje) {
        wynik.push_back(pozycja.get());
    }

    return wynik;
}