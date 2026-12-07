#pragma once

#include <cstddef>
#include <string>
#include <string_view>

namespace uin {

class Notificateur {
  public:
    virtual ~Notificateur() = default;

    void envoyer(std::string_view destinataire, std::string_view message);
    int nombreEnvois() const {
        return nombreEnvois_;
    }

    virtual std::string_view canal() const = 0;

  protected:
    Notificateur() = default;

  private:
    virtual bool destinataireValide(std::string_view destinataire) const = 0;
    virtual void transmettre(std::string_view destinataire, std::string_view message) = 0;

    int nombreEnvois_{0};
};

class AvecAccuseReception {
  public:
    virtual ~AvecAccuseReception() = default;
    virtual bool accuseRecu(std::string_view destinataire) const = 0;

  protected:
    AvecAccuseReception() = default;
};

class NotificateurSMS final : public Notificateur {
  public:
    std::string_view canal() const override {
        return "SMS";
    }

  private:
    static constexpr std::size_t longueurMax = 160;

    bool destinataireValide(std::string_view numero) const override;
    void transmettre(std::string_view numero, std::string_view message) override;
};

class NotificateurCourriel final : public Notificateur, public AvecAccuseReception {
  public:
    std::string_view canal() const override {
        return "Courriel";
    }

    bool accuseRecu(std::string_view adresse) const override;

  private:
    bool destinataireValide(std::string_view adresse) const override;
    void transmettre(std::string_view adresse, std::string_view message) override;

    std::string dernierDestinataire_;
};

} // namespace uin
