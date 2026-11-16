#ifndef BELOTE_H
#define BELOTE_H
#define MAX_CHAR 10


typedef struct {
    char pseudo_equipe[MAX_CHAR];
    T_joueur *joueurs;
    int nb_joueurs;
}T_equipe;

typedef struct {
    T_jeu jeu;
    int score_win;
    T_equipe *tab_equipes;
    int nb_equipes;
} T_partieBelote;


void initPartie(T_partie *partie);
void partieFinie(T_partie *partie);
void ajouterPoints(T_partie *partie);
void 
void lancerPartie();

#endif
