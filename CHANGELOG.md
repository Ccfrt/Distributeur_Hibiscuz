# Changelog

## v0.1 - 27/12/2026

Première version qui compile et réalise une vente complète.

### Ajouté
- Module Caisse : fond de caisse, encaissement, calcul du rendu avec les pièces présentes, remboursement, affichage de l'état de la caisse
- Module Boissons : catalogue de 5 boissons (nom, prix en centimes, stock), affichage, recherche et gestion des stocks
- Module Interface : saisies contrôlées (entiers, code à 4 chiffres), déroulé d'une vente pièce par pièce
- Module Statistiques : pas encore utilisé réellement 
- Makefile (cibles `all` et `clean`)

### Limites connues
- Une seule vente par exécution (la boucle principale n'est pas encore faite)
- Le menu propriétaire et l'état de la caisse (choix 8 et 9) ne sont pas encore accessibles depuis le programme
- Le fond de caisse et les stocks sont fixes au démarrage (pas de saisie)

## v0.2 - 27/12/2026

### Corrigé
- Interface : avertissement de compilation sur `lire_code` (prototype et définition identiques)

### Prévu pour la v1.0
- Boucle principale qui ne s'arrête qu'avec le code propriétaire
- Saisie du fond de caisse, des stocks et du code au démarrage
- Choix 8 et 9 protégés par le code propriétaire
