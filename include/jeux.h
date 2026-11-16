#ifndef JEUX_H
#define JEUX_H
#define MAX_CHAR 10

typedef enum { 
    BATAILLE,
    SKYJO,
    TAROT,
    BELOTE,
    JEU421,
    FLECHETTES,
    UNO
}T_jeu;

typedef struct {
    char pseudo[MAX_CHAR];
    int score;
} T_joueur;


typedef struct {
    T_jeu jeu;
    int score_win;
    T_joueur *tab_joueur;
    int nb_joueurs;
} T_partie;



#endif