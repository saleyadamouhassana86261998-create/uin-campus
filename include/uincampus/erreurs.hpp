#pragma once

#include <stdexcept>
#include <string>

namespace uin {

class ErreurUIN : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class ConflitDonnees : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

class CapaciteAtteinte : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

class SaisieInterrompue : public ErreurUIN {
public:
    SaisieInterrompue()
        : ErreurUIN{"Saisie interrompue : fin de l'entrée."} {}
};

} // namespace uin
