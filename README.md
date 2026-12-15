# Mots de 5 lettres : listes chaînées et tables de hachage

Application Qt qui trouve tous les mots français de 5 lettres possibles à partir de 7 lettres. Elle compare la vitesse de **quatre méthodes de recherche** dans un dictionnaire de 8 059 mots.

Projet réalisé en L3 Informatique PSM à l'Université Marie et Louis Pasteur (Montbéliard), en 2026.

## Sommaire

- [Fonctionnement](#fonctionnement)
- [Les quatre méthodes](#les-quatre-méthodes)
- [Résultats](#résultats)
- [Organisation du code](#organisation-du-code)
- [Compiler et lancer](#compiler-et-lancer)
- [Limites connues](#limites-connues)
- [Auteur](#auteur)

## Fonctionnement

1. On saisit 7 lettres, puis on clique sur **Générer**.
2. Le programme construit les 7 × 6 × 5 × 4 × 3 = **2 520** arrangements de 5 lettres.
3. Il cherche chaque arrangement dans le dictionnaire.
4. Il affiche les mots trouvés, triés et sans doublon, puis le nombre de comparaisons effectuées.

Le menu **Algorithmes** permet de changer de méthode.

## Les quatre méthodes

| Menu | Structure | Principe |
|---|---|---|
| Liste simple | Liste chaînée | On parcourt la liste jusqu'au mot, ou jusqu'à la fin |
| Liste triée | Liste chaînée triée | On s'arrête dès qu'on dépasse la place du mot |
| Table de hachage 1 | 26 listes triées | La clé est la première lettre du mot |
| Table de hachage 2 | 26 listes triées | La clé est la somme des codes ASCII, modulo 26 |

## Résultats

Nombre de comparaisons par recherche, pour les lettres `MARINES` (67 mots trouvés) :

| Méthode | Minimum | Maximum | Moyenne | Moyenne / dictionnaire |
|---|---:|---:|---:|---:|
| Liste simple | 163 | 8 059 | 7 956 | 98,7 % |
| Liste triée | 91 | 6 936 | 4 129 | 51,2 % |
| Hachage par première lettre | 1 | 475 | 207 | 2,6 % |
| Hachage par somme | 1 | 297 | 161 | 2,0 % |

**Conclusion :** par rapport à la liste simple, la liste triée demande environ 2 fois moins de comparaisons, le hachage par première lettre 38 fois moins et le hachage par somme 49 fois moins. La somme modulo 26 fait mieux que la première lettre sur cet exemple, car elle répartit mieux les mots entre les listes.

## Organisation du code

| Fichier | Rôle |
|---|---|
| `element.h` | Un maillon : un mot et un pointeur vers le suivant |
| `mylist.h/.cpp` | La liste chaînée : insertion, recherche, comptage itératif et récursif |
| `hachtable.h/.cpp` | La table de hachage abstraite et ses deux fonctions de hachage |
| `permutation.h` | La génération des arrangements à l'aide d'un arbre de lettres |
| `mainwindow.h/.cpp/.ui` | L'interface et les statistiques |
| `words5.txt` | Le dictionnaire |

`HachTable` déclare `getKey()` virtuelle pure. Pour ajouter une fonction de hachage, il suffit de créer une classe fille.

## Compiler et lancer

Prérequis : Qt 6 (module Widgets) et un compilateur C++17.

1. Ouvrir `TD2_Liste_G2.pro` dans Qt Creator.
2. Choisir un kit Qt 6.
3. Lancer avec `Ctrl+R`.

Le chemin de `words5.txt` est fixé à la compilation : si le dossier est déplacé, il faut recompiler.

## Limites connues

- L'entrée **B.S.T.** (arbre binaire de recherche) du menu est désactivée : elle n'est pas encore programmée.
- Le dictionnaire est en majuscules et sans accents.

## Auteur

Siruise AKODJINLOSSI, étudiant en L3 Informatique PSM.

Le sujet et certains fichiers de départ ont été fournis par l'enseignant.
