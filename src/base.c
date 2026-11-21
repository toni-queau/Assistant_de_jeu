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


static int executer(sqlite3 *db, char *sql)
{
    char *erreur = NULL;

    if (sqlite3_exec(db, sql, NULL, NULL, &erreur) != SQLITE_OK)
    {
        printf("Erreur SQLite : %s\n", erreur);
        sqlite3_free(erreur);
        return -1;
    }
    return 0;
}


static int terminer_requete(sqlite3 *db, sqlite3_stmt *req)
{
    int resultat = sqlite3_step(req);

    sqlite3_finalize(req);
    if (resultat != SQLITE_DONE)
    {
        printf("Erreur SQLite : %s\n", sqlite3_errmsg(db));
        return -1;
    }
    return 0;
}


int base_commencer(sqlite3 *db)
{
    return executer(db, "BEGIN");
}

int base_valider(sqlite3 *db)
{
    return executer(db, "COMMIT");
}

int base_annuler_transaction(sqlite3 *db)
{
    return executer(db, "ROLLBACK");
}


int base_ajouter_joueur(sqlite3 *db, char *nom)
{
    sqlite3_stmt *req = NULL;
    int id = -1;

    if (sqlite3_prepare_v2(db, "INSERT OR IGNORE INTO JOUEUR (nom) VALUES (?)", -1, &req, NULL) != SQLITE_OK)
    {
        printf("Erreur de preparation : %s\n", sqlite3_errmsg(db));
        return -1;
    }
    sqlite3_bind_text(req, 1, nom, -1, SQLITE_TRANSIENT);
    if (terminer_requete(db, req) != 0)
    {
        return -1;
    }

    if (sqlite3_prepare_v2(db, "SELECT id_joueur FROM JOUEUR WHERE nom = ?", -1, &req, NULL) != SQLITE_OK)
    {
        printf("Erreur de preparation : %s\n", sqlite3_errmsg(db));
        return -1;
    }
    sqlite3_bind_text(req, 1, nom, -1, SQLITE_TRANSIENT);
    if (sqlite3_step(req) == SQLITE_ROW)
    {
        id = sqlite3_column_int(req, 0);
    }
    sqlite3_finalize(req);
    return id;
}


int base_creer_partie(sqlite3 *db, int id_jeu, int seuil_fin)
{
    sqlite3_stmt *req = NULL;

    if (sqlite3_prepare_v2(db,
        "INSERT INTO PARTIE (id_jeu, date_debut, statut, seuil_fin) "
        "VALUES (?, datetime('now'), 'EN_COURS', ?)", -1, &req, NULL) != SQLITE_OK)
    {
        printf("Erreur de preparation : %s\n", sqlite3_errmsg(db));
        return -1;
    }
    sqlite3_bind_int(req, 1, id_jeu);
    if (seuil_fin > 0)
    {
        sqlite3_bind_int(req, 2, seuil_fin);
    }
    else
    {
        sqlite3_bind_null(req, 2);
    }
    if (terminer_requete(db, req) != 0)
    {
        return -1;
    }
    return (int)sqlite3_last_insert_rowid(db);
}

int base_ajouter_participation(sqlite3 *db, int id_partie, int id_joueur,int ordre, int equipe, int score_initial)
{
    sqlite3_stmt *req = NULL;

    if (sqlite3_prepare_v2(db,
        "INSERT INTO PARTICIPATION (id_partie, id_joueur, ordre, equipe, score_initial) "
        "VALUES (?, ?, ?, ?, ?)", -1, &req, NULL) != SQLITE_OK)
    {
        printf("Erreur de preparation : %s\n", sqlite3_errmsg(db));
        return -1;
    }
    sqlite3_bind_int(req, 1, id_partie);
    sqlite3_bind_int(req, 2, id_joueur);
    sqlite3_bind_int(req, 3, ordre);
    if (equipe >= 0)
    {
        sqlite3_bind_int(req, 4, equipe);
    }
    else
    {
        sqlite3_bind_null(req, 4);
    }
    sqlite3_bind_int(req, 5, score_initial);
    return terminer_requete(db, req);
}


int base_ajouter_saisie(sqlite3 *db, int id_partie, int id_joueur, int num_tour, int points, int annule)
{
    sqlite3_stmt *req = NULL;

    if (sqlite3_prepare_v2(db,
        "INSERT INTO SCORE (id_partie, id_joueur, num_tour, points, annule) "
        "VALUES (?, ?, ?, ?, ?)", -1, &req, NULL) != SQLITE_OK)
    {
        printf("Erreur de preparation : %s\n", sqlite3_errmsg(db));
        return -1;
    }
    sqlite3_bind_int(req, 1, id_partie);
    sqlite3_bind_int(req, 2, id_joueur);
    sqlite3_bind_int(req, 3, num_tour);
    sqlite3_bind_int(req, 4, points);
    sqlite3_bind_int(req, 5, annule);
    return terminer_requete(db, req);
}

int base_finir_participation(sqlite3 *db, int id_partie, int id_joueur, int score_final, int est_vainqueur)
{
    sqlite3_stmt *req = NULL;

    if (sqlite3_prepare_v2(db,
        "UPDATE PARTICIPATION SET score_final = ?, est_vainqueur = ? "
        "WHERE id_partie = ? AND id_joueur = ?", -1, &req, NULL) != SQLITE_OK)
    {
        printf("Erreur de preparation : %s\n", sqlite3_errmsg(db));
        return -1;
    }
    sqlite3_bind_int(req, 1, score_final);
    sqlite3_bind_int(req, 2, est_vainqueur);
    sqlite3_bind_int(req, 3, id_partie);
    sqlite3_bind_int(req, 4, id_joueur);
    return terminer_requete(db, req);
}

int base_terminer_partie(sqlite3 *db, int id_partie)
{
    sqlite3_stmt *req = NULL;

    if (sqlite3_prepare_v2(db,
        "UPDATE PARTIE SET statut = 'TERMINEE', date_fin = datetime('now') "
        "WHERE id_partie = ?", -1, &req, NULL) != SQLITE_OK)
    {
        printf("Erreur de preparation : %s\n", sqlite3_errmsg(db));
        return -1;
    }
    sqlite3_bind_int(req, 1, id_partie);
    return terminer_requete(db, req);
}
