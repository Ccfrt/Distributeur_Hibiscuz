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

    // getchar renvoie un int, différencié de EOF (stdio.h)
    while ((c = getchar()) != '\n' && c != EOF) { // EOF indique qu'il n'y a plus de caractères (stdio.h)
        if (!isspace(c)) { // isspace est vrai s'il y a un espace (ctype.h) + ! signifie non
            propre = 0;
        }
    }
    return propre;
}

// est utilisé quand cela renvoie EOF
static void fin_saisie(void)
{
    static int fins = 0; // prend cette valeur à chaque utilisation

    clearerr(stdin); // clearerr efface l'état de fin_saisie de stdin (= le clavier) afin que scanf le lise de nouveau
    fins++;
    if (fins >= 1000) { // pour éviter une boucle infinie
        exit(EXIT_FAILURE); // exit permet d'arrêter le programme + EXIT_FAILURE précise que c'est à cause d'un problème (stdlib.h)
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
        } else if (vider_ligne() && lus == 1 // vider_ligne est appelée avant les autres tests pour que la ligne soit vidée même si la saisie est mauvaise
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

        if (scanf("%4s", code) == EOF) { // 4 caractères au maximum + \0 (caractère nul)
            fin_saisie();
        } else {
            valide = vider_ligne() && strlen(code) == TAILLE_CODE - 1; // strlen compte les caractères sans le \0 (string.h)
            for (i = 0; valide && i < TAILLE_CODE - 1; i++) {
                valide = isdigit((unsigned char)code[i]) != 0; // isdigit est vrai si le caractère est un chiffre (ctype.h) 
            } // unsigned char prend les valeurs de 0 à 255 (table ASCII)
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
    if (strcmp(essai, code) == 0) { // strcmp permet de comparer deux chaînes, c'est comme == mais pour les caractères (string.h)
        // strcmp renvoie 0 si les 2 chaînes sont pareilles
        return 1;
    }
    printf("Code incorrect.\n");
    return 0;
}

// Démarrage du distributeur + remplit le stock:

// cela affiche un montant en centimes sous la forme "1,20 euros"
static void afficher_montant(int centimes)
{
    printf("%d,%02d euros", centimes / 100, centimes % 100); // les euros + le reste en centimes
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
static void saisie_stocks(Boisson catalogue[])
{
    int i;

    for (i = 0; i < NB_BOISSONS; i++) {
        printf("%s", catalogue[i].nom); // le point donne accès au champ nom de la structure
        catalogue[i].stock += entier(" (quantité à ajouter) : ", 0, 1000);
    }
}

void saisies_controlees(Caisse caisse[], Boisson catalogue[], char code[TAILLE_CODE])
{
    int quantite[NB_PIECES];

    printf("***** Mise en service *****\n\n*** Fond de caisse ***\n");
    saisie_pieces(quantite);
    caisse[0] = caisse_init(quantite); // caisse_init donne une caisse neuve que l'on met dans caisse[0] (module caisse.h)

    printf("\n*** Stock des boissons ***\n");
    saisie_stocks(catalogue);

    printf("\n");
    lire_code("Veuillez choisir le code propriétaire (4 chiffres) : ", code);
}

// Menu principal + déroulé d'une vente :

int afficher_menu(Boisson catalogue[])
{
    int choix;

    while (1) {
        printf("\n=== Distributeur de boissons ===\n");
        afficherCatalogue(catalogue, NB_BOISSONS); // fonction du module boisson qui affiche le menu des boissons
        printf("%d. Etat de la caisse\n", CHOIX_CAISSE);
        printf("%d. Menu propriétaire\n", CHOIX_PROPRIETAIRE);

        choix = entier("Votre choix : ", 1, CHOIX_PROPRIETAIRE);

        // 6 et 7 sont dans les bornes mais ça correspond à rien
        if (choix <= NB_BOISSONS || choix >= CHOIX_CAISSE) {
            return choix;
        }
        printf("Erreur : ce choix n'existe pas.\n");
    }
}

// cela return l'indice i de la pièce de la valeur correspondante ou -1 si c'est refusé
static int chercher_piece(int valeur)
{
    int i;

    for (i = 0; i < NB_PIECES; i++) {
        if (caisse_valeur_piece(i) == valeur) {
            return i;
        }
    }
    return -1;
}


// cela fait payer le client pièce par pièce ('inserees' compte chauqe pièce insérée) puis return le total reçu (ou -1 si le client a annulé)

static int faire_payer(int prix, int inserees[NB_PIECES])
{
    int total = 0;
    int valeur, i;

    printf("Pièces acceptées (en centimes) : 200, 100, 50, 20, 10, 5. Tapez 0 pour annuler.\n");

    while (total < prix) {
        printf("Reste à payer : ");
        afficher_montant(prix - total);
        valeur = entier("\nInsérez une pièce : ", 0, 200);

        if (valeur == 0) {
            return -1;
        }
        i = chercher_piece(valeur);
        if (i < 0) {
            printf("Pièce refusée.\n");
        } else {
            inserees[i]++;
            total += valeur;
        }
    }
    return total;
}

// cela affiche les pièces que le distributeur rend au client
static void afficher_pieces(const int pieces[NB_PIECES])
{
    int i;

    for (i = 0; i < NB_PIECES; i++) {
        if (pieces[i] > 0) {
            printf("  %d x ", pieces[i]);
            afficher_montant(caisse_valeur_piece(i));
            printf("\n");
        }
    }
}

void deroule_vente(Caisse caisse[], Boisson catalogue[], Statistiques stats[], int i, int ventes[][STATS_MAX_BOISSONS], int jour)
{
    int inserees[NB_PIECES] = {0}; // {0} met toutes les cases du tableau à 0
    int rendu[NB_PIECES] = {0};
    Caisse essai[1];
    int total;

    if (catalogue[i].stock <= 0) {
        printf("Cette boisson est en rupture de stock.\n");
        return;
    }

    total = faire_payer(catalogue[i].prix, inserees);
    if (total < 0) {
        printf("La vente a été annulée. Pièces rendues :\n");
        afficher_pieces(inserees);
        return;
    }

    
// cela ajoute une copie de la caisse : la caisse d'origine n'est pas modifiée si le rendu est finalement impossible  
    essai[0] = caisse_encaisser(caisse[0], inserees);

    if (!caisse_calculer_rendu(essai[0], total - catalogue[i].prix, rendu)) {
        printf("Impossible de rendre la monnaie. Vous êtes remboursé(e) :\n");
        afficher_pieces(inserees);
        return;
    }

    // la vente est terminée donc on met à jour la caisse, le stock et les statistiques
    essai[0] = caisse_retirer(essai[0], rendu);
    caisse[0] = essai[0];
    catalogue[i].stock--; // retire une boisson du stock
    stats[0] = stats_enregistrer_vente(stats[0], ventes, NB_BOISSONS, jour, i, catalogue[i].prix, total - catalogue[i].prix);
    
    stats[0] = stats_sync_caisse(stats[0], caisse[0]);

    printf("Voici votre %s !\n", catalogue[i].nom);
    if (total > catalogue[i].prix) {
        printf("Votre monnaie :\n");
        afficher_pieces(rendu);
    }
}

// Le menu propriétaire :

// cela affiche le bilan avant de passer au jour suivant
int code_proprietaire(Caisse caisse[], Boisson catalogue[], Statistiques stats[], int ventes[][STATS_MAX_BOISSONS], int jour[])
{
    int quantites[NB_PIECES];
    int choix;

    do {
        printf("\n***** Menu proprietaire *****\n");
        printf("1. Recharger le distributeur\n2. Terminer la journee\n");
        printf("3. Eteindre le distributeur\n0. Retour\n");
        choix = entier("Votre choix : ", 0, 3);

        if (choix == 1) {
            printf("\n*** Pièces à ajouter ***\n");
            saisie_pieces(quantites);
            caisse[0] = caisse_encaisser(caisse[0], quantites);
            stats[0] = stats_sync_caisse(stats[0], caisse[0]);
            printf("\n*** Boissons à ajouter ***\n");
            saisie_stocks(catalogue);
        } else if (choix == 2) {
            stats_afficher_jour(stats[0], catalogue, NB_BOISSONS, ventes, jour[0]);
            stats_afficher_semaine(stats[0], catalogue, NB_BOISSONS, ventes);
            if (jour[0] < STATS_NB_JOURS - 1) jour[0]++;
        }
    } while (choix != 0 && choix != 3); 

    return choix == 3;
}