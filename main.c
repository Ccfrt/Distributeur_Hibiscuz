// Module Interface - Responsable : Nolan Krug

// Version bêta (v0.1) : une simple vente

#include <stdio.h>
#include "interface.h"

int main(void)
{
    Caisse caisse[1];
    Boisson catalogue[nbBoissons];
    Stats stats[1];
    int quantites[NB_PIECES] = {5, 5, 5, 5, 5, 5}; // caisse fixe
    int choix, i;

    // Initialisation de la caissse, du stock et des stats (sans menu propriétaire)
    caisse_init(caisse, quantites);
    initialiserCatalogue(catalogue);
    for (i = 0; i < nbBoissons; i++) {
        catalogue[i].stock = 10;
    }
    stats_sync_caisse(stats);

    // La vente :
    printf("##### Distributeur Hibiscuz #####\n");
    afficherCatalogue(catalogue);
    choix = entier("Votre choix : ", 1, nbBoissons);
    deroule_vente(caisse, catalogue, stats, choix - 1);

    return 0;
}