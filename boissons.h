#ifndef BOISSONS_H
#define BOISSONS_H

#define NB_BOISSONS 5

typedef struct 
{
    char nom[20];
    int prix;
    int stock;

}Boisson;

void initialiserCatalogue(Boisson catalogue[]);

//Afficher toutes les boissons
void afficherCatalogue(Boisson catalogue[], int nbBoissons);

//Rechercher une boisson par son nom
int rechercherBoisson(Boisson catalogue[], int nbBoissons, char nom[20]);

//Vérifier si dispo
int verifierStock(Boisson catalogue[], int nbBoissons,int indice, int quantite);

//Retirer du stock
int retirerStock(Boisson catalogue[], int nbBoissons,int indice,int quantite);

//Ajouter au stock
void ajouterStock(Boisson catalogue[], int nbBoissons,int indice,int quantite);

#endif