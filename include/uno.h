#ifndef UNO_H
#define UNO_H
#include <stdbool.h>
#include "jeux.h"

#ifdef __cplusplus
extern "C" {
#endif
T_partie * init_partieUno(int nb_joueurs, T_joueur *tab_joueur);
bool point_valideUno(int points);
void ajout_pointUno(T_joueur *joueur,int points);
bool a_gagnerUno(T_joueur *joueur);

#ifdef __cplusplus
}
#endif
#endif
