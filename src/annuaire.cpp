#include "uincampus/annuaire.hpp"

#include <print>

namespace uin {

Annuaire::Annuaire(std::initializer_list<const Personne *> personnes) : personnes_(personnes) {}

void Annuaire::afficher() const {
    std::println("=== Annuaire UIN ===");

    for (const Personne *personne : personnes_) {
        std::println("{} : {}", personne->statut(), personne->nomComplet());
    }
}

} // namespace uin
