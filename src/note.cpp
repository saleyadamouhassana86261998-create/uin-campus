#include "uincampus/note.hpp"

#include <format>
#include <stdexcept>

namespace uin {

Note::Note(double valeur) : valeur_{valeur} {
    if (!estNoteValide(valeur_)) {
        throw std::invalid_argument(std::format("Note invalide : {}", valeur_));
    }
}

} // namespace uin
