#include "uincampus/note.hpp"

#include <format>
#include <iostream>

using namespace uin;

int main() {
    Note n1{12.5};
    Note n2{15.0};

    std::cout << "=== TEST DES NOTES ===\n";

    std::cout << "Note 1 : " << n1 << '\n';
    std::cout << "Note 2 : " << n2 << '\n';

    std::cout << "Note 1 < Note 2 : " << std::boolalpha << (n1 < n2) << '\n';

    std::cout << "Note formatee : " << std::format("{:.2f}", n1) << '\n';

    Note n3 = 16.5_note;
    std::cout << "Litteral _note : " << n3 << '\n';

    return 0;
}
