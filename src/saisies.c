#include <stdlib.h>
#include "../include/saisies.h"
#include "../include/jeux.h"


T_liste_saisies *saisies_creer(void){

    T_liste_saisies *liste = malloc (sizeof(T_liste_saisies));
    liste->capacite = 1000;
    liste->saisies = malloc(liste->capacite *sizeof(T_Saisie));

    if(liste->saisies == NULL) {
        free (liste);
        return NULL;
    }
    liste->nb = 0;
    return liste;
}

int ajouter_saisies (T_liste_saisies *liste, int index_joueur, int points , int score_avant) {
    if (liste == NULL || liste->nb >= liste->capacite) {
        return -1;
    }
    liste->saisies[liste->nb].index_joueur = index_joueur;
    liste->saisies[liste->nb].points = points;
    liste->saisies[liste->nb].score_avant = score_avant;
    liste->saisies[liste->nb].annule = 0;
    liste->nb ++;
    return 0;
}

void free_saisies(T_liste_saisies *liste){
    if (liste != NULL) {
        free(liste->saisies);
        free(liste);
    }
}


//Faire la fonction annuler dernier saisies 
