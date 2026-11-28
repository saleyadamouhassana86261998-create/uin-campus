#include "uincampus/calculs.hpp"

#include <cmath>

namespace uin {

double arrondir(double valeur, int decimales)
{
    double facteur = std::pow(10.0, decimales);
    return std::round(valeur * facteur) / facteur;
}

double racineCarree(double valeur)
{
    return std::sqrt(valeur);
}

double puissance(double base, double exposant)
{
    return std::pow(base, exposant);
}

} // namespace uin
