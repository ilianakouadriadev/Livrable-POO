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

Pour respecter ce principe, nous avons identifié les différents besoins de notre jeu, 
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

<img width="1009" height="727" alt="Capture d’écran 2026-12-07 à 19 45 59" src="https://github.com/user-attachments/assets/de6c4cf2-c10e-419c-86ed-b06e90e5ac9d" />


#### Explication des relations entre les classes

Pour construire notre diagramme de classes, nous avons utilisé plusieurs types de relations UML afin de représenter les liens entre les différentes classes de notre application.

**L'héritage (triangle vide)**

L'héritage permet à une classe fille d'hériter des caractéristiques d'une classe mère.

Dans notre diagramme :

- `ModeConsole` et `ModeGraphique` héritent de `ModeExecution`.
- `EtatVivante` et `EtatMorte` héritent de `EtatCellule`.
- `RegleConway` hérite de `RegleEvolution`.

Ces relations permettent notamment d'utiliser le polymorphisme et de faciliter l'ajout de nouvelles fonctionnalités.

**La composition (losange noir)**

La composition représente une relation forte entre deux classes. Un objet est constitué d'autres objets qui lui appartiennent.

Dans notre diagramme :

- Un jeu possède une grille.
- Une grille contient plusieurs cellules.

**L'association (trait continu)**

L'association représente un lien entre deux classes sans nécessairement impliquer une relation de possession.

Dans notre diagramme :

- La classe `Jeu` utilise une règle d'évolution pour déterminer les nouveaux états des cellules.
- La classe `Cellule` possède une référence à un état, vivant ou mort, à travers un pointeur de type `EtatCellule*`.

**La dépendance (flèche en pointillés)**

La dépendance indique qu'une classe utilise une autre classe pour réaliser une opération.

Dans notre diagramme :

- `ModeConsole` et `ModeGraphique` utilisent la classe `Jeu` pour exécuter la simulation sans avoir à implémenter eux-mêmes les règles du jeu.
- `ModeConsole` utilise les méthodes statiques de `GestionFichier` pour sauvegarder les différentes itérations.
- `GestionFichier` utilise la classe `Grille` pour charger et sauvegarder les grilles.
- `TestsUnitaires` utilise les différentes classes du jeu afin de vérifier leur bon fonctionnement.

Enfin, la classe `Terminal` est indépendante des autres classes. Elle est utilisée directement dans le `main.cpp` pour gérer les choix de l'utilisateur sans intervenir dans la logique du jeu.


### 8.3. Diagramme d'activité

Le diagramme d'activité représente le déroulement du programme, du lancement jusqu'à la fin de la simulation.
Il permet de visualiser les différentes étapes, les choix effectués par le programme et la boucle des itérations.

<img width="665" height="1053" alt="Diagramme_activite_Jeu_de_la_vie drawio" src="https://github.com/user-attachments/assets/d5b551f0-388e-4605-bfb8-8c101a35dc4c" />

#### Explication des éléments utilisés

**Le nœud initial (rond noir)**

Il indique le point de départ du programme, c'est-à-dire le moment où l'utilisateur lance l'application.

**Les actions (rectangles arrondis)**

Chaque action correspond à une étape réalisée par le programme.

Dans notre diagramme :

- Lire le fichier d'entrée.
- Créer la grille et les cellules.
- Calculer la nouvelle grille à partir des règles de Conway.
- Écrire la grille dans un fichier (mode console).
- Afficher la grille puis attendre le délai (mode graphique).

**Les décisions (losanges avec une question)**

Une décision permet de choisir un chemin en fonction d'une condition. Les conditions sont écrites entre crochets
sur les flèches qui sortent du losange.

Dans notre diagramme :

- `fichier valide ?` : si le fichier n'est pas valide, un message d'erreur est affiché et le programme s'arrête.
- `mode ?` : le programme écrit le résultat dans un fichier en mode console, ou l'affiche dans une fenêtre en mode graphique.
- `grille stable ou nombre max d'itérations atteint ?` : si ce n'est pas le cas, une nouvelle itération est calculée.

**Les fusions (petits losanges vides)**

Une fusion permet de regrouper plusieurs chemins en un seul.
Par exemple, après l'écriture du fichier ou l'affichage de la grille, les deux chemins se rejoignent avant de vérifier
si la simulation est terminée.

**La boucle**

La flèche `[non]` qui remonte vers le haut représente la boucle des itérations : tant que la grille évolue
et que le nombre maximal d'itérations n'est pas atteint, le programme calcule une nouvelle grille.

**Les nœuds finaux (rond noir entouré)**

Ils indiquent la fin du programme. Notre programme peut se terminer de deux façons : lorsque le fichier est invalide,
ou lorsque la simulation est terminée.

### 8.4. Diagramme de séquence

Le diagramme de séquence représente les échanges entre les objets de notre programme au cours du temps.
Il se lit de haut en bas et montre dans quel ordre les méthodes sont appelées lors d'une simulation.

Les méthodes utilisées dans ce diagramme sont les mêmes que celles définies dans notre diagramme de classes.

<img width="1127" height="777" alt="diagramme sequence draw io poo Capture d&#39;écran 2026-12-04 151951" src="https://github.com/user-attachments/assets/b93e765c-62e0-4b78-b6c8-a1a59ba51638" />

#### Explication des éléments utilisés

**Les lignes de vie (rectangles et traits en pointillés)**

Chaque ligne de vie représente un objet du programme : `main`, `GestionFichier`, `ModeExecution`, `Jeu`, `Grille`,
`RegleConway` et `Cellule`. L'utilisateur est représenté par un acteur.

**Les messages (flèches pleines)**

Un message correspond à l'appel d'une méthode d'un objet par un autre objet.
Par exemple, `Jeu` appelle la méthode `compterVoisinsVivants(l, c)` de `Grille` pour connaître le nombre de voisines vivantes d'une cellule.

**Les retours (flèches en pointillés)**

Un retour correspond à la valeur renvoyée par une méthode.
Par exemple, `RegleConway` renvoie le nouvel état de la cellule à `Jeu`.

**La création d'un objet (flèche en pointillés «create»)**

Le mot «create» indique qu'un objet est créé, c'est-à-dire que son constructeur est appelé.
Par exemple, `main` crée l'objet `jeu` en lui donnant la grille lue dans le fichier et la règle de Conway.

**Les barres d'activation (petits rectangles verticaux)**

Elles indiquent la période pendant laquelle un objet est en train d'exécuter une méthode.

**Les fragments combinés (cadres)**

- `loop [tant que jeu.estTermine() = faux]` : les itérations sont répétées tant que la simulation n'est pas terminée.
- `loop [pour chaque cellule]` : pour chaque cellule, le jeu compte ses voisines vivantes, demande son prochain état
  à la règle, puis met à jour son état avec `setEtat()`.
- `alt` : selon le mode choisi, la grille est écrite dans un fichier (mode console) ou affichée à l'écran (mode graphique).

#### Déroulement d'une simulation

1. L'utilisateur lance le programme en indiquant le chemin du fichier d'entrée.
2. `main` demande à `GestionFichier` de lire le fichier, qui renvoie la grille initiale.
3. `main` crée le jeu à partir de la grille et de la règle de Conway.
4. `main` appelle la méthode `executer(jeu)` du mode choisi. Grâce au polymorphisme, `main` n'a pas besoin de savoir
   s'il s'agit du mode console ou du mode graphique.
5. À chaque itération, le mode demande au jeu d'effectuer une itération.
6. Le jeu calcule le nouvel état de chaque cellule à l'aide de la grille et de la règle de Conway.
7. Le mode console écrit la grille dans un fichier, le mode graphique l'affiche.
8. Lorsque la simulation est terminée, le programme s'arrête.
