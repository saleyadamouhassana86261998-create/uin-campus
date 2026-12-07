#include "uincampus/administratif.hpp"
#include "uincampus/annuaire.hpp"
#include "uincampus/enseignant.hpp"
#include "uincampus/etudiant.hpp"

int main() {
    uin::Etudiant etudiant{{.matricule = "UIN-2026-042", .nom = "Garba", .prenom = "Ibrahim"}};

    uin::Enseignant enseignant{
        {.nom = "Garba", .prenom = "Ibrahim"}, uin::Grade::MaitreAssistant, "Informatique"};

    uin::Administratif administratif{
        {.nom = "Souley", .prenom = "Aicha"}, "Scolarité", "Agent de scolarité"};

    const uin::Annuaire annuaire{&etudiant, &enseignant, &administratif};

    annuaire.afficher();

    return 0;
}
