#include "uincampus/promotion.hpp"
#include "uincampus/semestre.hpp"

#include <print>
#include <stdexcept>
#include <utility>

using namespace uin;

int main() {
    std::println("=== GESTION DE LA PROMOTION ===");

    Promotion promotion{"L2 Reseaux et Telecommunications"};

    Semestre semestre{"Semestre 1"};
    auto ueProgrammation = semestre.ajouterUE(UE{"INF201", "Programmation C++", 5});

    Etudiant etudiant1{Identite{Matricule{"UIN-2026-001"}, "Garba", "Ibrahim"}};

    Etudiant etudiant2{Identite{Matricule{"UIN-2026-002"}, "Souley", "Aicha"}};
    Etudiant etudiant3{Identite{Matricule{"UIN-2026-003"}, "Moussa", "Issa"}};

    etudiant1.enregistrerResultat(ueProgrammation, Note{15.0});
    etudiant2.enregistrerResultat(ueProgrammation, Note{15.0});
    etudiant3.enregistrerResultat(ueProgrammation, Note{16.0});

    ueProgrammation.reset();

    std::println("UE partagee par le semestre et trois etudiants : {}",
                 etudiant1.resultats().front().ue.use_count());

    promotion.inscrire(etudiant1);
    promotion.inscrire(etudiant2);

    std::println("\n=== TEST DE LA CAPACITE MAXIMALE ===");

    Matricule::Generateur generateur{2026, 2};

    for (int i = 3; i <= 200; ++i) {
        Etudiant etudiant{Identite{generateur.suivant(), "Test", "Etudiant"}};
        promotion.inscrire(std::move(etudiant));
    }

    std::println("200 etudiants inscrits avec succes.");

    try {
        Etudiant etudiant201{Identite{generateur.suivant(), "Test", "Etudiant"}};
        promotion.inscrire(std::move(etudiant201));
    } catch (const std::length_error &erreur) {
        std::println("Inscription du 201e etudiant refusee : {}", erreur.what());
    }

    std::println("Promotion : {}", promotion.nom());

    std::println("\n=== RECHERCHE ===");

    const Etudiant *trouve = promotion.chercher("UIN-2026-001");

    if (trouve != nullptr) {
        std::println("Etudiant trouve : {}", trouve->matricule());
    } else {
        std::println("Etudiant introuvable");
    }

    std::println("\n=== CLASSEMENT ===");

    for (const Promotion::LigneClassement &ligne : promotion.classement()) {
        std::println("Rang {} : {} : moyenne = {:.2f}/20", ligne.rang, ligne.etudiant->matricule(),
                     ligne.etudiant->moyenne());
    }

    std::println("\nSuppression UIN-2026-002 : {}", promotion.retirer("UIN-2026-002"));

    std::println("UIN-2026-002 inscrit : {}", promotion.estInscrit("UIN-2026-002"));

    return 0;
}
