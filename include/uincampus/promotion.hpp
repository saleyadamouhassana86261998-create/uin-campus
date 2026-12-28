#pragma once

#include "uincampus/etudiant.hpp"

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

class Promotion {
  public:
    static constexpr std::size_t effectifMax = 200;

    struct LigneClassement {
        int rang;
        const Etudiant *etudiant;
    };

    explicit Promotion(std::string nom);

    // Garantie forte : en cas d'erreur, la promotion reste inchangée.
    void inscrire(Etudiant etudiant);

    [[nodiscard]] bool estInscrit(std::string_view matricule) const;

    [[nodiscard]] const Etudiant *chercher(std::string_view matricule) const;

    // Garantie forte : en cas d'erreur, la promotion reste inchangée.
    bool retirer(std::string_view matricule);

    [[nodiscard]] std::vector<LigneClassement> classement() const;

    [[nodiscard]] const std::string &nom() const {
        return nom_;
    }

  private:
    std::string nom_;
    std::vector<Etudiant> etudiants_;
};

} // namespace uin
