#include "uincampus/semestre.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace uin {

Semestre::Semestre(std::string libelle) : libelle_{std::move(libelle)} {
    if (libelle_.empty()) {
        throw std::invalid_argument("Le libellé du semestre est obligatoire.");
    }
}

std::shared_ptr<const UE> Semestre::ajouterUE(UE ue) {
    if (chercher(ue.code())) {
        throw std::invalid_argument("Une UE avec ce code existe déjà.");
    }

    auto partagee = std::make_shared<const UE>(std::move(ue));
    ues_.push_back(partagee);
    return partagee;
}

std::shared_ptr<const UE> Semestre::chercher(std::string_view code) const {
    const auto trouve = std::ranges::find_if(ues_, [code](const auto &ue) {
        return ue->code() == code;
    });

    return trouve == ues_.end() ? nullptr : *trouve;
}

int Semestre::totalCredits() const {
    int total = 0;

    for (const auto &ue : ues_) {
        total += ue->credits();
    }

    return total;
}

} // namespace uin
