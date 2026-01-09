#ifndef CLIENT_H
#define CLIENT_H

#include <string>
#include <iostream>

class Client {
public:
    Client(const std::string& id,
           const std::string& nom,
           const std::string& prenom);

    const std::string& id() const;
    const std::string& nom() const;
    const std::string& prenom() const;

private:
    std::string id_;
    std::string nom_;
    std::string prenom_;
};

std::ostream& operator<<(std::ostream& os, const Client& c);

#endif
