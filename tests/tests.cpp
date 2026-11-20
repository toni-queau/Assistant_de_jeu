#include <gtest/gtest.h>

#include <cstdio>
#include <cstdlib>
#include <jeux.h>
#include <j421.h>
#include <base.h>


T_partie *nouvelle_partie_421(int nb) {
	T_joueur joueurs[4] = {{"A",0},{"B",0},{"C",0},{"D",0}};
	return init_partieJ421(nb,joueurs);
}

void liberer_partie (T_partie *p) {
	free(p->tab_joueur);
	free(p);
}

int compter(sqlite3 *db, char *sql) {
	sqlite3_stmt *st = nullptr ;
	int n = -1;
	if (sqlite3_prepare_v2(db,sql,-1,&st,nullptr) != SQLITE_OK)
	{
		return -1;
	}
	if (sqlite3_step(st) == SQLITE_ROW) {
		n = sqlite3_column_int (st, 0);
	}
	sqlite3_finalize(st);
	return n;
}

//Tests unitaires 

TEST (J421Test, ScoreDeDepartsZero){
	T_partie *p = nouvelle_partie_421(2);
	ASSERT_NE (p, nullptr);

	ASSERT_EQ(p->tab_joueur[0].score, 0);
	ASSERT_EQ(p->tab_joueur[1].score,0);

	liberer_partie(p);
}

TEST (J421Test, PersonneGagneAuLancement){
	T_partie *p = nouvelle_partie_421(2);
	ASSERT_NE (p,nullptr);

	ASSERT_FALSE(a_gagnerJ421(&p->tab_joueur[0]));
	ASSERT_FALSE(a_gagnerJ421(&p->tab_joueur[1]));

	liberer_partie(p);
}

TEST (J421Test, PrendreDesJetonsNeFaitPasGagner) {
	T_partie *p = nouvelle_partie_421(2);
	ASSERT_NE(p,nullptr);

	ajout_pointJ421(&p->tab_joueur[0],2);
	ASSERT_EQ(p->tab_joueur[0].score,2);
	ASSERT_FALSE(a_gagnerJ421(&p->tab_joueur[0]));

	liberer_partie(p);
}

TEST (J421Test, RevenirAZeroFaitGagner) {
	T_partie *p = nouvelle_partie_421(2);
	ASSERT_NE(p,nullptr);

	ajout_pointJ421(&p->tab_joueur[0],2);
	ajout_pointJ421(&p->tab_joueur[0],-2);

	ASSERT_EQ(p->tab_joueur[0].score,0);
	ASSERT_TRUE(a_gagnerJ421(&p->tab_joueur[0]));

	liberer_partie(p);
}

TEST(J421Test, RetirerDesJetonsEstValide) {
	ASSERT_TRUE(point_valideJ421(-2));
}

TEST(J421Test, MoinsDeDeuxJoueursRefuse) {
	ASSERT_EQ(nouvelle_partie_421(1), nullptr);
}