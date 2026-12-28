#include "uincampus/uincampus.hpp"
#include "uincampus/erreurs.hpp"

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <memory>
#include <print>

int main() {
    using namespace uin;

    try {
        std::println("====================================");
        std::println("       GESTION DU SEMESTRE UIN");
        std::println("====================================");

        Semestre semestre{"Semestre 1"};

        auto modeCC = std::make_shared<const ControleContinuExamen>(0.40);
        auto modeDevoirs = std::make_shared<const MoyenneDevoirs>(3);

        auto programmation =
            semestre.ajouterUE(UE{"INF201", "Programmation C++", 6, 2.0});

        auto reseaux =
            semestre.ajouterUE(UE{"RES202", "Reseaux informatiques", 5, 1.5, modeCC});

        auto mathematiques =
            semestre.ajouterUE(UE{"MAT203", "Mathematiques", 4, 1.0, modeDevoirs});

        std::string nom = lireTexte("Nom de l'etudiant : ");
        std::string prenom = lireTexte("Prenom de l'etudiant : ");

        Etudiant etudiant{Identite{Matricule{"UIN-2026-001"}, nom, prenom}};

        for (const auto &ue : semestre.ues()) {
            Note note = saisirNoteFinale(*ue);
            etudiant.enregistrerResultat(ue, note);
        }

        std::println("\n========== RELEVE DE NOTES ==========");
        std::println("Etudiant : {} {}", prenom, nom);
        std::println("Matricule : {}", etudiant.matricule());
        std::println("Semestre : {}", semestre.libelle());

        std::println("\n{:<10} {:<28} {:>10}", "Code", "UE", "Note");
        std::println("-----------------------------------------------");

        for (const auto &resultat : etudiant.resultats()) {
            std::println("{:<10} {:<28} {:>8.2f}/20",
                         resultat.ue->code(),
                         resultat.ue->intitule(),
                         resultat.note.valeur());
        }

        std::println("-----------------------------------------------");
        std::println("Moyenne generale : {:.2f}/20", etudiant.moyenne());
        std::println("Credits obtenus : {}", etudiant.creditsObtenus());
        std::println("Credits inscrits : {}", etudiant.creditsInscrits());
        std::println("Mention : {}", etudiant.mention());
        std::println("Total credits du semestre : {}", semestre.totalCredits());

        std::println("\n====================================");

        return EXIT_SUCCESS;
    }
    catch (const SaisieInterrompue &e) {
        std::cerr << "\n" << e.what() << '\n';
        return 2;
    }
    catch (const ErreurUIN &e) {
        std::cerr << "\nErreur métier : " << e.what() << '\n';
        return EXIT_FAILURE;
    }
    catch (const std::exception &e) {
        std::cerr << "\nErreur : " << e.what() << '\n';
        return EXIT_FAILURE;
    }
}
