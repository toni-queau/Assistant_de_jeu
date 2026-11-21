#ifndef SAISIES_H
#define SAISIES_H

#include "jeux.h"


typedef struct {
    int index_joueur;
    int points;
    int score_avant;
    int annule;
} T_Saisie;

typedef struct {
    T_Saisie *saisies;
    int nb;
    int capacite;
} T_liste_saisies;

#ifdef __cplusplus
extern "C"{
#endif
T_liste_saisies *saisies_creer(void);
int ajouter_saisies (T_liste_saisies *liste, int index_joueur, int points , int score_avant);
void free_saisies(T_liste_saisies *liste);


#ifdef __cplusplus
}
#endif

#endif