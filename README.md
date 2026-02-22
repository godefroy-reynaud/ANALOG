# ANALOG - Manuel d'utilisation

## Description

**analog** est un outil d'analyse de fichiers logs Apache. Il permet d'analyser les requêtes HTTP enregistrées dans un fichier log et d'afficher les pages les plus consultées (Top 10), ainsi que de générer optionnellement un graphe des relations entre pages au format DOT (GraphViz).

---

## Compilation

Pour compiler le programme, utilisez le Makefile fourni :

```bash
make
```

L'exécutable `analog` sera créé à la racine du projet.

Pour nettoyer les fichiers objets :

```bash
make clean
```

---

## Syntaxe

```bash
./analog [-e] [-g fichier.dot] [-t heure] fichier.log
```

### Arguments

| Argument | Description |
|----------|-------------|
| `fichier.log` | **Obligatoire.** Chemin vers le fichier log Apache à analyser. |

### Options

| Option | Description |
|--------|-------------|
| `-e` | Exclut les ressources statiques (images, CSS, JavaScript) de l'analyse. |
| `-g fichier.dot` | Génère un fichier GraphViz (.dot) représentant les relations entre les pages. |
| `-t heure` | Filtre les requêtes pour ne considérer que celles effectuées à l'heure spécifiée (0-23 en UTC). |

---

## Exemples d'utilisation

### Analyse simple
Affiche le Top 10 des pages les plus consultées :

```bash
./analog data/exemple.log
```

**Sortie :**
```
/page2.html (3 hits)
/image.jpg (1 hits)
/page3.html (1 hits)
/page1.html (1 hits)
```

### Exclure les ressources statiques (-e)
Exclut les images (jpg, png, gif, etc.), les fichiers CSS et JavaScript :

```bash
./analog -e data/exemple.log
```

### Filtrer par heure (-t)
Analyse uniquement les requêtes effectuées à 9h UTC :

```bash
./analog -t 9 data/exemple.log
```

### Générer un graphe (-g)
Génère un fichier DOT pour visualiser les relations entre pages :

```bash
./analog -g graphe.dot data/exemple.log
```

Le fichier `graphe.dot` peut ensuite être visualisé avec GraphViz :

```bash
dot -Tpng graphe.dot -o graphe.png
```

### Combinaison d'options
Toutes les options peuvent être combinées :

```bash
./analog -e -t 9 -g graphe.dot data/exemple.log
```

L'ordre des options et du fichier log est flexible :

```bash
./analog -g graphe.dot data/exemple.log -e -t 9
```


---

## Format du fichier DOT généré

Le fichier DOT généré contient un graphe orienté où :
- Chaque nœud représente une page
- Chaque arc représente une relation "referer → cible"
- Le label de l'arc indique le nombre de fois où cette relation a été observée

**Exemple :**
```dot
digraph {
"/page1.html" -> "/page2.html"[label="1"];
"/page3.html" -> "/page2.html"[label="1"];
"/page2.html" -> "/page1.html"[label="1"];
}
```

---

## Extensions de fichiers exclues avec -e

L'option `-e` exclut les fichiers avec les extensions suivantes :

### Images
- `.jpg`, `.jpeg`, `.jpe`, `.jfif`
- `.png`, `.gif`, `.bmp`
- `.svg`, `.webp`
- `.tif`, `.tiff`
- `.ico`, `.heif`, `.heic`, `.avif`

### Feuilles de style
- `.css`, `.scss`, `.less`, `.styl`

### Scripts JavaScript
- `.js`, `.mjs`, `.ts`, `.jsx`, `.tsx`

---

## Codes de retour

| Code | Signification |
|------|---------------|
| `0` | Succès |
| `1` | Erreur (arguments invalides, fichier non trouvé, etc.) |

---

## Messages d'erreur

### Fichier log non spécifié ou options invalides
```
Usage: ./analog [-e] [-g dotfile] [-t heure] logfile
       heure doit etre comprise entre 0 et 23
```

### Fichier log introuvable
```
Erreur: impossible d'ouvrir le fichier chemin/vers/fichier.log
```

---

## Tests automatiques

Des tests automatiques sont disponibles dans le dossier `Tests/`. Pour les exécuter :

```bash
cd Tests
./mktest.sh
```

Ou pour exécuter un test spécifique :

```bash
cd Tests
./test.sh Test1
```

### Liste des tests

| Test | Catégorie | Description | Vérifie |
|------|-----------|-------------|---------|
| **Test1** | Erreurs CLI | Sans argument (code=1) | returncode |
| **Test2** | Fonctionnel | Comptage des visites de pages | stdout |
| **Test3** | Option -e | Exclusion des ressources statiques | stdout |
| **Test4** | Option -t | Filtrage par heure | stdout |
| **Test5** | Combinaison | Options -e et -t combinées | stdout |
| **Test6** | Erreurs fichier | Fichier log inexistant | stderr |
| **Test7** | Option -g | Génération de graphe DOT | stdout + fichier |
| **Test8** | Combinaison | Options -g et -e combinées | stdout + fichier |
| **Test9** | Combinaison | Toutes les options -g -e -t | stdout + fichier |
| **Test10** | Erreurs CLI | Option inconnue (-x) | returncode |
| **Test11** | Erreurs CLI | Option -t sans valeur d'heure | returncode |
| **Test12** | Erreurs CLI | Option -g sans fichier DOT | returncode |
| **Test13** | Cas limite | Fichier log vide | stdout |
| **Test14** | Cas limite | Plus de 10 pages (Top 10) | stdout |
| **Test15** | Parsing | URLs avec paramètres de requête | stdout |
| **Test16** | Cas limite | Filtrage heure sans résultats | stdout |
| **Test17** | Erreurs CLI | Heure >= 24 (invalide) | stderr |
| **Test18** | Erreurs CLI | Heure négative (-1) | stderr |
| **Test19** | UTC | Débordement UTC positif (23h -3 → 2h) | stdout |
| **Test20** | UTC | Débordement UTC négatif (1h +2 → 23h) | stdout |
| **Test21** | Graphe | Site avec auto-référence | stdout + fichier |

---

## Auteurs

- Yoan GUERIN
- Paul RETOURNE
- Godefroy REYNAUD
- Loan HADRI