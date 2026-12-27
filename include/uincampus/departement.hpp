#pragma once

#include "uincampus/enseignant.hpp"

#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

class Departement;

class Filiere {
  public:
    Filiere(std::string nom,
            std::weak_ptr<const Departement> departement,
            std::weak_ptr<const Enseignant> responsable);

    [[nodiscard]] std::string description() const;

  private:
    std::string nom_;
    std::weak_ptr<const Departement> departement_;
    std::weak_ptr<const Enseignant> responsable_;
};

class Departement : public std::enable_shared_from_this<Departement> {
  public:
    [[nodiscard]] static std::shared_ptr<Departement> creer(std::string nom);

    [[nodiscard]] const std::string& nom() const {
        return nom_;
    }

    [[nodiscard]] std::shared_ptr<const Enseignant>
    recruter(EtatCivil etatCivil, Grade grade, std::string specialite);

    void seSeparerDe(std::string_view nom);

    [[nodiscard]] Filiere& ouvrirFiliere(
        std::string nom,
        std::shared_ptr<const Enseignant> responsable);

    void afficher() const;

  private:
    explicit Departement(std::string nom);

    std::string nom_;
    std::vector<std::shared_ptr<const Enseignant>> enseignants_;
    std::vector<std::unique_ptr<Filiere>> filieres_;
};

} // namespace uin
