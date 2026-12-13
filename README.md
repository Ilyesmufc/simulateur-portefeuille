# Simulateur de portefeuille — actions américaines

Un jeu de Bourse : chaque joueur démarre avec **100 000 $ virtuels**, investit dans de grandes actions américaines et essaie de faire mieux que l'indice et que les autres joueurs.

👉 **Jouer en ligne : https://ilyesmufc.github.io/simulateur-portefeuille/**

## Pourquoi ce projet ?

En m'inscrivant au Next Challenge, le concours de gestion de portefeuille de NextWise, j'ai eu envie de comprendre ce qu'il y a derrière ce genre de jeu : comment on récupère les cours, comment on suit un portefeuille, comment on mesure une performance. Je suis étudiant en économie-gestion et à 42 Paris, et ce projet réunit les deux : la finance de marché et le code.

L'idée est simple : un jeu accessible avec un lien, sans rien installer, où l'on gère un portefeuille comme un vrai gérant, avec des frais, un indice de référence et des indicateurs de risque.

## Le projet

J'ai défini les règles du jeu : le capital de départ, la liste des actions, les frais de courtage, l'indice de référence et les statistiques affichées. Le projet existe en deux versions :

- une **version web**, jouable directement dans le navigateur (fichier `index.html`) ;
- une **version en C**, qui se joue dans le terminal (dossier [`version-c/`](version-c/)).

## Règles du jeu

- Capital de départ : **100 000 $** par joueur.
- 10 actions américaines : Apple, Microsoft, Nvidia, Alphabet, Amazon, Meta, Tesla, JPMorgan, ExxonMobil, Coca-Cola.
- Achat et vente au prix du marché, avec **0,1 % de frais** par ordre.
- Pas de vente à découvert, pas d'achat à crédit : on ne peut vendre que ce qu'on possède et acheter avec ses liquidités.
- Objectif : battre l'**indice de référence**, c'est-à-dire un portefeuille réparti à parts égales entre les 10 actions.

## Deux modes

| Mode | Cours | Mise à jour |
|---|---|---|
| **Démo** (par défaut) | simulés | une séance toutes les 3 secondes |
| **Cours réels** | API Finnhub | toutes les 30 secondes |

Pour les cours réels, il faut une clé API gratuite :
1. créer un compte sur [finnhub.io](https://finnhub.io) ;
2. copier sa clé API ;
3. la coller dans le champ prévu au lancement du jeu.

La clé reste enregistrée dans le navigateur du joueur. Elle n'est jamais envoyée ailleurs qu'à Finnhub, et ne doit jamais être mise dans le code ni sur GitHub.

Les cours réels ne bougent que pendant l'ouverture de la Bourse de New York, de 15 h 30 à 22 h, heure de Paris.

## Ce que l'on voit à l'écran

- **Valeur du portefeuille, performance et indice de référence**, avec une courbe qui compare les deux. Au survol, on voit la valeur à chaque instant.
- **Marché** : prix, variation du jour et variation depuis le début de la partie.
- **Passer un ordre** : choix de l'action, quantité, estimation du coût et des frais.
- **Mon portefeuille** : quantité, prix de revient, valeur, plus-value et poids de chaque ligne.
- **Statistiques** : nombre d'ordres, frais payés, volatilité, ratio de Sharpe et perte maximale.
- **Classement** des joueurs qui ont joué sur le même appareil.

## Formules utilisées

- **Performance** = valeur actuelle / 100 000 − 1
- **Prix de revient** = (montant investi + frais) / nombre d'actions détenues
- **Plus-value** = valeur actuelle de la ligne − quantité × prix de revient
- **Volatilité annualisée** = écart-type des rendements entre deux mises à jour × √(nombre de mises à jour par an)
- **Ratio de Sharpe** = (rendement annualisé − 2 %) / volatilité annualisée. Il mesure le rendement obtenu par unité de risque.
- **Perte maximale** = plus forte baisse entre un plus haut du portefeuille et le plus bas qui suit.
- **Mode démo** : chaque séance, prix × exp((μ − σ²/2)·dt + σ·√dt·Z), avec dt = 1/252, μ le rendement annuel moyen, σ la volatilité annuelle de chaque action et Z un tirage de loi normale. C'est le **mouvement brownien géométrique**, le modèle de base des cours de Bourse, également utilisé dans la formule de Black-Scholes.

## Organisation du dépôt

| Fichier | Contenu |
|---|---|
| `index.html` | la version web complète (HTML, CSS et JavaScript dans un seul fichier) |
| `version-c/` | la version en C pour le terminal, avec son propre README |

Dans `index.html`, le script est découpé en parties :
- **Marché** : liste des actions, simulation des cours (mode démo) et appel à l'API Finnhub (mode réel) ;
- **Joueur** : liquidités, positions, ordres d'achat et de vente, sauvegarde dans le navigateur (`localStorage`) ;
- **Statistiques** : volatilité, Sharpe, perte maximale ;
- **Affichage** : tableaux, courbe en SVG, classement.

## Version en C

```bash
cd version-c
make
./portefeuille mohamed
```
Les commandes (`achat NVDA 10`, `vente NVDA 5`, `pf`, `marche`, `classement`, `bilan`, `quitter`) et la clé API sont expliquées dans [version-c/README.md](version-c/README.md).

## Limites

- Le classement en ligne ne compare que les joueurs **du même appareil** : la page est hébergée sur GitHub Pages, sans serveur pour partager les scores entre joueurs.
- L'offre gratuite de Finnhub est limitée à 60 requêtes par minute. Avec 10 actions toutes les 30 secondes, on reste en dessous, à condition de n'ouvrir le jeu que dans un seul onglet.
- En mode démo, les cours sont fictifs : ils ne prédisent rien des vrais marchés.
- Jeu pédagogique, sans argent réel. Ce n'est pas un conseil en investissement.

## Auteur

Mohamed Ilyes Khazraoui, étudiant en économie-gestion à l'Université Paris-Saclay et à 42 Paris.

[LinkedIn](https://www.linkedin.com/in/mohamed-khazraoui-042106264/)
