// Module Statistiques - Responsable : Loann Bartoli
#include <stdio.h>
#include "statistiques.h"

// Initialise tous les compteurs globaux à 0
Statistiques stats_init(void) {
    Statistiques s = {0, 0, 0, 0};
    return s;
}

// Remet à zéro tout le tableau 2D des ventes [boisson][jour]
void stats_reset_ventes_2d(int ventes[][STATS_NB_JOURS], int nb_boissons) {
    for (int i = 0; i < nb_boissons; i++)
        for (int j = 0; j < STATS_NB_JOURS; j++) ventes[i][j] = 0;
}

// Enregistre une vente dans la structure et dans le tableau 2D (retourne une copie)
Statistiques stats_enregistrer_vente(Statistiques s, int ventes[][STATS_NB_JOURS], int nb_boissons,
                                     int jour, int indice_boisson, int prix_centimes, int rendu_centimes) {
    Statistiques out = s;
    // Vérifie que le prix, le jour et l'indice de la boisson sont valides (1 = vrai, 0 = faux)
    int ok = (prix_centimes > 0 && jour >= 0 && jour < STATS_NB_JOURS &&
              indice_boisson >= 0 && indice_boisson < nb_boissons);

    // Ajoute 1 vente et le prix seulement si ok vaut 1
    out.total_ventes += ok;
    out.chiffre_affaires += ok * prix_centimes;
    // Ajoute la monnaie rendue si elle est positive
    out.total_rendu += (rendu_centimes > 0) * rendu_centimes;
    // Incrémente la case [boisson][jour] si ok vaut 1 (sinon ajoute 0 en [0][0])
    ventes[ok ? indice_boisson : 0][ok ? jour : 0] += ok;
    return out;
}

// Met à jour le solde avec le total réel de la caisse
Statistiques stats_sync_caisse(Statistiques s, Caisse c) {
    Statistiques out = s;
    out.solde_caisse = caisse_total(c);
    return out;
}

// Calcule la part (%) des ventes d'une boisson sur un jour donné
double stats_part_vente_jour(int ventes[][STATS_NB_JOURS], int nb_boissons, int jour, int indice_boisson) {
    int somme = 0;
    for (int i = 0; i < nb_boissons; i++) somme += ventes[i][jour];
    // Évite la division par zéro s'il n'y a eu aucune vente
    return somme ? (100.0 * ventes[indice_boisson][jour]) / somme : 0.0;
}

// Calcule le nombre total de ventes d'une boisson sur la semaine (de 0 à jour_max - 1)
int stats_total_boisson_semaine(int ventes[][STATS_NB_JOURS], int jour_max, int indice_boisson) {
    int total = 0;
    for (int j = 0; j < jour_max; j++) total += ventes[indice_boisson][j];
    return total;
}

// Affiche le bilan d'un jour donné (en euros/centimes + détail par boisson et top)
void stats_afficher_jour(Statistiques s, Boisson catalogue[], int nb_boissons, int ventes[][STATS_NB_JOURS], int jour) {
    int top = 0, total = 0;
    printf("Jour %d | CA %d,%02d | Rendu %d,%02d | Caisse %d,%02d\n",
           jour + 1, s.chiffre_affaires / 100, s.chiffre_affaires % 100,
           s.total_rendu / 100, s.total_rendu % 100, s.solde_caisse / 100, s.solde_caisse % 100);
    for (int i = 0; i < nb_boissons; i++) {
        total += ventes[i][jour];
        // Garde l'indice de la boisson la plus vendue du jour
        top = (ventes[i][jour] > ventes[top][jour]) ? i : top;
        printf("  %s : %d (%.1f%%)\n", catalogue[i].nom, ventes[i][jour],
               stats_part_vente_jour(ventes, nb_boissons, jour, i));
    }
    printf("Total : %d | Top : %s (%d)\n", total, catalogue[top].nom, ventes[top][jour]);
}

// Affiche le bilan de la semaine (ventes par jour, total par boisson
