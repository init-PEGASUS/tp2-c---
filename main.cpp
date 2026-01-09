#include <iostream>
#include <vector>
#include <string>
#include "Hotel.h"
#include "Client.h"
#include "Reservation.h"
#include "Date.h"


int findClientIndex(const std::vector<Client>& clients, const std::string& id) {
    for (size_t i = 0; i < clients.size(); ++i) {
        if (clients[i].id() == id) return (int)i;
    }
    return -1;
}

double findPriceByRoomNumber(const Hotel& hotel, int numeroChambre) {
    for (const auto& ch : hotel.chambres()) {
        if (ch.numero() == numeroChambre) return ch.prixParNuit();
    }
    return 0.0;
}

bool isRoomAlreadyReserved(const std::vector<Reservation>& reservations, int numeroChambre) {
    for (const auto& r : reservations) {
        if (r.numeroChambre() == numeroChambre) return true;
    }
    return false;
}


int findFirstAvailableRoom(const Hotel& hotel,
                           const std::vector<Reservation>& reservations,
                           const std::string& type) {
    for (const auto& ch : hotel.chambres()) {
        if (ch.type() == type) {
            if (!isRoomAlreadyReserved(reservations, ch.numero())) {
                return ch.numero();
            }
        }
    }
    return -1;
}

void showAllReservations(const std::vector<Reservation>& reservations) {
    if (reservations.empty()) {
        std::cout << "Aucune reservation.\n";
        return;
    }
    for (size_t i = 0; i < reservations.size(); ++i) {
        std::cout << "[" << i << "] " << reservations[i] << "\n";
    }
}

void showReservationsByClient(const std::vector<Reservation>& reservations, const std::string& idClient) {
    bool found = false;
    for (const auto& r : reservations) {
        if (r.idClient() == idClient) {
            std::cout << r << "\n";
            found = true;
        }
    }
    if (!found) std::cout << "Aucune reservation pour ce client.\n";
}


int main() {
    Hotel hotel("OCEAN11", "Le Bellagio", "Las Vegas");

    hotel.ajouterChambre(Chambre(101, "Single", 100));
    hotel.ajouterChambre(Chambre(102, "Single", 100));
    hotel.ajouterChambre(Chambre(103, "Single", 100));
    hotel.ajouterChambre(Chambre(201, "Double", 125));
    hotel.ajouterChambre(Chambre(202, "Double", 125));
    hotel.ajouterChambre(Chambre(203, "Double", 125));
    hotel.ajouterChambre(Chambre(204, "Double", 125));
    hotel.ajouterChambre(Chambre(205, "Double", 125));

    hotel.ajouterChambre(Chambre(301, "Suite", 210));
    hotel.ajouterChambre(Chambre(302, "Suite", 210));

    std::cout << "=== HOTEL ===\n";
    std::cout << hotel << "\n";
    std::vector<Client> clients;
    clients.push_back(Client("dginhac", "Ginhac", "Dominique"));
    clients.push_back(Client("ilyas", "ENj", "Ilyas"));
    clients.push_back(Client("john", "Doe", "John"));

    std::cout << "=== CLIENTS ===\n";
    for (const auto& c : clients) {
        std::cout << c << "\n";
    }

    std::vector<Reservation> reservations;

    while (true) {
        std::cout << "\n===== MENU =====\n";
        std::cout << "1) Creer une reservation\n";
        std::cout << "2) Afficher toutes les reservations\n";
        std::cout << "3) Afficher une reservation (par numero)\n";
        std::cout << "4) Afficher reservations d'un client\n";
        std::cout << "5) Modifier une reservation\n";
        std::cout << "6) Annuler une reservation\n";
        std::cout << "0) Quitter\n";
        std::cout << "Choix : ";

        int choix;
        std::cin >> choix;

        if (choix == 0) break;

        if (choix == 1) {
            std::string idClient;
            std::cout << "ID client : ";
            std::cin >> idClient;

            int idx = findClientIndex(clients, idClient);

            if (idx == -1) {
                std::string nom, prenom;
                std::cout << "Client introuvable -> creation.\n";
                std::cout << "Nom : ";
                std::cin >> nom;
                std::cout << "Prenom : ";
                std::cin >> prenom;

                clients.push_back(Client(idClient, nom, prenom));
                idx = (int)clients.size() - 1;
            }

            std::cout << "Client choisi : " << clients[idx] << "\n";

            int j, m, a;
            int nuits;
            Date debut;

            do {
                std::cout << "Date debut (j m a) : ";
                std::cin >> j >> m >> a;
                debut = Date(j, m, a);
            } while (!debut.valide());

            do {
                std::cout << "Nombre de nuits : ";
                std::cin >> nuits;
            } while (nuits <= 0);

            std::string type;
            std::cout << "Type chambre (Single/Double/Suite) : ";
            std::cin >> type;

            int numero = findFirstAvailableRoom(hotel, reservations, type);

            if (numero == -1) {
                std::cout << "Aucune chambre disponible de ce type.\n";
                continue;
            }

            double prixNuit = findPriceByRoomNumber(hotel, numero);

            std::cout << "Chambre selectionnee : " << numero
                      << " | Prix/nuit = " << prixNuit << "€\n";

            double total = nuits * prixNuit;
            std::cout << "Prix total exact = " << total << "€\n";

            Reservation r(debut, nuits, hotel.id(), numero, idClient, prixNuit);
            reservations.push_back(r);

            std::cout << "Reservation creee :\n";
            std::cout << reservations.back() << "\n";
        }

        else if (choix == 2) {
            showAllReservations(reservations);
        }

        
        else if (choix == 3) {
            int num;
            std::cout << "Numero reservation : ";
            std::cin >> num;

            if (num >= 0 && num < (int)reservations.size()) {
                std::cout << reservations[num] << "\n";
            } else {
                std::cout << "Numero invalide.\n";
            }
        }

    
        else if (choix == 4) {
            std::string id;
            std::cout << "ID client : ";
            std::cin >> id;
            showReservationsByClient(reservations, id);
        }

        else if (choix == 5) {
            int num;
            std::cout << "Numero reservation a modifier : ";
            std::cin >> num;

            if (num < 0 || num >= (int)reservations.size()) {
                std::cout << "Numero invalide.\n";
                continue;
            }

            int j, m, a, nuits;
            std::cout << "Nouvelle date (j m a) : ";
            std::cin >> j >> m >> a;

            Date newDebut(j, m, a);
            if (!newDebut.valide()) {
                std::cout << "Date invalide.\n";
                continue;
            }

            std::cout << "Nouveau nombre de nuits : ";
            std::cin >> nuits;
            if (nuits <= 0) {
                std::cout << "Nuits invalide.\n";
                continue;
            }

            int room = reservations[num].numeroChambre();
            double prixNuit = findPriceByRoomNumber(hotel, room);

            reservations[num].modifierSejour(newDebut, nuits, prixNuit);
            std::cout << "Reservation modifiee :\n";
            std::cout << reservations[num] << "\n";
        }

        
        else if (choix == 6) {
            int num;
            std::cout << "Numero reservation a annuler : ";
            std::cin >> num;

            if (num >= 0 && num < (int)reservations.size()) {
                reservations.erase(reservations.begin() + num);
                std::cout << "Reservation annulee.\n";
            } else {
                std::cout << "Numero invalide.\n";
            }
        }

        else {
            std::cout << "Choix invalide.\n";
        }
    }

    std::cout << "Fin du programme.\n";
    return 0;
}
