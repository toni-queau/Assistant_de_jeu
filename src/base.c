#include <stdio.h>
#include <sqlite3.h>
#include "base.h"

#define SCHEMA_SQL \
"PRAGMA foreign_keys = ON; \n" \
"CREATE TABLE IF NOT EXISTS JEU (\n" \
"id_jeu INTEGER PRIMARY KEY, \n" \
"nom VARCHAR(50) NOT NULL UNIQUE\n" \
");\n" \
"CREATE TABLE IF NOT EXISTS JOUEUR (\n" \
"id_joueur INTEGER PRIMARY KEY,\n" \
"nom VARCHAR(50) NOT NULL UNIQUE \n" \
");\n" \
"CREATE TABLE IF NOT EXISTS PARTIE(\n" \
"id_partie INTEGER PRIMARY KEY,\n"\
"id_jeu INT NOT NULL,\n"\
"date_debut DATETIME,\n"\
"date_fin DATETIME,\n"\
"statut VARCHAR(10) NOT NULL,\n"\
"seuil_fin INT,\n"\
"FOREIGN KEY (id_jeu) REFERENCES JEU (id_jeu)\n"\
");\n"\
"CREATE TABLE IF NOT EXISTS PARTICIPATION (\n" \
"id_partie INT NOT NULL,\n" \
"id_joueur INT NOT NULL,\n" \
"ordre INT NOT NULL,\n" \
"equipe INT,\n" \
"score_initial INT NOT NULL,\n"\
"score_final INT ,\n" \
"est_vainqueur INT,\n" \
"PRIMARY KEY (id_partie, id_joueur), \n" \
"FOREIGN KEY (id_partie) REFERENCES PARTIE (id_partie),\n" \
"FOREIGN KEY (id_joueur) REFERENCES JOUEUR (id_joueur)\n" \
");\n" \
"CREATE TABLE IF NOT EXISTS SCORE(\n" \
"id_score INTEGER PRIMARY KEY,\n" \
"id_partie INT NOT NULL,\n" \
"id_joueur INT NOT NULL,\n" \
"num_tour INT NOT NULL, \n" \
"points INT NOT NULL ,\n" \
"annule INT NOT NULL,\n" \
"FOREIGN KEY (id_partie, id_joueur) REFERENCES PARTICIPATION (id_partie,id_joueur)\n" \
");\n" \
"INSERT OR IGNORE INTO JEU (nom) VALUES\n" \
" ('Bataille'), ('Skyjo'), ('Tarot'), ('Belote'), ('421'), ('Flechettes'), ('Uno');\n"


sqlite3 *base_ouvrir(char *chemin)
{
    sqlite3 *db = NULL;
    char *erreur = NULL;

    if (sqlite3_open(chemin, &db) != SQLITE_OK)
    {
        printf("Erreur d'ouverture %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        return NULL;
    }

    if (sqlite3_exec(db, SCHEMA_SQL, NULL, NULL, &erreur) != SQLITE_OK)
    {
        printf("Erreur de creation des tables : %s\n", erreur);
        sqlite3_free(erreur);
        sqlite3_close(db);
        return NULL;
    }

    return db;
}

void base_fermer(sqlite3 *db)
{
    sqlite3_close(db);
}