#include "uincampus/matrice.hpp"

#include <iomanip>
#include <iostream>

using namespace uin;

int main() {
    std::cout << "=== TEST DE LA CLASSE MATRICE ===\n\n";

    Matrice A{{1, 2, 3}, {4, 5, 6}};

    Matrice B{{7, 8, 9}, {10, 11, 12}};

    std::cout << "Matrice A :\n" << A << "\n\n";
    std::cout << "Matrice B :\n" << B << "\n\n";

    std::cout << "A + B :\n" << A + B << "\n\n";
    std::cout << "A - B :\n" << A - B << "\n\n";
    std::cout << "A * 2 :\n" << A * 2 << "\n\n";

    std::cout << "Transposee de A :\n" << A.transposee() << "\n\n";

    Matrice C{{1, 2}, {3, 4}, {5, 6}};

    std::cout << "Produit A * C :\n" << A * C << "\n\n";

    std::cout << "=== CALCUL DES MOYENNES PONDEREES ===\n\n";

    Matrice N{{12, 15, 9}, {14, 11, 16}, {8, 10, 12}, {17, 13.5, 15}};

    Matrice coefficients{{4}, {3}, {2}};

    Matrice resultats = N * coefficients;

    std::cout << std::fixed << std::setprecision(2);

    for (std::size_t i = 0; i < resultats.lignes(); ++i) {
        double moyenne = resultats(i, 0) / 9.0;

        std::cout << "Etudiant " << i + 1 << " : " << moyenne << "/20\n";
    }

    return 0;
}
