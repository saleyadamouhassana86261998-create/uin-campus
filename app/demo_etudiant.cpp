#include "uincampus/etudiant.hpp"
#include <print>

int main() {
    const uin::UE programmation{"INF101", "Programmation C++", 6};
    const uin::UE mathematiques{"MAT101", "Mathematiques", 5};
    const uin::UE reseaux{"RES101", "Reseaux", 4};

    uin::Etudiant etudiant{{.matricule = "UIN-2026-001", .nom = "Saley", .prenom = "Hassana"},
                           {
                               {.ue = programmation, .note = uin::Note{15}},
                               {.ue = mathematiques, .note = uin::Note{12}},
                               {.ue = reseaux, .note = uin::Note{8}},
                           }};

    std::println("ETUDIANT : {}", etudiant.nomComplet());
    std::println("Matricule : {}", etudiant.matricule());

    std::println("\nRESULTATS :");
    for (const auto &resultat : etudiant.resultats()) {
        std::println("{} - {} : {}/20", resultat.ue.code(), resultat.ue.intitule(),
                     resultat.note.valeur());
    }

    std::println("\nMoyenne : {:.2f}/20", etudiant.moyenne());
    std::println("Credits obtenus : {}", etudiant.creditsObtenus());
    std::println("Credits inscrits : {}", etudiant.creditsInscrits());
    std::println("Mention : {}", uin::libelle(etudiant.mention()));
}
