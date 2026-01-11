// Emprunt.cpp
#include "emprunt.h"
#include <iostream>
#include <iomanip>

using namespace std;

Emprunt::Emprunt() : dateEmprunt(0), dateRetourPrevu(0), dateRetourEffectif(0), retourne(false) {}

Emprunt::Emprunt(string idAdherent, string idLivre)
    : idAdherent(idAdherent), idLivre(idLivre), retourne(false) {
    dateEmprunt = time(0);
    // Date de retour prévue : 10 jours après l'emprunt
    dateRetourPrevu = dateEmprunt + (10 * 24 * 60 * 60);
    dateRetourEffectif = 0;
}

// Getters
string Emprunt::getId() const { return id; }
string Emprunt::getIdAdherent() const { return idAdherent; }
string Emprunt::getIdLivre() const { return idLivre; }
time_t Emprunt::getDateEmprunt() const { return dateEmprunt; }
time_t Emprunt::getDateRetourPrevu() const { return dateRetourPrevu; }
time_t Emprunt::getDateRetourEffectif() const { return dateRetourEffectif; }
bool Emprunt::isRetourne() const { return retourne; }

// Setters
void Emprunt::setId(const string& id) { this->id = id; }
void Emprunt::setIdAdherent(const string& idAdherent) { this->idAdherent = idAdherent; }
void Emprunt::setIdLivre(const string& idLivre) { this->idLivre = idLivre; }
void Emprunt::setDateEmprunt(time_t date) {
    this->dateEmprunt = date;
}

void Emprunt::setDateRetourPrevu(time_t date) {
    this->dateRetourPrevu = date;
}

void Emprunt::setDateRetourEffectif(time_t date) {
    this->dateRetourEffectif = date;
}

void Emprunt::setRetourne(bool retourne) {
    this->retourne = retourne;
}

void Emprunt::marquerRetourne() {
    retourne = true;
    dateRetourEffectif = time(0);
}

bool Emprunt::estEnRetard() const {
    if (retourne) return false;
    time_t maintenant = time(0);
    return maintenant > dateRetourPrevu;
}

int Emprunt::joursRetard() const {
    if (!estEnRetard()) return 0;
    time_t maintenant = time(0);
    return (int)((maintenant - dateRetourPrevu) / (24 * 60 * 60));
}

void Emprunt::afficher() const {
    cout << "+----------------------------------------+" << endl;
    cout << "| ID Emprunt: " << left << setw(26) << id << "|" << endl;
    cout << "| ID Adherent: " << left << setw(25) << idAdherent << "|" << endl;
    cout << "| ID Livre: " << left << setw(28) << idLivre << "|" << endl;

    // Formatage des dates
    char buffer[80];
    struct tm* timeinfo;

    timeinfo = localtime(&dateEmprunt);
    strftime(buffer, 80, "%d/%m/%Y", timeinfo);
    cout << "| Date emprunt: " << left << setw(24) << buffer << "|" << endl;

    timeinfo = localtime(&dateRetourPrevu);
    strftime(buffer, 80, "%d/%m/%Y", timeinfo);
    cout << "| Date retour prevu: " << left << setw(19) << buffer << "|" << endl;

    if (retourne) {
        timeinfo = localtime(&dateRetourEffectif);
        strftime(buffer, 80, "%d/%m/%Y", timeinfo);
        cout << "| Date retour effectif: " << left << setw(16) << buffer << "|" << endl;
        cout << "| Statut: " << left << setw(30) << "RETOURNE" << "|" << endl;
    } else if (estEnRetard()) {
        cout << "| Statut: " << left << setw(30) << "EN RETARD" << "|" << endl;
        cout << "| Jours de retard: " << left << setw(21) << joursRetard() << "|" << endl;
    } else {
        cout << "| Statut: " << left << setw(30) << "EN COURS" << "|" << endl;
    }

    cout << "+----------------------------------------+" << endl;
}
