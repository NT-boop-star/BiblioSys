#ifndef BIBLIOTHEQUE_H
#define BIBLIOTHEQUE_H

#include <vector>
#include <string>
#include "adherent.h"
#include "livre.h"
#include "emprunt.h"
#include "database.h"

using namespace std;

class Bibliotheque {
private:
    vector<Adherent> adherents;
    vector<Livre> livres;
    vector<Emprunt> emprunts;

    int compteurAdherents;
    int compteurLivres;
    int compteurEmprunts;

    Database* db;  // NOUVEAU: Pointeur vers la base de données

    // Générateurs d'ID
    string genererIdAdherent();
    string genererIdLivre();
    string genererIdEmprunt();

public:
    Bibliotheque();
    ~Bibliotheque();  // NOUVEAU: Destructeur pour fermer la DB

    // NOUVEAU: Initialisation de la base de données
    bool initialiserDB(const QString& nomFichier = "bibliotheque.db");
    void chargerDonnees();  // Charger depuis la DB

    // Recherche
    Adherent* trouverAdherent(const string& id);
    Livre* trouverLivre(const string& id);
    Emprunt* trouverEmprunt(const string& id);

    // Gestion des adhérents
    string creerAdherent(const string& nom, const string& prenom,
                         const string& email, const string& telephone);
    bool modifierAdherent(const string& id, const string& nom,
                          const string& prenom, const string& email,
                          const string& telephone);
    bool desabonnerAdherent(const string& id);
    bool reabonnerAdherent(const string& id);
    bool supprimerAdherent(const string& id);

    // Gestion des livres
    string ajouterLivre(const string& titre, const string& auteur,
                        const string& isbn, int annee);
    bool modifierLivre(const string& id, const string& titre,
                       const string& auteur, const string& isbn, int annee);
    bool supprimerLivre(const string& id);
    vector<Livre> getLivresDisponibles() const;

    // Gestion des emprunts
    bool peutEmprunter(const string& idAdherent, const string& idLivre) const;
    string emprunterLivre(const string& idAdherent, const string& idLivre);
    bool retournerLivre(const string& idEmprunt);
    vector<Emprunt> getEmpruntsActifs() const;
    vector<Emprunt> getEmpruntsAdherent(const string& idAdherent) const;

    // Statistiques
    vector<Livre> getLivresEmpruntes() const;
    vector<Adherent> getAdherentsAvecEmprunts() const;
    vector<Adherent> getAdherentsEnRetard() const;
    int getNombreEmpruntsActifs() const;
    int getNombreAdherents() const;
    int getNombreLivres() const { return livres.size(); }

    // Accesseurs
    const vector<Adherent>& getAdherents() const { return adherents; }
    const vector<Livre>& getLivres() const { return livres; }
    const vector<Emprunt>& getEmprunts() const { return emprunts; }
};

#endif // BIBLIOTHEQUE_H
