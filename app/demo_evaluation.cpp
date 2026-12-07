#include "uincampus/evaluation.hpp"
#include <print>

int main() {
    uin::ExamenSeul examen{15.0};
    uin::ControleContinuExamen controle{10.0, 15.0, 0.40};
    uin::MoyenneDevoirs devoirs{12.0, 14.0, 16.0};

    std::println("=== Modes d'évaluation UIN ===");
    std::println("{} : {:.2f}/20", examen.nomMode(), examen.calculerNoteFinale());
    std::println("{} : {:.2f}/20", controle.nomMode(), controle.calculerNoteFinale());
    std::println("{} : {:.2f}/20", devoirs.nomMode(), devoirs.calculerNoteFinale());

    return 0;
}
