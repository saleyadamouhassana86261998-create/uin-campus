#include "uincampus/semestre.hpp"
#include <memory>
#include <print>
#include <stdexcept>

int main() {
    using namespace uin;

    Semestre semestre{"Semestre 1"};

    auto inf = semestre.ajouterUE(
        UE{"INF201", "Programmation C++", 6});

    auto res = semestre.ajouterUE(
        UE{"RES202", "Reseaux informatiques", 5});

    std::println("Semestre : {}", semestre.libelle());
    std::println("Nombre d'UE : {}", semestre.ues().size());
    std::println("Total des credits : {}", semestre.totalCredits());

    auto recherche = semestre.chercher("INF201");
    std::println("Recherche INF201 : {}",
                 recherche ? recherche->intitule() : "introuvable");

    std::println("Mode par defaut partage : {}",
                 &inf->evaluation() == &res->evaluation() ? "oui" : "non");

    auto modeCC = std::make_shared<const ControleContinuExamen>(0.40);

    auto ue3 = semestre.ajouterUE(
        UE{"MAT203", "Mathematiques", 4, 1.0, modeCC});

    auto ue4 = semestre.ajouterUE(
        UE{"PHY204", "Physique", 3, 1.0, modeCC});

    std::println("Mode personnalise partage : {}",
                 &ue3->evaluation() == &ue4->evaluation() ? "oui" : "non");

    try {
        (void)semestre.ajouterUE(
            UE{"INF201", "Programmation en doublon", 3});
    } catch (const std::invalid_argument &e) {
        std::println("Doublon refuse : {}", e.what());
    }

    return 0;
}
