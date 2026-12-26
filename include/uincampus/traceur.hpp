#pragma once

#include <print>
#include <string>
#include <utility>

namespace uin {

class Traceur {
public:
    // Constructeur classique
    explicit Traceur(std::string nom)
        : nom_{std::move(nom)} {
        std::println("+ construction de {}", nom_);
    }

    // Constructeur de copie
    Traceur(const Traceur& autre)
        : nom_{autre.nom_} {
        std::println("* copie de {}", nom_);
    }

    // Constructeur de déplacement noexcept
    Traceur(Traceur&& autre) noexcept
        : nom_{std::move(autre.nom_)} {
        std::println("> déplacement de {}", nom_);
    }

    // Destructeur
    ~Traceur() {
        std::println("- destruction de {}", nom_);
    }

private:
    std::string nom_;
};

} // namespace uin
