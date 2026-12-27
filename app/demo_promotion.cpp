#include "uincampus/promotion.hpp"

#include <print>

using namespace uin;

int main() {
    std::println("=== GESTION DE LA PROMOTION ===");

    Promotion promotion{"L2 Reseaux et Telecommunications"};

    // Création des étudiants
    Etudiant etudiant1{
        Identite{
            Matricule{"UIN-2026-001"},
            "Garba",
            "Ibrahim"
        }
    };

    Etudiant etudiant2{
        Identite{
            Matricule{"UIN-2026-002"},
            "Souley",
            "Aicha"
        }
    };

    // Enregistrement des résultats
    etudiant1.enregistrerResultat(UE{"INF201", 5}, Note{15.0});
    etudiant2.enregistrerResultat(UE{"INF201", 5}, Note{13.5});

    // Inscription dans la promotion
    promotion.inscrire(etudiant1);
    promotion.inscrire(etudiant2);

    std::println("Promotion : {}", promotion.nom());

    // Recherche
    std::println("\n=== RECHERCHE ===");

    const Etudiant* trouve = promotion.chercher("UIN-2026-001");

    if (trouve != nullptr) {
        std::println("Etudiant trouve : {}", trouve->matricule());
    } else {
        std::println("Etudiant introuvable");
    }

    // Classement
    std::println("\n=== CLASSEMENT ===");

    for (const Promotion::LigneClassement& ligne : promotion.classement()) {
        std::println(
            "Rang {} : {} : moyenne = {:.2f}/20",
            ligne.rang,
            ligne.etudiant->matricule(),
            ligne.etudiant->moyenne()
        );
    }

    // Suppression
    std::println(
        "\nSuppression UIN-2026-002 : {}",
        promotion.retirer("UIN-2026-002")
    );

    std::println(
        "UIN-2026-002 inscrit : {}",
        promotion.estInscrit("UIN-2026-002")
    );

    return 0;
}
