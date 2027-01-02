// Module Statistiques - Responsable : Loann Bartoli
#include <stdio.h>
#include "statistiques.h"

Statistiques stats_init(void)
{
    Statistiques s = {0, 0, 0, 0};
    return s;
}

void stats_reset_ventes_2d(int ventes[][STATS_MAX_BOISSONS], int nb_boissons)
{
    if (nb_boissons <= 0 || nb_boissons > STATS_MAX_BOISSONS)
        return;
    for (int j = 0; j < STATS_NB_JOURS; j++)
        for (int i = 0; i < nb_boissons; i++)
            ventes[j][i] = 0;
}

Statistiques stats_enregistrer_vente(Statistiques s, int ventes[][STATS_MAX_BOISSONS], int nb_boissons,
                                     int jour, int indice_boisson, int prix_centimes, int rendu_centimes)
{
    Statistiques out = s;
    int ok = (prix_centimes > 0 && nb_boissons > 0 && nb_boissons <= STATS_MAX_BOISSONS &&
              jour >= 0 && jour < STATS_NB_JOURS && indice_boisson >= 0 && indice_boisson < nb_boissons);
    if (ok)
    {
        out.total_ventes += 1;
        out.chiffre_affaires += prix_centimes;
        ventes[jour][indice_boisson] += 1;
    }
    if (rendu_centimes > 0)
        out.total_rendu += rendu_centimes;
    return out;
}

Statistiques stats_sync_caisse(Statistiques s, Caisse c)
{
    Statistiques out = s;
    out.solde_caisse = caisse_total(c);
    return out;
}

double stats_part_vente_jour(int ventes[][STATS_MAX_BOISSONS], int nb_boissons, int jour, int indice_boisson)
{
    if (jour < 0 || jour >= STATS_NB_JOURS || nb_boissons <= 0 || nb_boissons > STATS_MAX_BOISSONS ||
        indice_boisson < 0 || indice_boisson >= nb_boissons)
        return 0.0;
    int somme = 0;
    for (int i = 0; i < nb_boissons; i++)
        somme += ventes[jour][i];
    return somme ? (100.0 * ventes[jour][indice_boisson]) / somme : 0.0;
}

int stats_total_boisson_semaine(int ventes[][STATS_MAX_BOISSONS], int jour_max, int indice_boisson)
{
    if (indice_boisson < 0 || indice_boisson >= STATS_MAX_BOISSONS || jour_max <= 0)
        return 0;
    if (jour_max > STATS_NB_JOURS)
        jour_max = STATS_NB_JOURS;
    int total = 0;
    for (int j = 0; j < jour_max; j++)
        total += ventes[j][indice_boisson];
    return total;
}

void stats_afficher_jour(Statistiques s, Boisson catalogue[], int nb_boissons, int ventes[][STATS_MAX_BOISSONS], int jour)
{
    int top = 0, total = 0, recette = 0;
    if (jour < 0 || jour >= STATS_NB_JOURS || nb_boissons <= 0 || nb_boissons > STATS_MAX_BOISSONS)
        return;
    printf("\033[1;4mBilan du jour %d :\033[0m\n", jour + 1);
    for (int i = 0; i < nb_boissons; i++)
    {
        total += ventes[jour][i];
        recette += ventes[jour][i] * catalogue[i].prix;
        if (ventes[jour][i] > ventes[jour][top]) top = i;
        printf("  %s : %d vente(s) (%.1f%%)\n", catalogue[i].nom, ventes[jour][i],
               stats_part_vente_jour(ventes, nb_boissons, jour, i));
    }
    printf("Boissons vendues : %d\n", total);
    printf("Recette du jour : %d,%02d euros\n", recette / 100, recette % 100);
    if (total > 0){
        printf("Boisson la plus vendue : %s (%d)\n", catalogue[top].nom, ventes[jour][top]);   
    }
      printf("Solde caisse : %d,%02d euros\n", s.solde_caisse / 100, s.solde_caisse % 100);
}

void stats_afficher_semaine(Statistiques s, Boisson catalogue[], int nb_boissons, int ventes[][STATS_MAX_BOISSONS])
{
    int top = 0, total = 0, recette = 0;
    int totaux[STATS_MAX_BOISSONS] = {0};
    if (nb_boissons <= 0 || nb_boissons > STATS_MAX_BOISSONS)
        return;
    printf("\033[1;4mBilan de la semaine :\033[0m\n");
    for (int i = 0; i < nb_boissons; i++)
    {
        printf("  %s : ", catalogue[i].nom);
        for (int j = 0; j < STATS_NB_JOURS; j++)
        {
            printf("J%d=%d ", j + 1, ventes[j][i]);
            totaux[i] += ventes[j][i];
        }
        printf("| total %d\n", totaux[i]);
        total += totaux[i];
        recette += totaux[i] * catalogue[i].prix;
        if (totaux[i] > totaux[top]) top = i;
    }
    printf("Boissons vendues : %d\n", total);
    printf("Recette de la semaine : %d,%02d euros\n", recette / 100, recette % 100);
    if (total > 0){
        printf("Boisson la plus vendue : %s (%d)\n", catalogue[top].nom, totaux[top]);
    }
     printf("Total rendu : %d,%02d euros\n", s.total_rendu / 100, s.total_rendu % 100);
    printf("Solde caisse : %d,%02d euros\n", s.solde_caisse / 100, s.solde_caisse % 100);
}
