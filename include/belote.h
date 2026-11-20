#ifndef BELOTE_H
#define BELOTE_H

#ifdef __cplusplus
extern "C" {
#endif
T_partie *init_partie_belote(T_joueur *tab_equipes);
void ajout_point_belote(T_joueur *equipe, int nbPoints);
bool point_valide_belote(int points);
bool a_gagner_belote(T_joueur *equipe);

#ifdef __cplusplus
}
#endif

#endif
