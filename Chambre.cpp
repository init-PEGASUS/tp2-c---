#include "Chambre.h"

Chambre::Chambre(int numero, const std::string& type, double prixParNuit)
    : numero_(numero), type_(type), prixParNuit_(prixParNuit)
{
    if (numero_ <= 0) numero_ = 1;
    if (prixParNuit_ < 0) prixParNuit_ = 0;
}

int Chambre::numero() const { return numero_; }
const std::string& Chambre::type() const { return type_; }
double Chambre::prixParNuit() const { return prixParNuit_; }

void Chambre::modifierPrix(double nouveauPrix) {
    if (nouveauPrix > 0) prixParNuit_ = nouveauPrix;
}

std::ostream& operator<<(std::ostream& os, const Chambre& ch) {
    os << "Chambre #" << ch.numero()
       << " | Type: " << ch.type()
       << " | Prix/nuit: " << ch.prixParNuit() << "€";
    return os;
}
