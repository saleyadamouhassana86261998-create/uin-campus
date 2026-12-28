#include "uincampus/import.hpp"

#include <print>
#include <string>
#include <vector>

int main() {
    uin::Carnet carnet;

    const std::vector<std::string> fichier1{
        "UIN-2026-001;INF201;14,5",
        "UIN-2026-002;INF201;abc",
        "UIN-2026-003;INF201;25",
        "UIN-2026-004;INF201"
    };

    const std::vector<std::string> fichier2{
        "UIN-2026-001;INF201;14,5",
        "UIN-2026-002;INF201;11",
        "UIN-2026-003;INF203;16.25"
    };

    for (const auto* fichier : {&fichier1, &fichier2}) {
        try {
            carnet.importer(*fichier);
            std::println("Import réussi : {} note(s) dans le carnet",
                         carnet.taille());
        } catch (const uin::ImportInvalide& e) {
            std::println("{}", e.what());

            for (const auto& erreur : e.erreurs()) {
                std::println(" - {}", erreur);
            }

            std::println("Le carnet contient toujours {} note(s)",
                         carnet.taille());
        }
    }
}
