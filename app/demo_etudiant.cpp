#include "uincampus/etudiant.hpp"

#include <iomanip>
#include <iostream>

int main() {
    try {
        uin::Etudiant etudiant{"UIN-2026-001", "Saley", "Hassana"};

        uin::UE programmation{"INF101", "Programmation C++", 6, 3.0};
        uin::UE mathematiques{"MAT101", "Mathematiques", 5, 2.0};
        uin::UE reseaux{"RES101", "Reseaux", 4, 1.0};

        etudiant.enregistrerResultat(programmation, uin::Note{15});
        etudiant.enregistrerResultat(mathematiques, uin::Note{12});
        etudiant.enregistrerResultat(reseaux, uin::Note{8});

        std::cout << "ETUDIANT : " << etudiant.nomComplet() << '\n';
        std::cout << "Matricule : " << etudiant.matricule() << '\n';

        std::cout << "\nRESULTATS :\n";

        for (const auto &[ue, note] : etudiant.resultats()) {
            std::cout << ue.code() << " - " << ue.intitule() << " : " << note.valeur() << "/20\n";
        }

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "\nMoyenne : " << etudiant.moyenne() << "/20\n";
        std::cout << "Credits obtenus : " << etudiant.creditsObtenus() << '\n';
        std::cout << "Credits inscrits : " << etudiant.creditsInscrits() << '\n';
        std::cout << "Mention : " << uin::libelle(etudiant.mention()) << '\n';

    } catch (const std::exception &e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }

    return 0;
}
