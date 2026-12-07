#include "uincampus/notificateur.hpp"

#include <format>
#include <memory>
#include <print>
#include <string_view>
#include <vector>

int main() {
    std::vector<std::unique_ptr<uin::Notificateur>> notifications;

    notifications.push_back(std::make_unique<uin::NotificateurSMS>());
    notifications.push_back(std::make_unique<uin::NotificateurCourriel>());

    constexpr std::string_view message = "UIN : les résultats sont disponibles.";

    for (const auto &n : notifications) {
        try {
            if (n->canal() == "SMS") {
                n->envoyer("+22790123456", message);
                n->envoyer("90123456", message);
            } else {
                n->envoyer("a.moussa@etudiant.uin.ne", message);
                n->envoyer("adresse-invalide", message);
            }
        } catch (const std::exception &e) {
            std::println("Échec : {}", e.what());
        }
    }

    std::println("\nStatistiques :");
    for (const auto &n : notifications) {
        std::println(" {} : {} envoi(s)", n->canal(), n->nombreEnvois());
    }

    std::println("\nAccusés de réception :");
    for (const auto &n : notifications) {
        const auto *accuse = dynamic_cast<const uin::AvecAccuseReception *>(n.get());

        if (accuse != nullptr) {
            std::println(" {} : reçu = {}", n->canal(),
                         accuse->accuseRecu("a.moussa@etudiant.uin.ne"));
        } else {
            std::println(" {} : non pris en charge", n->canal());
        }
    }

    return 0;
}
