#include "uincampus/uincampus.hpp"

#include <print>
#include <string>

int main() {
    using namespace uin;

    Promotion promotion{"Informatique 2026"};

    UE programmation{"INF201", "Programmation C++", 6, 2.0};
    UE reseaux{"RES202", "Reseaux", 5, 1.0};

    Etudiant etudiant1{
    Identite{
        .matricule = "ETU001",
        .nom = "Garba",
        .prenom = "Ibrahim"
    }
};

    Etudiant etudiant2{
    Identite{
        .matricule = "ETU002",
        .nom = "Souley",
        .prenom = "Aicha"
    }
};

    etudiant1.enregistrerResultat(programmation, Note{16.0});
    etudiant1.enregistrerResultat(reseaux, Note{14.0});

    etudiant2.enregistrerResultat(programmation, Note{12.0});
    etudiant2.enregistrerResultat(reseaux, Note{15.0});

    promotion.inscrire(std::move(etudiant1));
    promotion.inscrire(std::move(etudiant2));

    std::println("Promotion : {}", promotion.nom());

    std::println(
        "ETU001 inscrit : {}",
        promotion.estInscrit("ETU001")
    );

    const Etudiant* trouve = promotion.chercher("ETU001");

    if (trouve != nullptr) {
        std::println("Etudiant trouve : {}", trouve->matricule());
    }

    std::println("\n=== CLASSEMENT ===");

    for (const Etudiant* etudiant : promotion.classement()) {
        std::println(
            "{} : moyenne = {:.2f}/20",
            etudiant->matricule(),
            etudiant->moyenne()
        );
    }

    std::println(
        "\nSuppression ETU002 : {}",
        promotion.retirer("ETU002")
    );

    std::println(
        "ETU002 inscrit : {}",
        promotion.estInscrit("ETU002")
    );

    return 0;
}
