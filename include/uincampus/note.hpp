#pragma once

#include "uincampus/regles.hpp"

#include <compare>
#include <expected>
#include <format>
#include <ostream>
#include <string>

namespace uin {

class Note {
  public:
    // Constructeur : lève une exception si la note est invalide.
    explicit Note(double valeur);

    // Version sans exception : retourne la note ou un message d'erreur.
    [[nodiscard]]
    static std::expected<Note, std::string> essayer(double valeur);

    [[nodiscard]]
    static Note depuisBareme(double valeur, double bareme);

    [[nodiscard]]
    double valeur() const {
        return valeur_;
    }

    [[nodiscard]]
    bool estValidante() const {
        return valeur_ >= seuilValidation;
    }

    [[nodiscard]]
    Mention mention() const {
        return mentionPour(valeur_);
    }

    auto operator<=>(const Note &) const = default;

  private:
    double valeur_;
};

std::ostream &operator<<(std::ostream &os, const Note &note);

Note operator""_note(long double valeur);
Note operator""_note(unsigned long long valeur);

} // namespace uin

template <>
struct std::formatter<uin::Note> : std::formatter<double> {
    auto format(const uin::Note &note, std::format_context &ctx) const {
        return std::formatter<double>::format(note.valeur(), ctx);
    }
};
