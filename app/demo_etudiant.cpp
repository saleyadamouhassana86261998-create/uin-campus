#include "uincampus/etudiant.hpp"
#include "uincampus/semestre.hpp"

#include <print>

int main() {
    using namespace uin;

    Semestre semestre{"Semestre 1"};

    auto programmation = semestre.ajouterUE(UE{"INF201", "Programmation C++", 6, 2.0});

    auto reseaux = semestre.ajouterUE(UE{"RES202", "Reseaux", 5, 1.0});

    Etudiant etudiant{
        Identite{.matricule = Matricule{"UIN-2026-001"}, .nom = "Garba", .prenom = "Ibrahim"}};

    etudiant.enregistrerResultat(programmation, Note{16.0});
    etudiant.enregistrerResultat(reseaux, Note{14.0});

    std::println("Matricule : {}", etudiant.matricule());
    std::println("Moyenne : {:.2f}/20", etudiant.moyenne());
    std::println("Credits obtenus : {}", etudiant.creditsObtenus());
    std::println("Credits inscrits : {}", etudiant.creditsInscrits());
    std::println("Mention : {}", etudiant.mention());

    const ResultatUE &meilleur = etudiant.meilleurResultat();
    std::println("Meilleure UE : {}", meilleur.ue->code());
    std::println("Meilleure note : {:.2f}/20", meilleur.note);

    std::println("Total des credits du semestre : {}", semestre.totalCredits());

    return 0;
}
