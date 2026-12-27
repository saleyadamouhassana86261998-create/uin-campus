#pragma once

#include <string>
#include <string_view>

namespace uin {

class Matricule {
public:
    static constexpr std::string_view prefixe = "UIN";
    static constexpr int numeroMax = 999;

    class Generateur;

    explicit Matricule(std::string texte);

    [[nodiscard]] static bool estValide(std::string_view texte);

    [[nodiscard]] const std::string& texte() const {
        return texte_;
    }

    [[nodiscard]] int annee() const {
        return annee_;
    }

    [[nodiscard]] int numero() const {
        return numero_;
    }

private:
    std::string texte_;
    int annee_;
    int numero_;
};

class Matricule::Generateur {
public:
    explicit Generateur(int annee, int dernierNumero = 0);

    [[nodiscard]] Matricule suivant();

private:
    int annee_;
    int dernierNumero_;
};

} // namespace uin
