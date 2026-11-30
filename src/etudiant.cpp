#include "uincampus/etudiant.hpp"
#include <format>
#include <stdexcept>
#include <utility>

namespace uin {

Etudiant::Etudiant(Identite identite) : identite_{std::move(identite)} {
    if (identite_.matricule.empty()) {
        throw std::invalid_argument("Étudiant : le matricule est obligatoire");
    }
    if (identite_.nom.empty() || identite_.prenom.empty()) {
        throw std::invalid_argument(std::format(
            "Étudiant {} : le nom et le prénom sont obligatoires", identite_.matricule));
    }
}

Etudiant::Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats)
    : Etudiant(std::move(identite)) {
    for (const auto &[ue, note] : resultats) {
        enregistrerResultat(ue, note);
    }
}

std::string Etudiant::nomComplet() const {
    return std::format("{} {}", identite_.prenom, identite_.nom);
}

void Etudiant::enregistrerResultat(const UE &ue, Note note) {
    for (ResultatUE &resultat : resultats_) {
        if (resultat.ue.code() == ue.code()) {
            resultat.note = note;
            return;
        }
    }

    resultats_.push_back(ResultatUE{.ue = ue, .note = note});
}

double Etudiant::moyenne() const {
    if (resultats_.empty()) {
        throw std::logic_error("Aucun résultat enregistré");
    }

    double total = 0.0;
    double coefficients = 0.0;

    for (const auto &resultat : resultats_) {
        total += resultat.note.valeur() * resultat.ue.coefficient();
        coefficients += resultat.ue.coefficient();
    }

    return total / coefficients;
}

int Etudiant::creditsObtenus() const {
    int total = 0;
    for (const auto &resultat : resultats_) {
        if (resultat.note.estValidante()) {
            total += resultat.ue.credits();
        }
    }
    return total;
}

int Etudiant::creditsInscrits() const {
    int total = 0;
    for (const auto &resultat : resultats_) {
        total += resultat.ue.credits();
    }
    return total;
}

Mention Etudiant::mention() const {
    return mentionPour(moyenne());
}

} // namespace uin
