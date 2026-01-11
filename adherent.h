#ifndef ADHERENT_H
#define ADHERENT_H

#include <string>
#include <ctime>

using namespace std;
class Adherent{
private:
    string id;
    string nom;
    string prenom;
    string email;
    string telephone;
    time_t dateInscription;
    bool actif;

public:
    Adherent();
    Adherent(string nom,string prenom,string email,string telephone);

    string getId() const;
    string getNom() const;
    string getPrenom() const;
    string getEmail() const;
    string getTelephone() const;
    time_t getDateInscription() const;
    bool isActif() const;


    void setId(const string& id);
    void setNom(const string& nom);
    void setPrenom(const string& prenom);
    void setEmail(const string& email);
    void setTelephone(const string& telephone);
    void setActif(bool actif);

    void afficher() const;
    void desabonner();

};
#endif // ADHERENT_H
