#include "uincampus/matricule.hpp"
#include "uincampus/erreurs.hpp"
#include <format>
#include <stdexcept>
#include <utility>

namespace uin {

bool Matricule::estValide(std::string_view texte) {
    if (texte.size() != 12) {
        return false;
    }

    if (texte.substr(0, 4) != "UIN-") {
        return false;
    }

    if (texte[8] != '-') {
        return false;
    }

    for (int i = 4; i < 8; ++i) {
        if (texte[i] < '0' || texte[i] > '9') {
            return false;
        }
    }

    for (int i = 9; i < 12; ++i) {
        if (texte[i] < '0' || texte[i] > '9') {
            return false;
        }
    }

    int annee = std::stoi(std::string{texte.substr(4, 4)});
    int numero = std::stoi(std::string{texte.substr(9, 3)});

    return annee >= 1000 && annee <= 9999 && numero >= 1 && numero <= numeroMax;
}

Matricule::Matricule(std::string texte) : texte_{std::move(texte)}, annee_{0}, numero_{0} {

    if (!estValide(texte_)) {
        throw std::invalid_argument("Format de matricule invalide");
    }

    annee_ = std::stoi(texte_.substr(4, 4));
    numero_ = std::stoi(texte_.substr(9, 3));
}

Matricule::Generateur::Generateur(int annee, int dernierNumero)
    : annee_{annee}, dernierNumero_{dernierNumero} {

    if (annee < 1000 || annee > 9999) {
        throw std::invalid_argument("Année invalide");
    }

    if (dernierNumero < 0 || dernierNumero > Matricule::numeroMax) {
        throw std::invalid_argument("Dernier numéro invalide");
    }
}

Matricule Matricule::Generateur::suivant() {
    if (dernierNumero_ >= Matricule::numeroMax) {
        throw CapaciteAtteinte("Plus aucun matricule disponible");
    }

    Matricule nouveau{
        std::format("{}-{:04}-{:03}",
                    Matricule::prefixe,
                    annee_,
                    dernierNumero_ + 1)
    };

    ++dernierNumero_;

    return nouveau;
}

} // namespace uin

namespace uin {

std::ostream &operator<<(std::ostream &os, const Matricule &matricule) {
    return os << matricule.texte();
}

} // namespace uin
