
#ifndef LIVRE_H
#define LIVRE_H

#include <string>
using namespace std;

class Livre {
private:
    string id;
    string titre;
    string auteur;
    string isbn;
    int annee;
    bool disponible;

public:

    Livre();
    Livre(string titre, string auteur, string isbn, int annee);


    string getId() const;
    string getTitre() const;
    string getAuteur() const;
    string getIsbn() const;
    int getAnnee() const;
    bool isDisponible() const;


    void setId(const string& id);
    void setTitre(const string& titre);
    void setAuteur(const string& auteur);
    void setIsbn(const string& isbn);
    void setAnnee(int annee);
    void setDisponible(bool disponible);


    void afficher() const;
};

#endif
