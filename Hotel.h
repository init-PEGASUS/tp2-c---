#ifndef HOTEL_H
#define HOTEL_H

#include <string>
#include <vector>
#include <iostream>
#include "Chambre.h"

class Hotel {
public:
    Hotel(const std::string& id, const std::string& nom, const std::string& ville);

    const std::string& id() const;
    const std::string& nom() const;
    const std::string& ville() const;

    const std::vector<Chambre>& chambres() const;

    void ajouterChambre(const Chambre& c);
    bool supprimerChambre(int numero);

private:
    std::string id_;
    std::string nom_;
    std::string ville_;
    std::vector<Chambre> chambres_;
};

std::ostream& operator<<(std::ostream& os, const Hotel& h);

#endif
