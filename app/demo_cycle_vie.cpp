#include "uincampus/traceur.hpp"

#include <memory>
#include <print>
#include <stdexcept>
#include <vector>


class Fragile {
  public:
    explicit Fragile(bool echouer) : premier_{"premier"}, second_{"second"} {
        if (echouer) {
            throw std::runtime_error("échec du constructeur");
        }
    }

    ~Fragile() {
        std::println("corps du destructeur de Fragile");
    }

  private:
    uin::Traceur premier_;
    uin::Traceur second_;
};

int main() {
    std::println("\n=== A. Objet simple ===");
    {
        const uin::Traceur &ref = uin::Traceur{"prolongé"};
        (void)ref;
    }

    std::println("\n=== A. Objet dynamique intelligent ===");
    {
        auto p = std::make_unique<uin::Traceur>("dynamique");
    }

    std::println("\n=== B. Construction avec exception ===");
    try {
        Fragile f{true};
    } catch (const std::exception &e) {
        std::println("exception : {}", e.what());
    }

    std::println("\n=== B. Construction normale ===");
    {
        Fragile f{false};
    }

    std::println("\n=== C. Variante 1 : push_back sans reserve ===");
    {
        std::vector<uin::Traceur> v;
        v.push_back(uin::Traceur{"A"});
        v.push_back(uin::Traceur{"B"});
        v.push_back(uin::Traceur{"C"});
    }

    std::println("\n=== C. Variante 2 : push_back avec reserve ===");
    {
        std::vector<uin::Traceur> v;
        v.reserve(3);
        v.push_back(uin::Traceur{"A"});
        v.push_back(uin::Traceur{"B"});
        v.push_back(uin::Traceur{"C"});
    }

    std::println("\n=== C. Variante 3 : emplace_back sans reserve ===");
    {
        std::vector<uin::Traceur> v;
        v.emplace_back("A");
        v.emplace_back("B");
        v.emplace_back("C");
    }

    std::println("\n=== C. Variante 4 : emplace_back avec reserve ===");
    {
        std::vector<uin::Traceur> v;
        v.reserve(3);
        v.emplace_back("A");
        v.emplace_back("B");
        v.emplace_back("C");
    }
}
