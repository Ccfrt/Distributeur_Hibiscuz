// Module Interface - Responsable : Nolan Krug

#ifndef INTERFACE_H
#define INTERFACE_H

#include "boissons.h"
#include "caisse.h"
#include "statistiques.h"

// 4 chiffres + \0 pour compléter la chaîne
#define TAILLE_CODE 5

// numéros des choix pour le menu
#define CHOIX_CAISSE 8
#define CHOIX_PROPRIETAIRE 9

// lis un entier entre min et max, si ça dépasse on redemande
int entier(const char message[], int min, int max);

// lis un code de 4 chiffres
void lire_code(const char message[], char code[TAILLE_CODE]);

// au démarrage : saisir le fond de caisse, les stocks et le code propriétaire
void saisies_controlees(Caisse caisse[], Boisson catalogue[], char code[TAILLE_CODE]);

// 
int verifier_code(const char[TAILLE_CODE]);

// affiche le menu + donne le choix du client
int afficher_menu(Boisson catalogue[]);

// vente de la boisson d'indice i : de 0 à NB_BOISSONS - 1
void deroule_vente(Caisse caisse[], Boisson catalogue[], Statistiques stats[], int i, int ventes[][STATS_MAX_BOISSONS], int jour);

// menu du propriétaire : s'il faut arrêter le distributeur, renvoie 1 sinon 0
int code_proprietaire(Caisse caisse[], Boisson catalogue[], Statistiques stat[], int ventes[][STATS_MAX_BOISSONS], int jour[]);


#endif