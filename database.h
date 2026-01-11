#ifndef DATABASE_H
#define DATABASE_H

#include <QString>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <vector>
#include "adherent.h"
#include "livre.h"
#include "emprunt.h"

using namespace std;

class Database {
private:
    QString nomFichier;
    QJsonObject donnees;

    // Conversion objets -> JSON
    QJsonObject adherentToJson(const Adherent& adherent);
    QJsonObject livreToJson(const Livre& livre);
    QJsonObject empruntToJson(const Emprunt& emprunt);

    // Conversion JSON -> objets
    Adherent jsonToAdherent(const QJsonObject& json);
    Livre jsonToLivre(const QJsonObject& json);
    Emprunt jsonToEmprunt(const QJsonObject& json);

    // Lecture/Écriture fichier
    bool chargerFichier();
    bool sauvegarderFichier();

public:
    Database();
    ~Database();

    // Connexion
    bool ouvrir(const QString& nomFichier = "bibliotheque.json");
    void fermer();
    bool isOuvert() const { return !nomFichier.isEmpty(); }

    // === ADHERENTS ===
    bool sauvegarderAdherent(const Adherent& adherent);
    bool modifierAdherent(const Adherent& adherent);
    bool supprimerAdherent(const string& id);
    vector<Adherent> chargerAdherents();
    int getProchainNumeroAdherent();

    // === LIVRES ===
    bool sauvegarderLivre(const Livre& livre);
    bool modifierLivre(const Livre& livre);
    bool supprimerLivre(const string& id);
    vector<Livre> chargerLivres();
    int getProchainNumeroLivre();

    // === EMPRUNTS ===
    bool sauvegarderEmprunt(const Emprunt& emprunt);
    bool modifierEmprunt(const Emprunt& emprunt);
    bool supprimerEmprunt(const string& id);
    vector<Emprunt> chargerEmprunts();
    int getProchainNumeroEmprunt();

    // Utilitaires
    QString getLastError() const { return "Erreur JSON"; }
};

#endif // DATABASE_H
