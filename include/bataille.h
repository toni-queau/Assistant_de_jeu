#ifndef BATAILLE_H
#define BATAILLE_H
#include "jeux.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif
T_partie *init_partieBataille(int nb_joueurs,T_joueur *tab_joueur);
bool point_valideBataille(int point);
void ajout_pointBataille(T_joueur *joueur, int nbpoint);
bool a_gagnerBataille(T_joueur *joueur);


#ifdef __cplusplus
}
#endif
#endif