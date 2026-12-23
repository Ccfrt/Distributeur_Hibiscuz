// Module Caisse - Responsable : Adrien Robiolle
#include <stdio.h>
#include <stdlib.h>
#include "caisse.h"

int caisse_valeur_piece(int i){
    int valeur_pieces[NB_PIECES] = {200, 100, 50, 20, 10, 5};

        if (i<0 || i>= NB_PIECES) return 0;
        return valeur_pieces[i];
}

Caisse caisse_init(int stock_initial[NB_PIECES]){
    Caisse c;
    for (int i=0; i<NB_PIECES; i++){
        c.stock[i] = stock_initial[i];
    }
    return c;
} 

int caisse_total(Caisse c){
    int result = 0;
    for (int i=0;i<NB_PIECES;i++){
        result += c.stock[i] * caisse_valeur_piece(i);
    }
    return result;
}

Caisse caisse_encaisser(Caisse c, int pieces_encaissees[NB_PIECES]){
    Caisse c_sortie;
    for (int i = 0; i < NB_PIECES; i++){
        c_sortie.stock[i] = c.stock[i] + pieces_encaissees[i];
    } 
    return c_sortie;
}

int caisse_calculer_rendu(Caisse c, int montant, int rendu[NB_PIECES]){
    int reste = montant;
    int nb = 0;

    for (int i = 0; i<NB_PIECES; i++){
        rendu[i] = 0;
    }
    if (montant < 0) return 0;
    for (int i = 0; i < NB_PIECES; i++){
        nb = reste / caisse_valeur_piece(i);
        if (nb > c.stock[i]) nb = c.stock[i];
        rendu[i] = nb;
        reste = reste - nb * caisse_valeur_piece(i);
    }
    if (reste == 0) return 1;
    return 0;
}

Caisse caisse_retirer(Caisse c, int pieces[NB_PIECES]){
    Caisse c_sortie;
    for (int i = 0; i < NB_PIECES; i++){
        c_sortie.stock[i] = c.stock[i] - pieces[i];
    }
    return c_sortie;
}

void caisse_afficher_etat(Caisse c){

    printf("\033[1;4mEtat de la caisse :\033[0m\n");

    for (int i = 0; i < NB_PIECES; i++){
        printf("%d centimes : %d piece(s)\n", caisse_valeur_piece(i), c.stock[i]);
    }

    int euros = caisse_total(c) / 100;
    int centimes = caisse_total(c) %100;

    printf("\033[1;4mTotal :\033[0m %d,%02d euros\n", euros, centimes);
}

