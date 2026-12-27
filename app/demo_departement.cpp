#include "uincampus/departement.hpp"

#include <memory>
#include <print>

using namespace uin;

int main() {
    auto departement = Departement::creer("Mathématiques-Informatique");

    auto garba = departement->recruter(
        {"Garba", "Ibrahim"},
        Grade::MaitreAssistant,
        "Informatique");

    auto issa = departement->recruter(
        {"Issa", "Moussa"},
        Grade::Professeur,
        "Mathématiques");

    // Un deuxième propriétaire partage Garba.
    auto partageGarba = garba;

    std::println("{} est partagé par {} shared_ptr",
                 garba->nomComplet(), garba.use_count());

    departement->ouvrirFiliere("Informatique", garba);
    departement->ouvrirFiliere("Mathématiques", issa);

    departement->afficher();

    std::println("{} quitte le département :", garba->nomComplet());

    departement->seSeparerDe("Garba");

    // Les filières utilisent weak_ptr : le responsable reste vivant
    // tant que garba et partageGarba existent.
    departement->afficher();

    partageGarba.reset();
    garba.reset();

    std::println("\nAprès la disparition du dernier propriétaire :");
    departement->afficher();

    issa.reset();
    departement->seSeparerDe("Issa");

    return 0;
}
