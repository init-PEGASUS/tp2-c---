#include "Hotel.h"

Hotel::Hotel(const std::string& id, const std::string& nom, const std::string& ville)
    : id_(id), nom_(nom), ville_(ville)
{
}

const std::string& Hotel::id() const { return id_; }
const std::string& Hotel::nom() const { return nom_; }
const std::string& Hotel::ville() const { return ville_; }

const std::vector<Chambre>& Hotel::chambres() const { return chambres_; }

void Hotel::ajouterChambre(const Chambre& c) {
    chambres_.push_back(c);
}

bool Hotel::supprimerChambre(int numero) {
    for (size_t i = 0; i < chambres_.size(); ++i) {
        if (chambres_[i].numero() == numero) {
            chambres_.erase(chambres_.begin() + i);
            return true;
        }
    }
    return false;
}

std::ostream& operator<<(std::ostream& os, const Hotel& h) {
    os << "Hotel [" << h.id() << "] " << h.nom()
       << " (" << h.ville() << ")\n";
    os << "Chambres:\n";
    for (const auto& c : h.chambres()) {
        os << "  - " << c << "\n";
    }
    return os;
}
