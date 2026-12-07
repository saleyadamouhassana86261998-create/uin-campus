#pragma once

#include <initializer_list>
#include <string_view>
#include <vector>

namespace uin {

class ModeEvaluation {
  public:
    virtual ~ModeEvaluation() = default;

    [[nodiscard]] double calculerNoteFinale() const;

    [[nodiscard]] virtual std::string_view nomMode() const = 0;

  protected:
    virtual void valider() const = 0;
    [[nodiscard]] virtual double calculer() const = 0;
};

class ExamenSeul final : public ModeEvaluation {
  public:
    explicit ExamenSeul(double examen);

    [[nodiscard]] std::string_view nomMode() const override {
        return "Examen seul";
    }

  private:
    void valider() const override;
    [[nodiscard]] double calculer() const override;

    double examen_;
};

class ControleContinuExamen final : public ModeEvaluation {
  public:
    ControleContinuExamen(double controleContinu, double examen, double poidsCC);

    [[nodiscard]] std::string_view nomMode() const override {
        return "Contrôle continu + examen";
    }

  private:
    void valider() const override;
    [[nodiscard]] double calculer() const override;

    double controleContinu_;
    double examen_;
    double poidsCC_;
};

class MoyenneDevoirs final : public ModeEvaluation {
  public:
    MoyenneDevoirs(std::initializer_list<double> devoirs);

    [[nodiscard]] std::string_view nomMode() const override {
        return "Moyenne des devoirs";
    }

  private:
    void valider() const override;
    [[nodiscard]] double calculer() const override;

    std::vector<double> devoirs_;
};

} // namespace uin
