// Module Statistiques - Responsable : Loann Bartoli
#ifndef STATISTIQUES_H
#define STATISTIQUES_H
#include "caisse.h"
#include "boissons.h"

#define STATS_NB_JOURS 7
#define STATS_MAX_BOISSONS 64

// Résumé global des ventes et des recettes (tout est en centimes)
typedef struct {
    int total_ventes;      // Nombre total de boissons vendues
    int chiffre_affaires;  // Recettes totales en centimes
    int total_rendu;       // Total rendu aux clients en centimes
    int solde_caisse;      // Montant actuel en caisse en centimes
} Statistiques;

// Initialise une structure Statistiques à zéro
Statistiques stats_init(void);

// Remet à zéro le tableau 2D des ventes [jour][boisson]
void stats_reset_ventes_2d(int ventes[][STATS_MAX_BOISSONS], int nb_boissons);

// Enregistre une vente (met à jour la structure et le tableau 2D [jour][boisson])
Statistiques stats_enregistrer_vente(
    Statistiques s,
    int ventes[][STATS_MAX_BOISSONS],
    int nb_boissons,
    int jour,
    int indice_boisson,
    int prix_centimes,
    int rendu_centimes
);

// Met à jour le solde courant à partir de l'état de la caisse
Statistiques stats_sync_caisse(Statistiques s, Caisse c);

// Calcule le pourcentage des ventes d'une boisson sur un jour donné (0.0 à 100.0)
double stats_part_vente_jour(int ventes[][STATS_MAX_BOISSONS], int nb_boissons, int jour, int indice_boisson);

// Calcule le total des ventes d'une boisson sur la semaine (de 0 à jour_max - 1)
int stats_total_boisson_semaine(int ventes[][STATS_MAX_BOISSONS], int jour_max, int indice_boisson);

// Affiche le bilan d'un jour donné (indice de 0 à 6)
void stats_afficher_jour(Statistiques s, Boisson catalogue[], int nb_boissons, int ventes[][STATS_MAX_BOISSONS], int jour);

// Affiche le bilan complet de la semaine
void stats_afficher_semaine(Statistiques s, Boisson catalogue[], int nb_boissons, int ventes[][STATS_MAX_BOISSONS]);

#endif
