#pragma once

#include "uincampus/note.hpp"

#include <string>
#include <string_view>

namespace uin {

class UE;

std::string lireTexte(std::string_view invite);
int lireEntier(std::string_view invite, int min, int max);
double lireNote(std::string_view invite);
double saisirNoteFinale(std::string_view invite);
Note saisirNoteFinale(const UE &ue);

} // namespace uin
