#include "Client.h"

Client::Client(const std::string& id,
               const std::string& nom,
               const std::string& prenom)
    : id_(id), nom_(nom), prenom_(prenom)
{
}

const std::string& Client::id() const { return id_; }
const std::string& Client::nom() const { return nom_; }
const std::string& Client::prenom() const { return prenom_; }

std::ostream& operator<<(std::ostream& os, const Client& c) {
    os << "Client [" << c.id() << "] : " << c.prenom() << " " << c.nom();
    return os;
}
