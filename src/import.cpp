#include "uincampus/import.hpp"

#include <cmath>
#include <format>
#include <sstream>
#include <utility>
#include <optional>
namespace uin {

namespace {

std::optional<double> versReel(std::string_view texte) {
    std::string copie{texte};

    for (char& c : copie) {
        if (c == ',') {
            c = '.';
        }
    }

    std::istringstream flux{copie};
    double valeur{};
    char reste{};

    if (!(flux >> valeur) || (flux >> reste) || !std::isfinite(valeur)) {
        return std::nullopt;
    }

    return valeur;
}

bool estVide(std::string_view texte) {
    return texte.find_first_not_of(" \t\r\n") == std::string_view::npos;
}

} // namespace

std::expected<SaisieNote, std::string>
analyserLigne(std::string_view ligne) {

    const auto p1 = ligne.find(';');
    const auto p2 = (p1 == std::string_view::npos)
                        ? p1
                        : ligne.find(';', p1 + 1);

    if (p2 == std::string_view::npos) {
        return std::unexpected(
            "format attendu : matricule;codeUE;note");
    }

    const std::string_view matricule = ligne.substr(0, p1);
    const std::string_view codeUE =
        ligne.substr(p1 + 1, p2 - p1 - 1);
    const std::string_view texteNote = ligne.substr(p2 + 1);

    if (estVide(matricule) || estVide(codeUE)) {
        return std::unexpected(
            "matricule ou code d'UE manquant");
    }

    const auto note = versReel(texteNote);

    if (!note) {
        return std::unexpected(
            std::format("note illisible : « {} »", texteNote));
    }

    if (*note < 0.0 || *note > 20.0) {
        return std::unexpected(
            std::format("note hors barème : {}", *note));
    }

    return SaisieNote{
        std::string{matricule},
        std::string{codeUE},
        *note
    };
}

ImportInvalide::ImportInvalide(std::vector<std::string> erreurs)
    : std::runtime_error{
          std::format("import refusé : {} ligne(s) invalide(s)",
                      erreurs.size())},
      erreurs_{
          std::make_shared<const std::vector<std::string>>(
              std::move(erreurs))}
{
}

const std::vector<std::string>&
ImportInvalide::erreurs() const noexcept {
    return *erreurs_;
}

void Carnet::importer(std::span<const std::string> lignes) {

    // 1. Analyser toutes les lignes sans modifier le carnet.
    std::vector<SaisieNote> nouvelles;
    std::vector<std::string> erreurs;

    for (std::size_t i = 0; i < lignes.size(); ++i) {
        if (auto saisie = analyserLigne(lignes[i])) {
            nouvelles.push_back(std::move(*saisie));
        } else {
            erreurs.push_back(
                std::format("ligne {} : {}", i + 1, saisie.error()));
        }
    }

    if (!erreurs.empty()) {
        throw ImportInvalide{std::move(erreurs)};
    }

    // 2. Préparer le nouvel état sur une copie.
    std::vector<SaisieNote> resultat = saisies_;

    resultat.reserve(resultat.size() + nouvelles.size());

    for (SaisieNote& saisie : nouvelles) {
        resultat.push_back(std::move(saisie));
    }

    // 3. Valider : swap ne lève pas d'exception ici.
    saisies_.swap(resultat);
}

std::size_t Carnet::taille() const noexcept {
    return saisies_.size();
}

} // namespace uin
