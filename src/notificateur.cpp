#include "uincampus/notificateur.hpp"

#include <algorithm>
#include <format>
#include <print>
#include <stdexcept>
#include <string>

namespace uin {

void Notificateur::envoyer(std::string_view destinataire, std::string_view message) {
    if (message.empty()) {
        throw std::invalid_argument("Le message est vide.");
    }

    if (!destinataireValide(destinataire)) {
        throw std::invalid_argument(
            std::format("Destinataire invalide pour {} : {}", canal(), destinataire));
    }

    transmettre(destinataire, message);
    ++nombreEnvois_;
}

bool NotificateurSMS::destinataireValide(std::string_view numero) const {
    return numero.size() == 12 && numero.starts_with("+227") &&
           std::ranges::all_of(numero.substr(4), [](char c) { return c >= '0' && c <= '9'; });
}

void NotificateurSMS::transmettre(std::string_view numero, std::string_view message) {
    std::println("[SMS -> {}] {}", numero, message.substr(0, longueurMax));
}

bool NotificateurCourriel::destinataireValide(std::string_view adresse) const {
    const auto arobase = adresse.find('@');

    return arobase != std::string_view::npos && arobase > 0 &&
           adresse.find('.', arobase + 1) != std::string_view::npos;
}

void NotificateurCourriel::transmettre(std::string_view adresse, std::string_view message) {
    std::println("[Courriel -> {}] {}", adresse, message);
    dernierDestinataire_ = adresse;
}

bool NotificateurCourriel::accuseRecu(std::string_view adresse) const {
    return adresse == dernierDestinataire_;
}

} // namespace uin
