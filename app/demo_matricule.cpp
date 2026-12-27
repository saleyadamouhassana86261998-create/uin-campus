#include "uincampus/matricule.hpp"

#include <print>

int main() {
    using namespace uin;
    Matricule a{"UIN-2026-001"};
    Matricule b{"UIN-2026-002"};

    bool resultat = a < b;
    bool egal = a == "UIN-2026-001";

    std::println("a < b : {}", resultat);
    std::println("a == UIN-2026-001 : {}", egal);
    std::println("Matricule formate : {}", a);

    std::println("=== TEST DES MATRICULES ===");

    std::println("UIN-2026-001 : {}", Matricule::estValide("UIN-2026-001"));

    std::println("UIN-2026-999 : {}", Matricule::estValide("UIN-2026-999"));

    std::println("UIN-0000-001 : {}", Matricule::estValide("UIN-0000-001"));

    std::println("ABC-2026-001 : {}", Matricule::estValide("ABC-2026-001"));

    std::println("\n=== GENERATION AUTOMATIQUE ===");

    Matricule::Generateur generateur{2026};

    for (int i = 0; i < 3; ++i) {
        Matricule matricule = generateur.suivant();

        std::println("Matricule : {} | Année : {} | Numéro : {}", matricule.texte(),
                     matricule.annee(), matricule.numero());
    }
    std::println("\n=== TEST DE LA LIMITE ===");

    Matricule::Generateur dernier{2026, 998};

    std::println("Dernier matricule : {}", dernier.suivant().texte());

    try {
        (void)dernier.suivant();
    } catch (const std::length_error &erreur) {
        std::println("Limite atteinte : {}", erreur.what());
    }

    return 0;
}
