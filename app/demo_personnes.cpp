#include "uincampus/uincampus.hpp"
#include <print>
#include <string_view>

void afficherSignataire(std::string_view role, const uin::Personne &personne) {
    std::println("{} : {}", role, personne.nomComplet());
}

int main() {
    uin::Etudiant etudiant{
    uin::Identite{
        .matricule = uin::Matricule{"UIN-2026-042"},
        .nom = "Garba",
        .prenom = "Ibrahim"
    }
};

    uin::Enseignant enseignant{
        {.nom = "Garba", .prenom = "Ibrahim"}, uin::Grade::MaitreAssistant, "Informatique"};

    uin::Administratif administratif{
        {.nom = "Souley", .prenom = "Aicha"}, "Scolarité", "Agent de scolarité"};

    std::println("Étudiant : {}", etudiant.nomComplet());
    std::println("Enseignant : {} ({})", enseignant.nomComplet(), enseignant.grade());

    afficherSignataire("Visa du responsable", enseignant);
    afficherSignataire("Établi par", administratif);
}
