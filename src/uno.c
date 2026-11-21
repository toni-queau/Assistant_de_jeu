#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#include "../include/jeux.h"

T_partie * init_partieUno(int nb_joueurs, T_joueur *tab_joueur)
{
    T_partie *partie;
    partie = malloc(sizeof(T_partie));

    partie->nb_joueurs = nb_joueurs;

    partie->tab_joueur = malloc(partie->nb_joueurs * sizeof(T_joueur));
    

    partie->jeu = UNO;
    partie->score_win = 500;

    for(int i = 0; i < partie->nb_joueurs; i++)
    {
        partie->tab_joueur[i] = tab_joueur[i];
        partie->tab_joueur[i].score = 0;
        printf("initilisationreussie du pseudo\n");
    }

    return partie;
}

bool verifier_pointUno(int points)
{
    if(points > 0)
    {
        return true;
    }

    return false;
}

void ajout_pointUno(T_joueur *joueur,int points)
{
    if(verifier_pointUno(points))
    {
        joueur->score += points;
    }
   // else //affiche_erreur_saisie_point_UI();
}

bool a_gagnerUno(T_joueur *joueur)
{
    if(joueur->score >= 500)
    {
        return true;
    }
    
    return false;
}




void lancer_flechettes_UI(int nb_joueur,T_joueur *tab)
{
    T_partie *p = init_partieFlechettes(nb_joueur,tab);
    bool etat = true;
    int choix;
    int i = 0;
    while(etat)
    {
    printf("score");
    for(int j = 0; j < p ->nb_joueurs;j++ )
    {
        printf("score joueur %s -> %d\n",p ->tab_joueur[j].pseudo,p->tab_joueur[j].score);
    }
    printf("joueur %s,faite votre choix (choix 1 ->ajouter point)\n",p->tab_joueur[i].pseudo);
    choix = readInt(1,3);
    if (choix == 1)
    {
      printf("faite un choix entre 0 et 60");
      int score = readInt(0,60);
      if(point_valideFlechettes(score))
      {
      ajout_pointFlechettes(&p ->tab_joueur[i],score);
      }
      

      if(a_gagnerFlechettes(&p ->tab_joueur[i]))
      {
        printf("le joueur %s a gagne !\n",p->tab_joueur[i].pseudo);
        etat = false;
        
      }
      i = i + 1;
      if(i >= p->nb_joueurs)
      {
        i = 0;
      }
      
    }
}
      free(p->tab_joueur);
     free(p);


    
}
