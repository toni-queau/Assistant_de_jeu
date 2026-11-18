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


#ifdef __cplusplus
extern "C" {
#endif
bool j421_init_partie(T_partie *partie, int nb_joueurs);
bool j421_point_valide(int pt,T_partie *p,int joueur_choisi);
bool j421_ajout_point(int pt,T_partie *p,int joueur_choisi);
bool j421_a_gagner(int pt,T_partie *p,int joueur_choisi);
void j421_free_partie (T_partie *p);

#ifdef __cplusplus
}
#endif
#endif
