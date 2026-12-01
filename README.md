# Livrable 1 - POO

## 1. Contexte du projet

Nous devons réaliser en binôme un projet de programmation orientée objet (POO) portant sur le jeu de la vie de Conway.

Le jeu de la vie est un automate cellulaire dans lequel des cellules évoluent au sein d'une grille selon des règles précises. 
À chaque itération, l'état d'une cellule dépend de son état actuel et du nombre de cellules vivantes qui l'entourent.
L'objectif de ce projet est de développer une application en C++ permettant de simuler cette évolution, tout en mettant en pratique 
les notions de programmation orientée objet étudiées en cours.

## 2. Sommaire

1. Contexte du projet
2. Sommaire
3. Contraintes à respecter
4. Règles du jeu de la vie
5. Application des principes SOLID
   - Diagramme de classes
   - Diagramme d'activité
   - Diagramme de séquence
6. Développement des fonctionnalités
7. Tests et validation
8. Conclusion

## 3. Contraintes à respecter

### 3.1. Contraintes techniques

- Utiliser le langage C++.
- Respecter les principes de la programmation orientée objet.
- Respecter les cinq principes SOLID.
- Utiliser la bibliothèque standard STL.
- Utiliser la bibliothèque SFML pour l'interface graphique.
- Utiliser l'héritage et le polymorphisme pour représenter les différents états des cellules.
- Définir les règles d'évolution dans une hiérarchie de classes indépendante.
- Séparer la logique du jeu de l'affichage.
- Assurer la lisibilité, la robustesse et la maintenabilité du code.

### 3.2. Contraintes fonctionnelles

- Représenter le jeu sous la forme d'une grille rectangulaire.
- Gérer les cellules vivantes et mortes.
- Respecter les règles d'évolution du jeu de la vie.
- Initialiser la grille à partir d'un fichier d'entrée.
- Calculer les nouveaux états à partir de l'itération précédente.
- Arrêter la simulation lorsque la grille devient stable ou lorsque le nombre maximal d'itérations est atteint.
- Proposer deux modes d'exécution :
  - Un mode console permettant d'enregistrer les résultats dans des fichiers.
  - Un mode graphique permettant de visualiser l'évolution de la grille et de régler la vitesse des itérations.
- Mettre en place des tests permettant de vérifier le bon fonctionnement du programme.

## 5. Règles du jeu de la vie

Le jeu de la vie repose sur une grille rectangulaire composée de cellules pouvant prendre deux états : vivante (1) ou morte (0).

Chaque cellule peut avoir jusqu'à huit voisines, en comptant les diagonales.

À chaque itération, les règles suivantes sont appliquées :

| État actuel | Nombre de voisines vivantes | État suivant |
|---|---|---|
| Vivante | Moins de 2 | Morte (sous-population) |
| Vivante | 2 ou 3 | Vivante (survie) |
| Vivante | Plus de 3 | Morte (surpopulation) |
| Morte | Exactement 3 | Vivante (naissance) |
| Morte | Autre | Morte |

Les états de toutes les cellules doivent être calculés à partir de la grille de l'itération précédente, avant d'être mis à jour simultanément.

La simulation s'arrête lorsque la grille devient stable ou lorsque le nombre maximal d'itérations est atteint.

## 8. Application des principes SOLID

Afin d'obtenir une application structurée, nous devons nous appuyer sur les cinq principes SOLID 
dès la phase de conception.

#### S — Single Responsibility Principle (Principe de responsabilité unique)

Ce principe consiste à attribuer une seule responsabilité à chaque classe.

Pour respecter ce principe, nous avons identifié les différents besoins de notre jeux, 
puis réparti les responsabilités entre plusieurs classes.
Cette séparation des responsabilités permet de limiter les dépendances entre les classes
et de faciliter la maintenance du programme. 
Par exemple, une modification de l'affichage graphique ne doit pas nécessiter de modifier
les règles d'évolution des cellules.

Par exemple, pour la gestion des modes d'exécution, nous avons choisi de séparer le mode console du mode graphique en deux classes distinctes, héritant d'une classe mère commune `ModeExecution`.

Le schéma ci-dessous illustre cette séparation des responsabilités :


<img width="458" height="282" alt="Capture d’écran 2026-11-27 à 15 01 37" src="https://github.com/user-attachments/assets/f5c06351-2238-408e-a8ee-60e1bbc1521f" />


### 8.2. Diagramme de classes

Avant de commencer le développement, nous avons choisi de réaliser un diagramme de classes afin de définir 
la structure de notre application.
Ce diagramme permet d'identifier les différentes classes, leurs attributs, leurs méthodes 
ainsi que les relations qui les unissent.
Sa conception s'appuie sur les principes SOLID abordés précédemment, 
notamment le principe de responsabilité unique, qui nous a permis de définir le rôle 
de chaque classe.

<img width="610" height="629" alt="Capture d’écran 2026-12-01 à 16 25 41" src="https://github.com/user-attachments/assets/b489265f-5ca5-43ea-a65b-e46214c26f83" />

#### Explication des relations entre les classes

Pour construire notre diagramme de classes, nous avons utilisé plusieurs types de relations UML 
afin de représenter les liens entre les différentes classes de notre application.

**L'héritage (triangle vide)**

L'héritage permet à une classe fille d'hériter des caractéristiques d'une classe mère.

Dans notre diagramme :

- `ModeConsole` et `ModeGraphique` héritent de `ModeExecution`.
- `EtatVivante` et `EtatMorte` héritent de `EtatCellule`.
- `RegleConway` hérite de `RegleEvolution`.

Ces relations permettent notamment d'utiliser le polymorphisme et de faciliter l'ajout 
de nouvelles fonctionnalités.

**La composition (losange noir)**

La composition représente une relation forte entre deux classes. Un objet est constitué 
d'autres objets qui lui appartiennent.

Dans notre diagramme :

- Un jeu possède une grille.
- Une grille contient plusieurs cellules.
- Le mode console possède un objet de gestion des fichiers.

**L'association (trait continu)**

L'association représente un lien entre deux classes sans nécessairement impliquer 
une relation de possession.

Par exemple, la classe `Jeu` utilise une règle d'évolution pour déterminer les nouveaux
états des cellules.

**La dépendance (flèche en pointillés)**

La dépendance indique qu'une classe utilise une autre classe pour réaliser une opération.

Par exemple, `ModeConsole` et `ModeGraphique` utilisent la classe `Jeu` pour exécuter 
la simulation sans avoir à implémenter eux-mêmes les règles du jeu.
