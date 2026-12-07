
// Wygenerowano przez GPT-6, 2026-12-07
#include <gtest/gtest.h>

#include "Kolekcja.hpp"
#include "Ksiazka.hpp"

#include <memory>
#include <stdexcept>

class KolekcjaTest : public ::testing::Test {
protected:
    Kolekcja kolekcja;

    std::unique_ptr<Pozycja> utworzKsiazke(int id) {
        return std::make_unique<Ksiazka>(
            id,
            "Testowa ksiazka",
            2020,
            "Jan Kowalski",
            "978-83-000000-0-0",
            250
        );
    }
};

TEST_F(KolekcjaTest, PoczatkowoJestPusta) {
    EXPECT_EQ(kolekcja.rozmiar(), 0);
}

TEST_F(KolekcjaTest, DodajePozycje) {
    kolekcja.dodaj(utworzKsiazke(1));

    EXPECT_EQ(kolekcja.rozmiar(), 1);
    EXPECT_NE(kolekcja.znajdz(1), nullptr);
}

TEST_F(KolekcjaTest, WyszukujePozycjePoId) {
    kolekcja.dodaj(utworzKsiazke(1));

    const Pozycja* pozycja = kolekcja.znajdz(1);

    ASSERT_NE(pozycja, nullptr);
    EXPECT_EQ(pozycja->getId(), 1);
}

TEST_F(KolekcjaTest, NieZnajdujeNieistniejacegoId) {
    EXPECT_EQ(kolekcja.znajdz(999), nullptr);
}

TEST_F(KolekcjaTest, UsuwaPozycje) {
    kolekcja.dodaj(utworzKsiazke(1));

    kolekcja.usun(1);

    EXPECT_EQ(kolekcja.rozmiar(), 0);
    EXPECT_EQ(kolekcja.znajdz(1), nullptr);
}

TEST_F(KolekcjaTest, NieDodajeDuplikatuId) {
    kolekcja.dodaj(utworzKsiazke(1));

    EXPECT_THROW(
        kolekcja.dodaj(utworzKsiazke(1)),
        std::invalid_argument
    );

    EXPECT_EQ(kolekcja.rozmiar(), 1);
}

TEST_F(KolekcjaTest, NieDodajePustegoWskaznika) {
    EXPECT_THROW(
        kolekcja.dodaj(nullptr),
        std::invalid_argument
    );

    EXPECT_EQ(kolekcja.rozmiar(), 0);
}

TEST_F(KolekcjaTest, PobieraWszystkiePozycje) {
    kolekcja.dodaj(utworzKsiazke(1));
    kolekcja.dodaj(utworzKsiazke(2));

    const auto pozycje = kolekcja.pobierzWszystkie();

    ASSERT_EQ(pozycje.size(), 2);
    ASSERT_NE(pozycje[0], nullptr);
    ASSERT_NE(pozycje[1], nullptr);

    EXPECT_EQ(pozycje[0]->getId(), 1);
    EXPECT_EQ(pozycje[1]->getId(), 2);
}
