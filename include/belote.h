#ifndef BELOTE_H
#define BELOTE_H
#include <stdbool.h>
#include "jeux.h"

#ifdef __cplusplus
extern "C" {
#endif
T_partie *init_partieBelote(int nb_joueurs, T_joueur *tab_equipes);
void ajout_pointBelote(T_joueur *equipe, int nbPoints);
bool point_valideBelote(int points);
bool a_gagnerBelote(T_joueur *equipe);

#ifdef __cplusplus
}
#endif

#endif
