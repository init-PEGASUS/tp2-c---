#ifndef RESERVATION_H
#define RESERVATION_H

#include <string>
#include <iostream>
#include "Date.h"

class Reservation {
public:
    Reservation(const Date& debut, int nbNuits,
                const std::string& idHotel,
                int numeroChambre,
                const std::string& idClient,
                double prixParNuit);

    const Date& debut() const;
    int nbNuits() const;
    const std::string& idHotel() const;
    int numeroChambre() const;
    const std::string& idClient() const;
    double total() const;

    void modifierSejour(const Date& nouveauDebut, int nouveauNbNuits, double prixParNuit);

private:
    Date debut_;
    int nbNuits_;
    std::string idHotel_;
    int numeroChambre_;
    std::string idClient_;
    double total_;

    double calculTotal(int nbNuits, double prixParNuit) const;
};

std::ostream& operator<<(std::ostream& os, const Reservation& r);

#endif
