#include <stdio.h>
#include <stdbool.h>
#include "jeux.h"

void init_partie(T_partie *partie,int nb_joueurs)
{
   partie -> jeu = BATAILLE;
   partie -> score_win = 52;
   partie ->equipes.nb_joueurs = nb_joueurs;
   partie ->equipes.joueurs = malloc(partie ->equipes.nb_joueurs * sizeof(T_joueur));
   for(int i = 0; i < partie ->equipes.nb_joueurs;i++)
   {
       partie ->equipes.joueurs[i].score = 52 / nb_joueurs;
   }
}

bool point_valide(int pt)
{
    if (pt % 3 != 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void ajout_point(int pt,T_partie *p,int joueur_choisi)
{
    p -> equipes.joueurs[joueur_choisi].score += pt;

}

bool a_gagner(int joueur_choisi,T_partie *p)
{
if(p -> equipes.joueurs[joueur_choisi].score == p ->score_win)
{
  return true;
}
else
return false;
}

