# Simulateur de portefeuille — actions américaines

Un jeu de Bourse dans le terminal, écrit en C. Chaque joueur démarre avec **100 000 $** virtuels et gère son portefeuille d'actions américaines, avec des **cours réels mis à jour en direct**. Un classement compare les joueurs, comme dans un concours de gestion.

## Fonctionnalités
- 10 grandes actions américaines : Apple, Microsoft, Nvidia, Alphabet, Amazon, Meta, Tesla, JPMorgan, ExxonMobil, Coca-Cola
- Cours réels via l'API **Finnhub**, rafraîchis automatiquement toutes les 30 secondes
- Achat et vente au prix du marché, avec 0,1 % de frais par ordre
- Suivi du portefeuille : prix de revient, plus-values, poids de chaque ligne
- Sauvegarde de la partie de chaque joueur et **classement** des joueurs
- Bilan de fin de session : performance, comparaison avec un indice de référence, volatilité, ratio de Sharpe, perte maximale
- **Mode démo** sans clé API : les cours sont simulés (mouvement brownien géométrique), une séance toutes les 3 secondes

## Installation
```bash
make
```
Le programme utilise la commande `curl`, déjà présente sur macOS et la plupart des Linux.

## Clé API (gratuite)
1. Créer un compte sur [finnhub.io](https://finnhub.io) et copier sa clé API.
2. La donner au programme par une variable d'environnement :
```bash
export FINNHUB_API_KEY="votre_cle"
```
Ne mettez jamais la clé dans le code ni sur GitHub. Sans clé, le jeu se lance en mode démo.

## Jouer
```bash
./portefeuille mohamed
```
Le nom du joueur sert à sauvegarder sa partie dans `sauvegardes/`. Relancer avec le même nom reprend la partie.

| Commande | Effet |
|---|---|
| `marche` | afficher les cours |
| `pf` | afficher mon portefeuille |
| `achat NVDA 10` | acheter 10 actions Nvidia |
| `vente NVDA 5` | vendre 5 actions Nvidia |
| `classement` | classement de tous les joueurs |
| `bilan` | statistiques de la session |
| `aide` | liste des commandes |
| `quitter` | sauvegarder et quitter |

## Organisation du code
| Fichier | Rôle |
|---|---|
| `src/main.c` | boucle de jeu : lit les commandes et rafraîchit les cours à intervalle régulier (`select`) |
| `src/market.c` | liste des actions, récupération des cours (Finnhub) ou simulation (mode démo) |
| `src/portfolio.c` | liquidités, positions, achats, ventes, frais |
| `src/stats.c` | rendement, volatilité annualisée, ratio de Sharpe, perte maximale |
| `src/save.c` | sauvegarde des parties et classement |
| `src/rng.c` | générateur aléatoire et loi normale (Box-Muller) pour le mode démo |

## Formules utilisées
- **Performance** : valeur finale / valeur initiale − 1
- **Volatilité annualisée** : écart-type des rendements entre deux mises à jour × √252
- **Ratio de Sharpe** : (rendement annualisé − 2 %) / volatilité annualisée
- **Perte maximale** : plus forte baisse entre un plus haut et le plus bas qui suit
- **Mode démo** : prix × exp((μ − σ²/2)·dt + σ·√dt·Z), avec dt = 1/252 et Z suivant une loi normale

## Limites
- Les cours réels ne bougent que pendant les heures d'ouverture de la Bourse de New York (15 h 30 – 22 h, heure de Paris).
- En mode réel, les statistiques portent sur la session en cours : volatilité et Sharpe ne sont parlants qu'après de nombreuses mises à jour.
- L'offre gratuite de Finnhub limite à 60 requêtes par minute : 10 actions toutes les 30 secondes restent en dessous.
- Jeu pédagogique, sans argent réel. Ce n'est pas un conseil en investissement.
