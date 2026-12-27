#pragma once

#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <vector>

namespace uin {

class Matrice {
  public:
    Matrice(std::size_t lignes, std::size_t colonnes, double valeur = 0.0);

    Matrice(std::initializer_list<std::initializer_list<double>> valeurs);

    [[nodiscard]] std::size_t lignes() const {
        return lignes_;
    }

    [[nodiscard]] std::size_t colonnes() const {
        return colonnes_;
    }

    double &operator()(std::size_t i, std::size_t j) {
        assert(i < lignes_ && j < colonnes_);
        return donnees_[i * colonnes_ + j];
    }

    const double &operator()(std::size_t i, std::size_t j) const {
        assert(i < lignes_ && j < colonnes_);
        return donnees_[i * colonnes_ + j];
    }

    double &operator[](std::size_t i, std::size_t j) {
        return (*this)(i, j);
    }

    const double &operator[](std::size_t i, std::size_t j) const {
        return (*this)(i, j);
    }

    Matrice &operator+=(const Matrice &autre);
    Matrice &operator-=(const Matrice &autre);
    Matrice &operator*=(double scalaire);

    [[nodiscard]] Matrice transposee() const;

    friend Matrice operator+(Matrice gauche, const Matrice &droite);
    friend Matrice operator-(Matrice gauche, const Matrice &droite);
    friend Matrice operator*(const Matrice &matrice, double scalaire);
    friend Matrice operator*(double scalaire, const Matrice &matrice);
    friend Matrice operator*(const Matrice &gauche, const Matrice &droite);

    friend bool operator==(const Matrice &gauche, const Matrice &droite);

    friend std::ostream &operator<<(std::ostream &os, const Matrice &matrice);

  private:
    std::size_t lignes_;
    std::size_t colonnes_;
    std::vector<double> donnees_;

    void verifierDimensions(const Matrice &autre) const;
};

} // namespace uin
