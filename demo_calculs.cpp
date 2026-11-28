#include "uincampus/calculs.hpp"

#include <iostream>

int main()
{
    std::cout << "Arrondi : "
              << uin::arrondir(12.345, 2) << '\n';

    std::cout << "Racine carree : "
              << uin::racineCarree(25) << '\n';

    std::cout << "Puissance : "
              << uin::puissance(2, 3) << '\n';

    return 0;
}
