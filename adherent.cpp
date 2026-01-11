// adherent.cpp
#include "adherent.h"
#include <iostream>
#include <iomanip>

using namespace std;

Adherent::Adherent() : actif(true) {
    dateInscription = time(0);
}

Adherent::Adherent(string nom, string prenom, string email, string telephone)
    : nom(nom), prenom(prenom), email(email), telephone(telephone), actif(true) {
    dateInscription = time(0);
}

// Getters
string Adherent::getId() const { return id; }
string Adherent::getNom() const { return nom; }
string Adherent::getPrenom() const { return prenom; }
string Adherent::getEmail() const { return email; }
string Adherent::getTelephone() const { return telephone; }
time_t Adherent::getDateInscription() const { return dateInscription; }
bool Adherent::isActif() const { return actif; }

// Setters
void Adherent::setId(const string& id) { this->id = id; }
void Adherent::setNom(const string& nom) { this->nom = nom; }
void Adherent::setPrenom(const string& prenom) { this->prenom = prenom; }
void Adherent::setEmail(const string& email) { this->email = email; }
void Adherent::setTelephone(const string& telephone) { this->telephone = telephone; }
void Adherent::setActif(bool actif) { this->actif = actif; }
void Adherent::setDateInscription(time_t date) {
    this->dateInscription = date;
}

void Adherent::desabonner() {
    actif = false;
}

void Adherent::afficher() const {
    cout << "| ID: " << left << setw(32) << id << "|" << endl;
    cout << "| Nom: " << left << setw(31) << nom << "|" << endl;
    cout << "| Prenom: " << left << setw(28) << prenom << "|" << endl;
    cout << "| Email: " << left << setw(29) << email << "|" << endl;
    cout << "| Telephone: " << left << setw(25) << telephone << "|" << endl;

    char buffer[80];
    struct tm* timeinfo = localtime(&dateInscription);
    strftime(buffer, 80, "%d/%m/%Y", timeinfo);
    cout << "| Date inscription: " << left << setw(18) << buffer << "|" << endl;
    cout << "| Statut: " << left << setw(28) << (actif ? "ACTIF" : "DESABONNE") << "|" << endl;
}
