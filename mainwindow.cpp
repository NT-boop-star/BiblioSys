#include "mainwindow.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QHeaderView>
#include <QGroupBox>
#include <QFormLayout>
#include <QScrollArea>

// Dans mainwindow.cpp - REMPLACEZ le constructeur par celui-ci

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    biblio = new Bibliotheque();

    // Utiliser JSON au lieu de SQLite
    if (!biblio->initialiserDB("bibliotheque.json")) {
        QMessageBox::critical(this, "Erreur",
                              "Impossible d'ouvrir le fichier de données JSON!");
    } else {
        qDebug() << "✅ Base de données JSON chargée avec succès!";
    }

    setupUI();
    appliquerStyleModerne();
    afficherAccueil();
}
MainWindow::~MainWindow() {
    delete biblio;
}

void MainWindow::setupUI() {
    setWindowTitle("Système de Gestion de Bibliothèque");
    setMinimumSize(1200, 700);

    QWidget* central = new QWidget(this);
    QHBoxLayout* mainLayout = new QHBoxLayout(central);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // Sidebar
    setupSideBar();
    mainLayout->addWidget(sideBar);

    // Stack de pages
    stackedWidget = new QStackedWidget();
    setupPageAccueil();
    setupPageAdherents();
    setupPageLivres();
    setupPageEmprunts();
    setupPageStats();

    mainLayout->addWidget(stackedWidget, 1);
    setCentralWidget(central);
}

void MainWindow::setupSideBar() {
    sideBar = new QWidget();
    sideBar->setObjectName("sidebar");
    sideBar->setFixedWidth(250);

    QVBoxLayout* layout = new QVBoxLayout(sideBar);
    layout->setSpacing(5);
    layout->setContentsMargins(15, 20, 15, 20);

    // Logo/Titre
    QLabel* logo = new QLabel("📚 BiblioSys");
    logo->setObjectName("logo");
    logo->setAlignment(Qt::AlignCenter);
    layout->addWidget(logo);

    layout->addSpacing(30);

    // Boutons de navigation
    btnAccueil = creerBoutonSidebar("🏠 Accueil", "accueil");
    btnAdherents = creerBoutonSidebar("👥 Adhérents", "adherents");
    btnLivres = creerBoutonSidebar("📖 Livres", "livres");
    btnEmprunts = creerBoutonSidebar("📝 Emprunts", "emprunts");
    btnStats = creerBoutonSidebar("📊 Statistiques", "stats");

    connect(btnAccueil, &QPushButton::clicked, this, &MainWindow::afficherAccueil);
    connect(btnAdherents, &QPushButton::clicked, this, &MainWindow::afficherGestionAdherents);
    connect(btnLivres, &QPushButton::clicked, this, &MainWindow::afficherGestionLivres);
    connect(btnEmprunts, &QPushButton::clicked, this, &MainWindow::afficherGestionEmprunts);
    connect(btnStats, &QPushButton::clicked, this, &MainWindow::afficherStatistiques);

    layout->addWidget(btnAccueil);
    layout->addWidget(btnAdherents);
    layout->addWidget(btnLivres);
    layout->addWidget(btnEmprunts);
    layout->addWidget(btnStats);

    layout->addStretch();
}

QPushButton* MainWindow::creerBoutonSidebar(const QString& texte, const QString& icone) {
    QPushButton* btn = new QPushButton(texte);
    btn->setObjectName("sidebarBtn");
    btn->setCursor(Qt::PointingHandCursor);
    btn->setMinimumHeight(45);
    return btn;
}

void MainWindow::setupPageAccueil() {
    pageAccueil = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(pageAccueil);
    layout->setSpacing(20);
    layout->setContentsMargins(40, 40, 40, 40);

    // Titre
    QLabel* titre = new QLabel("Tableau de bord");
    titre->setObjectName("pageTitle");
    layout->addWidget(titre);

    // Cartes de statistiques
    QHBoxLayout* cartesLayout = new QHBoxLayout();
    cartesLayout->setSpacing(20);

    cartesLayout->addWidget(creerCarteStat("Adhérents", "0", "#4CAF50"));
    cartesLayout->addWidget(creerCarteStat("Livres", "0", "#2196F3"));
    cartesLayout->addWidget(creerCarteStat("Emprunts actifs", "0", "#FF9800"));

    layout->addLayout(cartesLayout);

    // Message de bienvenue
    QFrame* welcomeFrame = new QFrame();
    welcomeFrame->setObjectName("welcomeFrame");
    QVBoxLayout* welcomeLayout = new QVBoxLayout(welcomeFrame);

    QLabel* welcome = new QLabel("Bienvenue dans le système de gestion de bibliothèque");
    welcome->setAlignment(Qt::AlignCenter);
    welcome->setStyleSheet("font-size: 18px; color: #555; margin: 30px;");
    welcomeLayout->addWidget(welcome);

    layout->addWidget(welcomeFrame);
    layout->addStretch();

    stackedWidget->addWidget(pageAccueil);
}

QFrame* MainWindow::creerCarteStat(const QString& titre, const QString& valeur, const QString& couleur) {
    QFrame* carte = new QFrame();
    carte->setObjectName("statCard");
    carte->setStyleSheet(QString("QFrame#statCard { border-left: 4px solid %1; }").arg(couleur));

    QVBoxLayout* layout = new QVBoxLayout(carte);
    layout->setSpacing(10);

    QLabel* lblTitre = new QLabel(titre);
    lblTitre->setStyleSheet("color: #666; font-size: 14px;");

    QLabel* lblValeur = new QLabel(valeur);
    lblValeur->setStyleSheet("color: #333; font-size: 32px; font-weight: bold;");

    layout->addWidget(lblTitre);
    layout->addWidget(lblValeur);

    return carte;
}

// Remplacez la fonction setupPageAdherents() dans mainwindow.cpp

void MainWindow::setupPageAdherents() {
    pageAdherents = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(pageAdherents);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setSpacing(20);

    // En-tête
    QLabel* titre = new QLabel("Gestion des Adhérents");
    titre->setObjectName("pageTitle");
    layout->addWidget(titre);

    // Boutons d'action
    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(10);

    QPushButton* btnCreer = creerBoutonAction(" Créer un adhérent", "#4CAF50");
    QPushButton* btnModifier = creerBoutonAction("️ Modifier", "#2196F3");
    QPushButton* btnDesabonner = creerBoutonAction(" Désabonner", "#FF9800");
    QPushButton* btnReabonner = creerBoutonAction(" Réabonner", "#8BC34A");  // NOUVEAU
    QPushButton* btnSupprimer = creerBoutonAction(" Supprimer", "#F44336");

    connect(btnCreer, &QPushButton::clicked, this, &MainWindow::creerAdherent);
    connect(btnModifier, &QPushButton::clicked, this, &MainWindow::modifierAdherent);
    connect(btnDesabonner, &QPushButton::clicked, this, &MainWindow::desabonnerAdherent);
    connect(btnReabonner, &QPushButton::clicked, this, &MainWindow::reabonnerAdherent);  // NOUVEAU
    connect(btnSupprimer, &QPushButton::clicked, this, &MainWindow::supprimerAdherent);

    btnLayout->addWidget(btnCreer);
    btnLayout->addWidget(btnModifier);
    btnLayout->addWidget(btnDesabonner);
    btnLayout->addWidget(btnReabonner);  // NOUVEAU
    btnLayout->addWidget(btnSupprimer);
    btnLayout->addStretch();

    layout->addLayout(btnLayout);

    // Table
    tableAdherents = new QTableWidget();
    tableAdherents->setColumnCount(6);
    tableAdherents->setHorizontalHeaderLabels({"ID", "Nom", "Prénom", "Email", "Téléphone", "Statut"});
    tableAdherents->horizontalHeader()->setStretchLastSection(true);
    tableAdherents->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableAdherents->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableAdherents->setAlternatingRowColors(true);

    layout->addWidget(tableAdherents);

    stackedWidget->addWidget(pageAdherents);
}

// Ajoutez cette nouvelle fonction pour réabonner un adhérent

void MainWindow::reabonnerAdherent() {
    int row = tableAdherents->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Attention", "Veuillez sélectionner un adhérent!");
        return;
    }

    QString id = tableAdherents->item(row, 0)->text();
    QString statut = tableAdherents->item(row, 5)->text();

    if (statut == "ACTIF") {
        QMessageBox::information(this, "Information", "Cet adhérent est déjà actif!");
        return;
    }

    QString nom = tableAdherents->item(row, 1)->text();
    QString prenom = tableAdherents->item(row, 2)->text();

    QMessageBox msgBox;
    msgBox.setWindowTitle("Confirmation");
    msgBox.setText(QString("Réabonner l'adhérent %1 %2 ?").arg(prenom, nom));
    msgBox.setInformativeText("L'adhérent pourra à nouveau emprunter des livres.");
    msgBox.setIcon(QMessageBox::Question);
    msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    msgBox.setDefaultButton(QMessageBox::Yes);

    if (msgBox.exec() == QMessageBox::Yes) {
        if (biblio->reabonnerAdherent(id.toStdString())) {
            rafraichirTableAdherents();
            mettreAJourAccueil();  // AJOUTER cette ligne
            QMessageBox::information(this, "Succès",
                                     QString(" %1 %2 a été réabonné avec succès!").arg(prenom, nom));
        } else {
            QMessageBox::warning(this, "Erreur", "Impossible de réabonner cet adhérent!");
        }
    }
}

void MainWindow::setupPageLivres() {
    pageLivres = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(pageLivres);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setSpacing(20);

    QLabel* titre = new QLabel("Gestion des Livres");
    titre->setObjectName("pageTitle");
    layout->addWidget(titre);

    // Boutons d'action
    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(10);

    QPushButton* btnAjouter = creerBoutonAction(" Ajouter un livre", "#4CAF50");
    QPushButton* btnModifier = creerBoutonAction("️ Modifier", "#2196F3");
    QPushButton* btnSupprimer = creerBoutonAction(" Supprimer", "#F44336");

    connect(btnAjouter, &QPushButton::clicked, this, &MainWindow::ajouterLivre);
    connect(btnModifier, &QPushButton::clicked, this, &MainWindow::modifierLivre);
    connect(btnSupprimer, &QPushButton::clicked, this, &MainWindow::supprimerLivre);

    btnLayout->addWidget(btnAjouter);
    btnLayout->addWidget(btnModifier);
    btnLayout->addWidget(btnSupprimer);
    btnLayout->addStretch();

    layout->addLayout(btnLayout);

    // Table
    tableLivres = new QTableWidget();
    tableLivres->setColumnCount(6);
    tableLivres->setHorizontalHeaderLabels({"ID", "Titre", "Auteur", "ISBN", "Année", "Disponibilité"});
    tableLivres->horizontalHeader()->setStretchLastSection(true);
    tableLivres->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableLivres->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableLivres->setAlternatingRowColors(true);

    layout->addWidget(tableLivres);

    stackedWidget->addWidget(pageLivres);
}

void MainWindow::setupPageEmprunts() {
    pageEmprunts = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(pageEmprunts);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setSpacing(20);

    QLabel* titre = new QLabel("Gestion des Emprunts");
    titre->setObjectName("pageTitle");
    layout->addWidget(titre);

    // Boutons d'action
    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(10);

    QPushButton* btnEmprunter = creerBoutonAction(" Emprunter un livre", "#4CAF50");
    QPushButton* btnRetourner = creerBoutonAction(" Retourner un livre", "#2196F3");

    connect(btnEmprunter, &QPushButton::clicked, this, &MainWindow::emprunterLivre);
    connect(btnRetourner, &QPushButton::clicked, this, &MainWindow::retournerLivre);

    btnLayout->addWidget(btnEmprunter);
    btnLayout->addWidget(btnRetourner);
    btnLayout->addStretch();

    layout->addLayout(btnLayout);

    // Table - MODIFIÉE : 7 colonnes au lieu de 6
    tableEmprunts = new QTableWidget();
    tableEmprunts->setColumnCount(7);  // CHANGÉ de 6 à 7
    tableEmprunts->setHorizontalHeaderLabels({
        "ID",
        "ID Adhérent",
        "ID Livre",
        "Date Emprunt",
        "Date Retour Prévu",
        "Date Retour Effectif",  // NOUVELLE COLONNE
        "Statut"
    });
    tableEmprunts->setColumnWidth(0, 80);   // ID
    tableEmprunts->setColumnWidth(1, 100);  // ID Adhérent
    tableEmprunts->setColumnWidth(2, 100);  // ID Livre
    tableEmprunts->setColumnWidth(3, 120);  // Date Emprunt
    tableEmprunts->setColumnWidth(4, 130);  // Date Retour Prévu
    tableEmprunts->setColumnWidth(5, 150);  // Date Retour Effectif
    tableEmprunts->setColumnWidth(6, 200);  // Statut

    tableEmprunts->horizontalHeader()->setStretchLastSection(true);
    tableEmprunts->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableEmprunts->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableEmprunts->setAlternatingRowColors(true);

    layout->addWidget(tableEmprunts);
    stackedWidget->addWidget(pageEmprunts);
}

void MainWindow::setupPageStats() {
    pageStats = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(pageStats);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setSpacing(20);

    QLabel* titre = new QLabel("Statistiques");
    titre->setObjectName("pageTitle");
    layout->addWidget(titre);

    // Boutons de statistiques
    QVBoxLayout* statsLayout = new QVBoxLayout();
    statsLayout->setSpacing(15);

    QPushButton* btnLivresEmpruntes = creerBoutonAction(" Livres actuellement empruntés", "#2196F3");
    QPushButton* btnAdherentsActifs = creerBoutonAction(" Adhérents avec emprunts actifs", "#4CAF50");
    QPushButton* btnRetards = creerBoutonAction(" Adhérents en retard", "#FF9800");

    connect(btnLivresEmpruntes, &QPushButton::clicked, this, &MainWindow::afficherLivresEmpruntes);
    connect(btnAdherentsActifs, &QPushButton::clicked, this, &MainWindow::afficherAdherentsAvecEmprunts);
    connect(btnRetards, &QPushButton::clicked, this, &MainWindow::afficherAdherentsEnRetard);

    statsLayout->addWidget(btnLivresEmpruntes);
    statsLayout->addWidget(btnAdherentsActifs);
    statsLayout->addWidget(btnRetards);

    layout->addLayout(statsLayout);
    layout->addStretch();

    stackedWidget->addWidget(pageStats);
}

QPushButton* MainWindow::creerBoutonAction(const QString& texte, const QString& couleur) {
    QPushButton* btn = new QPushButton(texte);
    btn->setObjectName("actionBtn");
    btn->setCursor(Qt::PointingHandCursor);
    btn->setMinimumHeight(40);
    btn->setStyleSheet(QString(
                           "QPushButton#actionBtn { background-color: %1; color: white; }"
                           "QPushButton#actionBtn:hover { background-color: %2; }"
                           ).arg(couleur, couleur + "DD"));
    return btn;
}

void MainWindow::appliquerStyleModerne() {
    setStyleSheet(R"(
        QMainWindow {
            background-color: #f5f5f5;
        }

        QWidget#sidebar {
            background-color: #2c3e50;
        }

        QLabel#logo {
            font-size: 24px;
            font-weight: bold;
            color: white;
            padding: 10px;
        }

        QPushButton#sidebarBtn {
            background-color: transparent;
            color: #ecf0f1;
            border: none;
            border-radius: 8px;
            padding: 12px 15px;
            text-align: left;
            font-size: 15px;
        }

        QPushButton#sidebarBtn:hover {
            background-color: #34495e;
        }

        QPushButton#sidebarBtn:pressed {
            background-color: #1abc9c;
        }

        QLabel#pageTitle {
            font-size: 28px;
            font-weight: bold;
            color: #2c3e50;
            margin-bottom: 10px;
        }

        QPushButton#actionBtn {
            border: none;
            border-radius: 6px;
            padding: 10px 20px;
            font-size: 14px;
            font-weight: 500;
        }

        QFrame#statCard {
            background-color: white;
            border-radius: 10px;
            padding: 20px;
            border: 1px solid #e0e0e0;
        }

        QFrame#welcomeFrame {
            background-color: white;
            border-radius: 10px;
            padding: 40px;
            border: 1px solid #e0e0e0;
        }

        QTableWidget {
            background-color: white;
            border: 1px solid #e0e0e0;
            border-radius: 8px;
            gridline-color: #f0f0f0;
            color: #000000;
        }

        QTableWidget::item {
            padding: 8px;
            color: #000000;
            border-bottom: 1px solid #f0f0f0;
        }

        QTableWidget::item:selected {
            background-color: #3498db;
            color: white;
        }

        QTableWidget::item:hover {
            background-color: #e3f2fd;
        }

        QHeaderView::section {
            background-color: #34495e;
            color: white;
            padding: 10px;
            border: none;
            font-weight: bold;
        }
    )");
}

// Navigation
void MainWindow::afficherAccueil() {
    mettreAJourAccueil();  // AJOUTER cette ligne
    stackedWidget->setCurrentWidget(pageAccueil);
}


void MainWindow::afficherGestionAdherents() {
    rafraichirTableAdherents();
    stackedWidget->setCurrentWidget(pageAdherents);
}

void MainWindow::afficherGestionLivres() {
    rafraichirTableLivres();
    stackedWidget->setCurrentWidget(pageLivres);
}

void MainWindow::afficherGestionEmprunts() {
    rafraichirTableEmprunts();
    stackedWidget->setCurrentWidget(pageEmprunts);
}

void MainWindow::afficherStatistiques() {
    stackedWidget->setCurrentWidget(pageStats);
}

// Gestion Adhérents
void MainWindow::creerAdherent() {
    QDialog dialog(this);
    dialog.setWindowTitle("Créer un adhérent");
    dialog.setMinimumWidth(400);

    QFormLayout* form = new QFormLayout(&dialog);

    QLineEdit* editNom = new QLineEdit();
    QLineEdit* editPrenom = new QLineEdit();
    QLineEdit* editEmail = new QLineEdit();
    QLineEdit* editTel = new QLineEdit();

    form->addRow("Nom:", editNom);
    form->addRow("Prénom:", editPrenom);
    form->addRow("Email:", editEmail);
    form->addRow("Téléphone:", editTel);

    QHBoxLayout* btnLayout = new QHBoxLayout();
    QPushButton* btnOk = new QPushButton("Créer");
    QPushButton* btnAnnuler = new QPushButton("Annuler");

    connect(btnOk, &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(btnAnnuler, &QPushButton::clicked, &dialog, &QDialog::reject);

    btnLayout->addWidget(btnOk);
    btnLayout->addWidget(btnAnnuler);
    form->addRow(btnLayout);

    if (dialog.exec() == QDialog::Accepted) {
        biblio->creerAdherent(
            editNom->text().toStdString(),
            editPrenom->text().toStdString(),
            editEmail->text().toStdString(),
            editTel->text().toStdString()
            );
        rafraichirTableAdherents();
        mettreAJourAccueil();  // AJOUTER cette ligne
        QMessageBox::information(this, "Succès", "Adhérent créé avec succès!");
    }
}

void MainWindow::modifierAdherent() {
    int row = tableAdherents->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Attention", "Veuillez sélectionner un adhérent!");
        return;
    }

    // Récupérer l'ID de l'adhérent sélectionné
    QString id = tableAdherents->item(row, 0)->text();
    Adherent* adherent = biblio->trouverAdherent(id.toStdString());

    if (!adherent) {
        QMessageBox::warning(this, "Erreur", "Adhérent introuvable!");
        return;
    }

    // Créer le dialogue avec les valeurs actuelles
    QDialog dialog(this);
    dialog.setWindowTitle("Modifier un adhérent");
    dialog.setMinimumWidth(400);

    QFormLayout* form = new QFormLayout(&dialog);

    QLineEdit* editNom = new QLineEdit(QString::fromStdString(adherent->getNom()));
    QLineEdit* editPrenom = new QLineEdit(QString::fromStdString(adherent->getPrenom()));
    QLineEdit* editEmail = new QLineEdit(QString::fromStdString(adherent->getEmail()));
    QLineEdit* editTel = new QLineEdit(QString::fromStdString(adherent->getTelephone()));

    form->addRow("Nom:", editNom);
    form->addRow("Prénom:", editPrenom);
    form->addRow("Email:", editEmail);
    form->addRow("Téléphone:", editTel);

    QHBoxLayout* btnLayout = new QHBoxLayout();
    QPushButton* btnOk = new QPushButton("Modifier");
    QPushButton* btnAnnuler = new QPushButton("Annuler");

    connect(btnOk, &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(btnAnnuler, &QPushButton::clicked, &dialog, &QDialog::reject);

    btnLayout->addWidget(btnOk);
    btnLayout->addWidget(btnAnnuler);
    form->addRow(btnLayout);

    if (dialog.exec() == QDialog::Accepted) {
        biblio->modifierAdherent(
            id.toStdString(),
            editNom->text().toStdString(),
            editPrenom->text().toStdString(),
            editEmail->text().toStdString(),
            editTel->text().toStdString()
            );
        rafraichirTableAdherents();
        QMessageBox::information(this, "Succès", "Adhérent modifié avec succès!");
    }
}

void MainWindow::desabonnerAdherent() {
    int row = tableAdherents->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Attention", "Veuillez sélectionner un adhérent!");
        return;
    }

    QString id = tableAdherents->item(row, 0)->text();

    if (QMessageBox::question(this, "Confirmation", "Désabonner cet adhérent?") == QMessageBox::Yes) {
        if (biblio->desabonnerAdherent(id.toStdString())) {
            rafraichirTableAdherents();
            mettreAJourAccueil();  // AJOUTER cette ligne
            QMessageBox::information(this, "Succès", "Adhérent désabonné!");
        } else {
            QMessageBox::warning(this, "Erreur", "Impossible de désabonner cet adhérent!");
        }
    }
}
void MainWindow::supprimerAdherent() {
    int row = tableAdherents->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Attention", "Veuillez sélectionner un adhérent!");
        return;
    }

    QString id = tableAdherents->item(row, 0)->text();

    if (QMessageBox::question(this, "Confirmation",
                              "Supprimer cet adhérent? Cette action est irréversible!") == QMessageBox::Yes) {
        if (biblio->supprimerAdherent(id.toStdString())) {
            rafraichirTableAdherents();
            mettreAJourAccueil();  // AJOUTER cette ligne
            QMessageBox::information(this, "Succès", "Adhérent supprimé!");
        } else {
            QMessageBox::warning(this, "Erreur", "Impossible de supprimer cet adhérent!");
        }
    }
}

void MainWindow::rafraichirTableAdherents() {
    tableAdherents->setRowCount(0);

    // Récupérer tous les adhérents depuis la bibliothèque
    const vector<Adherent>& adherents = biblio->getAdherents();

    // Remplir la table
    for (size_t i = 0; i < adherents.size(); i++) {
        const Adherent& adh = adherents[i];

        tableAdherents->insertRow(i);

        tableAdherents->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(adh.getId())));
        tableAdherents->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(adh.getNom())));
        tableAdherents->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(adh.getPrenom())));
        tableAdherents->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(adh.getEmail())));
        tableAdherents->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(adh.getTelephone())));
        tableAdherents->setItem(i, 5, new QTableWidgetItem(adh.isActif() ? "ACTIF" : "DÉSABONNÉ"));
    }
}

// Gestion Livres
void MainWindow::ajouterLivre() {
    QDialog dialog(this);
    dialog.setWindowTitle("Ajouter un livre");
    dialog.setMinimumWidth(400);

    QFormLayout* form = new QFormLayout(&dialog);

    QLineEdit* editTitre = new QLineEdit();
    QLineEdit* editAuteur = new QLineEdit();
    QLineEdit* editIsbn = new QLineEdit();
    QLineEdit* editAnnee = new QLineEdit();

    form->addRow("Titre:", editTitre);
    form->addRow("Auteur:", editAuteur);
    form->addRow("ISBN:", editIsbn);
    form->addRow("Année:", editAnnee);

    QHBoxLayout* btnLayout = new QHBoxLayout();
    QPushButton* btnOk = new QPushButton("Ajouter");
    QPushButton* btnAnnuler = new QPushButton("Annuler");

    connect(btnOk, &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(btnAnnuler, &QPushButton::clicked, &dialog, &QDialog::reject);

    btnLayout->addWidget(btnOk);
    btnLayout->addWidget(btnAnnuler);
    form->addRow(btnLayout);

    if (dialog.exec() == QDialog::Accepted) {
        biblio->ajouterLivre(
            editTitre->text().toStdString(),
            editAuteur->text().toStdString(),
            editIsbn->text().toStdString(),
            editAnnee->text().toInt()
            );
        rafraichirTableLivres();
        mettreAJourAccueil();  // AJOUTER cette ligne
        QMessageBox::information(this, "Succès", "Livre ajouté avec succès!");
    }
}

void MainWindow::modifierLivre() {
    int row = tableLivres->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Attention", "Veuillez sélectionner un livre!");
        return;
    }

    QString id = tableLivres->item(row, 0)->text();
    Livre* livre = biblio->trouverLivre(id.toStdString());

    if (!livre) {
        QMessageBox::warning(this, "Erreur", "Livre introuvable!");
        return;
    }

    QDialog dialog(this);
    dialog.setWindowTitle("Modifier un livre");
    dialog.setMinimumWidth(400);

    QFormLayout* form = new QFormLayout(&dialog);

    QLineEdit* editTitre = new QLineEdit(QString::fromStdString(livre->getTitre()));
    QLineEdit* editAuteur = new QLineEdit(QString::fromStdString(livre->getAuteur()));
    QLineEdit* editIsbn = new QLineEdit(QString::fromStdString(livre->getIsbn()));
    QLineEdit* editAnnee = new QLineEdit(QString::number(livre->getAnnee()));

    form->addRow("Titre:", editTitre);
    form->addRow("Auteur:", editAuteur);
    form->addRow("ISBN:", editIsbn);
    form->addRow("Année:", editAnnee);

    QHBoxLayout* btnLayout = new QHBoxLayout();
    QPushButton* btnOk = new QPushButton("Modifier");
    QPushButton* btnAnnuler = new QPushButton("Annuler");

    connect(btnOk, &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(btnAnnuler, &QPushButton::clicked, &dialog, &QDialog::reject);

    btnLayout->addWidget(btnOk);
    btnLayout->addWidget(btnAnnuler);
    form->addRow(btnLayout);

    if (dialog.exec() == QDialog::Accepted) {
        biblio->modifierLivre(
            id.toStdString(),
            editTitre->text().toStdString(),
            editAuteur->text().toStdString(),
            editIsbn->text().toStdString(),
            editAnnee->text().toInt()
            );
        rafraichirTableLivres();
        QMessageBox::information(this, "Succès", "Livre modifié avec succès!");
    }
}

void MainWindow::supprimerLivre() {
    int row = tableLivres->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Attention", "Veuillez sélectionner un livre!");
        return;
    }

    QString id = tableLivres->item(row, 0)->text();

    if (QMessageBox::question(this, "Confirmation",
                              "Supprimer ce livre? Cette action est irréversible!") == QMessageBox::Yes) {
        if (biblio->supprimerLivre(id.toStdString())) {
            rafraichirTableLivres();
            mettreAJourAccueil();  // AJOUTER cette ligne
            QMessageBox::information(this, "Succès", "Livre supprimé!");
        } else {
            QMessageBox::warning(this, "Erreur", "Impossible de supprimer ce livre!");
        }
    }
}

void MainWindow::rafraichirTableLivres() {
    tableLivres->setRowCount(0);

    // Récupérer tous les livres depuis la bibliothèque
    const vector<Livre>& livres = biblio->getLivres();

    // Remplir la table
    for (size_t i = 0; i < livres.size(); i++) {
        const Livre& liv = livres[i];

        tableLivres->insertRow(i);

        tableLivres->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(liv.getId())));
        tableLivres->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(liv.getTitre())));
        tableLivres->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(liv.getAuteur())));
        tableLivres->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(liv.getIsbn())));
        tableLivres->setItem(i, 4, new QTableWidgetItem(QString::number(liv.getAnnee())));
        tableLivres->setItem(i, 5, new QTableWidgetItem(liv.isDisponible() ? "DISPONIBLE" : "EMPRUNTÉ"));
    }
}

// Gestion Emprunts
void MainWindow::emprunterLivre() {
    QDialog dialog(this);
    dialog.setWindowTitle("Emprunter un livre");
    dialog.setMinimumWidth(400);

    QFormLayout* form = new QFormLayout(&dialog);

    QLineEdit* editIdAdherent = new QLineEdit();
    QLineEdit* editIdLivre = new QLineEdit();

    form->addRow("ID Adhérent:", editIdAdherent);
    form->addRow("ID Livre:", editIdLivre);

    QHBoxLayout* btnLayout = new QHBoxLayout();
    QPushButton* btnOk = new QPushButton("Emprunter");
    QPushButton* btnAnnuler = new QPushButton("Annuler");

    connect(btnOk, &QPushButton::clicked, &dialog, &QDialog::accept);
    connect(btnAnnuler, &QPushButton::clicked, &dialog, &QDialog::reject);

    btnLayout->addWidget(btnOk);
    btnLayout->addWidget(btnAnnuler);
    form->addRow(btnLayout);

    if (dialog.exec() == QDialog::Accepted) {
        string idEmprunt = biblio->emprunterLivre(
            editIdAdherent->text().toStdString(),
            editIdLivre->text().toStdString()
            );

        if (!idEmprunt.empty()) {
            rafraichirTableEmprunts();
            rafraichirTableLivres();
            mettreAJourAccueil();  // AJOUTER cette ligne
            QMessageBox::information(this, "Succès",
                                     QString("Emprunt créé avec succès! ID: %1").arg(QString::fromStdString(idEmprunt)));
        } else {
            QMessageBox::warning(this, "Erreur",
                                 "Impossible de créer l'emprunt. Vérifiez que l'adhérent et le livre existent et que le livre est disponible.");
        }
    }
}

void MainWindow::retournerLivre() {
    int row = tableEmprunts->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Attention", "Veuillez sélectionner un emprunt!");
        return;
    }

    QString id = tableEmprunts->item(row, 0)->text();

    if (QMessageBox::question(this, "Confirmation", "Marquer ce livre comme retourné?") == QMessageBox::Yes) {
        if (biblio->retournerLivre(id.toStdString())) {
            rafraichirTableEmprunts();
            rafraichirTableLivres();
            mettreAJourAccueil();  // AJOUTER cette ligne
            QMessageBox::information(this, "Succès", "Livre retourné avec succès!");
        } else {
            QMessageBox::warning(this, "Erreur", "Impossible de retourner ce livre!");
        }
    }
}

void MainWindow::rafraichirTableEmprunts() {
    tableEmprunts->setRowCount(0);

    // Récupérer tous les emprunts depuis la bibliothèque
    const vector<Emprunt>& emprunts = biblio->getEmprunts();

    // Remplir la table
    for (size_t i = 0; i < emprunts.size(); i++) {
        const Emprunt& emp = emprunts[i];

        tableEmprunts->insertRow(i);

        // Colonne 0: ID
        tableEmprunts->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(emp.getId())));

        // Colonne 1: ID Adhérent
        tableEmprunts->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(emp.getIdAdherent())));

        // Colonne 2: ID Livre
        tableEmprunts->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(emp.getIdLivre())));

        // Colonne 3: Date d'emprunt
        time_t dateEmprunt = emp.getDateEmprunt();
        char buffer[80];
        struct tm* timeinfo = localtime(&dateEmprunt);
        strftime(buffer, 80, "%d/%m/%Y", timeinfo);
        tableEmprunts->setItem(i, 3, new QTableWidgetItem(QString(buffer)));

        // Colonne 4: Date de retour prévue
        time_t dateRetourPrevu = emp.getDateRetourPrevu();
        timeinfo = localtime(&dateRetourPrevu);
        strftime(buffer, 80, "%d/%m/%Y", timeinfo);
        tableEmprunts->setItem(i, 4, new QTableWidgetItem(QString(buffer)));

        // Colonne 5: Date de retour effectif - NOUVELLE
        QTableWidgetItem* itemRetourEffectif;
        if (emp.isRetourne() && emp.getDateRetourEffectif() > 0) {
            // Le livre a été retourné, afficher la date
            time_t dateRetourEffectif = emp.getDateRetourEffectif();
            timeinfo = localtime(&dateRetourEffectif);
            strftime(buffer, 80, "%d/%m/%Y", timeinfo);
            itemRetourEffectif = new QTableWidgetItem(QString(buffer));

            // Colorer en vert si retour à temps, en rouge si en retard
            if (dateRetourEffectif <= dateRetourPrevu) {
                itemRetourEffectif->setForeground(QBrush(QColor("#4CAF50")));  // Vert
                itemRetourEffectif->setFont(QFont("Arial", 9, QFont::Bold));
            } else {
                itemRetourEffectif->setForeground(QBrush(QColor("#F44336")));  // Rouge
                itemRetourEffectif->setFont(QFont("Arial", 9, QFont::Bold));
            }
        } else {
            // Le livre n'a pas encore été retourné
            itemRetourEffectif = new QTableWidgetItem("-");
            itemRetourEffectif->setForeground(QBrush(QColor("#999999")));  // Gris
            itemRetourEffectif->setFont(QFont("Arial", 9, QFont::Bold));
        }
        tableEmprunts->setItem(i, 5, itemRetourEffectif);

        // Colonne 6: Statut
        QString statut;
        QTableWidgetItem* itemStatut;

        if (emp.isRetourne()) {
            // Vérifier si le retour était en retard
            if (emp.getDateRetourEffectif() <= dateRetourPrevu) {
                statut = " RETOURNÉ À TEMPS";
                itemStatut = new QTableWidgetItem(statut);
                itemStatut->setForeground(QBrush(QColor("#4CAF50")));
            } else {
                int joursRetard = (int)((emp.getDateRetourEffectif() - dateRetourPrevu) / (24 * 60 * 60));
                statut = QString("️ RETOURNÉ EN RETARD (%1j)").arg(joursRetard);
                itemStatut = new QTableWidgetItem(statut);
                itemStatut->setForeground(QBrush(QColor("#FF9800")));
            }
        } else if (emp.estEnRetard()) {
            statut = " EN RETARD (" + QString::number(emp.joursRetard()) + " jours)";
            itemStatut = new QTableWidgetItem(statut);
            itemStatut->setForeground(QBrush(QColor("#F44336")));
            itemStatut->setFont(QFont("Arial", 9, QFont::Bold));
        } else {
            statut = " EN COURS";
            itemStatut = new QTableWidgetItem(statut);
            itemStatut->setForeground(QBrush(QColor("#2196F3")));
        }

        tableEmprunts->setItem(i, 6, itemStatut);
    }
}

// Statistiques
void MainWindow::afficherLivresEmpruntes() {
    vector<Livre> livresEmpruntes = biblio->getLivresEmpruntes();

    if (livresEmpruntes.empty()) {
        QMessageBox::information(this, "Statistiques", "Aucun livre n'est actuellement emprunté.");
        return;
    }

    // Créer un dialogue pour afficher les résultats
    QDialog dialog(this);
    dialog.setWindowTitle("Livres actuellement empruntés");
    dialog.setMinimumSize(800, 500);

    QVBoxLayout* layout = new QVBoxLayout(&dialog);

    QLabel* titre = new QLabel(QString("Total: %1 livre(s) emprunté(s)").arg(livresEmpruntes.size()));
    titre->setStyleSheet("font-size: 16px; font-weight: bold; margin-bottom: 10px;");
    layout->addWidget(titre);

    // Créer une table pour afficher les livres
    QTableWidget* table = new QTableWidget();
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels({"ID", "Titre", "Auteur", "ISBN", "Année"});
    table->horizontalHeader()->setStretchLastSection(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);

    // Remplir la table
    table->setRowCount(livresEmpruntes.size());
    for (size_t i = 0; i < livresEmpruntes.size(); i++) {
        const Livre& liv = livresEmpruntes[i];

        table->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(liv.getId())));
        table->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(liv.getTitre())));
        table->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(liv.getAuteur())));
        table->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(liv.getIsbn())));
        table->setItem(i, 4, new QTableWidgetItem(QString::number(liv.getAnnee())));
    }

    layout->addWidget(table);

    // Bouton Fermer
    QPushButton* btnFermer = new QPushButton("Fermer");
    connect(btnFermer, &QPushButton::clicked, &dialog, &QDialog::accept);
    layout->addWidget(btnFermer);

    dialog.exec();
}


void MainWindow::afficherAdherentsAvecEmprunts() {
    vector<Adherent> adherentsAvecEmprunts = biblio->getAdherentsAvecEmprunts();

    if (adherentsAvecEmprunts.empty()) {
        QMessageBox::information(this, "Statistiques", "Aucun adhérent n'a d'emprunt actif.");
        return;
    }

    // Créer un dialogue pour afficher les résultats
    QDialog dialog(this);
    dialog.setWindowTitle("Adhérents avec emprunts actifs");
    dialog.setMinimumSize(900, 500);

    QVBoxLayout* layout = new QVBoxLayout(&dialog);

    QLabel* titre = new QLabel(QString("Total: %1 adhérent(s) avec emprunt(s) actif(s)").arg(adherentsAvecEmprunts.size()));
    titre->setStyleSheet("font-size: 16px; font-weight: bold; margin-bottom: 10px;");
    layout->addWidget(titre);

    // Créer une table pour afficher les adhérents
    QTableWidget* table = new QTableWidget();
    table->setColumnCount(6);
    table->setHorizontalHeaderLabels({"ID", "Nom", "Prénom", "Email", "Téléphone", "Nb Emprunts"});
    table->horizontalHeader()->setStretchLastSection(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);

    // Remplir la table
    table->setRowCount(adherentsAvecEmprunts.size());
    for (size_t i = 0; i < adherentsAvecEmprunts.size(); i++) {
        const Adherent& adh = adherentsAvecEmprunts[i];

        // Compter le nombre d'emprunts actifs pour cet adhérent
        vector<Emprunt> empruntsAdherent = biblio->getEmpruntsAdherent(adh.getId());
        int nbEmpruntsActifs = 0;
        for (const auto& emp : empruntsAdherent) {
            if (!emp.isRetourne()) {
                nbEmpruntsActifs++;
            }
        }

        table->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(adh.getId())));
        table->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(adh.getNom())));
        table->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(adh.getPrenom())));
        table->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(adh.getEmail())));
        table->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(adh.getTelephone())));
        table->setItem(i, 5, new QTableWidgetItem(QString::number(nbEmpruntsActifs)));
    }

    layout->addWidget(table);

    // Bouton Fermer
    QPushButton* btnFermer = new QPushButton("Fermer");
    connect(btnFermer, &QPushButton::clicked, &dialog, &QDialog::accept);
    layout->addWidget(btnFermer);

    dialog.exec();
}

void MainWindow::afficherAdherentsEnRetard() {
    vector<Adherent> adherentsEnRetard = biblio->getAdherentsEnRetard();

    if (adherentsEnRetard.empty()) {
        QMessageBox::information(this, "Statistiques", "Aucun adhérent n'est en retard.");
        return;
    }

    // Créer un dialogue pour afficher les résultats
    QDialog dialog(this);
    dialog.setWindowTitle("Adhérents en retard");
    dialog.setMinimumSize(1000, 500);

    QVBoxLayout* layout = new QVBoxLayout(&dialog);

    QLabel* titre = new QLabel(QString("️ Total: %1 adhérent(s) en retard").arg(adherentsEnRetard.size()));
    titre->setStyleSheet("font-size: 16px; font-weight: bold; color: #FF9800; margin-bottom: 10px;");
    layout->addWidget(titre);

    // Créer une table pour afficher les adhérents
    QTableWidget* table = new QTableWidget();
    table->setColumnCount(7);
    table->setHorizontalHeaderLabels({"ID", "Nom", "Prénom", "Email", "Téléphone", "Nb Retards", "Max Jours Retard"});
    table->horizontalHeader()->setStretchLastSection(true);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setAlternatingRowColors(true);

    // Remplir la table
    table->setRowCount(adherentsEnRetard.size());
    for (size_t i = 0; i < adherentsEnRetard.size(); i++) {
        const Adherent& adh = adherentsEnRetard[i];

        // Compter le nombre d'emprunts en retard et trouver le retard maximum
        vector<Emprunt> empruntsAdherent = biblio->getEmpruntsAdherent(adh.getId());
        int nbRetards = 0;
        int maxJoursRetard = 0;

        for (const auto& emp : empruntsAdherent) {
            if (emp.estEnRetard()) {
                nbRetards++;
                int joursRetard = emp.joursRetard();
                if (joursRetard > maxJoursRetard) {
                    maxJoursRetard = joursRetard;
                }
            }
        }

        table->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(adh.getId())));
        table->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(adh.getNom())));
        table->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(adh.getPrenom())));
        table->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(adh.getEmail())));
        table->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(adh.getTelephone())));
        table->setItem(i, 5, new QTableWidgetItem(QString::number(nbRetards)));

        // Colorer en rouge les jours de retard
        QTableWidgetItem* itemRetard = new QTableWidgetItem(QString::number(maxJoursRetard));
        itemRetard->setForeground(QBrush(QColor("#F44336")));
        itemRetard->setFont(QFont("Arial", 10, QFont::Bold));
        table->setItem(i, 6, itemRetard);
    }

    layout->addWidget(table);

    // Message d'avertissement
    QLabel* avertissement = new QLabel(" Ces adhérents doivent être contactés pour le retour des livres.");
    avertissement->setStyleSheet("color: #FF9800; margin-top: 10px; font-style: italic;");
    layout->addWidget(avertissement);

    // Bouton Fermer
    QPushButton* btnFermer = new QPushButton("Fermer");
    connect(btnFermer, &QPushButton::clicked, &dialog, &QDialog::accept);
    layout->addWidget(btnFermer);

    dialog.exec();
}

void MainWindow::mettreAJourAccueil() {
    // Trouver le layout des cartes (c'est le 2ème élément du layout principal)
    QVBoxLayout* mainLayout = dynamic_cast<QVBoxLayout*>(pageAccueil->layout());
    if (!mainLayout) return;

    // Le layout des cartes est à l'index 1 (après le titre)
    QLayoutItem* cartesItem = mainLayout->itemAt(1);
    if (!cartesItem) return;

    QHBoxLayout* cartesLayout = dynamic_cast<QHBoxLayout*>(cartesItem->layout());
    if (!cartesLayout) return;

    // Mettre à jour chaque carte
    for (int i = 0; i < cartesLayout->count(); i++) {
        QLayoutItem* item = cartesLayout->itemAt(i);
        if (!item) continue;

        QFrame* carte = dynamic_cast<QFrame*>(item->widget());
        if (!carte) continue;

        QVBoxLayout* carteLayout = dynamic_cast<QVBoxLayout*>(carte->layout());
        if (!carteLayout || carteLayout->count() < 2) continue;

        // Le label de valeur est le 2ème élément (index 1)
        QLabel* lblValeur = dynamic_cast<QLabel*>(carteLayout->itemAt(1)->widget());
        if (!lblValeur) continue;

        // Mettre à jour selon la carte (on se base sur l'ordre)
        if (i == 0) {
            // Carte Adhérents
            lblValeur->setText(QString::number(biblio->getNombreAdherents()));
        } else if (i == 1) {
            // Carte Livres
            lblValeur->setText(QString::number(biblio->getNombreLivres()));
        } else if (i == 2) {
            // Carte Emprunts actifs
            lblValeur->setText(QString::number(biblio->getNombreEmpruntsActifs()));
        }
    }
}

