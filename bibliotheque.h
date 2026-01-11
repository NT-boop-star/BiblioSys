// Bibliotheque.h
#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H

#include "adherent.h"
#include "livre.h"
#include "emprunt.h"
#include <vector>
#include <string>

using namespace std;

class Bibliotheque {
private:
    vector<Adherent> adherents;
    vector<Livre> livres;
    vector<Emprunt> emprunts;
    int compteurAdherents;
    int compteurLivres;
    int compteurEmprunts;

    // Méthodes utilitaires privées
    string genererIdAdherent();
    string genererIdLivre();
    string genererIdEmprunt();

public:
    // Constructeur
    Bibliotheque();

    // Recherche
    Adherent* trouverAdherent(const string& id);
    Livre* trouverLivre(const string& id);
    Emprunt* trouverEmprunt(const string& id);

    // Getters pour accès aux collections
    vector<Adherent>& getAdherents() { return adherents; }
    vector<Livre>& getLivres() { return livres; }
    vector<Emprunt>& getEmprunts() { return emprunts; }

    const vector<Adherent>& getAdherents() const { return adherents; }
    const vector<Livre>& getLivres() const { return livres; }
    const vector<Emprunt>& getEmprunts() const { return emprunts; }

    // ===== GESTION DES ADHERENTS =====
    string creerAdherent(const string& nom, const string& prenom,
                         const string& email, const string& telephone);
    bool modifierAdherent(const string& id, const string& nom,
                          const string& prenom, const string& email,
                          const string& telephone);
    bool desabonnerAdherent(const string& id);
    bool supprimerAdherent(const string& id);
    // Dans bibliotheque.h, section GESTION DES ADHERENTS
    bool reabonnerAdherent(const string& id);

    // ===== GESTION DES LIVRES =====
    string ajouterLivre(const string& titre, const string& auteur,
                        const string& isbn, int annee);
    bool modifierLivre(const string& id, const string& titre,
                       const string& auteur, const string& isbn, int annee);
    bool supprimerLivre(const string& id);
    vector<Livre> getLivresDisponibles() const;

    // ===== GESTION DES EMPRUNTS =====
    string emprunterLivre(const string& idAdherent, const string& idLivre);
    bool retournerLivre(const string& idEmprunt);
    bool peutEmprunter(const string& idAdherent, const string& idLivre) const;
    vector<Emprunt> getEmpruntsActifs() const;
    vector<Emprunt> getEmpruntsAdherent(const string& idAdherent) const;

    // ===== STATISTIQUES =====
    vector<Livre> getLivresEmpruntes() const;
    vector<Adherent> getAdherentsAvecEmprunts() const;
    vector<Adherent> getAdherentsEnRetard() const;
    int getNombreAdherents() const;  // Retirer l'implémentation inline
    int getNombreLivres() const { return livres.size(); }
    int getNombreEmpruntsActifs() const;
};

#endif
