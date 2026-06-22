#include "mainwindow.h"
#include <QGridLayout>
#include <QWidget>
#include <QMessageBox>
#include <QIcon>
#include <QSize>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Jeu d'Echecs - Mode Graphique");

    QWidget *centralWidget = new QWidget(this);
    QGridLayout *layoutGrille = new QGridLayout(centralWidget);
    layoutGrille->setSpacing(0);

    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            cases[i][j] = new QPushButton(this);
            cases[i][j]->setFixedSize(65, 65);
            cases[i][j]->setProperty("ligne", i);
            cases[i][j]->setProperty("colonne", j);

            if ((i + j) % 2 == 0)
                cases[i][j]->setStyleSheet("background-color: #f0d9b5; border: none;");
            else
                cases[i][j]->setStyleSheet("background-color: #b58863; border: none;");

            connect(cases[i][j], &QPushButton::clicked, this, &MainWindow::dectectionClicCase);
            layoutGrille->addWidget(cases[i][j], i, j);
        }
    }

    setCentralWidget(centralWidget);
    rafraichirIconesPieces();
}

MainWindow::~MainWindow() {}

// ── Remet la couleur normale d'une case (sans bordure ni surbrillance) ────────
void MainWindow::resetCouleurCase(int lig, int col) {
    if ((lig + col) % 2 == 0)
        cases[lig][col]->setStyleSheet("background-color: #f0d9b5; border: none;");
    else
        cases[lig][col]->setStyleSheet("background-color: #b58863; border: none;");
}

// ── Affiche les cases valides après le 1er clic ───────────────────────────────
void MainWindow::afficherCasesValides(int lig, int col) {
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            if (i == lig && j == col) continue; // ignorer la case sélectionnée

            if (p.evaluation(lig, col, i, j) == 1) {
                bool caseEnnemie = (p.get_Piece(i, j) != 0); // case occupée par ennemi

                QString couleurFond = ((i + j) % 2 == 0) ? "#f0d9b5" : "#b58863";

                if (caseEnnemie) {
                    // Cercle orange/rouge pour capture possible
                    cases[i][j]->setStyleSheet(
                        "background-color: " + couleurFond + ";"
                        "border: 4px solid #e74c3c;"
                        "border-radius: 8px;"
                    );
                } else {
                    // Cercle vert pour déplacement libre
                    // On simule un cercle avec border-radius élevé + padding
                    cases[i][j]->setStyleSheet(
                        "background-color: " + couleurFond + ";"
                        "border: none;"
                        // Le "cercle" vert est rendu via un fond radial simulé
                        // en Qt on utilise un background avec border-radius sur le bouton
                        // La meilleure approche Qt : fond coloré centré
                        "image: none;"
                    );
                    // On superpose un effet visuel : fond semi-transparent vert
                    cases[i][j]->setStyleSheet(
                        "QPushButton {"
                        "  background-color: " + couleurFond + ";"
                        "  border: none;"
                        "}"
                        "QPushButton::flat {"
                        "  background: transparent;"
                        "}"
                    );
                    // Solution propre Qt : on dessine un rond vert via stylesheet avancée
                    cases[i][j]->setStyleSheet(
                        "background-color: " + couleurFond + ";"
                        "border: 14px solid " + couleurFond + ";"
                        "border-radius: 6px;"
                        "background-clip: content;"
                        // Fond de contenu vert (le "cercle")
                    );
                    // ── Approche finale retenue : overlay couleur sur fond ──
                    // Qt supporte les dégradés radiaux dans stylesheet
                    cases[i][j]->setStyleSheet(
                        "background-color: qradialgradient("
                        "  cx:0.5, cy:0.5, radius:0.35,"
                        "  fx:0.5, fy:0.5,"
                        "  stop:0 rgba(46,204,113,200),"
                        "  stop:0.35 rgba(46,204,113,200),"
                        "  stop:0.36 rgba(0,0,0,0),"
                        "  stop:1 " + couleurFond + ");"
                        "border: none;"
                    );
                }
            }
        }
    }
}

// ── Efface toutes les surbrillances (remet les couleurs normales) ─────────────
void MainWindow::effacerCasesValides() {
    for (int i = 0; i < 8; ++i)
        for (int j = 0; j < 8; ++j)
            resetCouleurCase(i, j);
}

// ── Gestion des clics ─────────────────────────────────────────────────────────
void MainWindow::dectectionClicCase() {
    QPushButton *boutonClique = qobject_cast<QPushButton*>(sender());
    if (!boutonClique) return;

    int lig = boutonClique->property("ligne").toInt();
    int col = boutonClique->property("colonne").toInt();

    qDebug() << "Clic detecte - lig:" << lig << "col:" << col << "premierClic:" << premierClic;

    if (premierClic) {
        // ── 1er clic : sélection de la pièce ──────────────────────────────
        if (p.get_Piece(lig, col) == 0) return; // case vide

        bool tourBlancs = (p.get_Tour() % 2 == 0);
        int piece = p.get_Piece(lig, col);

        if (tourBlancs && piece < 0) return;
        if (!tourBlancs && piece > 0) return;

        ligneDepart   = lig;
        colonneDepart = col;
        premierClic   = false;

        // Bordure bleue sur la pièce sélectionnée
        QString base = ((lig + col) % 2 == 0)
                           ? "background-color: #f0d9b5;"
                           : "background-color: #b58863;";
        boutonClique->setStyleSheet(base + "border: 3px solid #3498db;");

        // NOUVEAU : afficher les cases valides
        afficherCasesValides(lig, col);
    }
    else {
        // ── 2ème clic : destination ────────────────────────────────────────

        // Nettoyer toutes les surbrillances
        effacerCasesValides();

        // Re-clic sur la même case → annuler la sélection
        if (lig == ligneDepart && col == colonneDepart) {
            premierClic = true;
            return;
        }

        // Clic sur une autre pièce alliée → changer la sélection
        bool tourBlancs = (p.get_Tour() % 2 == 0);
        int pieceDestination = p.get_Piece(lig, col);

        if ((tourBlancs && pieceDestination > 0) || (!tourBlancs && pieceDestination < 0)) {
            ligneDepart   = lig;
            colonneDepart = col;
            premierClic   = false;

            QString base = ((lig + col) % 2 == 0)
                               ? "background-color: #f0d9b5;"
                               : "background-color: #b58863;";
            cases[lig][col]->setStyleSheet(base + "border: 3px solid #3498db;");

            // NOUVEAU : afficher les cases valides pour la nouvelle pièce
            afficherCasesValides(lig, col);
            return;
        }

        premierClic = true;

        // Tenter le déplacement
        bool coupReussi = p.mov_Piece(ligneDepart, colonneDepart, lig, col);

        if (coupReussi) {
            rafraichirIconesPieces();

            if (p.fin_Partie() != 0) {
                QMessageBox::information(this, "Fin de partie", "La partie est terminée !");
                return;
            }

            faireJouerIA();
        }
        else {
            QMessageBox::warning(this, "Coup invalide", "Mouvement interdit !");
        }
    }
}

// ── IA ────────────────────────────────────────────────────────────────────────
void MainWindow::faireJouerIA() {
    if (p.get_Tour() % 2 != 0 && p.fin_Partie() == 0) {
        p.scanner_Plateau_IA();
        p.evalMovIA();
        p.deplacer_IA();
        rafraichirIconesPieces();

        if (p.fin_Partie() != 0) {
            QMessageBox::information(this, "Fin de partie", "L'IA a terminé la partie !");
        }
    }
}

// ── Rafraîchissement des icônes ───────────────────────────────────────────────
void MainWindow::rafraichirIconesPieces() {
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            int piece = p.get_Piece(i, j);
            QString cheminIcone = "";

            switch (piece) {
            case  1: cheminIcone = ":/image/pion_blanc.svg";     break;
            case  2: cheminIcone = ":/image/tour_blanc.svg";     break;
            case  3: cheminIcone = ":/image/cavalier_blanc.svg"; break;
            case  4: cheminIcone = ":/image/fou_blanc.svg";      break;
            case  5: cheminIcone = ":/image/dame_blanc.svg";     break;
            case  6: cheminIcone = ":/image/roi_blanc.svg";      break;
            case  7: cheminIcone = ":/image/fou_blanc.svg";      break;

            case -1: cheminIcone = ":/image/pion_noir.svg";      break;
            case -2: cheminIcone = ":/image/tour_noir.svg";      break;
            case -3: cheminIcone = ":/image/cavalier_noir.svg";  break;
            case -4: cheminIcone = ":/image/fou_noir.svg";       break;
            case -5: cheminIcone = ":/image/dame_noir.svg";      break;
            case -6: cheminIcone = ":/image/roi_noir.svg";       break;
            case -7: cheminIcone = ":/image/fou_noir.svg";       break;

            default: cheminIcone = ""; break;
            }

            if (!cheminIcone.isEmpty()) {
                cases[i][j]->setIcon(QIcon(cheminIcone));
                cases[i][j]->setIconSize(QSize(50, 50));
            } else {
                cases[i][j]->setIcon(QIcon());
            }

            resetCouleurCase(i, j);
        }
    }
}
