#include "uincampus/enseignant.hpp"
#include <algorithm>
#include <stdexcept>
#include <print>
#include <utility>

namespace uin {

std::string_view libelle(Grade grade) {
    using enum Grade;
    switch (grade) {
    case Assistant:
        return "Assistant";
    case MaitreAssistant:
        return "Maître-assistant";
    case MaitreDeConferences:
        return "Maître de conférences";
    case Professeur:
        return "Professeur titulaire";
    }
    return "Inconnu";
}

std::string_view titre(Grade grade) {
    using enum Grade;
    switch (grade) {
    case Assistant:
        return "";
    case MaitreAssistant:
    case MaitreDeConferences:
        return "Dr";
    case Professeur:
        return "Pr";
    }
    return "";
}

Enseignant::Enseignant(EtatCivil etatCivil, Grade grade, std::string specialite)
    : Personne{std::move(etatCivil)}, grade_{grade}, specialite_{std::move(specialite)} {
    verifierNonVide(specialite_, "La spécialité");
}

Enseignant::~Enseignant() {
    std::println("(départ de {})", nomComplet());
}

std::string Enseignant::nomComplet() const {
    const std::string_view t = titre(grade_);
    if (t.empty()) {
        return Personne::nomComplet();
    }
    return std::format("{} {}", t, Personne::nomComplet());
}

void Enseignant::attribuerUE(std::string codeUE) {
    verifierNonVide(codeUE, "Le code de l'UE");

    if (std::find(uesAssurees_.begin(), uesAssurees_.end(), codeUE) == uesAssurees_.end()) {
        uesAssurees_.push_back(std::move(codeUE));
    }
}

} // namespace uin
