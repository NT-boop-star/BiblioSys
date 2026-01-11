// Livre.cpp
#include "livre.h"
#include <iostream>
#include <iomanip>

using namespace std;

Livre::Livre() : annee(0), disponible(true) {}

Livre::Livre(string titre, string auteur, string isbn, int annee)
    : titre(titre), auteur(auteur), isbn(isbn), annee(annee), disponible(true) {}

// Getters
string Livre::getId() const { return id; }
string Livre::getTitre() const { return titre; }
string Livre::getAuteur() const { return auteur; }
string Livre::getIsbn() const { return isbn; }
int Livre::getAnnee() const { return annee; }
bool Livre::isDisponible() const { return disponible; }

// Setters
void Livre::setId(const string& id) { this->id = id; }
void Livre::setTitre(const string& titre) { this->titre = titre; }
void Livre::setAuteur(const string& auteur) { this->auteur = auteur; }
void Livre::setIsbn(const string& isbn) { this->isbn = isbn; }
void Livre::setAnnee(int annee) { this->annee = annee; }
void Livre::setDisponible(bool disponible) { this->disponible = disponible; }

void Livre::afficher() const {

    cout << "| ID: " << left << setw(34) << id << "|" << endl;
    cout << "| Titre: " << left << setw(31) << titre << "|" << endl;
    cout << "| Auteur: " << left << setw(30) << auteur << "|" << endl;
    cout << "| ISBN: " << left << setw(32) << isbn << "|" << endl;
    cout << "| Annee: " << left << setw(31) << annee << "|" << endl;
    cout << "| Statut: " << left << setw(29) << (disponible ? "DISPONIBLE" : "EMPRUNTE") << "|" << endl;

}
