#include <stdbool.h>
#include <stdlib.h>
#include "j421.h"
#include "jeux.h"


#define J421_SCORE_DEPART 0
#define J421_SCORE_WIN 0
#define J421_NB_JOUEURS_MIN 2

bool j421_init_partie(T_partie *partie,int nb_joueurs)
{
    if (nb_joueurs < J421_NB_JOUEURS_MIN)
    {
        return false;
    }

   partie -> jeu = JEU421;
   partie -> score_win = J421_SCORE_WIN;
   partie->tab_joueur = malloc(nb_joueurs * sizeof(T_joueur));

   if (partie->tab_joueur == NULL) 
   {
    return false;
   }

   partie->nb_joueurs = nb_joueurs;

   for(int i = 0;  i < nb_joueurs; i++)
   {
    partie->tab_joueur[i].pseudo[0] = '\0';
    partie->tab_joueur[i].score = J421_SCORE_DEPART;
   }
   return true;
}

bool j421_point_valide(int pt,T_partie *p,int joueur_choisi)
{
    if (joueur_choisi < 0 || joueur_choisi >= p->nb_joueurs)
    {
        return false;
    }
    if (p->tab_joueur[joueur_choisi].score + pt < 0)
    {
        return false;
    }
    return true;
}

bool j421_ajout_point(int pt,T_partie *p,int joueur_choisi)
{
    if(!j421_point_valide(pt,p,joueur_choisi))
    {
        return false;
    }
    p->tab_joueur[joueur_choisi].score += pt;
    return true;
}

bool j421_a_gagner(int pt,T_partie *p,int joueur_choisi)
{
if(pt < 0 && p->tab_joueur[joueur_choisi].score == p->score_win) {
    return true;
}
return false;
}

void j421_free_partie (T_partie *p)
 {
    if(p->tab_joueur != NULL)
    {
        free(p->tab_joueur);
        p->tab_joueur = NULL;
    }
}
