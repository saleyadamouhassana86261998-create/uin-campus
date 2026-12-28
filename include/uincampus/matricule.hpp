#pragma once

#include <compare>
#include <format>
#include <ostream>
#include <string>
#include <string_view>

namespace uin {

class Matricule {
  public:
    static constexpr std::string_view prefixe = "UIN";
    static constexpr int numeroMax = 999;

    class Generateur;

    explicit Matricule(std::string texte);

    [[nodiscard]] static bool estValide(std::string_view texte);

    [[nodiscard]] const std::string &texte() const {
        return texte_;
    }

    [[nodiscard]] int annee() const {
        return annee_;
    }

    [[nodiscard]] int numero() const {
        return numero_;
    }

    auto operator<=>(const Matricule &) const = default;

    friend bool operator==(const Matricule &matricule, std::string_view texte) {
        return matricule.texte_ == texte;
    }

    friend bool operator==(std::string_view texte, const Matricule &matricule) {
        return matricule == texte;
    }

  private:
    std::string texte_;
    int annee_;
    int numero_;
};

class Matricule::Generateur {
  public:
    explicit Generateur(int annee, int dernierNumero = 0);

    // Garantie forte : si une erreur survient, le compteur reste inchangé.
    [[nodiscard]] Matricule suivant();

  private:
    int annee_;
    int dernierNumero_;
};

std::ostream &operator<<(std::ostream &os, const Matricule &matricule);

} // namespace uin

template <> struct std::formatter<uin::Matricule> : std::formatter<std::string_view> {
    auto format(const uin::Matricule &matricule, std::format_context &ctx) const {
        return std::formatter<std::string_view>::format(matricule.texte(), ctx);
    }
};
