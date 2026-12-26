#include "uincampus/promotion.hpp"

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

std::vector<const Etudiant*> Promotion::classement() const {
    std::vector<const Etudiant*> resultat;

    for (const Etudiant& etudiant : etudiants_) {
        if (etudiant.aDesResultats()) {
            resultat.push_back(&etudiant);
        }
    }

    std::ranges::stable_sort(
        resultat,
        [](const Etudiant* a, const Etudiant* b) {
            return a->moyenne() > b->moyenne();
        }
    );

    return resultat;
}

} // namespace uin

