// Module Statistiques - Responsable : Loann Bartoli
#ifndef STATISTIQUES_H
#define STATISTIQUES_H
#include "caisse.h"
#include "boissons.h"

#define STATS_NB_JOURS 7
#define STATS_MAX_BOISSONS 64

// Résumé global des ventes et de la caisse
typedef struct {
    int total_ventes;      // Nombre total de boissons vendues
    int chiffre_affaires;  // Recettes totales en centimes
    int total_rendu;       // Total rendu aux clients en centimes
    int solde_caisse;      // Montant actuel en caisse en centimes
} Statistiques;

// Initialise une structure Statistiques à zéro
Statistiques stats_init(void);

// Remet à zéro un tableau 2D de ventes [boisson][jour]
void stats_reset_ventes_2d(int ventes[][STATS_NB_JOURS], int nb_boissons);

// Enregistre une vente (structure globale + tableau 2D par boisson et par jour)
Statistiques stats_enregistrer_vente(
    Statistiques s,
    int ventes[][STATS_NB_JOURS],
    int nb_boissons,
    int jour,
    int indice_boisson,
    int prix_centimes,
    int rendu_centimes
);

// Met à jour le solde courant à partir de l'état de la caisse
Statistiques stats_sync_caisse(Statistiques s, Caisse c);

// Calcule le pourcentage de part de ventes d'une boisson (0.0 à 100.0) sur un jour donné
double stats_part_vente_jour(int ventes[][STATS_NB_JOURS], int nb_boissons, int jour, int indice_boisson);

// Calcule le total des ventes d'une boisson sur toute la semaine
int stats_total_boisson_semaine(int ventes[][STATS_NB_JOURS], int jour_max, int indice_boisson);

// Affiche le rapport statistique du jour (0 à 6) et de la semaine
void stats_afficher_jour(Statistiques s, Boisson catalogue[], int nb_boissons, int ventes[][STATS_NB_JOURS], int jour);
void stats_afficher_semaine(Statistiques s, Boisson catalogue[], int nb_boissons, int ventes[][STATS_NB_JOURS]);

#endif
