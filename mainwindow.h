#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QTableWidget>
#include <QLineEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include "bibliotheque.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Navigation
    void afficherAccueil();
    void afficherGestionAdherents();
    void afficherGestionLivres();
    void afficherGestionEmprunts();
    void afficherStatistiques();

    // Adhérents
    void creerAdherent();
    void modifierAdherent();
    void desabonnerAdherent();
    void supprimerAdherent();
    void rafraichirTableAdherents();
    void reabonnerAdherent();

    // Livres
    void ajouterLivre();
    void modifierLivre();
    void supprimerLivre();
    void rafraichirTableLivres();

    // Emprunts
    void emprunterLivre();
    void retournerLivre();
    void rafraichirTableEmprunts();

    // Statistiques
    void afficherLivresEmpruntes();
    void afficherAdherentsAvecEmprunts();
    void afficherAdherentsEnRetard();

    void mettreAJourAccueil();


private:
    // Logique métier
    Bibliotheque* biblio;

    // Widgets principaux
    QStackedWidget* stackedWidget;
    QWidget* sideBar;

    // Boutons de navigation
    QPushButton* btnAccueil;
    QPushButton* btnAdherents;
    QPushButton* btnLivres;
    QPushButton* btnEmprunts;
    QPushButton* btnStats;

    // Pages
    QWidget* pageAccueil;
    QWidget* pageAdherents;
    QWidget* pageLivres;
    QWidget* pageEmprunts;
    QWidget* pageStats;

    // Tables
    QTableWidget* tableAdherents;
    QTableWidget* tableLivres;
    QTableWidget* tableEmprunts;

    // Méthodes de création d'interface
    void setupUI();
    void setupSideBar();
    void setupPageAccueil();
    void setupPageAdherents();
    void setupPageLivres();
    void setupPageEmprunts();
    void setupPageStats();

    // Helpers
    QPushButton* creerBoutonSidebar(const QString& texte, const QString& icone);
    QPushButton* creerBoutonAction(const QString& texte, const QString& couleur);
    QFrame* creerCarteStat(const QString& titre, const QString& valeur, const QString& couleur);
    void appliquerStyleModerne();
};

#endif // MAINWINDOW_H
