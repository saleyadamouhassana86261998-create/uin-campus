#include "uincampus/annuaire.hpp"
#include "uincampus/etudiant.hpp"

int main() {
    using namespace uin;

    Etudiant etudiant{
        Identite{
            .matricule = Matricule{"UIN-2026-042"},
            .nom = "Garba",
            .prenom = "Ibrahim"
        }
    };

    Annuaire annuaire{
        &etudiant
    };

    annuaire.afficher();

    return 0;
}
