#include "uincampus/evaluation.hpp"

#include <numeric>
#include <stdexcept>

namespace uin {

double ModeEvaluation::calculerNoteFinale() const {
    valider();
    return calculer();
}

ExamenSeul::ExamenSeul(double examen) : examen_(examen) {}

void ExamenSeul::valider() const {
    if (examen_ < 0.0 || examen_ > 20.0) {
        throw std::invalid_argument("Note d'examen invalide.");
    }
}

double ExamenSeul::calculer() const {
    return examen_;
}

ControleContinuExamen::ControleContinuExamen(double controleContinu, double examen, double poidsCC)
    : controleContinu_(controleContinu), examen_(examen), poidsCC_(poidsCC) {}

void ControleContinuExamen::valider() const {
    if (controleContinu_ < 0.0 || controleContinu_ > 20.0 || examen_ < 0.0 || examen_ > 20.0 ||
        poidsCC_ < 0.0 || poidsCC_ > 1.0) {
        throw std::invalid_argument("Paramètres d'évaluation invalides.");
    }
}

double ControleContinuExamen::calculer() const {
    return controleContinu_ * poidsCC_ + examen_ * (1.0 - poidsCC_);
}

MoyenneDevoirs::MoyenneDevoirs(std::initializer_list<double> devoirs) : devoirs_(devoirs) {}

void MoyenneDevoirs::valider() const {
    if (devoirs_.empty()) {
        throw std::invalid_argument("Il faut au moins un devoir.");
    }

    for (double note : devoirs_) {
        if (note < 0.0 || note > 20.0) {
            throw std::invalid_argument("Une note de devoir est invalide.");
        }
    }
}

double MoyenneDevoirs::calculer() const {
    const double somme = std::accumulate(devoirs_.begin(), devoirs_.end(), 0.0);
    return somme / static_cast<double>(devoirs_.size());
}

} // namespace uin
