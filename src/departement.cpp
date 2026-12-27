#include "uincampus/departement.hpp"

#include <algorithm>
#include <format>
#include <print>
#include <stdexcept>
#include <utility>

namespace uin {

Filiere::Filiere(std::string nom,
                 std::weak_ptr<const Departement> departement,
                 std::weak_ptr<const Enseignant> responsable)
    : nom_{std::move(nom)},
      departement_{std::move(departement)},
      responsable_{std::move(responsable)} {
    if (nom_.empty()) {
        throw std::invalid_argument("Le nom de la filière est obligatoire");
    }
}

std::string Filiere::description() const {
    const auto departement = departement_.lock();

    if (!departement) {
        return std::format("Filière {} — sans département", nom_);
    }

    const auto responsable = responsable_.lock();

    const std::string nomResponsable =
        responsable ? responsable->nomComplet() : "poste vacant";

    return std::format("Filière {} ({}) — responsable : {}",
                       nom_, departement->nom(), nomResponsable);
}

Departement::Departement(std::string nom) : nom_{std::move(nom)} {
    if (nom_.empty()) {
        throw std::invalid_argument("Le nom du département est obligatoire");
    }
}

std::shared_ptr<Departement> Departement::creer(std::string nom) {
    return std::shared_ptr<Departement>(new Departement{std::move(nom)});
}

std::shared_ptr<const Enseignant>
Departement::recruter(EtatCivil etatCivil, Grade grade, std::string specialite) {
    auto enseignant = std::make_shared<Enseignant>(
        std::move(etatCivil), grade, std::move(specialite));

    enseignants_.push_back(enseignant);
    return enseignant;
}

void Departement::seSeparerDe(std::string_view nom) {
    const auto it = std::ranges::find_if(
        enseignants_,
        [nom](const auto& enseignant) {
            return enseignant->nom() == nom;
        });

    if (it != enseignants_.end()) {
        enseignants_.erase(it);
    }
}

Filiere& Departement::ouvrirFiliere(
    std::string nom,
    std::shared_ptr<const Enseignant> responsable) {

    auto filiere = std::make_unique<Filiere>(
        std::move(nom), weak_from_this(), responsable);

    Filiere& reference = *filiere;
    filieres_.push_back(std::move(filiere));

    return reference;
}

void Departement::afficher() const {
    std::println("Département {} : {} enseignant(s)",
                 nom_, enseignants_.size());

    for (const auto& filiere : filieres_) {
        std::println(" {}", filiere->description());
    }
}

} // namespace uin
