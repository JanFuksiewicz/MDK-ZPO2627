
 // Wygenerowano przez GPT-6, 2026-12-07
#include <gtest/gtest.h>

#include "Pozycja.hpp"
#include "Ksiazka.hpp"
#include "Film.hpp"
#include "Gra.hpp"
#include "Album.hpp"

#include <memory>
#include <stdexcept>
#include <string>

// Klasa pomocnicza do testowania abstrakcyjnej klasy Pozycja
class TestowaPozycja : public Pozycja {
public:
    TestowaPozycja(int id, const std::string& tytul, int rok)
        : Pozycja(id, tytul, rok) {}

    std::string opis() const override {
        return getTitle();
    }

    std::string getTyp() const override {
        return "Test";
    }
};

// ==================== POZYCJA ====================

TEST(PozycjaTest, PoprawnieInicjalizujeDane) {
    TestowaPozycja p(1, "Test", 2020);

    EXPECT_EQ(p.getId(), 1);
    EXPECT_EQ(p.getTitle(), "Test");
    EXPECT_EQ(p.getRelease(), 2020);
    EXPECT_FALSE(p.isWypozyczona());
}

TEST(PozycjaTest, OdrzucaNiepoprawneId) {
    EXPECT_THROW(
        TestowaPozycja(0, "Test", 2020),
        std::invalid_argument
    );

    EXPECT_THROW(
        TestowaPozycja(-1, "Test", 2020),
        std::invalid_argument
    );
}

TEST(PozycjaTest, OdrzucaPustyTytul) {
    EXPECT_THROW(
        TestowaPozycja(1, "", 2020),
        std::invalid_argument
    );
}

TEST(PozycjaTest, OdrzucaNiepoprawnyRok) {
    EXPECT_THROW(
        TestowaPozycja(1, "Test", 0),
        std::invalid_argument
    );
}

TEST(PozycjaTest, PoprawnieWypozyczaPozycje) {
    TestowaPozycja p(1, "Test", 2020);

    p.wypozycz();

    EXPECT_TRUE(p.isWypozyczona());
}

TEST(PozycjaTest, NiePozwalaPonownieWypozyczyc) {
    TestowaPozycja p(1, "Test", 2020);

    p.wypozycz();

    EXPECT_THROW(
        p.wypozycz(),
        std::invalid_argument
    );
}

TEST(PozycjaTest, PoprawnieZwracaPozycje) {
    TestowaPozycja p(1, "Test", 2020);

    p.wypozycz();
    p.zwroc();

    EXPECT_FALSE(p.isWypozyczona());
}

TEST(PozycjaTest, NiePozwalaZwrocicNiewypozyczonejPozycji) {
    TestowaPozycja p(1, "Test", 2020);

    EXPECT_THROW(
        p.zwroc(),
        std::invalid_argument
    );
}

// ==================== KSIAZKA ====================

TEST(KsiazkaTest, PoprawnieInicjalizujeDane) {
    Ksiazka k(
        1, "Wiedzmin", 1993,
        "Andrzej Sapkowski",
        "978-83-000000-0-0",
        320
    );

    EXPECT_EQ(k.getId(), 1);
    EXPECT_EQ(k.getTitle(), "Wiedzmin");
    EXPECT_EQ(k.getRelease(), 1993);
    EXPECT_EQ(k.getAutor(), "Andrzej Sapkowski");
    EXPECT_EQ(k.getISBN(), "978-83-000000-0-0");
    EXPECT_EQ(k.getLiczbaStron(), 320);
    EXPECT_EQ(k.getTyp(), "Książka");
}

TEST(KsiazkaTest, PoprawnieGenerujeOpis) {
    Ksiazka k(
        1, "Wiedzmin", 1993,
        "Andrzej Sapkowski",
        "978-83-000000-0-0",
        320
    );

    EXPECT_EQ(k.opis(), "Wiedzmin (1993)");
}

// ==================== FILM ====================

TEST(FilmTest, PoprawnieInicjalizujeDane) {
    Film f(
        1, "Matrix", 1999,
        "Lana Wachowski",
        "Sci-Fi",
        "Blu-ray"
    );

    EXPECT_EQ(f.getId(), 1);
    EXPECT_EQ(f.getTitle(), "Matrix");
    EXPECT_EQ(f.getRelease(), 1999);
    EXPECT_EQ(f.getRezyser(), "Lana Wachowski");
    EXPECT_EQ(f.getGenre(), "Sci-Fi");
    EXPECT_EQ(f.getFormat(), "Blu-ray");
    EXPECT_EQ(f.getTyp(), "Film");
}

TEST(FilmTest, AkceptujePoprawneFormaty) {
    const std::string formaty[] = {
        "VCD", "DVD", "Blu-ray",
        "Digital", "VHS", "Betamax"
    };

    for (const auto& format : formaty) {
        EXPECT_NO_THROW(
            Film(1, "Film", 2020, "Rezyser", "Drama", format)
        );
    }
}

TEST(FilmTest, OdrzucaNiepoprawnyFormat) {
    EXPECT_THROW(
        Film(1, "Film", 2020, "Rezyser", "Drama", "MP4"),
        std::invalid_argument
    );
}

TEST(FilmTest, PoprawnieGenerujeOpis) {
    Film f(1, "Matrix", 1999, "Rezyser", "Sci-Fi", "DVD");

    EXPECT_EQ(f.opis(), "Matrix (1999)");
}

// ==================== GRA ====================

TEST(GraTest, PoprawnieInicjalizujeDane) {
    Gra g(
        1, "Wiedzmin 3", 2015,
        "PC", "CD Projekt",
        "RPG", true, 18,
        "CD Projekt RED", "PAL"
    );

    EXPECT_EQ(g.getId(), 1);
    EXPECT_EQ(g.getTitle(), "Wiedzmin 3");
    EXPECT_EQ(g.getRelease(), 2015);
    EXPECT_EQ(g.getPlatforma(), "PC");
    EXPECT_EQ(g.getWydawca(), "CD Projekt");
    EXPECT_EQ(g.getGenre(), "RPG");
    EXPECT_EQ(g.getProducent(), "CD Projekt RED");
    EXPECT_EQ(g.getRegion(), "PAL");
    EXPECT_TRUE(g.getMP());
    EXPECT_EQ(g.getAgeRating(), 18);
    EXPECT_EQ(g.getTyp(), "Gra");
}

TEST(GraTest, PoprawnieObslugujeTrybMultiplayer) {
    Gra g1(
        1, "Gra 1", 2020, "PC", "Wydawca",
        "RPG", true, 18, "Producent", "PAL"
    );

    Gra g2(
        2, "Gra 2", 2020, "PC", "Wydawca",
        "RPG", false, 12, "Producent", "PAL"
    );

    EXPECT_TRUE(g1.getMP());
    EXPECT_FALSE(g2.getMP());
}

TEST(GraTest, AkceptujePoprawneRegiony) {
    const std::string regiony[] = {
        "NTSC-J", "NTSC-U", "PAL"
    };

    for (const auto& region : regiony) {
        EXPECT_NO_THROW(
            Gra(
                1, "Gra", 2020, "PC", "Wydawca",
                "RPG", false, 12, "Producent", region
            )
        );
    }
}

TEST(GraTest, OdrzucaNiepoprawnyRegion) {
    EXPECT_THROW(
        Gra(
            1, "Gra", 2020, "PC", "Wydawca",
            "RPG", false, 12, "Producent", "SECAM"
        ),
        std::invalid_argument
    );
}

TEST(GraTest, PoprawnieGenerujeOpis) {
    Gra g(
        1, "Wiedzmin 3", 2015, "PC", "CD Projekt",
        "RPG", true, 18, "CD Projekt RED", "PAL"
    );

    EXPECT_EQ(g.opis(), "Wiedzmin 3 (2015)");
}

// ==================== ALBUM ====================

TEST(AlbumTest, PoprawnieInicjalizujeDane) {
    Album a(
        1, "Thriller", 1982,
        "CD", "Michael Jackson",
        "Pop", "Epic Records"
    );

    EXPECT_EQ(a.getId(), 1);
    EXPECT_EQ(a.getTitle(), "Thriller");
    EXPECT_EQ(a.getRelease(), 1982);
    EXPECT_EQ(a.getFormat(), "CD");
    EXPECT_EQ(a.getAutor(), "Michael Jackson");
    EXPECT_EQ(a.getGatunek(), "Pop");
    EXPECT_EQ(a.getWydawca(), "Epic Records");
    EXPECT_EQ(a.getTyp(), "Album");
}

TEST(AlbumTest, AkceptujePoprawneFormaty) {
    const std::string formaty[] = {
        "LP", "CD", "Kaseta", "8-Track", "Digital"
    };

    for (const auto& format : formaty) {
        EXPECT_NO_THROW(
            Album(
                1, "Album", 2020, format,
                "Autor", "Pop", "Wydawca"
            )
        );
    }
}

TEST(AlbumTest, OdrzucaNiepoprawnyFormat) {
    EXPECT_THROW(
        Album(
            1, "Album", 2020, "MP3",
            "Autor", "Pop", "Wydawca"
        ),
        std::invalid_argument
    );
}

TEST(AlbumTest, PoprawnieGenerujeOpis) {
    Album a(
        1, "Thriller", 1982,
        "CD", "Michael Jackson", "Pop", "Epic Records"
    );

    EXPECT_EQ(a.opis(), "Thriller (1982)");
}

// ==================== POLIMORFIZM ====================

TEST(PolimorfizmTest, PoprawnieObslugujeRozneTypyPozycji) {
    std::vector<std::unique_ptr<Pozycja>> pozycje;

    pozycje.push_back(
        std::make_unique<Ksiazka>(
            1, "Wiedzmin", 1993, "Sapkowski", "ISBN", 320
        )
    );

    pozycje.push_back(
        std::make_unique<Film>(
            2, "Matrix", 1999, "Wachowski", "Sci-Fi", "DVD"
        )
    );

    pozycje.push_back(
        std::make_unique<Gra>(
            3, "Wiedzmin 3", 2015, "PC", "CD Projekt",
            "RPG", true, 18, "CD Projekt RED", "PAL"
        )
    );

    pozycje.push_back(
        std::make_unique<Album>(
            4, "Thriller", 1982, "CD",
            "Michael Jackson", "Pop", "Epic Records"
        )
    );

    ASSERT_EQ(pozycje.size(), 4);

    EXPECT_EQ(pozycje[0]->getTyp(), "Książka");
    EXPECT_EQ(pozycje[1]->getTyp(), "Film");
    EXPECT_EQ(pozycje[2]->getTyp(), "Gra");
    EXPECT_EQ(pozycje[3]->getTyp(), "Album");

    EXPECT_EQ(pozycje[0]->opis(), "Wiedzmin (1993)");
    EXPECT_EQ(pozycje[1]->opis(), "Matrix (1999)");
    EXPECT_EQ(pozycje[2]->opis(), "Wiedzmin 3 (2015)");
    EXPECT_EQ(pozycje[3]->opis(), "Thriller (1982)");
}
