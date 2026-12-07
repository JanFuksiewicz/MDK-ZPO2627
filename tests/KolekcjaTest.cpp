
// Wygenerowano przez GPT-6, 2026-12-07
#include <gtest/gtest.h>

#include "Kolekcja.hpp"
#include "Ksiazka.hpp"
#include "Film.hpp"
#include "Gra.hpp"
#include "Album.hpp"

#include <memory>
#include <vector>
#include <stdexcept>

// ==================================================
// TESTY KOLEKCJI
// ==================================================

class KolekcjaTest : public ::testing::Test {
protected:
    Kolekcja kolekcja;

    std::unique_ptr<Pozycja> utworzKsiazke(int id) {
        return std::make_unique<Ksiazka>(
            id, "Wiedzmin", 1993,
            "Andrzej Sapkowski", "ISBN", 320
        );
    }

    std::unique_ptr<Pozycja> utworzFilm(int id) {
        return std::make_unique<Film>(
            id, "Matrix", 1999,
            "Wachowski", "Sci-Fi", "DVD"
        );
    }

    std::unique_ptr<Pozycja> utworzGre(int id) {
        return std::make_unique<Gra>(
            id, "Wiedzmin 3", 2015,
            "PC", "CD Projekt", "RPG",
            true, 18, "CD Projekt RED", "PAL"
        );
    }

    std::unique_ptr<Pozycja> utworzAlbum(int id) {
        return std::make_unique<Album>(
            id, "Thriller", 1982, "CD",
            "Michael Jackson", "Pop", "Epic Records"
        );
    }
};

TEST_F(KolekcjaTest, PoczatkowoJestPusta) {
    EXPECT_EQ(kolekcja.rozmiar(), 0);
    EXPECT_TRUE(kolekcja.pobierzWszystkie().empty());
}

TEST_F(KolekcjaTest, DodajeKsiazke) {
    kolekcja.dodaj(utworzKsiazke(1));

    EXPECT_EQ(kolekcja.rozmiar(), 1);
    EXPECT_NE(kolekcja.znajdz(1), nullptr);
}

TEST_F(KolekcjaTest, DodajeWszystkieTypyPozycji) {
    kolekcja.dodaj(utworzKsiazke(1));
    kolekcja.dodaj(utworzFilm(2));
    kolekcja.dodaj(utworzGre(3));
    kolekcja.dodaj(utworzAlbum(4));

    EXPECT_EQ(kolekcja.rozmiar(), 4);

    ASSERT_NE(kolekcja.znajdz(1), nullptr);
    ASSERT_NE(kolekcja.znajdz(2), nullptr);
    ASSERT_NE(kolekcja.znajdz(3), nullptr);
    ASSERT_NE(kolekcja.znajdz(4), nullptr);

    EXPECT_EQ(kolekcja.znajdz(1)->getTyp(), "Książka");
    EXPECT_EQ(kolekcja.znajdz(2)->getTyp(), "Film");
    EXPECT_EQ(kolekcja.znajdz(3)->getTyp(), "Gra");
    EXPECT_EQ(kolekcja.znajdz(4)->getTyp(), "Album");
}

TEST_F(KolekcjaTest, WyszukujePozycjePoId) {
    kolekcja.dodaj(utworzKsiazke(10));

    const Pozycja* pozycja = kolekcja.znajdz(10);

    ASSERT_NE(pozycja, nullptr);
    EXPECT_EQ(pozycja->getId(), 10);
}

TEST_F(KolekcjaTest, NieZnajdujeNieistniejacegoId) {
    EXPECT_EQ(kolekcja.znajdz(999), nullptr);
}

TEST_F(KolekcjaTest, NieZnajdujePozycjiWPustejKolekcji) {
    EXPECT_EQ(kolekcja.znajdz(1), nullptr);
}

TEST_F(KolekcjaTest, NieDodajePustegoWskaznika) {
    EXPECT_THROW(
        kolekcja.dodaj(nullptr),
        std::invalid_argument
    );

    EXPECT_EQ(kolekcja.rozmiar(), 0);
}

TEST_F(KolekcjaTest, NieDodajeDuplikatuId) {
    kolekcja.dodaj(utworzKsiazke(1));

    EXPECT_THROW(
        kolekcja.dodaj(utworzFilm(1)),
        std::invalid_argument
    );

    EXPECT_EQ(kolekcja.rozmiar(), 1);
    EXPECT_EQ(kolekcja.znajdz(1)->getTyp(), "Książka");
}

TEST_F(KolekcjaTest, PozwalaDodacPozycjeONowymId) {
    kolekcja.dodaj(utworzKsiazke(1));
    kolekcja.dodaj(utworzKsiazke(2));

    EXPECT_EQ(kolekcja.rozmiar(), 2);
}

TEST_F(KolekcjaTest, UsuwaPozycje) {
    kolekcja.dodaj(utworzKsiazke(1));

    kolekcja.usun(1);

    EXPECT_EQ(kolekcja.rozmiar(), 0);
    EXPECT_EQ(kolekcja.znajdz(1), nullptr);
}

TEST_F(KolekcjaTest, UsuwaPozycjeZeSrodkaKolekcji) {
    kolekcja.dodaj(utworzKsiazke(1));
    kolekcja.dodaj(utworzFilm(2));
    kolekcja.dodaj(utworzGre(3));

    kolekcja.usun(2);

    EXPECT_EQ(kolekcja.rozmiar(), 2);
    EXPECT_NE(kolekcja.znajdz(1), nullptr);
    EXPECT_EQ(kolekcja.znajdz(2), nullptr);
    EXPECT_NE(kolekcja.znajdz(3), nullptr);
}

TEST_F(KolekcjaTest, UsuwaPierwszaIPozostawiaPozostale) {
    kolekcja.dodaj(utworzKsiazke(1));
    kolekcja.dodaj(utworzFilm(2));

    kolekcja.usun(1);

    EXPECT_EQ(kolekcja.rozmiar(), 1);
    EXPECT_EQ(kolekcja.znajdz(1), nullptr);
    EXPECT_NE(kolekcja.znajdz(2), nullptr);
}

TEST_F(KolekcjaTest, UsuwaOstatniaIPozostawiaPozostale) {
    kolekcja.dodaj(utworzKsiazke(1));
    kolekcja.dodaj(utworzFilm(2));

    kolekcja.usun(2);

    EXPECT_EQ(kolekcja.rozmiar(), 1);
    EXPECT_NE(kolekcja.znajdz(1), nullptr);
    EXPECT_EQ(kolekcja.znajdz(2), nullptr);
}

TEST_F(KolekcjaTest, UsuniecieNieistniejacegoIdNieZmieniaKolekcji) {
    kolekcja.dodaj(utworzKsiazke(1));

    kolekcja.usun(999);

    EXPECT_EQ(kolekcja.rozmiar(), 1);
    EXPECT_NE(kolekcja.znajdz(1), nullptr);
}

TEST_F(KolekcjaTest, PobieraWszystkiePozycje) {
    kolekcja.dodaj(utworzKsiazke(1));
    kolekcja.dodaj(utworzFilm(2));
    kolekcja.dodaj(utworzGre(3));
    kolekcja.dodaj(utworzAlbum(4));

    const auto pozycje = kolekcja.pobierzWszystkie();

    ASSERT_EQ(pozycje.size(), 4);

    for (const Pozycja* pozycja : pozycje) {
        EXPECT_NE(pozycja, nullptr);
    }

    EXPECT_EQ(pozycje[0]->getId(), 1);
    EXPECT_EQ(pozycje[1]->getId(), 2);
    EXPECT_EQ(pozycje[2]->getId(), 3);
    EXPECT_EQ(pozycje[3]->getId(), 4);
}

TEST_F(KolekcjaTest, PobieraPozycjePoUsunieciu) {
    kolekcja.dodaj(utworzKsiazke(1));
    kolekcja.dodaj(utworzFilm(2));

    kolekcja.usun(1);

    const auto pozycje = kolekcja.pobierzWszystkie();

    ASSERT_EQ(pozycje.size(), 1);
    EXPECT_EQ(pozycje[0]->getId(), 2);
}

TEST_F(KolekcjaTest, WyszukiwanieWersjaNieconstPozwalaModyfikowacPozycje) {
    kolekcja.dodaj(utworzKsiazke(1));

    Pozycja* pozycja = kolekcja.znajdz(1);

    ASSERT_NE(pozycja, nullptr);

    pozycja->wypozycz();

    EXPECT_TRUE(pozycja->isWypozyczona());
}

TEST_F(KolekcjaTest, WyszukiwanieWersjaConstUdostepniaOdczyt) {
    kolekcja.dodaj(utworzKsiazke(1));

    const Kolekcja& stalaKolekcja = kolekcja;
    const Pozycja* pozycja = stalaKolekcja.znajdz(1);

    ASSERT_NE(pozycja, nullptr);
    EXPECT_EQ(pozycja->getId(), 1);
    EXPECT_FALSE(pozycja->isWypozyczona());
}

TEST_F(KolekcjaTest, WypozyczaIZwracaPozycjePrzezKolekcje) {
    kolekcja.dodaj(utworzKsiazke(1));

    Pozycja* pozycja = kolekcja.znajdz(1);

    ASSERT_NE(pozycja, nullptr);
    EXPECT_FALSE(pozycja->isWypozyczona());

    pozycja->wypozycz();
    EXPECT_TRUE(kolekcja.znajdz(1)->isWypozyczona());

    pozycja->zwroc();
    EXPECT_FALSE(kolekcja.znajdz(1)->isWypozyczona());
}

TEST_F(KolekcjaTest, UsunieciePozycjiNieZmieniaPozostalych) {
    kolekcja.dodaj(utworzKsiazke(1));
    kolekcja.dodaj(utworzFilm(2));

    kolekcja.znajdz(2)->wypozycz();
    kolekcja.usun(1);

    const Pozycja* pozostala = kolekcja.znajdz(2);

    ASSERT_NE(pozostala, nullptr);
    EXPECT_TRUE(pozostala->isWypozyczona());
}
