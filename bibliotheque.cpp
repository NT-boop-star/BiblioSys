// Bibliotheque.cpp
#include "bibliotheque.h"
#include <iostream>
#include <sstream>
#include <algorithm>

using namespace std;

Bibliotheque::Bibliotheque() : compteurAdherents(0), compteurLivres(0), compteurEmprunts(0) {
    // Constructeur simple sans affichage
}

// ===== GÉNÉRATEURS D'ID =====
string Bibliotheque::genererIdAdherent() {
    compteurAdherents++;
    stringstream ss;
    ss << "ADH" << compteurAdherents;
    return ss.str();
}

string Bibliotheque::genererIdLivre() {
    compteurLivres++;
    stringstream ss;
    ss << "LIV" << compteurLivres;
    return ss.str();
}

string Bibliotheque::genererIdEmprunt() {
    compteurEmprunts++;
    stringstream ss;
    ss << "EMP" << compteurEmprunts;
    return ss.str();
}

// ===== RECHERCHE =====
Adherent* Bibliotheque::trouverAdherent(const string& id) {
    for (auto& adh : adherents) {
        if (adh.getId() == id) {
            return &adh;
        }
    }
    return nullptr;
}

Livre* Bibliotheque::trouverLivre(const string& id) {
    for (auto& liv : livres) {
        if (liv.getId() == id) {
            return &liv;
        }
    }
    return nullptr;
}

Emprunt* Bibliotheque::trouverEmprunt(const string& id) {
    for (auto& emp : emprunts) {
        if (emp.getId() == id) {
            return &emp;
        }
    }
    return nullptr;
}

// ===== GESTION DES ADHERENTS =====
string Bibliotheque::creerAdherent(const string& nom, const string& prenom,
                                   const string& email, const string& telephone) {
    Adherent adherent(nom, prenom, email, telephone);
    string id = genererIdAdherent();
    adherent.setId(id);
    adherents.push_back(adherent);
    return id;
}

bool Bibliotheque::modifierAdherent(const string& id, const string& nom,
                                    const string& prenom, const string& email,
                                    const string& telephone) {
    Adherent* adherent = trouverAdherent(id);
    if (adherent == nullptr) {
        return false;
    }

    if (!nom.empty()) adherent->setNom(nom);
    if (!prenom.empty()) adherent->setPrenom(prenom);
    if (!email.empty()) adherent->setEmail(email);
    if (!telephone.empty()) adherent->setTelephone(telephone);

    return true;
}

bool Bibliotheque::desabonnerAdherent(const string& id) {
    Adherent* adherent = trouverAdherent(id);
    if (adherent == nullptr) {
        return false;
    }

    if (!adherent->isActif()) {
        return false; // Déjà désabonné
    }

    adherent->desabonner();
    return true;
}

bool Bibliotheque::supprimerAdherent(const string& id) {
    auto it = find_if(adherents.begin(), adherents.end(),
                      [&id](const Adherent& a) { return a.getId() == id; });

    if (it == adherents.end()) {
        return false;
    }

    adherents.erase(it);
    return true;
}

// ===== GESTION DES LIVRES =====
string Bibliotheque::ajouterLivre(const string& titre, const string& auteur,
                                  const string& isbn, int annee) {
    Livre livre(titre, auteur, isbn, annee);
    string id = genererIdLivre();
    livre.setId(id);
    livres.push_back(livre);
    return id;
}

bool Bibliotheque::modifierLivre(const string& id, const string& titre,
                                 const string& auteur, const string& isbn, int annee) {
    Livre* livre = trouverLivre(id);
    if (livre == nullptr) {
        return false;
    }

    if (!titre.empty()) livre->setTitre(titre);
    if (!auteur.empty()) livre->setAuteur(auteur);
    if (!isbn.empty()) livre->setIsbn(isbn);
    if (annee > 0) livre->setAnnee(annee);

    return true;
}

bool Bibliotheque::supprimerLivre(const string& id) {
    auto it = find_if(livres.begin(), livres.end(),
                      [&id](const Livre& l) { return l.getId() == id; });

    if (it == livres.end()) {
        return false;
    }

    livres.erase(it);
    return true;
}

vector<Livre> Bibliotheque::getLivresDisponibles() const {
    vector<Livre> disponibles;
    for (const auto& liv : livres) {
        if (liv.isDisponible()) {
            disponibles.push_back(liv);
        }
    }
    return disponibles;
}

// ===== GESTION DES EMPRUNTS =====
bool Bibliotheque::peutEmprunter(const string& idAdherent, const string& idLivre) const {
    // Vérifier que l'adhérent existe et est actif
    Adherent* adherent = const_cast<Bibliotheque*>(this)->trouverAdherent(idAdherent);
    if (adherent == nullptr) {
        return false;
    }

    if (!adherent->isActif()) {
        return false;
    }

    // Vérifier que le livre existe et est disponible
    Livre* livre = const_cast<Bibliotheque*>(this)->trouverLivre(idLivre);
    if (livre == nullptr) {
        return false;
    }

    if (!livre->isDisponible()) {
        return false;
    }

    // Vérifier que l'adhérent n'a pas déjà emprunté ce livre
    for (const auto& emp : emprunts) {
        if (emp.getIdAdherent() == idAdherent &&
            emp.getIdLivre() == idLivre &&
            !emp.isRetourne()) {
            return false;
        }
    }

    return true;
}

string Bibliotheque::emprunterLivre(const string& idAdherent, const string& idLivre) {
    if (!peutEmprunter(idAdherent, idLivre)) {
        return ""; // Retourne une chaîne vide si l'emprunt n'est pas possible
    }

    Emprunt emprunt(idAdherent, idLivre);
    string id = genererIdEmprunt();
    emprunt.setId(id);
    emprunts.push_back(emprunt);

    // Marquer le livre comme non disponible
    Livre* livre = trouverLivre(idLivre);
    if (livre != nullptr) {
        livre->setDisponible(false);
    }

    return id;
}

bool Bibliotheque::retournerLivre(const string& idEmprunt) {
    Emprunt* emprunt = trouverEmprunt(idEmprunt);

    if (emprunt == nullptr) {
        return false;
    }

    if (emprunt->isRetourne()) {
        return false; // Déjà retourné
    }

    emprunt->marquerRetourne();

    // Marquer le livre comme disponible
    Livre* livre = trouverLivre(emprunt->getIdLivre());
    if (livre != nullptr) {
        livre->setDisponible(true);
    }

    return true;
}

vector<Emprunt> Bibliotheque::getEmpruntsActifs() const {
    vector<Emprunt> actifs;
    for (const auto& emp : emprunts) {
        if (!emp.isRetourne()) {
            actifs.push_back(emp);
        }
    }
    return actifs;
}

vector<Emprunt> Bibliotheque::getEmpruntsAdherent(const string& idAdherent) const {
    vector<Emprunt> empruntsAdherent;
    for (const auto& emp : emprunts) {
        if (emp.getIdAdherent() == idAdherent) {
            empruntsAdherent.push_back(emp);
        }
    }
    return empruntsAdherent;
}

// ===== STATISTIQUES =====
vector<Livre> Bibliotheque::getLivresEmpruntes() const {
    vector<Livre> empruntes;
    for (const auto& liv : livres) {
        if (!liv.isDisponible()) {
            empruntes.push_back(liv);
        }
    }
    return empruntes;
}

vector<Adherent> Bibliotheque::getAdherentsAvecEmprunts() const {
    vector<Adherent> adherentsAvecEmprunts;
    vector<string> idsTraites;

    for (const auto& emp : emprunts) {
        if (!emp.isRetourne()) {
            string id = emp.getIdAdherent();

            // Vérifier si on a déjà traité cet adhérent
            if (find(idsTraites.begin(), idsTraites.end(), id) == idsTraites.end()) {
                Adherent* adh = const_cast<Bibliotheque*>(this)->trouverAdherent(id);
                if (adh != nullptr) {
                    adherentsAvecEmprunts.push_back(*adh);
                    idsTraites.push_back(id);
                }
            }
        }
    }

    return adherentsAvecEmprunts;
}

vector<Adherent> Bibliotheque::getAdherentsEnRetard() const {
    vector<Adherent> adherentsEnRetard;
    vector<string> idsTraites;

    for (const auto& emp : emprunts) {
        if (emp.estEnRetard()) {
            string id = emp.getIdAdherent();

            // Vérifier si on a déjà traité cet adhérent
            if (find(idsTraites.begin(), idsTraites.end(), id) == idsTraites.end()) {
                Adherent* adh = const_cast<Bibliotheque*>(this)->trouverAdherent(id);
                if (adh != nullptr) {
                    adherentsEnRetard.push_back(*adh);
                    idsTraites.push_back(id);
                }
            }
        }
    }

    return adherentsEnRetard;
}

int Bibliotheque::getNombreEmpruntsActifs() const {
    int count = 0;
    for (const auto& emp : emprunts) {
        if (!emp.isRetourne()) {
            count++;
        }
    }
    return count;
}
// Dans bibliotheque.cpp
bool Bibliotheque::reabonnerAdherent(const string& id) {
    Adherent* adherent = trouverAdherent(id);
    if (adherent == nullptr) {
        return false;
    }

    if (adherent->isActif()) {
        return false; // Déjà actif
    }

    adherent->setActif(true);
    return true;
}

int Bibliotheque::getNombreAdherents() const {
    int count = 0;
    for (const auto& adh : adherents) {
        if (adh.isActif()) {  // Ne compte que les adhérents actifs
            count++;
        }
    }
    return count;
}
