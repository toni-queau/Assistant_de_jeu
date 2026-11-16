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
    char pseudo_equipe[MAX_CHAR]; // = a pseudo si chaqu'un pour soi
    T_joueur *joueurs;
    int nb_joueurs;
} T_equipe; //equipe de 1 pour les jeux sans equipe

typedef struct {
    T_jeu jeu;
    int score_win;
    T_equipe *tab_equipes;
    int nb_equipes;
} T_partie;



#endif