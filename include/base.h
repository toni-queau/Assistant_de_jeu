#ifndef BASE_H
#define BASE_H

#include <sqlite3.h>

#ifdef __cplusplus
extern "C" {
#endif

sqlite3 *base_ouvrir(char *chemin);
void base_fermer(sqlite3 *db);

int base_commencer(sqlite3 *db);
int base_valider(sqlite3 *db);
int base_annuler_transaction(sqlite3 *db);

int base_ajouter_joueur(sqlite3 *db, char *nom);
int base_creer_partie(sqlite3 *db, int id_jeu, int seuil_fin);
int base_ajouter_participation(sqlite3 *db, int id_partie, int id_joueur, int ordre, int equipe, int score_initial);
int base_ajouter_saisie(sqlite3 *db, int id_partie, int id_joueur, int num_tour, int points, int annule);
int base_finir_participation(sqlite3 *db, int id_partie, int id_joueur, int score_final, int est_vainqueur);
int base_terminer_partie(sqlite3 *db, int id_partie);

#ifdef __cplusplus
}
#endif

#endif