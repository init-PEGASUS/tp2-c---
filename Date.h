#ifndef DATE_H
#define DATE_H

class Date {
public:
    Date(int jour = 1, int mois = 1, int annee = 2000);

    int jour() const;
    int mois() const;
    int annee() const;

    bool valide() const;

private:
    int jour_;
    int mois_;
    int annee_;

    int nbJoursDansMois(int mois, int annee) const;
    bool estBissextile(int annee) const;
};

#endif
