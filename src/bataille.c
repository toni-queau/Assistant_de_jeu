#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../include/jeux.h"
#include "../include/bataille.h"
T_partie *init_partieBataille (int nb_joueurs,T_joueur *tab_joueur)
{
    T_partie *partie = malloc(sizeof(T_partie));
    partie -> jeu = BATAILLE;
    partie -> score_win = 52;
    partie -> nb_joueurs = nb_joueurs;


    partie ->tab_joueur = malloc(partie ->nb_joueurs * sizeof(T_joueur));
    for(int i = 0; i < partie ->nb_joueurs;i++)
    {
    
        partie ->tab_joueur[i] = tab_joueur[i];
        partie ->tab_joueur[i].score = 52/partie ->nb_joueurs;
        
    }
   
    return partie;
}


void ajout_pointBataille(T_joueur *joueur, int nbpoint)
{
    if (joueur->score + nbpoint >= 0)
    {
        joueur->score += nbpoint;
    }
    else{
        joueur->score = 0; 
    }
    if(joueur->score >52) 
    {
        joueur->score =52;
    }
}
    
  


bool point_valideBataille(int point)
{
    
    if (point == -3 || point == -1 || point == 1 || point == 3)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool a_gagnerBataille(T_joueur *joueur)
{
    if (joueur ->score >= 52)
    {
        return true;
    }
    else
    {
        return false;
    }
}







