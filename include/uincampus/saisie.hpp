#pragma once

#include "uincampus/note.hpp"

#include <expected>
#include <optional>
#include <string>
#include <string_view>

namespace uin {

class UE;

/// Lit une ligne de texte.
/// @throws SaisieInterrompue en fin d'entrée.
std::string lireTexte(std::string_view invite);

/// Lit une ligne non vide.
std::string lireTexteNonVide(std::string_view invite);

/// Lit un entier dans [min ; max].
int lireEntier(std::string_view invite, int min, int max);

/// Lit une note valide.
Note lireNote(std::string_view invite);

/// Convertit un texte en entier, ou renvoie rien.
[[nodiscard]]
std::optional<int> versEntier(std::string_view texte);

/// Convertit un texte en réel, ou renvoie un message d'erreur.
[[nodiscard]]
std::expected<double, std::string> versReel(std::string_view texte);

double saisirNoteFinale(std::string_view invite);
Note saisirNoteFinale(const UE &ue);

} // namespace uin
