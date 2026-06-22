#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include "plateau.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void dectectionClicCase();

private:
    plateau p;
    QPushButton *cases[8][8];
    bool premierClic = true;
    int ligneDepart = 0;
    int colonneDepart = 0;

    void rafraichirIconesPieces();
    void faireJouerIA();
    void resetCouleurCase(int lig, int col);
    void afficherCasesValides(int lig, int col);  // NOUVEAU : surbrillance
    void effacerCasesValides();                   // NOUVEAU : nettoyer surbrillance
};

#endif // MAINWINDOW_H
