// Module Interface - Responsable : Nolan Krug

#ifndef INTERFACE_H
#define INTERFACE_H

// 4 chiifres + \O pour compléter la chaîne
#define TAILLE_CODE 5

// numéros des choix pour le menu
#define CHOIX_CAISSE 8
#define CHOIX_PROPRIETAIRE 9

// affiche le menu des boissons avec leur prix
void afficher_menu(void);

// permet, au démarrage, de saisir le fond de caisse et le stock de boissons
void saisies_controlees(void);

// saisir le code propritaire
void code_proprietaire(int);

// faire payer le client
void deroule_vente(void);


#endif