# gestion-employes-c
Gestion d'une liste simplement chaînée d'employés en C : insertion, suppression, recherche, statistiques d'absences, tri récursif et archivage dans un fichier texte, avec menu interactif
# Gestion des employés avec une liste chaînée (C)

Gestion des employés à travers une liste simplement chaînée : chaque employé est défini par un ID, un nom, un salaire de base, un nombre de jours d'absence et une rémunération par jour.

Salaire net = SalaireBase - (Absences × RemunerationJour)

## Fonctions

- `InsertTete` / `InsertQueue` : insertion en tête ou en queue
- `parcours` : affichage de la liste avec le salaire net
- `SuppTete` / `SuppK` : suppression en tête ou du k-ième employé
- `RechercheID` : recherche par ID
- `MasseSalariale` : masse salariale totale
- `FiltrerAbsences` : employés dépassant un seuil d'absences
- `StatistiquesAbsences` : total, moyenne et employé le plus absent
- `TrierAbsencesRec` : tri récursif par nombre d'absences
- `ArchiverListe` : sauvegarde dans un fichier texte

Un menu interactif dans le `main` permet de tester toutes les fonctions.

## Environnement

Développé avec Code::Blocks (compilateur GCC).

## Utilisation

1. Ouvrir le projet (`.cbp`) dans Code::Blocks
2. Compiler et lancer avec **Build and run** (F9)
