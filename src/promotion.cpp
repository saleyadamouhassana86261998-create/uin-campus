#include "uincampus/promotion.hpp"
#include "uincampus/calculs.hpp"

#include <algorithm>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace uin {

static_assert(std::is_nothrow_move_constructible_v<Note>);
static_assert(std::is_nothrow_move_constructible_v<UE>);
static_assert(std::is_nothrow_move_constructible_v<Etudiant>);

Promotion::Promotion(std::string nom)
    : nom_{std::move(nom)} {

    if (nom_.empty()) {
        throw std::invalid_argument("Le nom de la promotion est vide");
    }
}

void Promotion::inscrire(Etudiant etudiant) {
    if (estInscrit(etudiant.matricule())) {
        throw std::invalid_argument("Cet étudiant est déjà inscrit");
    }

    if (etudiants_.size() >= effectifMax) {
        throw std::length_error("La promotion est pleine");
    }

    etudiants_.push_back(std::move(etudiant));
}

bool Promotion::estInscrit(std::string_view matricule) const {
    return chercher(matricule) != nullptr;
}

const Etudiant* Promotion::chercher(std::string_view matricule) const {
    for (const Etudiant& etudiant : etudiants_) {
        if (etudiant.matricule() == matricule) {
            return &etudiant;
        }
    }

    return nullptr;
}

bool Promotion::retirer(std::string_view matricule) {
    auto position = std::ranges::find_if(
        etudiants_,
        [matricule](const Etudiant& etudiant) {
            return etudiant.matricule() == matricule;
        }
    );

    if (position == etudiants_.end()) {
        return false;
    }

    etudiants_.erase(position);
    return true;
}

std::vector<Promotion::LigneClassement> Promotion::classement() const {
    std::vector<const Etudiant*> resultat;

    for (const Etudiant& etudiant : etudiants_) {
        if (etudiant.aDesResultats()) {
            resultat.push_back(&etudiant);
        }
    }

    std::ranges::stable_sort(
        resultat,
        [](const Etudiant* a, const Etudiant* b) {
            return arrondir(a->moyenne(), 2)
                   > arrondir(b->moyenne(), 2);
        }
    );

    std::vector<LigneClassement> lignes;
    lignes.reserve(resultat.size());

    int rang = 0;
    double moyennePrecedente = -1.0;

    for (std::size_t i = 0; i < resultat.size(); ++i) {
        double moyenneActuelle = arrondir(resultat[i]->moyenne(), 2);

        if (i == 0 || moyenneActuelle != moyennePrecedente) {
            rang = static_cast<int>(i) + 1;
        }

        lignes.push_back({
            .rang = rang,
            .etudiant = resultat[i]
        });

        moyennePrecedente = moyenneActuelle;
    }

    return lignes;
}

} // namespace uin
