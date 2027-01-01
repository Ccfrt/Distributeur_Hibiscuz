# Distributeur_Hibiscuzz
Distributeur de boissons chaudes en langage C

## Rôles de l'équipe

| Membre | Rôle | Module |
|---|---|---|
| Adrien Robiolle | Chef de projet / développement | Caisse |
| Tuakiani Tahiata | développement | Boissons |
| Nolan Krug | développement | Interface |
| Loann Bartoli | développement | Statistiques |

## Modules

| Module | Fichiers | Contenu | Responsable |
|---|---|---|---|
| 1. Caisse | `caisse.h/.c` | Structure `Caisse`, encaissement, calcul du rendu, remboursement, état de la caisse. | Adrien Robiolle |
| 2. Boissons | `boissons.h/.c` | Structure `Boisson` (nom, prix, stock), catalogue en tableau de structures, menu, stocks. | Tuakiani Tahiata |
| 3. Interface | `interface.h/.c`, `main.c` | Menus, saisies contrôlées, code propriétaire, déroulé d'une vente, boucle principale. | Nolan Krug |
| 4. Statistiques | `stats.h/.c` | Tableau 2D des ventes, bilan du jour et de la semaine, recettes. | Loann Bartoli |

## Planning

| Échéance | Objectif |
|---|---|
| Ven. 18/12 | Jalon 1 : dépôt GitHub, README, les 4 fichiers `.h`, tâches en issues |
| Dim. 27/12 | Jalon 2 : version étiquetée qui compile et fait une vente complète |
| Dim. 03/01 | Rendu final : dernière version étiquetée, code, rapport, diaporama |
| Lun. 04/01 | Soutenance |

## utilisation de L'IA

| fichier | description de l'aide |
|---|---|
| boissons.c | aide a la rédaction de ajouterStock, retirerStock, verifierStock et rechercherBoisson |
| README.md | aide a la mise en page du .md uniquement |

(NB : l'IA a également été quelques fois utilisée afin de comprendre certaines notions mais n'est pas intervenue directement dans le code plus que décrit au dessus) 
