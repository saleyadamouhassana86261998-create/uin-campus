#include "uincampus/csv.hpp"

#include <iostream>
#include <vector>
#include <stdexcept>

int main() {
    std::cout << "===== DEMONSTRATION CSV UIN-CAMPUS =====\n";

    try {
        std::vector<uin::NoteCsv> notes{
            {"UIN001", "Ibrahim Garba", "INF201", 15.50},
            {"UIN002", "Aicha Souley", "INF202", 13.75},
            {"UIN003", "Moussa Adamou", "INF203", 17.00}
        };

        const std::string fichier = "notes.csv";

        uin::ecrireCsv(fichier, notes);

        std::cout << "\nExportation réussie : " << fichier << '\n';

        auto resultat = uin::lireCsv(fichier);

        std::cout << "\n===== NOTES IMPORTEES =====\n";

        for (const auto& note : resultat.notes) {
            std::cout
                << note.matricule << " | "
                << note.nom << " | "
                << note.codeUE << " | "
                << note.note << "/20\n";
        }

        std::cout << "\nNombre de notes importées : "
                  << resultat.notes.size() << '\n';

        std::cout << "Nombre d'erreurs : "
                  << resultat.erreurs.size() << '\n';

    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }

    return 0;
}
