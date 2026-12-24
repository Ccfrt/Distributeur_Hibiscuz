#include <stdio.h>
#include <stdlib.h>

#include "boissons.h"

int main()
{
    Boisson Catalogue [5] = 
    {
        {"Cappuccino" , 80 , 20 },
        {"Expresso", 70 , 20},
        {"Chocolat", 120 , 20},
        {"Thé citron", 110 , 20},
        {"Potage",  180 , 20} 
    };

}

void initialiserCatalogue(Boisson catalogue[])
{
    catalogue[0] = ( Boisson ){"Cappuccino" , 80 , 20};
    catalogue[1] = ( Boisson ){"Expresso" , 80 , 20};
    catalogue[2] = ( Boisson ){"Chocolat" , 80 , 20};
    catalogue[3] = ( Boisson ){"Thé citron" , 80 , 20};
    catalogue[4] = ( Boisson ){"Potage" , 80 , 20};

}

void afficherCatalogue(Boisson catalogue[], int nbBoissons)
{
    printf("\n===== CATALOGUE DES BOISSONS =====\n");
    for (int i = 0; i < nbBoissons; i++)
    {
        printf("%d. %s | Prix : %d centimes | Stock : %d\n", 
            i++,
        catalogue[i].nom,
        catalogue[i].prix,
        catalogue[i].stock);
    }
    printf("==================================\n");
}


int rechercherBoisson(Boisson catalogue[], int nbBoissons, char nom[20])
{
    

}

int verifierStock(Boisson catalogue[], int nbBoissons,int indice, int quantite)
{

}

int retirerStock(Boisson catalogue[], int nbBoissons,int indice,int quantite)
{

}

void ajouterStock(Boisson catalogue[], int nbBoissons,int indice,int quantite)
{

}
