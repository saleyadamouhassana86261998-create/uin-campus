#include "uincampus/evaluation.hpp"

#include <format>
#include <numeric>
#include <stdexcept>

namespace uin {

Note ModeEvaluation::noteFinale(std::span<const Note> epreuves) const {
    valider(epreuves);
    return Note{calculer(epreuves)};
}

std::string_view ExamenSeul::libelleEpreuve(std::size_t indice) const {
    if (indice != 0) {
        throw std::out_of_range("Indice d'épreuve invalide.");
    }
    return "Examen";
}

void ExamenSeul::valider(std::span<const Note> epreuves) const {
    if (epreuves.size() != nombreEpreuves()) {
        throw std::invalid_argument("Examen seul : une note est requise.");
    }
}

double ExamenSeul::calculer(std::span<const Note> epreuves) const {
    return epreuves[0].valeur();
}

ControleContinuExamen::ControleContinuExamen(double poidsCC) : poidsCC_{poidsCC} {
    if (poidsCC_ < 0.0 || poidsCC_ > 1.0) {
        throw std::invalid_argument("Poids du contrôle continu invalide.");
    }
}

std::string_view ControleContinuExamen::libelleEpreuve(std::size_t indice) const {
    if (indice == 0) {
        return "Contrôle continu";
    }
    if (indice == 1) {
        return "Examen";
    }
    throw std::out_of_range("Indice d'épreuve invalide.");
}

void ControleContinuExamen::valider(std::span<const Note> epreuves) const {
    if (epreuves.size() != nombreEpreuves()) {
        throw std::invalid_argument("Deux notes sont requises.");
    }
}

double ControleContinuExamen::calculer(std::span<const Note> epreuves) const {
    return epreuves[0].valeur() * poidsCC_ +
           epreuves[1].valeur() * (1.0 - poidsCC_);
}

MoyenneDevoirs::MoyenneDevoirs(std::size_t nombre) : nombre_{nombre} {
    if (nombre_ == 0) {
        throw std::invalid_argument("Il faut au moins un devoir.");
    }
}

std::string_view MoyenneDevoirs::libelleEpreuve(std::size_t indice) const {
    if (indice >= nombre_) {
        throw std::out_of_range("Indice de devoir invalide.");
    }
    return "Devoir";
}

void MoyenneDevoirs::valider(std::span<const Note> epreuves) const {
    if (epreuves.size() != nombre_) {
        throw std::invalid_argument(
            std::format("{} note(s) de devoir sont requises.", nombre_));
    }
}

double MoyenneDevoirs::calculer(std::span<const Note> epreuves) const {
    double somme = 0.0;
    for (const Note &note : epreuves) {
        somme += note.valeur();
    }
    return somme / static_cast<double>(epreuves.size());
}

} // namespace uin
