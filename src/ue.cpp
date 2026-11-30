#include "uincampus/ue.hpp"

#include <stdexcept>
#include <utility>

namespace uin {

UE::UE(std::string code, std::string intitule, int credits, double coefficient)
    : code_{std::move(code)}, intitule_{std::move(intitule)}, credits_{credits},
      coefficient_{coefficient} {
    if (code_.empty() || intitule_.empty()) {
        throw std::invalid_argument("UE : code et intitulé obligatoires");
    }

    if (credits_ <= 0) {
        throw std::invalid_argument("UE : crédits invalides");
    }

    if (!(coefficient_ > 0.0)) {
        throw std::invalid_argument("UE : coefficient invalide");
    }
}

} // namespace uin
