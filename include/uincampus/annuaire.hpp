#pragma once

#include "uincampus/personne.hpp"

#include <initializer_list>
#include <vector>

namespace uin {

class Annuaire {
  public:
    Annuaire(std::initializer_list<const Personne *> personnes);

    void afficher() const;

  private:
    std::vector<const Personne *> personnes_;
};

} // namespace uin
