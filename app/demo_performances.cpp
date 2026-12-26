#include "uincampus/tableau_notes.hpp"

#include <chrono>
#include <iostream>
#include <vector>
#include <cstddef>
#include <utility>

template<bool Deplacement, bool Noexcept>
class NotesTest {
public:
    explicit NotesTest(std::size_t n)
        : taille_{n}, donnees_{new double[n]{}}
    {
    }

    NotesTest(const NotesTest& autre)
        : NotesTest{autre.taille_}
    {
        for (std::size_t i = 0; i < taille_; ++i)
            donnees_[i] = autre.donnees_[i];
    }

    NotesTest(NotesTest&& autre) noexcept
        requires (Deplacement && Noexcept)
        : taille_{std::exchange(autre.taille_, 0)},
          donnees_{std::exchange(autre.donnees_, nullptr)}
    {
    }

    NotesTest(NotesTest&& autre) noexcept(false)
        requires (Deplacement && !Noexcept)
        : taille_{std::exchange(autre.taille_, 0)},
          donnees_{std::exchange(autre.donnees_, nullptr)}
    {
    }

    ~NotesTest()
    {
        delete[] donnees_;
    }

private:
    std::size_t taille_;
    double* donnees_;
};

template<typename T>
void mesurer(const char* nom)
{
    auto debut = std::chrono::steady_clock::now();

    std::vector<T> tableaux;

    for (int i = 0; i < 1000; ++i)
        tableaux.push_back(T{10000});

    auto fin = std::chrono::steady_clock::now();

    auto duree =
        std::chrono::duration<double, std::milli>(fin - debut);

    std::cout << nom << " : "
              << duree.count() << " ms\n";
}

int main()
{
    std::cout << "=== TP9 : Mesures de performances ===\n\n";

    mesurer<NotesTest<true, true>>(
        "1. Deplacement noexcept");

    mesurer<NotesTest<true, false>>(
        "2. Deplacement sans noexcept");

    mesurer<NotesTest<false, false>>(
        "3. Sans operations de deplacement");

    mesurer<std::vector<double>>(
        "4. std::vector<double>");
}
