// Module Statistiques - Responsable : Loann Bartoli
#include <stdio.h>
#include <stdlib.h>
#include "satistiques.h"
// Initialise tous les compteurs a 0 et l'indice de meilleure boisson a -1 (aucune vente).
Statistiques stats_init(void) {
    Statistiques s;
    s.total_ventes = 0;
    s.chiffre_affaires = 0;
    s.total_rendu = 0;
    s.solde_caisse = 0;
    s.indice_boisson_top = -1;
    return s;
}

// Retourne une copie mise a jour sans muter l'etat precedent (meme logique que caisse.c).
Statistiques stats_enregistrer_vente(Statistiques s, int prix_centimes, int rendu_centimes, int indice_boisson) {
    Statistiques out = s;

    // Ignore les prix invalides/negatifs pour eviter de fausser le nombre de ventes.
    if (prix_centimes > 0) {
        out.total_ventes += 1;
        out.chiffre_affaires += prix_centimes;
    }
    // N'ajoute que du rendu positif.
    if (rendu_centimes > 0) {
        out.total_rendu += rendu_centimes;
    }
    // Met a jour l'indice de la derniere boisson vendue si l'indice est valide.
    if (indice_boisson >= 0) {
        out.indice_boisson_top = indice_boisson;
    }

    return out;
}

// Synchronise le solde en centimes avec le contenu reel de la caisse via caisse_total().
Statistiques stats_sync_caisse(Statistiques s, Caisse c) {
    Statistiques out = s;
    out.solde_caisse = caisse_total(c);
    return out;
}

// Calcule la part (%) d'une boisson par rapport au total des ventes positives.
double stats_part_vente(const int ventes[], int nb_boissons, int indice) {
    int somme = 0;

    // Garde-fous contre les pointeurs nuls, tailles invalides ou indices hors bornes.
    if (ventes == NULL || nb_boissons <= 0 || indice < 0 || indice >= nb_boissons) {
        return 0.0;
    }

    // Cumule uniquement les valeurs positives pour eviter un denominateur incoherent.
    for (int i = 0; i < nb_boissons; i++) {
        if (ventes[i] > 0) {
            somme += ventes[i];
        }
    }

    // Evite la division par zero s'il n'y a eu aucune vente.
    if (somme == 0) {
        return 0.0;
    }

    // Conversion en double via 100.0 pour garder les decimales du pourcentage.
    return (100.0 * ventes[indice]) / somme;
}

// Affiche le resume global (en euros/centimes) puis le detail par boisson si fourni.
void stats_afficher(Statistiques s, const char * const noms[], const int ventes[], int nb_boissons) {
    int meilleur_idx = -1;
    int max_ventes = 0;

    // Titre souligne via codes ANSI, comme dans caisse_afficher_etat().
    printf("\033[1;4mStatistiques :\033[0m\n");
    printf("Boissons vendues : %d\n", s.total_ventes);
    // Affichage entier en euros + 2 chiffres pour les centimes (evite les flottants).
    printf("Chiffre d'affaires : %d,%02d euros\n", s.chiffre_affaires / 100, s.chiffre_affaires % 100);
    printf("Total rendu : %d,%02d euros\n", s.total_rendu / 100, s.total_rendu % 100);
    printf("Solde caisse : %d,%02d euros\n", s.solde_caisse / 100, s.solde_caisse % 100);

    // Detail optionnel par boisson et recherche du maximum de ventes.
    if (noms != NULL && ventes != NULL && nb_boissons > 0) {
        for (int i = 0; i < nb_boissons; i++) {
            if (ventes[i] > max_ventes) {
                max_ventes = ventes[i];
                meilleur_idx = i;
            }
            printf("  - %s : %d vente(s) (%.1f%%)\n",
                   noms[i], ventes[i], stats_part_vente(ventes, nb_boissons, i));
        }
        // N'affiche la boisson top que si au moins une vente a ete enregistree.
        if (meilleur_idx >= 0) {
            printf("Boisson la plus vendue : %s (%d)\n", noms[meilleur_idx], max_ventes);
        }
    }
}
