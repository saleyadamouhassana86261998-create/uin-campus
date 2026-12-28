#include "uincampus/saisie.hpp"
#include "uincampus/erreurs.hpp"
#include "uincampus/ue.hpp"

#include <algorithm>
#include <cmath>
#include <format>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace uin {

namespace {

std::string lireLigne(std::string_view invite) {
    std::cout << invite;

    std::string ligne;

    if (!std::getline(std::cin, ligne)) {
        throw SaisieInterrompue{};
    }

    return ligne;
}

} // namespace

std::optional<int> versEntier(std::string_view texte) {
    std::istringstream flux{std::string{texte}};

    int valeur{};
    char reste{};

    if (!(flux >> valeur) || (flux >> reste)) {
        return std::nullopt;
    }

    return valeur;
}

std::expected<double, std::string>
versReel(std::string_view texte) {
    std::string copie{texte};

    std::ranges::replace(copie, ',', '.');

    std::istringstream flux{copie};

    double valeur{};
    char reste{};

    if (!(flux >> valeur) || (flux >> reste)
        || !std::isfinite(valeur)) {
        return std::unexpected(
            std::format(
                "« {} » n'est pas un nombre valide (ex. 12.5 ou 12,5)",
                texte
            )
        );
    }

    return valeur;
}

std::string lireTexte(std::string_view invite) {
    return lireLigne(invite);
}

std::string lireTexteNonVide(std::string_view invite) {
    while (true) {
        std::string ligne = lireLigne(invite);

        if (ligne.find_first_not_of(" \t\r\n")
            != std::string::npos) {
            return ligne;
        }

        std::cout << "Ce champ est obligatoire.\n";
    }
}

int lireEntier(std::string_view invite, int min, int max) {
    while (true) {
        const std::optional<int> valeur =
            versEntier(lireLigne(invite));

        if (!valeur) {
            std::cout << "Saisie invalide : entrez un entier.\n";
        } else if (*valeur < min || *valeur > max) {
            std::cout << std::format(
                "La valeur doit être comprise entre {} et {}.\n",
                min,
                max
            );
        } else {
            return *valeur;
        }
    }
}

Note lireNote(std::string_view invite) {
    while (true) {
        const std::expected<Note, std::string> note =
            versReel(lireLigne(invite)).and_then(Note::essayer);

        if (note) {
            return *note;
        }

        std::cout << " " << note.error() << '\n';
    }
}

// Compatibilité avec demo_saisie.cpp.
double saisirNoteFinale(std::string_view invite) {
    return lireNote(invite).valeur();
}

// Saisie de la note finale d'une UE.
Note saisirNoteFinale(const UE &ue) {
    const ModeEvaluation &mode = ue.evaluation();

    std::vector<Note> epreuves;

    std::cout << "\nUE : " << ue.code()
              << " - " << ue.intitule() << '\n';

    std::cout << "Mode : " << mode.nomMode() << '\n';
    std::cout << mode.description() << '\n';

    for (std::size_t i = 0; i < mode.nombreEpreuves(); ++i) {
        const std::string invite =
            std::string{mode.libelleEpreuve(i)} + " : ";

        epreuves.emplace_back(lireNote(invite));
    }

    return ue.noteFinale(epreuves);
}

} // namespace uin
