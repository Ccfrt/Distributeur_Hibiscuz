# Distributeur_Hibiscuz

Distributeur de boissons chaudes (projet, décembre 2026).
Le distributeur tourne en boucle et seul le propriétaire peut l'arrêter.

## Équipe et rôles

| Membre | Rôle | Module |
|---|---|---|
| Adrien Robiolle | Chef de projet et développement | Caisse |
| Tuakiani Tahiata | Développement | Boissons |
| Nolan Krug | Développement | Interface |
| Loann Bartoli | Développement | Statistiques |

Responsable des envois : Adrien Robiolle

## Modules

| Module | Fichiers | Contenu | Responsable |
|---|---|---|---|
| 1. Caisse | `caisse.h/.c` | Structure `Caisse`, encaissement, calcul du rendu, remboursement, état de la caisse. | Adrien Robiolle |
| 2. Boissons | `boissons.h/.c` | Structure `Boisson` (nom, prix, stock), catalogue en tableau de structures, menu, stocks. | Tuakiani Tahiata |
| 3. Interface | `interface.h/.c`, `main.c` | Menus, saisies contrôlées, code propriétaire, déroulé d'une vente, boucle principale. | Nolan Krug |
| 4. Statistiques | `statistiques.h/.c` | Tableau 2D des ventes, bilan du jour et de la semaine, recettes. | Loann Bartoli |

## Compiler et utiliser

### Commandes

```bash
make          # compile le programme (exécutable Vente)
make run      # compile puis lance le distributeur
make clean    # supprime les fichiers générés
```

Le `Makefile` compile avec `gcc -Wall -Wextra -g`.

### Utiliser le distributeur

**1. Mise en service.** Au démarrage, saisir le nombre de pièces de chaque valeur (2 €, 1 €, 0,50 €, 0,20 €, 0,10 €, 0,05 €), le stock de chaque boisson, puis choisir un code propriétaire de 4 chiffres.

**2. Menu.**

| Choix | Action |
|---|---|
| 1 | Cappuccino (0,80 €) |
| 2 | Expresso (0,70 €) |
| 3 | Chocolat (1,20 €) |
| 4 | Thé citron (1,10 €) |
| 5 | Potage (1,80 €) |
| 8 | État de la caisse (code propriétaire demandé) |
| 9 | Menu propriétaire (code propriétaire demandé) |

**3. Paiement.** Insérer les pièces une par une, en centimes : 200, 100, 50, 20, 10 ou 5. Taper 0 pour annuler. Le distributeur rend la monnaie avec les pièces présentes en caisse ; si c'est impossible, le client est remboursé et la boisson n'est pas servie.

**4. Menu propriétaire (choix 9).**

| Choix | Action |
|---|---|
| 1 | Recharger le distributeur (pièces et boissons) |
| 2 | Terminer la journée : affiche le bilan du jour et de la semaine, puis passe au jour suivant |
| 3 | Éteindre le distributeur |
| 0 | Retour au menu |

Le programme ne plante pas sur une saisie invalide : il redemande la saisie.

## Versions

Chaque version est étiquetée sur GitHub (onglet Releases) et décrite dans `CHANGELOG.md`.

## Planning

| Échéance | Objectif |
|---|---|
| Ven. 18/12 | Jalon 1 : dépôt GitHub, README, les 4 fichiers `.h`, tâches en issues |
| Dim. 27/12 | Jalon 2 : version étiquetée qui compile et fait une vente complète |
| Dim. 03/01 | Rendu final : dernière version étiquetée, code, rapport, diaporama |
| Lun. 04/01 | Soutenance |

## Utilisation de l'IA

| Membre | Fichier ou document | Description de l'aide |
|---|---|---|
| Tuakiani Tahiata | `boissons.c` | Aide à la rédaction de `ajouterStock`, `retirerStock`, `verifierStock` et `rechercherBoisson` |
| Adrien Robiolle | `Makefile`, `README.md` | Relecture du Makefile, mise en page du README |

(NB : l'IA a également été utilisée pour comprendre certaines notions, sans intervenir directement dans le code au-delà de ce qui est décrit ci-dessus.)
