#include "uincampus/saisie.hpp"
#include <print>

int main() {
    const double note = uin::saisirNoteFinale("Entrez votre note finale : ");
    std::println("Note finale saisie : {:.2f}/20", note);
    return 0;
}
