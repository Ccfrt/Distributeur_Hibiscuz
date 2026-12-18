// Module Caisse - Responsable : Adrien Robiolle
#include <stdio.h>
#include <stdlib.h>
#include "caisse.h"

int caisse_valeur_piece(int i){
    for (int i=0;i<NB_PIECES;i++){
        int valeur_pieces[NB_PIECES] = {200, 100, 50, 20, 10, 5};
        if (i<0 || i>= NB_PIECES) return 0;
        return valeur_pieces[i];
    }
}

Caisse caisse_init(int stock_initial[NB_PIECES]){
    Caisse c;
    for (int i=0;i<NB_PIECES;i++){
        c.stock[i] = stock_initial[i];
    }
    return c;
} 

int caisse_total(Caisse c){
    int result = 0;
    for (int i=0;i<NB_PIECES;i++){
        result += c.stock[i] * caisse_valeur_piece(i);
    }

}

