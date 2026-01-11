#include "database.h"
#include <QDebug>
#include <QDir>

Database::Database() {
}

Database::~Database() {
    fermer();
}

bool Database::ouvrir(const QString& fichier) {
    nomFichier = fichier;

    QFile file(nomFichier);

    // Si le fichier n'existe pas, créer une structure vide
    if (!file.exists()) {
        donnees["adherents"] = QJsonArray();
        donnees["livres"] = QJsonArray();
        donnees["emprunts"] = QJsonArray();
        donnees["compteurs"] = QJsonObject{
            {"adherents", 0},
            {"livres", 0},
            {"emprunts", 0}
        };
        return sauvegarderFichier();
    }

    return chargerFichier();
}

void Database::fermer() {
    if (!nomFichier.isEmpty()) {
        sauvegarderFichier();
    }
}

bool Database::chargerFichier() {
    QFile file(nomFichier);

    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "Impossible d'ouvrir le fichier:" << nomFichier;
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);

    if (doc.isNull() || !doc.isObject()) {
        qDebug() << "Fichier JSON invalide";
        return false;
    }

    donnees = doc.object();
    return true;
}

bool Database::sauvegarderFichier() {
    QFile file(nomFichier);

    if (!file.open(QIODevice::WriteOnly)) {
        qDebug() << "Impossible d'écrire dans le fichier:" << nomFichier;
        return false;
    }

    QJsonDocument doc(donnees);
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();

    return true;
}

// ===== CONVERSIONS ADHERENT =====

QJsonObject Database::adherentToJson(const Adherent& adherent) {
    QJsonObject obj;
    obj["id"] = QString::fromStdString(adherent.getId());
    obj["nom"] = QString::fromStdString(adherent.getNom());
    obj["prenom"] = QString::fromStdString(adherent.getPrenom());
    obj["email"] = QString::fromStdString(adherent.getEmail());
    obj["telephone"] = QString::fromStdString(adherent.getTelephone());
    obj["dateInscription"] = (qint64)adherent.getDateInscription();
    obj["actif"] = adherent.isActif();
    return obj;
}

Adherent Database::jsonToAdherent(const QJsonObject& json) {
    Adherent adh;
    adh.setId(json["id"].toString().toStdString());
    adh.setNom(json["nom"].toString().toStdString());
    adh.setPrenom(json["prenom"].toString().toStdString());
    adh.setEmail(json["email"].toString().toStdString());
    adh.setTelephone(json["telephone"].toString().toStdString());
    adh.setDateInscription((time_t)json["dateInscription"].toInteger());
    adh.setActif(json["actif"].toBool());
    return adh;
}

// ===== GESTION ADHERENTS =====

bool Database::sauvegarderAdherent(const Adherent& adherent) {
    QJsonArray adherents = donnees["adherents"].toArray();
    adherents.append(adherentToJson(adherent));
    donnees["adherents"] = adherents;

    // Mettre à jour le compteur
    QJsonObject compteurs = donnees["compteurs"].toObject();
    QString id = QString::fromStdString(adherent.getId());
    QString numStr = id.mid(3); // Extraire le numéro de "ADH123"
    int num = numStr.toInt();
    if (num > compteurs["adherents"].toInt()) {
        compteurs["adherents"] = num;
        donnees["compteurs"] = compteurs;
    }

    return sauvegarderFichier();
}

bool Database::modifierAdherent(const Adherent& adherent) {
    QJsonArray adherents = donnees["adherents"].toArray();
    QString id = QString::fromStdString(adherent.getId());

    for (int i = 0; i < adherents.size(); i++) {
        QJsonObject obj = adherents[i].toObject();
        if (obj["id"].toString() == id) {
            adherents[i] = adherentToJson(adherent);
            donnees["adherents"] = adherents;
            return sauvegarderFichier();
        }
    }

    return false;
}

bool Database::supprimerAdherent(const string& id) {
    QJsonArray adherents = donnees["adherents"].toArray();
    QString qid = QString::fromStdString(id);

    for (int i = 0; i < adherents.size(); i++) {
        QJsonObject obj = adherents[i].toObject();
        if (obj["id"].toString() == qid) {
            adherents.removeAt(i);
            donnees["adherents"] = adherents;
            return sauvegarderFichier();
        }
    }

    return false;
}

vector<Adherent> Database::chargerAdherents() {
    vector<Adherent> adherents;
    QJsonArray array = donnees["adherents"].toArray();

    for (const QJsonValue& val : array) {
        adherents.push_back(jsonToAdherent(val.toObject()));
    }

    return adherents;
}

int Database::getProchainNumeroAdherent() {
    QJsonObject compteurs = donnees["compteurs"].toObject();
    return compteurs["adherents"].toInt();
}

// ===== CONVERSIONS LIVRE =====

QJsonObject Database::livreToJson(const Livre& livre) {
    QJsonObject obj;
    obj["id"] = QString::fromStdString(livre.getId());
    obj["titre"] = QString::fromStdString(livre.getTitre());
    obj["auteur"] = QString::fromStdString(livre.getAuteur());
    obj["isbn"] = QString::fromStdString(livre.getIsbn());
    obj["annee"] = livre.getAnnee();
    obj["disponible"] = livre.isDisponible();
    return obj;
}

Livre Database::jsonToLivre(const QJsonObject& json) {
    Livre liv;
    liv.setId(json["id"].toString().toStdString());
    liv.setTitre(json["titre"].toString().toStdString());
    liv.setAuteur(json["auteur"].toString().toStdString());
    liv.setIsbn(json["isbn"].toString().toStdString());
    liv.setAnnee(json["annee"].toInt());
    liv.setDisponible(json["disponible"].toBool());
    return liv;
}

// ===== GESTION LIVRES =====

bool Database::sauvegarderLivre(const Livre& livre) {
    QJsonArray livres = donnees["livres"].toArray();
    livres.append(livreToJson(livre));
    donnees["livres"] = livres;

    // Mettre à jour le compteur
    QJsonObject compteurs = donnees["compteurs"].toObject();
    QString id = QString::fromStdString(livre.getId());
    QString numStr = id.mid(3);
    int num = numStr.toInt();
    if (num > compteurs["livres"].toInt()) {
        compteurs["livres"] = num;
        donnees["compteurs"] = compteurs;
    }

    return sauvegarderFichier();
}

bool Database::modifierLivre(const Livre& livre) {
    QJsonArray livres = donnees["livres"].toArray();
    QString id = QString::fromStdString(livre.getId());

    for (int i = 0; i < livres.size(); i++) {
        QJsonObject obj = livres[i].toObject();
        if (obj["id"].toString() == id) {
            livres[i] = livreToJson(livre);
            donnees["livres"] = livres;
            return sauvegarderFichier();
        }
    }

    return false;
}

bool Database::supprimerLivre(const string& id) {
    QJsonArray livres = donnees["livres"].toArray();
    QString qid = QString::fromStdString(id);

    for (int i = 0; i < livres.size(); i++) {
        QJsonObject obj = livres[i].toObject();
        if (obj["id"].toString() == qid) {
            livres.removeAt(i);
            donnees["livres"] = livres;
            return sauvegarderFichier();
        }
    }

    return false;
}

vector<Livre> Database::chargerLivres() {
    vector<Livre> livres;
    QJsonArray array = donnees["livres"].toArray();

    for (const QJsonValue& val : array) {
        livres.push_back(jsonToLivre(val.toObject()));
    }

    return livres;
}

int Database::getProchainNumeroLivre() {
    QJsonObject compteurs = donnees["compteurs"].toObject();
    return compteurs["livres"].toInt();
}

// ===== CONVERSIONS EMPRUNT =====

QJsonObject Database::empruntToJson(const Emprunt& emprunt) {
    QJsonObject obj;
    obj["id"] = QString::fromStdString(emprunt.getId());
    obj["idAdherent"] = QString::fromStdString(emprunt.getIdAdherent());
    obj["idLivre"] = QString::fromStdString(emprunt.getIdLivre());
    obj["dateEmprunt"] = (qint64)emprunt.getDateEmprunt();
    obj["dateRetourPrevu"] = (qint64)emprunt.getDateRetourPrevu();
    obj["dateRetourEffectif"] = (qint64)emprunt.getDateRetourEffectif();
    obj["retourne"] = emprunt.isRetourne();
    return obj;
}

Emprunt Database::jsonToEmprunt(const QJsonObject& json) {
    Emprunt emp;
    emp.setId(json["id"].toString().toStdString());
    emp.setIdAdherent(json["idAdherent"].toString().toStdString());
    emp.setIdLivre(json["idLivre"].toString().toStdString());
    emp.setDateEmprunt((time_t)json["dateEmprunt"].toInteger());
    emp.setDateRetourPrevu((time_t)json["dateRetourPrevu"].toInteger());
    emp.setDateRetourEffectif((time_t)json["dateRetourEffectif"].toInteger());
    emp.setRetourne(json["retourne"].toBool());
    return emp;
}

// ===== GESTION EMPRUNTS =====

bool Database::sauvegarderEmprunt(const Emprunt& emprunt) {
    QJsonArray emprunts = donnees["emprunts"].toArray();
    emprunts.append(empruntToJson(emprunt));
    donnees["emprunts"] = emprunts;

    // Mettre à jour le compteur
    QJsonObject compteurs = donnees["compteurs"].toObject();
    QString id = QString::fromStdString(emprunt.getId());
    QString numStr = id.mid(3);
    int num = numStr.toInt();
    if (num > compteurs["emprunts"].toInt()) {
        compteurs["emprunts"] = num;
        donnees["compteurs"] = compteurs;
    }

    return sauvegarderFichier();
}

bool Database::modifierEmprunt(const Emprunt& emprunt) {
    QJsonArray emprunts = donnees["emprunts"].toArray();
    QString id = QString::fromStdString(emprunt.getId());

    for (int i = 0; i < emprunts.size(); i++) {
        QJsonObject obj = emprunts[i].toObject();
        if (obj["id"].toString() == id) {
            emprunts[i] = empruntToJson(emprunt);
            donnees["emprunts"] = emprunts;
            return sauvegarderFichier();
        }
    }

    return false;
}

bool Database::supprimerEmprunt(const string& id) {
    QJsonArray emprunts = donnees["emprunts"].toArray();
    QString qid = QString::fromStdString(id);

    for (int i = 0; i < emprunts.size(); i++) {
        QJsonObject obj = emprunts[i].toObject();
        if (obj["id"].toString() == qid) {
            emprunts.removeAt(i);
            donnees["emprunts"] = emprunts;
            return sauvegarderFichier();
        }
    }

    return false;
}

vector<Emprunt> Database::chargerEmprunts() {
    vector<Emprunt> emprunts;
    QJsonArray array = donnees["emprunts"].toArray();

    for (const QJsonValue& val : array) {
        emprunts.push_back(jsonToEmprunt(val.toObject()));
    }

    return emprunts;
}

int Database::getProchainNumeroEmprunt() {
    QJsonObject compteurs = donnees["compteurs"].toObject();
    return compteurs["emprunts"].toInt();
}
