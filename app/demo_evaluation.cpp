#include "uincampus/evaluation.hpp"

#include <array>
#include <print>

int main() {
    using namespace uin;

    ExamenSeul examen;
    ControleContinuExamen controle{0.40};
    MoyenneDevoirs devoirs{3};

    const std::array notesExamen{Note{15.0}};

    const std::array notesControle{Note{10.0}, Note{15.0}};

    const std::array notesDevoirs{Note{12.0}, Note{14.0}, Note{16.0}};

    std::println("{} : {:.2f}/20", examen.nomMode(), examen.noteFinale(notesExamen));

    std::println("{} : {:.2f}/20", controle.nomMode(), controle.noteFinale(notesControle));

    std::println("{} : {:.2f}/20", devoirs.nomMode(), devoirs.noteFinale(notesDevoirs));

    return 0;
}
