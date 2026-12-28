#pragma once

#include "uincampus/ue.hpp"

#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

class Semestre {
  public:
    explicit Semestre(std::string libelle);

    // Garantie forte : en cas d'erreur, le semestre reste inchangé.
    [[nodiscard]] std::shared_ptr<const UE> ajouterUE(UE ue);

    [[nodiscard]] std::shared_ptr<const UE> chercher(std::string_view code) const;

    [[nodiscard]] std::span<const std::shared_ptr<const UE>> ues() const {
        return ues_;
    }

    [[nodiscard]] int totalCredits() const;

    [[nodiscard]] const std::string &libelle() const {
        return libelle_;
    }

  private:
    std::string libelle_;
    std::vector<std::shared_ptr<const UE>> ues_;
};

} // namespace uin
