//  Module Caisse - Responsable : Adrien Robiolle
#ifndef CAISSE_H
#define CAISSE_H

#define NB_PIECES 6  // Nombre de pièces différentes (200, 100, 50, 20, 10, 5 centimes)


// définit le stock des différentes pièces (dans l'ordre)
typedef struct
{
    int stock[NB_PIECES]; 
} Caisse;

// permet de donner la valeur en centimes de chaque pièce d'indice i ( 0 à NB_PIECES - 1).
int caisse_valeur_piece(int i);

// permet de créer une caisse avec les fonds de départ saisis
Caisse caisse_init(int stock_initial[NB_PIECES]);

// renvoi le montant total disponible dans la caisse
int caisse_total(Caisse c);

// renvoie une caisse après encaissement d'un nombre de pieces données par le client
Caisse caisse_encaisser(Caisse c, int pieces_encaissees[NB_PIECES]);

/* Calcule les pièces à rendre pour 'montant' centimes avec les pièces présentes en caisse.
   Met d'abord toutes les cases de rendu[] à 0, puis les remplit (même ordre que stock[]).
   Renvoie 1 si le rendu est possible, 0 sinon (rendu[] est alors inutilisable). */
int caisse_calculer_rendu(Caisse c, int montant, int rendu[NB_PIECES]);

// permet d'enlever de l'argent de la caisse (en cas de rendu ou de remboursement)
Caisse caisse_retirer(Caisse c, int pieces[NB_PIECES]);

// affiche l'état de la caisse
void caisse_afficher_etat(Caisse c);

#endif