import regles;
#include <iostream>

int main() {
    double note = 14.0;

    std::cout << "Seuil : " << uin::seuilValidation << '\n';

    if (uin::estAdmis(note)) {
        std::cout << "Bien ! Etudiant admis." << '\n';
    } else {
        std::cout << "Etudiant non admis." << '\n';
    }

    return 0;
}
