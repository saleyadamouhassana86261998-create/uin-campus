#pragma once

#include "uincampus/note.hpp"

#include <cstddef>
#include <span>
#include <string_view>

namespace uin {

class ModeEvaluation {
  public:
    virtual ~ModeEvaluation() = default;

    [[nodiscard]] virtual std::string_view nomMode() const = 0;
    [[nodiscard]] virtual std::string_view description() const = 0;
    [[nodiscard]] virtual std::size_t nombreEpreuves() const = 0;
    [[nodiscard]] virtual std::string_view libelleEpreuve(std::size_t indice) const = 0;

    [[nodiscard]] Note noteFinale(std::span<const Note> epreuves) const;

  protected:
    virtual void valider(std::span<const Note> epreuves) const = 0;
    [[nodiscard]] virtual double calculer(std::span<const Note> epreuves) const = 0;
};

class ExamenSeul final : public ModeEvaluation {
  public:
    [[nodiscard]] std::string_view nomMode() const override {
        return "Examen seul";
    }

    [[nodiscard]] std::string_view description() const override {
        return "100 % examen";
    }

    [[nodiscard]] std::size_t nombreEpreuves() const override {
        return 1;
    }

    [[nodiscard]] std::string_view libelleEpreuve(std::size_t indice) const override;

  protected:
    void valider(std::span<const Note> epreuves) const override;
    [[nodiscard]] double calculer(std::span<const Note> epreuves) const override;
};

class ControleContinuExamen final : public ModeEvaluation {
  public:
    explicit ControleContinuExamen(double poidsCC = 0.40);

    [[nodiscard]] std::string_view nomMode() const override {
        return "Contrôle continu + examen";
    }

    [[nodiscard]] std::string_view description() const override {
        return "Contrôle continu + examen";
    }

    [[nodiscard]] std::size_t nombreEpreuves() const override {
        return 2;
    }

    [[nodiscard]] std::string_view libelleEpreuve(std::size_t indice) const override;

  protected:
    void valider(std::span<const Note> epreuves) const override;
    [[nodiscard]] double calculer(std::span<const Note> epreuves) const override;

  private:
    double poidsCC_;
};

class MoyenneDevoirs final : public ModeEvaluation {
  public:
    explicit MoyenneDevoirs(std::size_t nombre = 3);

    [[nodiscard]] std::string_view nomMode() const override {
        return "Moyenne des devoirs";
    }

    [[nodiscard]] std::string_view description() const override {
        return "Moyenne des devoirs";
    }

    [[nodiscard]] std::size_t nombreEpreuves() const override {
        return nombre_;
    }

    [[nodiscard]] std::string_view libelleEpreuve(std::size_t indice) const override;

  protected:
    void valider(std::span<const Note> epreuves) const override;
    [[nodiscard]] double calculer(std::span<const Note> epreuves) const override;

  private:
    std::size_t nombre_;
};

} // namespace uin
