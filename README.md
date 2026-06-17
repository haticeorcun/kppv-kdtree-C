# K Plus Proches Voisins (K-PPV)

Projet de Licence 2 Informatique — Université Jean Monnet  
**Auteurs :** Avan Yelda, Landry Nduwimana, Orcun Hatice

---

## Description

Implémentation en C de l'algorithme des **K Plus Proches Voisins (K-PPV)** avec deux méthodes de recherche :

- **Recherche exhaustive** : parcours linéaire du tableau de points
- **Arbre k-d** : structure de partitionnement spatial pour une recherche efficace

L'application dispose d'une interface graphique interactive (bibliothèque MLV) permettant d'ajouter des points, de visualiser les voisins trouvés et le cercle de voisinage, et de comparer les deux méthodes.

---

## Structure du projet

```
kppv/
├── main.c              # Point d'entrée
├── mesure.c            # Programme de mesure des temps
├── generer.c           # Générateur de fichiers de test
├── Makefile
├── include/
│   ├── point.h         # Type point et tableau dynamique
│   ├── kppv.h          # Algorithme K-PPV exhaustif
│   ├── arbre_kd.h      # Arbre k-d
│   └── interface.h     # Interface graphique MLV
├── src/
│   ├── point.c
│   ├── kppv.c
│   ├── arbre_kd.c
│   └── interface.c
└── exemple/            # Jeux de données fournis
    ├── blobs.txt
    ├── moons.txt
    ├── circles.txt
    └── sun_*.txt       # Variantes avec 100 à 100 000 points
```

---

## Dépendances

- GCC (standard C89)
- Bibliothèque **MLV** (interface graphique)

Vérifier que MLV est installée et détectable par `pkg-config` avant de compiler.

---

## Compilation

```bash
# Programme principal
make

# Générateur de fichiers de test
make generer

# Programme de mesure des performances
make mesure

# Nettoyage des fichiers compilés
make clean
```

---

## Utilisation

### Programme principal

```bash
# Sans données (interface vide)
./kppv

# Avec un fichier de données
./kppv exemple/blobs.txt
```

### Générateur de fichiers de test

```bash
./generer <nom_fichier> <nb_points> <nb_classes>

# Exemple : 1000 points, 2 classes
./generer mon_fichier.txt 1000 2
```

### Mesure des performances

Générer d'abord les fichiers de benchmark, puis lancer la mesure :

```bash
for n in 100 1000 10000 100000; do
    for f in $(seq 0 19); do
        ./generer exemple/rand_${n}_${f}.txt $n 3
    done
done

./mesure
```

Les résultats sont sauvegardés dans `resultats_mesure.csv`.

---

## Format des fichiers de données

```
n d c
classe coord_x coord_y
...
```

- `n` : nombre de points
- `d` : dimension (2 dans ce projet)
- `c` : nombre de classes

Les coordonnées sont des réels entre -1 et 1, les classes des entiers entre 1 et `c`.

**Exemple :**
```
4 2 2
1 0.5 0.67
1 0.45 0.1111
2 -0.4 -1.0
2 -0.75 -0.3212
```

---

## Interface graphique

| Mode | Description |
|------|-------------|
| **Création** | Ajouter des points manuellement ou charger un fichier |
| **K-PPV** | Rechercher les K plus proches voisins d'un point cliqué |
| **Valeur de K** | Saisir K dans la zone prévue |
| **Options** | Affichage du cercle de voisinage, vote à la classe majoritaire |
| **Méthode** | Choisir entre recherche exhaustive (tableau) ou arbre k-d |

---

## Algorithmes

### Recherche exhaustive — `trouver_kppv`
Parcours complet du tableau de points. Complexité O(n·k).

### Arbre k-d — `rechercher_kppv`
Partitionnement récursif de l'espace 2D en alternant les axes x et y. Chaque nœud stocke directement l'indice du point dans le tableau pour éviter un parcours linéaire. Complexité moyenne O(log n).

La distance au carré (`dist2`) est utilisée en interne pour éviter les calculs de racine carrée inutiles lors des comparaisons.
