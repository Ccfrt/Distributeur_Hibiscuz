#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "interface.h"

// Saisies contrôlées :

// cela lit la ligne et renvoie 1 s'il n'y a que des espaces
static int vider_ligne(void)
{
    int c;
    int propre = 1;

    while ((c = getchar()) != '\n' && c != EOF) {
        if (!isspace(c)) {
            propre = 0;
        }
    }
    return propre;
}

// est utilisé quand cela renvoie EOF
static void fin_saisie(void)
{
    static int fins = 0; // prend cette valeur à chaque utilisation

    clearerr(stdin);
    fins++;
    if (fins >= 1000) { // pour éviter une boucle infinie
        exit(EXIT_FAILURE);
    }
}

int entier(const char message[], int min, int max)
{
    int valeur, lus;

    while (1) {
        printf("%s", message);
        lus = scanf("%9d", &valeur); // 9 chiffres au max

        if (lus == EOF) {
            fin_saisie();
        } else if (vider_ligne() && lus == 1
                   && valeur >= min && valeur <= max) {
            return valeur;
        }
        printf("Saisie non valide (nombre entre %d et %d).\n", min, max);
    }
}

void lire_code(const char message[], char code[TAILLE_CODE])
{
    int i, valide;

    while (1) {
        printf("%s", message);

        if (scanf("%4s", code) == EOF) { // 4 caractères au minimum
            fin_saisie();
        } else {
            valide = vider_ligne() && strlen(code) == TAILLE_CODE - 1;
            for (i = 0; valide && i < TAILLE_CODE - 1; i++) {
                valide = isdigit((unsigned char)code[i]) != 0;
            }
            if (valide) {
                return;
            }
        }
        printf("Le code doit contenir exactement 4 chiffres.\n");
    }
}

int verifier_code(const char code[TAILLE_CODE])
{
    char essai[TAILLE_CODE];

    lire_code("Code propriétaire : ", essai);
    if (strcmp(essai, code) == 0) { // strcmp renvoie 0 si les 2 chaînes sont pareilles
        return 1;
    }
    printf("Code incorrect.\n");
    return 0;
}

// Démarrage du distributeur + remplit le stock:

// cela affiche un montant en centimes sous la forme "1.20 EUR"
static void afficher_montant(int centimes)
{
    printf("%d.%02d EUR", centimes / 100, centimes % 100);
}

// cela demande un nombre de pièces pour chaque valeur
static void saisie_pieces(int quantite[NB_PIECES])
{
    int i;

    for (i = 0; i < NB_PIECES; i++) {
        printf("Pièces de ");
        afficher_montant(caisse_valeur_piece(i));
        quantite[i] = entier(" : ", 0, 1000);
    }
}

// cela ajoute du stock pour toutes les boissons
static void saisie_stocks(Boisson catalogue[nbBoissons])
{
    int i;

    for (i = 0; i < nbBoissons; i++) {
        printf("%s", catalogue[i].nom);
        catalogue[i].stock += entier(" (quantité à ajouter) : ", 0, 1000);
    }
}

void saisies_controlees(Caisse caisse[], Boisson catalogue[nbBoissons], char code[TAILLE_CODE])
{
    int quantite[NB_PIECES];

    printf("***** Mise en service *****\n\n*** Fond de caisse ***\n");
    saisie_pieces(quantite);
    caisse_init(caisse, quantite);

    printf("\n*** Stock des boissons ***\n");
    saisie_stocks(catalogue);

    printf("\n");
    lire_code("Veuillez choisir le code propriétaire (4 chiffres) : ", code);
}