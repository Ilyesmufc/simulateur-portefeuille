# Simulateur de portefeuille

Un jeu de Bourse : chaque joueur démarre avec **100 000 $ virtuels**, investit dans de grandes actions américaines et essaie de faire mieux que l'indice et que les autres joueurs.

👉 **Jouer en ligne : https://ilyesmufc.github.io/simulateur-portefeuille/**

## Pourquoi ce projet ?

En m'inscrivant au Next Challenge, le concours de gestion de portefeuille de NextWise, j'ai eu envie de comprendre ce qu'il y a derrière ce genre de jeu : comment on récupère les cours, comment on suit un portefeuille, comment on mesure une performance. Je suis étudiant en économie-gestion et à 42 Paris, et ce projet réunit les deux : la finance de marché et le code.

L'idée est simple : un jeu accessible avec un lien, sans rien installer, où l'on gère un portefeuille comme un vrai gérant, avec des frais, un indice de référence et des indicateurs de risque.

## Le projet

J'ai défini les règles du jeu : le capital de départ, la liste des actifs, les types d'ordres, les frais, le levier et les statistiques affichées. Le projet existe en deux versions :

- une **version web**, jouable directement dans le navigateur (fichier `index.html`) ;
- une **version en C**, qui se joue dans le terminal (dossier [`version-c/`](version-c/)), limitée à 10 actions américaines.

## Règles du jeu

- Capital de départ : **100 000 $** par joueur.
- **41 actifs** répartis en 6 catégories :

| Catégorie | Actifs |
|---|---|
| Actions | Apple, Microsoft, Nvidia, Alphabet, Amazon, Meta, Tesla, AMD, Palantir, Coinbase, Strategy, GameStop, JPMorgan, ExxonMobil, Coca-Cola |
| Indices | S&P 500 (SPY), Nasdaq 100 (QQQ), Dow Jones (DIA), Russell 2000 (IWM) |
| Levier | Nasdaq ×3 (TQQQ), Nasdaq ×−3 (SQQQ), S&P 500 ×3 (SPXL), semi-conducteurs ×3 (SOXL), volatilité VIX (UVXY) |
| Matières premières | or (GLD), argent (SLV), pétrole (USO), gaz naturel (UNG), cuivre (CPER), agriculture (DBA), blé (WEAT) |
| Devises | euro (FXE), livre sterling (FXB), yen (FXY), dollar (UUP) |
| Crypto | Bitcoin, Ether, Solana, BNB, XRP, Dogecoin |

  Les indices, matières premières et devises passent par des **ETF cotés à New York**, qui suivent leur cours.
- **0,1 % de frais** sur chaque ordre.
- **Vente à découvert** autorisée : vendre un actif qu'on ne possède pas permet de gagner si son cours baisse.
- Quantités décimales possibles, par exemple 0,05 BTC.
- Objectif : battre le **S&P 500**, en partant de la même mise.

## Types d'ordres

| Ordre | Ce qu'il fait |
|---|---|
| **Au marché** | exécuté tout de suite, au cours actuel |
| **À cours limité** | achat seulement si le cours descend jusqu'au prix choisi, vente seulement s'il monte jusqu'au prix choisi |
| **Stop** | se déclenche quand le cours franchit le prix choisi, puis s'exécute au marché |
| **Stop suiveur** | un stop qui suit le cours à une distance en % : pour une vente, il monte avec le cours et se déclenche si le cours recule de ce % depuis son plus haut |
| **Stop-loss + objectif** | avec un ordre au marché, placent deux ordres de sortie liés : le stop-loss coupe la perte, l'objectif encaisse le gain. Quand l'un s'exécute, l'autre est annulé |

Les ordres en attente sont listés à l'écran et peuvent être annulés à tout moment.

## Levier et appel de marge

Le joueur choisit un levier maximum : ×1, ×2, ×5 ou ×10. Avec ×5, il peut détenir des positions jusqu'à 5 fois la valeur de son portefeuille : les gains et les pertes sont multipliés d'autant.

Si les pertes deviennent trop fortes, c'est l'**appel de marge** : toutes les positions sont vendues ou rachetées automatiquement.

## Deux modes

| Mode | Cours | Mise à jour |
|---|---|---|
| **Démo** (par défaut) | simulés | une séance toutes les 3 secondes |
| **Cours réels** | Finnhub + Binance | toutes les 10 secondes |

Pour les cours réels, il faut une clé API gratuite :
1. créer un compte sur [finnhub.io](https://finnhub.io) ;
2. copier sa clé API ;
3. la coller dans le champ prévu au lancement du jeu.

La clé reste enregistrée dans le navigateur du joueur. Elle n'est jamais envoyée ailleurs qu'à Finnhub, et ne doit jamais être mise dans le code ni sur GitHub.

- Les **cryptos** viennent de l'API publique de Binance, sans clé. Elles bougent **24 h/24, 7 j/7**.
- Les **autres actifs** viennent de Finnhub et ne bougent que pendant l'ouverture de la Bourse de New York, de 15 h 30 à 22 h, heure de Paris.

## Ce que l'on voit à l'écran

- **Valeur du portefeuille, performance et S&P 500**, avec une courbe qui compare les deux. Au survol, on voit la valeur à chaque instant.
- **Marché**, filtrable par catégorie : prix, variation du jour et variation depuis le début de la partie.
- **Passer un ordre** : actif, quantité, type d'ordre, stop-loss, objectif et levier.
- **Ordres en attente** et **journal** de toutes les opérations.
- **Mon portefeuille** : quantité, prix de revient, valeur, plus-value et poids de chaque ligne. Les positions à découvert sont signalées.
- **Statistiques** : nombre d'ordres, frais payés, positions à découvert, levier utilisé, volatilité, ratio de Sharpe et perte maximale.
- **Classement** des joueurs qui ont joué sur le même appareil.

## Formules utilisées

**Valeur du portefeuille**
```
valeur = liquidités + somme(quantité × prix)
```
Une position à découvert a une quantité négative : elle diminue la valeur quand le cours monte.

**Performance**
```
performance = valeur / 100 000 − 1
```

**Frais d'un ordre**
```
frais = quantité × prix × 0,1 %
```

**Prix de revient** (prix moyen d'entrée, frais comptés à part)
```
prix de revient = (ancien prix de revient × ancienne quantité + prix × quantité ajoutée) / nouvelle quantité
```

**Plus-value d'une ligne**
```
plus-value = quantité × (prix actuel − prix de revient)
```

**Levier utilisé**
```
levier = somme(|quantité| × prix) / valeur du portefeuille
```

**Appel de marge**
```
si valeur ≤ 0  ou  levier > 1,25 × levier maximum  →  toutes les positions sont liquidées
```

**Stop suiveur** (vente)
```
plus haut = plus haut cours depuis la pose de l'ordre
déclenchement si : prix ≤ plus haut × (1 − distance %)
```

**Volatilité annualisée**
```
rendement = valeur(t) / valeur(t−1) − 1
volatilité = écart-type(rendements) × √(nombre de relevés par an)
```

**Ratio de Sharpe** (rendement obtenu par unité de risque)
```
Sharpe = (rendement annualisé − 2 %) / volatilité annualisée
```

**Perte maximale**
```
perte maximale = plus forte baisse entre un plus haut et le plus bas qui suit
```

**Mode démo** : mouvement brownien géométrique, le modèle de base des cours de Bourse, aussi utilisé dans la formule de Black-Scholes
```
nouveau prix = prix × exp((μ − σ²/2) × dt + σ × √dt × Z)

dt = 1/252  (une séance)
μ  = rendement annuel moyen de l'actif
σ  = volatilité annuelle de l'actif
Z  = tirage aléatoire de loi normale
```

## Organisation du dépôt

| Fichier | Contenu |
|---|---|
| `index.html` | la version web complète (HTML, CSS et JavaScript dans un seul fichier) |
| `version-c/` | la version en C pour le terminal, avec son propre README |

Dans `index.html`, le script est découpé en parties :
- **Marché** : liste des actifs, simulation des cours (mode démo) et appels aux API Finnhub et Binance (mode réel) ;
- **Joueur** : liquidités, positions, exécution des ordres, ordres en attente, levier et appel de marge, sauvegarde dans le navigateur (`localStorage`) ;
- **Statistiques** : volatilité, Sharpe, perte maximale ;
- **Affichage** : tableaux, courbe en SVG, classement.

## Version en C

```bash
cd version-c
make
./portefeuille john
```
Les commandes (`achat NVDA 10`, `vente NVDA 5`, `pf`, `marche`, `classement`, `bilan`, `quitter`) et la clé API sont expliquées dans [version-c/README.md](version-c/README.md).

## Limites

- Le classement en ligne ne compare que les joueurs **du même appareil** : la page est hébergée sur GitHub Pages, sans serveur pour partager les scores entre joueurs.
- L'offre gratuite de Finnhub est limitée à 60 requêtes par minute. Le jeu met donc à jour 3 actifs toutes les 10 secondes, à tour de rôle : chaque cours non crypto est rafraîchi environ toutes les 2 minutes. Il faut n'ouvrir le jeu que dans un seul onglet.
- Les cours des ETF de matières premières et de devises suivent ces marchés de près, mais pas parfaitement.
- Les ordres déclenchés s'exécutent au dernier cours connu, sans glissement de prix, et l'argent emprunté avec le levier ne coûte pas d'intérêts.
- En mode démo, les cours sont fictifs : ils ne prédisent rien des vrais marchés.
- Jeu pédagogique, sans argent réel. Ce n'est pas un conseil en investissement.

## Auteur

Mohamed Ilyes Khazraoui, étudiant en économie-gestion à l'Université Paris-Saclay et à 42 Paris.

[LinkedIn](https://www.linkedin.com/in/mohamed-khazraoui-042106264/)
