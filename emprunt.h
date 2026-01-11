#ifndef EMPRUNT_H
#define EMPRUNT_H

#include <string>
#include <ctime>

using namespace std;

class Emprunt {
private:
    string id;
    string idAdherent;
    string idLivre;
    time_t dateEmprunt;
    time_t dateRetourPrevu;
    time_t dateRetourEffectif;
    bool retourne;

public:

    Emprunt();
    Emprunt(string idAdherent, string idLivre);


    string getId() const;
    string getIdAdherent() const;
    string getIdLivre() const;
    time_t getDateEmprunt() const;
    time_t getDateRetourPrevu() const;
    time_t getDateRetourEffectif() const;
    bool isRetourne() const;


    void setId(const string& id);
    void setIdAdherent(const string& idAdherent);
    void setIdLivre(const string& idLivre);


    void marquerRetourne();
    bool estEnRetard() const;
    int joursRetard() const;
    void afficher() const;
};

#endif

