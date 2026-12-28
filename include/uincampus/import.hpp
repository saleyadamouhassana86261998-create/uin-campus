#pragma once

#include <expected>
#include <memory>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

struct SaisieNote {
    std::string matricule;
    std::string codeUE;
    double note;
};

[[nodiscard]]
std::expected<SaisieNote, std::string>
analyserLigne(std::string_view ligne);

class ImportInvalide : public std::runtime_error {
public:
    explicit ImportInvalide(std::vector<std::string> erreurs);

    [[nodiscard]]
    const std::vector<std::string>& erreurs() const noexcept;

private:
    std::shared_ptr<const std::vector<std::string>> erreurs_;
};

class Carnet {
public:
    /// Importe toutes les lignes ou aucune.
    /// Garantie : forte.
    void importer(std::span<const std::string> lignes);

    [[nodiscard]]
    std::size_t taille() const noexcept;

private:
    std::vector<SaisieNote> saisies_;
};

} // namespace uin
