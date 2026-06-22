#include "plateau.h"
#include <cmath>
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

plateau::plateau() {
    init_Plateau();
    cp = 0;
    tour = 0;
}

plateau::~plateau() {}

void plateau::init_Plateau() {
    for(int i = 0; i < 8; i++)
        for(int j = 0; j < 8; j++)
            ech[i][j] = 0;

    for(int j = 0; j < 8; j++) {
        ech[1][j] = -1;
        ech[6][j] =  1;
    }

    ech[0][0]=-2; ech[0][1]=-3; ech[0][2]=-7;
    ech[0][3]=-5; ech[0][4]=-6; ech[0][5]=-4;
    ech[0][6]=-3; ech[0][7]=-2;

    ech[7][0]=2; ech[7][1]=3; ech[7][2]=7;
    ech[7][3]=5; ech[7][4]=6; ech[7][5]=4;
    ech[7][6]=3; ech[7][7]=2;
}

int plateau::get_Tour() { return tour; }

int plateau::get_Piece(int i, int j) { return ech[i][j]; }

int plateau::check_arival_space(int ld, int cd, int la, int ca) {
    if((ech[ld][cd]>0 && ech[la][ca]<0) ||
       (ech[ld][cd]<0 && ech[la][ca]>0) ||
        ech[la][ca]==0)
        return 1;
    return 0;
}

int plateau::eval_pion(int ld, int cd, int la, int ca) {
    if(ech[ld][cd] == 1) {
        if(la==ld-1 && ca==cd && ech[la][ca]==0) return 1;
        if(ld==6 && la==ld-2 && ca==cd && ech[ld-1][cd]==0 && ech[la][ca]==0) return 1;
        if(la==ld-1 && (ca==cd+1||ca==cd-1) && ech[la][ca]<0) return 1;
    }
    if(ech[ld][cd] == -1) {
        if(la==ld+1 && ca==cd && ech[la][ca]==0) return 1;
        if(ld==1 && la==ld+2 && ca==cd && ech[ld+1][cd]==0 && ech[la][ca]==0) return 1;
        if(la==ld+1 && (ca==cd+1||ca==cd-1) && ech[la][ca]>0) return 1;
    }
    return 0;
}

int plateau::eval_cavalier(int ld, int cd, int la, int ca) {
    if(((ld+2==la)&&(cd+1==ca))||((ld+2==la)&&(cd-1==ca))||
       ((ld+1==la)&&(cd+2==ca))||((ld-1==la)&&(cd+2==ca))||
       ((ld-2==la)&&(cd+1==ca))||((ld-2==la)&&(cd-1==ca))||
       ((ld+1==la)&&(cd-2==ca))||((ld-1==la)&&(cd-2==ca)))
        return check_arival_space(ld,cd,la,ca);
    return 0;
}

// CORRECTION : eval_tour avait un bug de logique — les deux branches
// (même ligne / même colonne) s'écrasaient mutuellement avec ok=true.
// On les traite maintenant séparément et on retourne dès qu'on trouve un chemin libre.
int plateau::eval_tour(int ld, int cd, int la, int ca) {
    if(ld == la && cd != ca) {
        // Déplacement horizontal
        int mn = min(cd, ca) + 1, mx = max(cd, ca);
        for(int i = mn; i < mx; i++)
            if(ech[ld][i] != 0) return 0; // chemin bloqué
        return check_arival_space(ld, cd, la, ca);
    }
    if(cd == ca && ld != la) {
        // Déplacement vertical
        int mn = min(ld, la) + 1, mx = max(ld, la);
        for(int i = mn; i < mx; i++)
            if(ech[i][cd] != 0) return 0; // chemin bloqué
        return check_arival_space(ld, cd, la, ca);
    }
    return 0;
}

int plateau::eval_fou(int ld, int cd, int la, int ca) {
    if(abs(la-ld) == abs(ca-cd) && ld != la) {
        int dr = (la > ld) ? 1 : -1;
        int dc = (ca > cd) ? 1 : -1;
        for(int i = 1; i < abs(la-ld); i++)
            if(ech[ld+i*dr][cd+i*dc] != 0) return 0; // chemin bloqué
        return check_arival_space(ld, cd, la, ca);
    }
    return 0;
}

int plateau::eval_dame(int ld, int cd, int la, int ca) {
    return (eval_tour(ld,cd,la,ca) || eval_fou(ld,cd,la,ca)) ? 1 : 0;
}

int plateau::eval_special(int ld, int cd, int la, int ca) {
    // Pièce spéciale (code 7) : fou blanc déplacé en [7][2]
    // On lui donne les règles du fou normal
    return eval_fou(ld, cd, la, ca);
}

int plateau::eval_roi(int ld, int cd, int la, int ca) {
    if(abs(la-ld) < 2 && abs(ca-cd) < 2 && (ld != la || cd != ca))
        return check_arival_space(ld, cd, la, ca);
    return 0;
}

int plateau::evaluation(int ld, int cd, int la, int ca) {
    switch(abs(ech[ld][cd])) {
        case 1: return eval_pion(ld,cd,la,ca);
        case 2: return eval_tour(ld,cd,la,ca);
        case 3: return eval_cavalier(ld,cd,la,ca);
        case 4: return eval_fou(ld,cd,la,ca);
        case 5: return eval_dame(ld,cd,la,ca);
        case 6: return eval_roi(ld,cd,la,ca);
        case 7: return eval_special(ld,cd,la,ca);
    }
    return 0;
}

int plateau::roi_en_echec(int couleur) {
    int ki=-1, kj=-1;
    for(int i=0;i<8;i++)
        for(int j=0;j<8;j++)
            if(ech[i][j] == couleur*6) { ki=i; kj=j; }
    if(ki==-1) return 1; // roi absent → considéré en échec
    for(int i=0;i<8;i++)
        for(int j=0;j<8;j++) {
            if(couleur==1  && ech[i][j]<0 && evaluation(i,j,ki,kj)==1) return 1;
            if(couleur==-1 && ech[i][j]>0 && evaluation(i,j,ki,kj)==1) return 1;
        }
    return 0;
}

int plateau::a_mouvement_legal(int couleur) {
    for(int i=0;i<8;i++) for(int j=0;j<8;j++) {
        if(couleur==1  && ech[i][j]<=0) continue;
        if(couleur==-1 && ech[i][j]>=0) continue;
        for(int k=0;k<8;k++) for(int l=0;l<8;l++) {
            if(evaluation(i,j,k,l)==1) {
                int sauv=ech[k][l], piece=ech[i][j];
                ech[k][l]=piece; ech[i][j]=0;
                int enc=roi_en_echec(couleur);
                ech[i][j]=piece; ech[k][l]=sauv;
                if(enc==0) return 1;
            }
        }
    }
    return 0;
}

int plateau::fin_Partie() {
    int couleur = (tour % 2 == 0) ? 1 : -1;
    if(roi_en_echec(couleur)==1 && a_mouvement_legal(couleur)==0) {
        if(couleur==1) cout << "Echec et mat ! Les Noirs gagnent !" << endl;
        else           cout << "Echec et mat ! Les Blancs gagnent !" << endl;
        return 1;
    }
    if(roi_en_echec(couleur)==0 && a_mouvement_legal(couleur)==0) {
        cout << "Pat ! Match nul !" << endl;
        return 1;
    }
    if(roi_en_echec(couleur)==1) {
        if(couleur==1) cout << "Echec au Roi Blanc !" << endl;
        else           cout << "Echec au Roi Noir !" << endl;
    }
    return 0;
}

bool plateau::mov_Piece(int ld, int cd, int la, int ca) {
    // Vérification de base : ne pas jouer sur place
    if(ld == la && cd == ca) return false;

    // 1. Le mouvement est-il légal pour cette pièce ?
    if(evaluation(ld, cd, la, ca) != 1) {
        cout << "ERREUR : Mouvement interdit pour cette piece !\n";
        return false;
    }

    // 2. Simuler le coup et vérifier qu'on ne laisse pas son roi en échec
    int piece_depart  = ech[ld][cd];
    int piece_arrivee = ech[la][ca];

    ech[la][ca] = piece_depart;
    ech[ld][cd] = 0;

    int couleur_joueur = (piece_depart > 0) ? 1 : -1;
    if(roi_en_echec(couleur_joueur) == 1) {
        cout << "Coup impossible : Votre Roi est ou reste en ECHEC !\n";
        // Annuler le coup
        ech[ld][cd] = piece_depart;
        ech[la][ca] = piece_arrivee;
        return false;
    }

    // Coup validé définitivement
    tour++;
    return true;
}

// CORRECTION : scanner_Plateau_IA remet cp=0 au début pour éviter
// les doublons si elle est appelée plusieurs fois
void plateau::scanner_Plateau_IA() {
    cp = 0; // reset propre avant chaque scan
    int rep = 0;
    for(int i=0;i<8;i++) for(int j=0;j<8;j++) {
        if(ech[i][j] < 0) {
            for(int k=0;k<8;k++) for(int l=0;l<8;l++) {
                if(ech[k][l] >= 0) {
                    switch(ech[i][j]) {
                        case -1: rep=eval_pion(i,j,k,l);     break;
                        case -2: rep=eval_tour(i,j,k,l);     break;
                        case -3: rep=eval_cavalier(i,j,k,l); break;
                        case -4: rep=eval_fou(i,j,k,l);      break;
                        case -5: rep=eval_dame(i,j,k,l);     break;
                        case -6: rep=eval_roi(i,j,k,l);      break;
                        case -7: rep=eval_special(i,j,k,l);  break;
                        default: rep=0; break;
                    }
                    if(rep==1 && cp < 1000) {
                        t[cp].ld=i; t[cp].cd=j;
                        t[cp].la=k; t[cp].ca=l;
                        t[cp].poid=0; cp++;
                    }
                }
            }
        }
    }
}

void plateau::evalMovIA() {
    if(cp == 0) return;

    int poids[] = {0, 5, 15, 10, 20, 50, 1000, 30};
    for(int i=0;i<cp;i++)
        if(ech[t[i].la][t[i].ca] > 0 && ech[t[i].la][t[i].ca] < 8)
            t[i].poid += poids[ech[t[i].la][t[i].ca]];

    // Tri décroissant par poids
    for(int i=0;i<cp;i++)
        for(int j=i+1;j<cp;j++)
            if(t[i].poid < t[j].poid) {
                predict_move tmp=t[i]; t[i]=t[j]; t[j]=tmp;
            }

    // Parmi les coups de poids égal, choisir aléatoirement
    int cpMp = 0;
    for(int j=0;j<cp;j++) {
        if(t[0].poid == t[j].poid) cpMp++;
        else break;
    }
    srand((unsigned)time(NULL));
    int val = rand() % cpMp;
    predict_move tmp = t[0]; t[0] = t[val]; t[val] = tmp;
}

// CORRECTION : deplacer_IA ne rescanne plus le plateau (c'est faireJouerIA
// qui appelle scanner + eval + deplacer dans le bon ordre)
void plateau::deplacer_IA() {
    if(cp == 0) return;
    ech[t[0].la][t[0].ca] = ech[t[0].ld][t[0].cd];
    ech[t[0].ld][t[0].cd] = 0;
    cp = 0; // reset après utilisation
    tour++;
}
