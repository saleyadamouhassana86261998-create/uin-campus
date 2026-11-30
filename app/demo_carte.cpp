#include "uincampus/carte_campus.hpp"

#include <exception>
#include <format>
#include <iostream>

int main() {
    try {
        uin::CarteCampus carte{"C-000123", "UIN-2026-001"};

        std::cout << "Carte : " << carte.numero() << '\n';
        std::cout << "Titulaire : " << carte.matricule() << '\n';

        carte.recharger(5000);

        if (!carte.payer(1500, "Cafeteria")) {
            std::cout << "Paiement refuse\n";
        }

        if (!carte.payer(4000, "Reprographie")) {
            std::cout << std::format("Paiement refuse : solde insuffisant ({} F)\n", carte.solde());
        }

        std::cout << "\nHistorique :\n";

        for (const auto &operation : carte.historique()) {
            const auto signe = operation.type == uin::TypeOperation::Recharge ? "+" : "-";

            std::cout << std::format("{}{} F | {} | Solde : {} F\n", signe, operation.montant,
                                     operation.libelle, operation.soldeApres);
        }

        carte.bloquer();

        std::cout << "\nCarte bloquee : " << std::boolalpha << carte.estBloquee() << '\n';

        carte.debloquer();

        std::cout << "Carte debloquee : " << carte.estBloquee() << '\n';

    } catch (const std::exception &e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }

    return 0;
}