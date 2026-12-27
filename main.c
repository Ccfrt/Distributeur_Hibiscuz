// Module Interface - Responsable : Nolan Krug

// Version bêta (v0.1) : une simple vente

#include <stdio.h>
#include "interface.h"

int main(void)
{
    Caisse caisse[1];
    Boisson catalogue[nbBoissons];
    Statistiques stats[1];
    int quantites[NB_PIECES] = {5, 5, 5, 5, 5, 5}; // caisse fixe
    int choix, i;

    // Initialisation de la caisse, du stock et des stats (sans menu propriétaire)
    caisse[0] = caisse_init(quantites);
    initialiserCatalogue(catalogue);
    for (i = 0; i < nbBoissons; i++) {
        catalogue[i].stock = 10;
    }
    stats[0] = stats_init();
    stats[0] = stats_sync_caisse(stats[0], caisse[0]);

    // La vente :
    printf("##### Distributeur Hibiscuz #####\n");
    afficherCatalogue(catalogue, NB_BOISSONS);
    choix = entier("Votre choix : ", 1, NB_BOISSONS);
    deroule_vente(caisse, catalogue, stats, choix - 1, int ventes[][STATS_MAX_BOISSONS], int jour);

    return 0;
}