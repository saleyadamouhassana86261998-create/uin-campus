#include "uincampus/csv.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>

namespace uin {

namespace {

std::string nettoyerBOM(std::string texte) {
    if (texte.starts_with("\xEF\xBB\xBF")) {
        texte.erase(0, 3);
    }
    return texte;
}

std::string protegerChamp(const std::string& champ) {
    if (champ.find_first_of(";\"\r\n") == std::string::npos) {
        return champ;
    }

    std::string resultat = "\"";

    for (char caractere : champ) {
        if (caractere == '"') {
            resultat += "\"\"";
        } else {
            resultat += caractere;
        }
    }

    resultat += '"';
    return resultat;
}

std::vector<std::string> decouperLigne(const std::string& ligne) {
    std::vector<std::string> champs;
    std::string champ;
    bool entreGuillemets = false;
    bool guillemetFerme = false;

    for (std::size_t i = 0; i < ligne.size(); ++i) {
        char c = ligne[i];

        if (entreGuillemets) {
            if (c == '"') {
                if (i + 1 < ligne.size() && ligne[i + 1] == '"') {
                    champ += '"';
                    ++i;
                } else {
                    entreGuillemets = false;
                    guillemetFerme = true;
                }
            } else {
                champ += c;
            }
        } else if (c == ';') {
            champs.push_back(champ);
            champ.clear();
            guillemetFerme = false;
        } else if (c == '"' && champ.empty() && !guillemetFerme) {
            entreGuillemets = true;
        } else {
            if (guillemetFerme) {
                throw std::runtime_error("Caractère après un guillemet fermant.");
            }
            champ += c;
        }
    }

    if (entreGuillemets) {
        throw std::runtime_error("Guillemet non fermé.");
    }

    champs.push_back(champ);
    return champs;
}

double convertirNote(std::string texte) {
    std::replace(texte.begin(), texte.end(), ',', '.');

    std::istringstream flux{texte};
    double valeur{};
    char reste{};

    if (!(flux >> valeur) || (flux >> reste) || !std::isfinite(valeur)) {
        throw std::runtime_error("Note invalide.");
    }

    if (valeur < 0.0 || valeur > 20.0) {
        throw std::runtime_error("La note doit être comprise entre 0 et 20.");
    }

    return valeur;
}

} // namespace

void ecrireCsv(
    const std::filesystem::path& chemin,
    std::span<const NoteCsv> notes
) {
    const auto temporaire = chemin.string() + ".tmp";

    {
        std::ofstream fichier{temporaire, std::ios::binary};

        if (!fichier) {
            throw std::runtime_error("Impossible de créer le fichier CSV.");
        }

        // BOM UTF-8 pour Excel.
        fichier << "\xEF\xBB\xBF";

        fichier << "matricule;nom;codeUE;note\n";

        for (const auto& note : notes) {
            if (!std::isfinite(note.note) || note.note < 0.0 || note.note > 20.0) {
                throw std::invalid_argument("Une note doit être comprise entre 0 et 20.");
            }

            std::ostringstream valeur;
            valeur << std::fixed << std::setprecision(2) << note.note;

            std::string noteTexte = valeur.str();
            std::replace(noteTexte.begin(), noteTexte.end(), '.', ',');

            fichier
                << protegerChamp(note.matricule) << ';'
                << protegerChamp(note.nom) << ';'
                << protegerChamp(note.codeUE) << ';'
                << noteTexte << '\n';
        }

        fichier.flush();

        if (!fichier) {
            throw std::runtime_error("Erreur pendant l'écriture du CSV.");
        }
    }

    std::error_code erreur;
    std::filesystem::rename(temporaire, chemin, erreur);

    if (erreur) {
        std::filesystem::remove(temporaire);
        throw std::runtime_error("Impossible de remplacer le fichier CSV : "
                                 + erreur.message());
    }
}

ResultatLectureCsv lireCsv(const std::filesystem::path& chemin) {
    std::ifstream fichier{chemin, std::ios::binary};

    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir le fichier CSV.");
    }

    ResultatLectureCsv resultat;
    std::string ligne;

    if (!std::getline(fichier, ligne)) {
        throw std::runtime_error("Le fichier CSV est vide.");
    }

    ligne = nettoyerBOM(ligne);

    if (!ligne.empty() && ligne.back() == '\r') {
        ligne.pop_back();
    }

    if (ligne != "matricule;nom;codeUE;note") {
        throw std::runtime_error("En-tête CSV invalide.");
    }

    std::size_t numeroLigne = 1;

    while (std::getline(fichier, ligne)) {
        ++numeroLigne;

        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }

        if (ligne.empty()) {
            continue;
        }

        try {
            auto champs = decouperLigne(ligne);

            if (champs.size() != 4) {
                throw std::runtime_error("La ligne doit contenir exactement 4 champs.");
            }

            NoteCsv note{
                champs[0],
                champs[1],
                champs[2],
                convertirNote(champs[3])
            };

            resultat.notes.push_back(std::move(note));
        } catch (const std::exception& erreur) {
            resultat.erreurs.push_back({
                numeroLigne,
                erreur.what()
            });
        }
    }

    return resultat;
}

} // namespace uin
