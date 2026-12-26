#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boissons.h"


// Boisson Catalogue [5] = 
// {
//     {"Cappuccino" , 80 , 20 },
//     {"Expresso", 70 , 20},
//     {"Chocolat", 120 , 20},
//     {"Thé citron", 110 , 20},
//     {"Potage",  180 , 20} 
// };

void initialiserCatalogue(Boisson catalogue[])
{
    catalogue[0] = ( Boisson ){"Cappuccino" , 80 , 20};
    catalogue[1] = ( Boisson ){"Expresso" , 70 , 20};
    catalogue[2] = ( Boisson ){"Chocolat" , 120 , 20};
    catalogue[3] = ( Boisson ){"Thé citron" , 110 , 20};
    catalogue[4] = ( Boisson ){"Potage" , 180 , 20};

}

void afficherCatalogue(Boisson catalogue[], int nbBoissons)
{
    printf("\n===== CATALOGUE DES BOISSONS =====\n");
    for (int i = 0; i < nbBoissons; i++)
    {
        printf("%d. %s | Prix : %d centimes | Stock : %d\n",
            i + 1,
            catalogue[i].nom,
            catalogue[i].prix,
            catalogue[i].stock);
    }

    printf("==================================\n");
}




//UTILISATION DE L'IA

int rechercherBoisson(Boisson catalogue[], int nbBoissons, char nom[20])
{
    for (int i = 0; i < nbBoissons; i++)
    {
        if (strcmp(catalogue[i].nom, nom) == 0)
        {
            return i;
        }
    }

    return -1 ;

}

int verifierStock(Boisson catalogue[], int nbBoissons,int indice, int quantite)
{
    if (indice < 0 || indice >= nbBoissons || quantite <= 0)
    {
        return 0;
    }
    else if (catalogue[indice].stock >= quantite)
    {
        return 1;
    }
    else 
    {
        return 0;
    }

}

int retirerStock(Boisson catalogue[], int nbBoissons,int indice,int quantite)
{
    if (verifierStock(catalogue, nbBoissons, indice, quantite))
    {
        catalogue[indice].stock -= quantite;
        return 1;
    }

    else
    {
        return 0;
    }
}

void ajouterStock(Boisson catalogue[], int nbBoissons,int indice,int quantite)
{
    if (indice >= 0 && indice < nbBoissons && quantite > 0)
    {
        catalogue[indice].stock += quantite;
    }
}
