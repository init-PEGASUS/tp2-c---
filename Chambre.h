#ifndef CHAMBRE_H
#define CHAMBRE_H

#include <string>
#include <iostream>

class Chambre {
public:
    Chambre(int numero, const std::string& type, double prixParNuit);

    int numero() const;
    const std::string& type() const;
    double prixParNuit() const;

    void modifierPrix(double nouveauPrix);

private:
    int numero_;
    std::string type_;
    double prixParNuit_;
};

std::ostream& operator<<(std::ostream& os, const Chambre& ch);

#endif
