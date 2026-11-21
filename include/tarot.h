#ifndef TAROT_H
#define TAROT_H
#include <stdbool.h>
#include "jeux.h"

#ifdef __cplusplus
extern "C" {
#endif
T_partie *init_partieTarot(int nb_joueurs,T_joueur *tab_joueur,int choix_point);
void ajout_pointTarot(T_joueur *joueur, int nbpoint);
bool point_valideTarot(int point, int nb_joueurs);
int gagnant_tarot(T_partie *partie);


#ifdef __cplusplus
}
#endif
#endif
