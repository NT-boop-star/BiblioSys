#ifndef ADHERENT_H
#define ADHERENT_H

#include <string>
#include <ctime>

using namespace std;

class Adherent {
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
    Adherent(string nom, string prenom, string email, string telephone);

    // Getters
    string getId() const;
    string getNom() const;
    string getPrenom() const;
    string getEmail() const;
    string getTelephone() const;
    time_t getDateInscription() const;
    bool isActif() const;

    // Setters
    void setId(const string& id);
    void setNom(const string& nom);
    void setPrenom(const string& prenom);
    void setEmail(const string& email);
    void setTelephone(const string& telephone);
    void setDateInscription(time_t date);  // NOUVEAU
    void setActif(bool actif);

    void desabonner();
    void afficher() const;
};

#endif // ADHERENT_H
