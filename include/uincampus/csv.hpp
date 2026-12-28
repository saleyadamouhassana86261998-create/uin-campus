#pragma once
#include <cstddef>
#include <filesystem>
#include <span>
#include <string>
#include <vector>

namespace uin {

struct NoteCsv {
    std::string matricule;
    std::string nom;
    std::string codeUE;
    double note;
};

struct ErreurCsv {
    std::size_t numeroLigne;
    std::string message;
};

struct ResultatLectureCsv {
    std::vector<NoteCsv> notes;
    std::vector<ErreurCsv> erreurs;
};

/// Écrit les notes dans un fichier CSV compatible avec Excel en français.
void ecrireCsv(
    const std::filesystem::path& chemin,
    std::span<const NoteCsv> notes
);

/// Lit un fichier CSV et sépare les notes valides des lignes invalides.
[[nodiscard]]
ResultatLectureCsv lireCsv(const std::filesystem::path& chemin);

} // namespace uin
