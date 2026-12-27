#include "uincampus/etudiant.hpp"

#include <stdexcept>
#include <utility>

namespace uin {

Etudiant::Etudiant(Identite identite)
    : Personne{EtatCivil{.nom = std::move(identite.nom),
                         .prenom = std::move(identite.prenom)}},
      matricule_{std::move(identite.matricule)} {}

Etudiant::Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats)
    : Etudiant(std::move(identite)) {
    for (const auto &[ue, note] : resultats) {
        enregistrerResultat(ue, note);
    }
}

void Etudiant::enregistrerResultat(std::shared_ptr<const UE> ue, Note note) {
    if (!ue) {
        throw std::invalid_argument("L'UE ne peut pas être nulle.");
    }

    for (ResultatUE &resultat : resultats_) {
        if (resultat.ue->code() == ue->code()) {
            resultat.note = note;
            return;
        }
    }

    resultats_.push_back(ResultatUE{.ue = std::move(ue), .note = note});
}

const ResultatUE &Etudiant::meilleurResultat() const {
    if (resultats_.empty()) {
        throw std::logic_error("Aucun résultat enregistré.");
    }

    const ResultatUE *meilleur = &resultats_.front();

    for (const ResultatUE &resultat : resultats_) {
        if (resultat.note > meilleur->note) {
            meilleur = &resultat;
        }
    }

    return *meilleur;
}

double Etudiant::moyenne() const {
    if (resultats_.empty()) {
        throw std::logic_error("Aucun résultat enregistré.");
    }

    double total = 0.0;
    double coefficients = 0.0;

    for (const auto &resultat : resultats_) {
        total += resultat.note.valeur() * resultat.ue->coefficient();
        coefficients += resultat.ue->coefficient();
    }

    return total / coefficients;
}

int Etudiant::creditsObtenus() const {
    int total = 0;

    for (const auto &resultat : resultats_) {
        if (resultat.note.estValidante()) {
            total += resultat.ue->credits();
        }
    }

    return total;
}

int Etudiant::creditsInscrits() const {
    int total = 0;

    for (const auto &resultat : resultats_) {
        total += resultat.ue->credits();
    }

    return total;
}

Mention Etudiant::mention() const {
    return mentionPour(moyenne());
}

} // namespace uin
