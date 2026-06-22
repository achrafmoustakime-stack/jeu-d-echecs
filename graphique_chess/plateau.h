#ifndef PLATEAU_H
#define PLATEAU_H

struct predict_move {
    int ld, cd, la, ca, poid;
};

class plateau {
public:
    plateau();
    ~plateau();

    void init_Plateau();
    int  get_Tour();
    int  get_Piece(int i, int j);
    bool mov_Piece(int ld, int cd, int la, int ca);

    // IMPORTANT : evaluation doit être public pour afficherCasesValides()
    int  evaluation(int ld, int cd, int la, int ca);

    int  check_arival_space(int ld, int cd, int la, int ca);
    int  eval_pion(int ld, int cd, int la, int ca);
    int  eval_cavalier(int ld, int cd, int la, int ca);
    int  eval_tour(int ld, int cd, int la, int ca);
    int  eval_fou(int ld, int cd, int la, int ca);
    int  eval_dame(int ld, int cd, int la, int ca);
    int  eval_special(int ld, int cd, int la, int ca);
    int  eval_roi(int ld, int cd, int la, int ca);

    int  roi_en_echec(int couleur);
    int  a_mouvement_legal(int couleur);
    int  fin_Partie();

    void scanner_Plateau_IA();
    void evalMovIA();
    void deplacer_IA();

private:
    int ech[8][8];
    int tour;
    predict_move t[1000];
    int cp;
};

#endif // PLATEAU_H
