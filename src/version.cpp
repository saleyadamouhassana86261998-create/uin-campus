#include "uincampus/version.hpp"
#include "config.hpp"

#include <format>

namespace uin {

std::string_view version() {
    return UIN_VERSION;
}

std::string informationsConstruction() {
    return std::format("Projet : {}\n"
                       "Version : {}\n"
                       "Compilateur : {} {}\n",
                       UIN_PROJECT_NAME, UIN_VERSION, UIN_COMPILER_ID, UIN_COMPILER_VERSION);
}

} // namespace uin
