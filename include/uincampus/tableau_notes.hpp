#pragma once

#include <cstddef>
#include <utility>

class TableauNotes {
public:
    explicit TableauNotes(std::size_t taille)
        : taille_{taille},
          donnees_{taille ? new double[taille]{} : nullptr}
    {
    }

    // Constructeur de copie
    TableauNotes(const TableauNotes& autre)
        : TableauNotes{autre.taille_}
    {
        for (std::size_t i = 0; i < taille_; ++i) {
            donnees_[i] = autre.donnees_[i];
        }
    }

    // Constructeur de déplacement
    TableauNotes(TableauNotes&& autre) noexcept
        : taille_{std::exchange(autre.taille_, 0)},
          donnees_{std::exchange(autre.donnees_, nullptr)}
    {
    }

    // Destructeur
    ~TableauNotes()
    {
        delete[] donnees_;
    }

    // Opérateur unique par valeur
    TableauNotes& operator=(TableauNotes autre)
    {
        swap(*this, autre);
        return *this;
    }

    // Fonction swap amie
    friend void swap(TableauNotes& a, TableauNotes& b) noexcept
    {
        using std::swap;
        swap(a.taille_, b.taille_);
        swap(a.donnees_, b.donnees_);
    }

    double& operator[](std::size_t indice)
    {
        return donnees_[indice];
    }

    const double& operator[](std::size_t indice) const
    {
        return donnees_[indice];
    }

    [[nodiscard]] std::size_t taille() const
    {
        return taille_;
    }

private:
    std::size_t taille_{};
    double* donnees_{};
};
