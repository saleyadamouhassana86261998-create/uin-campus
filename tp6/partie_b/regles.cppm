module;

#define SEUIL 10.0

export module regles;

export namespace uin {
    constexpr double seuilValidation = SEUIL;

    bool estAdmis(double note) {
        return note >= seuilValidation;
    }
}

namespace uin {
    int fonctionPrivee() {
        return 100;
    }
}

