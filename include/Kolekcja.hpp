#ifndef MDK_ZPO2627_KOLEKCJA_HPP
#define MDK_ZPO2627_KOLEKCJA_HPP

#include "Pozycja.hpp"
#include <memory>
#include <vector>
#include <cstddef>

class Kolekcja
{
private:
    std::vector<std::unique_ptr<Pozycja>> pozycje;

public:
    void dodaj(std::unique_ptr<Pozycja> pozycja);
    void usun(int id);

    const Pozycja* znajdz(int id) const;
    Pozycja* znajdz(int id);

    std::size_t rozmiar() const;
    std::vector<const Pozycja*> pobierzWszystkie() const;
};

#endif
