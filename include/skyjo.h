#ifndef SKYJO_H
#define SKYJO_H
#include <stdbool.h>
#include <jeux.h>

#ifdef __cplusplus
extern "C" {
#endif
T_partie *init_partieSkyjo(int nb_joueurs,T_joueur *tab_equipes);
void ajout_pointSkyjo(T_joueur *equipe, int nbPoints);
bool point_valideSkyjo(int points);
bool a_gagnerSkyjo(T_joueur *equipe);

#ifdef __cplusplus
}
#endif

#endif
