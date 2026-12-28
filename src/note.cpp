#include "uincampus/note.hpp"

#include <cmath>
#include <format>
#include <stdexcept>

namespace uin {

namespace {

std::string messageNoteInvalide(double valeur) {
    return std::format(
        "Note invalide : {} (attendu entre {} et {})",
        valeur,
        noteMin,
        noteMax
    );
}

} // namespace

Note::Note(double valeur) : valeur_{valeur} {
    if (!estNoteValide(valeur_)) {
        throw std::invalid_argument(messageNoteInvalide(valeur_));
    }
}

std::expected<Note, std::string> Note::essayer(double valeur) {
    if (!estNoteValide(valeur)) {
        return std::unexpected(messageNoteInvalide(valeur));
    }

    return Note{valeur};
}

Note Note::depuisBareme(double valeur, double bareme) {
    if (!std::isfinite(bareme) || bareme <= 0.0) {
        throw std::invalid_argument("Bareme invalide.");
    }

    if (!std::isfinite(valeur) || valeur < 0.0 || valeur > bareme) {
        throw std::invalid_argument("Note hors bareme.");
    }

    return Note{valeur * noteMax / bareme};
}

std::ostream &operator<<(std::ostream &os, const Note &note) {
    return os << note.valeur();
}

Note operator""_note(long double valeur) {
    return Note{static_cast<double>(valeur)};
}

Note operator""_note(unsigned long long valeur) {
    return Note{static_cast<double>(valeur)};
}

} // namespace uin
