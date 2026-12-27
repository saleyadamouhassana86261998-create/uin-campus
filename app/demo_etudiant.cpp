#include "uincampus/etudiant.hpp"

#include <print>

int main() {
    using namespace uin;

    UE programmation{"INF201", "Programmation C++", 6, 2.0};
    UE reseaux{"RES202", "Reseaux", 5, 1.0};

    Etudiant etudiant{
        Identite{
            .matricule = Matricule{"UIN-2026-001"},
            .nom = "Garba",
            .prenom = "Ibrahim"
        },
        {
            {programmation, Note{16.0}},
            {reseaux, Note{14.0}}
        }
    };

    std::println("Matricule : {}", etudiant.matricule());
    std::println("Moyenne : {:.2f}/20", etudiant.moyenne());
    std::println("Credits obtenus : {}", etudiant.creditsObtenus());
    std::println("Credits inscrits : {}", etudiant.creditsInscrits());

    return 0;
}
