#include "uincampus/saisie.hpp"
#include "uincampus/regles.hpp"

#include <iostream>
#include <sstream>
#include <string>

namespace uin {

namespace {

std::string lireLigne(std::string_view invite) {
    std::cout << invite;
    std::string ligne;
    std::getline(std::cin, ligne);
    return ligne;
}

bool estEntierStrict(const std::string &texte, int &valeur) {
    std::istringstream flux{texte};
    char reste{};
    return (flux >> valeur) && !(flux >> reste);
}

bool estReelStrict(std::string texte, double &valeur) {
    for (char &c : texte) {
        if (c == ',') {
            c = '.';
        }
    }

    std::istringstream flux{texte};
    char reste{};
    return (flux >> valeur) && !(flux >> reste);
}

} // namespace

std::string lireTexte(std::string_view invite) {
    return lireLigne(invite);
}

int lireEntier(std::string_view invite, int min, int max) {
    while (std::cin) {
        const std::string ligne = lireLigne(invite);
        int valeur{};

        if (!estEntierStrict(ligne, valeur)) {
            std::cout << "Saisie invalide. Entrez un entier.\n";
        } else if (valeur < min || valeur > max) {
            std::cout << "Valeur comprise entre " << min << " et " << max << ".\n";
        } else {
            return valeur;
        }
    }

    return min;
}

double lireNote(std::string_view invite) {
    while (std::cin) {
        const std::string ligne = lireLigne(invite);
        double note{};

        if (!estReelStrict(ligne, note)) {
            std::cout << "Saisie invalide. Exemple : 12,5.\n";
        } else if (!estNoteValide(note)) {
            std::cout << "La note doit être entre 0 et 20.\n";
        } else {
            return note;
        }
    }

    return noteMin;
}
double saisirNoteFinale(std::string_view invite) {
    return lireNote(invite);
}
} // namespace uin

#include "uincampus/ue.hpp"

#include <vector>

namespace uin {

Note saisirNoteFinale(const UE &ue) {
    const ModeEvaluation &mode = ue.evaluation();
    std::vector<Note> epreuves;

    std::cout << "\nUE : " << ue.code() << " - " << ue.intitule() << '\n';
    std::cout << "Mode : " << mode.nomMode() << '\n';
    std::cout << mode.description() << '\n';

    for (std::size_t i = 0; i < mode.nombreEpreuves(); ++i) {
        const std::string invite = std::string(mode.libelleEpreuve(i)) + " : ";
        epreuves.emplace_back(lireNote(invite));
    }

    return ue.noteFinale(epreuves);
}

} // namespace uin
