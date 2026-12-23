// Module Statistiques - Responsable : Loann Bartoli
#include <stdio.h>
#include <stdlib.h>
#include "satistiques.h"
// Résumé global des ventes et de la caisse
typedef struct {
    int total_ventes;           // Nombre total de boissons vendues
    int chiffre_affaires;         // Recettes totales en centimes
    int total_rendu;            // Total rendu aux clients en centimes
    int solde_caisse;           // Montant actuel en caisse en centimes
    int indice_boisson_top;     // Indice de la boisson la plus vendue (-1 si aucune)
} Statistiques;

// Initialise une structure Statistiques à zéro
Statistiques stats_init(void);

// Enregistre une vente (met à jour le nombre de ventes et le chiffre d'affaires)
Statistiques stats_enregistrer_vente(Statistiques s, int prix_centimes, int rendu_centimes, int indice_boisson);

// Met à jour le solde courant à partir de l'état de la caisse
Statistiques stats_sync_caisse(Statistiques s, Caisse c);

// Calcule le pourcentage de part de ventes d'une boisson (0.0 à 100.0)
double stats_part_vente(const int ventes[], int nb_boissons, int indice);

// Affiche le rapport statistique complet
void stats_afficher(Statistiques s, const char * const noms[], const int ventes[], int nb_boissons);

#endif /* STATS_H */
