// Module Interface - Responsable : Nolan Krug

// Version v1.0 :  

#include <stdio.h>
#include "interface.h"

int main(void)
{
    // Les variables :
    Caisse caisse[1];
    Boisson catalogue[NB_BOISSONS];
    Statistiques stats[1];
    int ventes[STATS_NB_JOURS][STATS_MAX_BOISSONS];
    int jour[1] = {0};
    char code[TAILLE_CODE];
    int arret = 0;
    int choix;

    // Initialisation de la caisse, du stock et des stats :
    initialiserCatalogue(catalogue);
    stats[0] = stats_init();
    stats_reset_ventes_2d(ventes, NB_BOISSONS);
    saisies_controlees(caisse, catalogue, code);
    stats[0] = stats_sync_caisse(stats[0], caisse[0]);

    // Boucle de la vente (arrêtable par la propriétaire) :
    while (!arret) {
        choix = afficher_menu(catalogue);

        if (choix == CHOIX_CAISSE) {
            if (verifier_code(code)) {
                caisse_afficher_etat(caisse[0]);
            }
        } else if (choix == CHOIX_PROPRIETAIRE) {
            if (verifier_code(code)) {
                arret = code_proprietaire(caisse, catalogue, stats, ventes, jour);
            }
        } else {
            deroule_vente(caisse, catalogue, stats, choix - 1, ventes, jour[0]);
        }
    }

    printf("Distributeur arrêté.\n");

    return 0;
}