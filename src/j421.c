#include <stdbool.h>
#include <stdlib.h>
#include "j421.h"
#include "assistant.h"


#define J421_SCORE_DEPART 0
#define J421_SCORE_WIN 0
#define J421_NB_JOUEURS_MIN 2

bool j421_init_partie(T_partie *partie,int nb_joueurs)
{
    if (nb_joueurs < J421_NB_JOUEURS_MIN) {
        return false;
    }

   partie -> jeu = JEU421;
   partie -> score_win = J421_SCORE_WIN;
   partie->equipes = malloc(sizeof(T_equipe));

   if (partie->equipes == NULL) {
    return false;
   }

   partie->equipes->pseudo_equipe[0] = '\0';
   partie->equipes->nb_joueurs = nb_joueurs;
   partie->equipes->joueurs = malloc (nb_joueurs * sizeof(T_joueur));
   
   if (partie->equipes->joueurs == NULL) {
    free(partie->equipes);
    partie->equipes = NULL;
    return false;
   }

   for(int i = 0;  i < nb_joueurs; i++)
   {
    partie->equipes->joueurs[i].pseudo[0] = '\0';
    partie->equipes->joueurs[i].score = J421_SCORE_DEPART;
   }
   return true;
}

bool j421_point_valide(int pt,T_partie *p,int joueur_choisi)
{
    if (joueur_choisi < 0 || joueur_choisi >= p->equipes->nb_joueurs )
    {
        return false;
    }
    if (p->equipes->joueurs[joueur_choisi].score + pt < 0)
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
    p->equipes->joueurs[joueur_choisi].score += pt;
    return true;
}

bool j421_a_gagner(int pt,T_partie *p,int joueur_choisi)
{
if(pt < 0 && p->equipes->joueurs[joueur_choisi].score == p->score_win) {
    return true;
}
return false;
}

void j421_free_partie (T_partie *p)
 {
    if(p->equipes != NULL)
    {
        free(p->equipes->joueurs);
        free(p->equipes);
        p->equipes = NULL;
    }
}
