#pragma once

#include "uincampus/etudiant.hpp"

#include <string>
#include <string_view>
#include <vector>

namespace uin {

class Promotion {
public:
    explicit Promotion(std::string nom);

    void inscrire(Etudiant etudiant);

    [[nodiscard]] bool estInscrit(std::string_view matricule) const;

    [[nodiscard]] const Etudiant* chercher(std::string_view matricule) const;

    bool retirer(std::string_view matricule);

    [[nodiscard]] std::vector<const Etudiant*> classement() const;

    [[nodiscard]] const std::string& nom() const {
        return nom_;
    }

private:
    std::string nom_;
    std::vector<Etudiant> etudiants_;
};

} // namespace uin
