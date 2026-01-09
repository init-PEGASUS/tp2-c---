#include "Date.h"
#include <iostream>

Date::Date(int jour, int mois, int annee)
    : jour_(jour), mois_(mois), annee_(annee)
{
    if (!valide()) {
        std::cout << "Date invalide -> 01/01/2000\n";
        jour_ = 1; mois_ = 1; annee_ = 2000;
    }
}

int Date::jour() const { return jour_; }
int Date::mois() const { return mois_; }
int Date::annee() const { return annee_; }

bool Date::estBissextile(int annee) const {
    if (annee % 400 == 0) return true;
    if (annee % 100 == 0) return false;
    return (annee % 4 == 0);
}

int Date::nbJoursDansMois(int mois, int annee) const {
    if (mois == 2) return estBissextile(annee) ? 29 : 28;
    if (mois == 4 || mois == 6 || mois == 9 || mois == 11) return 30;
    return 31;
}

bool Date::valide() const {
    if (annee_ < 0) return false;
    if (mois_ < 1 || mois_ > 12) return false;
    int maxJ = nbJoursDansMois(mois_, annee_);
    if (jour_ < 1 || jour_ > maxJ) return false;
    return true;
}
