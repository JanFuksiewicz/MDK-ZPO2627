
# ============================================================
# Wygenerowano przy pomocy: ChatGPT (OpenAI), model GPT-6
# Data: 2026-11-19
# Godzina: 17:13 (CET)
# ============================================================

cmake_minimum_required(VERSION 3.20)

project(MenedzerKolekcji
    VERSION 0.1.0
    LANGUAGES CXX
)

# Ustawienia standardu C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ============================================================
# Biblioteka zawierajaca klasy projektu
# ============================================================

add_library(kolekcja_lib
    src/Pozycja.cpp
    src/Ksiazka.cpp
    src/Film.cpp
    src/Gra.cpp
    src/Album.cpp
    src/Kolekcja.cpp
)

target_include_directories(kolekcja_lib
    PUBLIC include
)

# ============================================================
# Glowny program
# ============================================================

add_executable(MenedzerKolekcji
    src/main.cpp
)

target_link_libraries(MenedzerKolekcji
    PRIVATE kolekcja_lib
)


# Wygenerowano przez GPT-6, 2026-12-07 - dodanie testow jednostkowych przy uzyciu Google Test

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(kolekcja_tests
    tests/KolekcjaTest.cpp
    tests/PozycjeTest.cpp
)

target_link_libraries(kolekcja_tests
    PRIVATE
        kolekcja_lib
        GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(kolekcja_tests)
