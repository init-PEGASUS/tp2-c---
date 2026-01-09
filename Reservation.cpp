#include "Reservation.h"

Reservation::Reservation(const Date& debut, int nbNuits,
                         const std::string& idHotel,
                         int numeroChambre,
                         const std::string& idClient,
                         double prixParNuit)
    : debut_(debut),
      nbNuits_(nbNuits),
      idHotel_(idHotel),
      numeroChambre_(numeroChambre),
      idClient_(idClient),
      total_(0.0)
{
    if (!debut_.valide()) nbNuits_ = 0;
    if (nbNuits_ < 1) nbNuits_ = 1;
    total_ = calculTotal(nbNuits_, prixParNuit);
}

double Reservation::calculTotal(int nbNuits, double prixParNuit) const {
    return nbNuits * prixParNuit;
}

const Date& Reservation::debut() const { return debut_; }
int Reservation::nbNuits() const { return nbNuits_; }
const std::string& Reservation::idHotel() const { return idHotel_; }
int Reservation::numeroChambre() const { return numeroChambre_; }
const std::string& Reservation::idClient() const { return idClient_; }
double Reservation::total() const { return total_; }

void Reservation::modifierSejour(const Date& nouveauDebut, int nouveauNbNuits, double prixParNuit) {
    if (nouveauDebut.valide() && nouveauNbNuits > 0) {
        debut_ = nouveauDebut;
        nbNuits_ = nouveauNbNuits;
        total_ = calculTotal(nbNuits_, prixParNuit);
    }
}

std::ostream& operator<<(std::ostream& os, const Reservation& r) {
    os << "Reservation: Client=" << r.idClient()
       << " | Hotel=" << r.idHotel()
       << " | Chambre=" << r.numeroChambre()
       << " | Debut=" << r.debut().jour() << "/" << r.debut().mois() << "/" << r.debut().annee()
       << " | Nuits=" << r.nbNuits()
       << " | Total=" << r.total() << "€";
    return os;
}
