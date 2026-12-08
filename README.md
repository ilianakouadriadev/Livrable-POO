# Livrable 1 - POO

## 1. Contexte du projet

Nous devons réaliser en binôme un projet de programmation orientée objet (POO) portant sur le jeu de la vie de Conway.

Le jeu de la vie est un automate cellulaire dans lequel des cellules évoluent au sein d'une grille selon des règles précises. 
À chaque itération, l'état d'une cellule dépend de son état actuel et du nombre de cellules vivantes qui l'entourent.
L'objectif de ce projet est de développer une application en C++ permettant de simuler cette évolution, tout en mettant en pratique 
les notions de programmation orientée objet étudiées en cours.

## 2. Sommaire

1. Contexte du projet
2.	Sommaire
3.	Contraintes à respecter
4.	Règles du jeu de la vie
5.	Application des principes SOLID
6.	Diagrammes UML
o	6.1. Diagramme de classes
o	6.2. Diagramme d'activité
o	6.3. Diagramme de séquence
7.	Développement du projet
o	7.1. Organisation des fichiers
o	7.2. Gestion des états des cellules
o	7.3. Gestion des cellules et de la grille
o	7.4. Règles d'évolution
o	7.5. Gestion des itérations
o	7.6. Gestion des fichiers
o	7.7. Modes d'exécution
o	7.8. Menu interactif
o	7.9. Programme principal
8.	Utilisation de la STL et de SFML
9.	Guide d'utilisation
10.	Tests et validation
11.	Gestion du projet et travail collaboratif
12.	Conclusion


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

## 4. Règles du jeu de la vie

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

## 5. Application des principes SOLID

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

### O — Open/Closed Principle (Principe ouvert/fermé)

Ce principe consiste à permettre l'ajout de nouvelles fonctionnalités sans avoir à modifier inutilement le code existant.
Pour respecter ce principe, nous avons créé une classe abstraite RegleEvolution, dont hérite la classe RegleConway. Si nous souhaitons ajouter une nouvelle règle d'évolution, il est possible de créer une nouvelle classe héritant de RegleEvolution sans modifier la classe Jeu.

### L — Liskov Substitution Principle (Principe de substitution de Liskov)

Ce principe indique qu'une classe fille doit pouvoir être utilisée à la place de sa classe mère sans perturber le fonctionnement du programme.
Dans notre projet, les classes EtatVivante et EtatMorte héritent de la classe abstraite EtatCellule. La classe Cellule utilise un pointeur de type EtatCellule*, ce qui lui permet de manipuler les deux états de la même manière grâce au polymorphisme.

### I — Interface Segregation Principle (Principe de ségrégation des interfaces)

Ce principe consiste à ne pas imposer aux classes des méthodes dont elles n'ont pas besoin.
Par exemple, la classe abstraite ModeExecution définit la méthode executer(). Les classes ModeConsole et ModeGraphique implémentent cette méthode selon leur propre fonctionnement, sans être obligées d'implémenter les méthodes spécifiques à l'autre mode.

### D — Dependency Inversion Principle (Principe d'inversion des dépendances)

Ce principe consiste à faire dépendre les classes d'abstractions plutôt que d'implémentations concrètes.
Dans notre projet, la classe Jeu utilise un pointeur de type RegleEvolution* plutôt que de dépendre directement de la classe RegleConway. La règle d'évolution est transmise au jeu lors de sa création.
Cette organisation permet de rendre la logique du jeu indépendante de la règle utilisée et facilite les évolutions futures.



### 6.Diagrammes UML

### 6.1. Diagramme de classes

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


### 6.2. Diagramme d'activité

Le diagramme d'activité représente le déroulement du programme, du lancement jusqu'à la fin de la simulation.
Il permet de visualiser les différentes étapes, les choix faits par l'utilisateur ou par le programme, et la boucle des itérations.

<img width="1522" height="3565" alt="Diagramme_activite_Jeu_de_la_vie" src="https://github.com/user-attachments/assets/0dbe1258-7042-46f5-9775-9083bf32d51d" />

#### Explication des éléments utilisés

**Le nœud initial (rond noir)**

Il indique le point de départ du programme, c'est-à-dire le moment où l'utilisateur lance l'application.

**Les actions (rectangles arrondis)**

Chaque action correspond à une étape réalisée par le programme.

Dans notre diagramme :

- Lancer les tests unitaires.
- Afficher le menu avec les motifs du dossier `motifs`.
- Choisir le motif, le mode et le nombre maximal de générations.
- Lire les arguments, si le programme est lancé avec des options (`--fichier`, `--mode`, `--iterations`).
- Lire le fichier d'entrée, puis créer la grille, la règle et le jeu.
- Écrire chaque génération dans le fichier `sorties/nom_generations.txt`.
- Afficher la grille dans le terminal et écrire un fichier `iteration_N.txt` (mode console).
- Afficher la grille dans la fenêtre puis attendre le délai (mode graphique).
- Écrire la raison de l'arrêt dans le fichier.

**Les décisions (losanges avec une question)**

Une décision permet de choisir un chemin en fonction d'une condition. Les conditions sont écrites entre crochets
sur les flèches qui sortent du losange.

Dans notre diagramme :

- `lancé avec des arguments ?` : sans argument, le programme lance les tests puis affiche le menu dans le terminal.
  Avec des arguments, il lit directement les options données par l'utilisateur.
- `fichier valide ?` : si le fichier n'existe pas ou est mal écrit, un message d'erreur est affiché et le programme s'arrête.
- `Quel mode ?` : le programme affiche la grille dans le terminal en mode console, ou dans une fenêtre en mode graphique.
- `grille stable ou nombre max d'itérations atteint ?` : si ce n'est pas le cas, une nouvelle itération est calculée.

**Les fusions (petits losanges vides)**

Une fusion permet de regrouper plusieurs chemins en un seul.
Par exemple, que l'utilisateur passe par le menu ou par les arguments, les deux chemins se rejoignent
avant la lecture du fichier d'entrée.

**La boucle**

La flèche `[non]` qui remonte vers le haut représente la boucle des itérations : tant que la grille évolue
et que le nombre maximal d'itérations n'est pas atteint, le programme calcule une nouvelle grille.

**Les nœuds finaux (rond noir entouré)**

Ils indiquent la fin du programme. Notre programme peut se terminer de deux façons : lorsque le fichier est invalide,
ou lorsque la simulation est terminée.

### 6.3. Diagramme de séquence

Le diagramme de séquence représente les échanges entre les objets de notre programme au cours du temps.
Il se lit de haut en bas et montre dans quel ordre les méthodes sont appelées lors d'une simulation.

Les méthodes utilisées dans ce diagramme sont celles de notre code.

<img width="2913" height="2283" alt="Diagramme_sequence_Jeu_de_la_vie" src="https://github.com/user-attachments/assets/dd7dd746-6526-487c-b0d5-2b2439bf34a8" />

#### Explication des éléments utilisés

**Les lignes de vie (rectangles et traits en pointillés)**

Chaque ligne de vie représente un objet du programme : `main`, `AnalyseurArguments`, `GestionFichier`,
`EcrivainGenerations`, `ModeExecution`, `Jeu`, `Grille`, `RegleConway` et `Cellule`.
L'utilisateur est représenté par un acteur.

**Les messages (flèches pleines)**

Un message correspond à l'appel d'une méthode d'un objet par un autre objet.
Par exemple, `Jeu` appelle la méthode `compterVoisinsVivants(l, c)` de `Grille` pour connaître le nombre de voisines vivantes d'une cellule.

**Les retours (flèches en pointillés)**

Un retour correspond à la valeur renvoyée par une méthode.
Par exemple, `AnalyseurArguments` renvoie à `main` la configuration choisie dans le menu,
et `RegleConway` renvoie le nouvel état de la cellule à `Jeu`.

**La création d'un objet (flèche en pointillés «create»)**

Le mot «create» indique qu'un objet est créé, c'est-à-dire que son constructeur est appelé.
Par exemple, `main` crée l'objet `jeu` avec la grille lue dans le fichier, la règle de Conway et le nombre maximal d'itérations.
Il crée aussi l'objet `ecrivain`, qui ouvre le fichier où seront écrites toutes les générations.

**Les barres d'activation (petits rectangles verticaux)**

Elles indiquent la période pendant laquelle un objet est en train d'exécuter une méthode.

**Les fragments combinés (cadres)**

- `loop [tant que jeu.estTermine() = faux]` : les itérations sont répétées tant que la simulation n'est pas terminée.
- `loop [pour chaque cellule]` : pour chaque cellule, le jeu compte ses voisines vivantes, demande son prochain état
  à la règle, puis met à jour son état avec `setEtat()`.
- `alt` : en mode console, la grille est affichée dans le terminal puis sauvegardée dans un fichier `iteration_N.txt`.
  En mode graphique, elle est dessinée dans la fenêtre, puis le programme attend le délai choisi.

#### Déroulement d'une simulation

1. L'utilisateur lance le programme.
2. `main` appelle `menuInteractif()` : `AnalyseurArguments` affiche le menu, l'utilisateur choisit le motif,
   le mode et le nombre maximal de générations, puis la configuration est renvoyée à `main`.
3. `main` demande à `GestionFichier` de charger le fichier choisi, qui renvoie la grille initiale.
4. `main` crée le jeu et l'écrivain des générations.
5. `main` appelle la méthode `executer(jeu)` du mode choisi. Grâce au polymorphisme, `main` n'a pas besoin de savoir
   s'il s'agit du mode console ou du mode graphique.
6. Le mode écrit la génération 0, puis, à chaque tour de boucle, demande au jeu d'effectuer une itération.
7. Le jeu calcule le nouvel état de chaque cellule à l'aide de la grille et de la règle de Conway,
   puis vérifie avec `estIdentique()` si la grille a changé.
8. Le mode écrit la nouvelle génération dans le fichier, puis l'affiche dans le terminal ou dans la fenêtre.
9. Quand la simulation est terminée, le mode écrit la raison de l'arrêt avec `ecrireFin()`, et le programme se termine.


### 7. Développement du projet

### 7.1. Organisation des fichiers

Afin de faciliter la lecture et la maintenance du code, nous avons choisi de séparer les déclarations des classes de leurs méthodes.
Notre projet est organisé de la manière suivante :

#### Dossier `include/` — Déclaration des classes

- `EtatCellule.hpp`
- `EtatVivante.hpp`
- `EtatMorte.hpp`
- `Cellule.hpp`
- `Grille.hpp`
- `RegleEvolution.hpp`
- `RegleConway.hpp`
- `Jeu.hpp`
- `GestionFichier.hpp`
- `ModeExecution.hpp`
- `ModeConsole.hpp`
- `ModeGraphique.hpp`
- `Terminal.hpp`
- `TestsUnitaires.hpp`

#### Dossier `src/` — Implémentation des classes

- `EtatVivante.cpp`
- `EtatMorte.cpp`
- `Cellule.cpp`
- `Grille.cpp`
- `RegleConway.cpp`
- `Jeu.cpp`
- `GestionFichier.cpp`
- `ModeConsole.cpp`
- `ModeGraphique.cpp`
- `Terminal.cpp`
- `TestsUnitaires.cpp`

#### Autres dossiers

- `motifs/`
- `modeles/`
- `docs/`

#### Fichiers à la racine du projet

- `main.cpp`
- `Makefile`
- `.gitignore`
- `README.md`

### Les fichiers et leur Rôle :

include	 : Contient les fichiers d'en-tête (.hpp) dans lesquels sont déclarés les classes, leurs attributs et leurs méthodes.

src : Contient les fichiers (.cpp) dans lesquels sont implémentées les méthodes des classes.

motifs :	Contient les fichiers texte représentant les différents motifs du jeu.

modeles : Contient des modèles de grilles vides.

docs : Dossier destiné à la documentation du projet.

main.cpp : Contient le main de notre code.

Makefile : Permet d'automatiser la compilation du programme.

README.md : Contient notre livrable, la documentation technique et le guide d'utilisation.

### 7.2. Gestion des états des cellules

Les fichiers concernés sont :

•	EtatCellule.hpp
•	EtatVivante.hpp et EtatVivante.cpp
•	EtatMorte.hpp et EtatMorte.cpp

Pour représenter les différents états d'une cellule, nous avons utilisé l'héritage et le polymorphisme.
La classe EtatCellule est une classe abstraite qui contient une méthode virtuelle pure :
virtual bool estVivante() = 0;
Les classes EtatVivante et EtatMorte héritent de cette classe et redéfinissent la méthode estVivante().
•	EtatVivante retourne true.
•	EtatMorte retourne false.
Cette organisation permet de manipuler les différents états à travers un même type de pointeur.

### 7.3. Gestion des cellules et de la grille

### Classe Cellule

Fichiers concernés : Cellule.hpp et Cellule.cpp.

La classe Cellule permet de représenter une cellule du jeu. Elle possède un attribut privé de type EtatCellule* qui représente son état actuel.
Lors de sa création, une cellule est morte par défaut.
Les méthodes getEtat() et setEtat() permettent respectivement de récupérer et de modifier son état.

### Classe Grille

Fichiers concernés : Grille.hpp et Grille.cpp.

La classe Grille permet de stocker l'ensemble des cellules du jeu. Elle possède trois attributs principaux :
•	Le nombre de lignes.
•	Le nombre de colonnes.
•	Un tableau dynamique à deux dimensions contenant les cellules.

Nous avons utilisé les vectors de la STL pour représenter ce tableau :
std::vector<std::vector<Cellule>> cellules;

Les principales méthodes de cette classe sont :

getCellule() : Accéder à une cellule à partir de ses coordonnées.
compterVoisinsVivants() : Compter les cellules vivantes autour d'une cellule.
estIdentique() : Comparer deux grilles afin de détecter une stabilisation.
getNbLignes() : Récupérer le nombre de lignes.
getNbColonnes() : Récupérer le nombre de colonnes.
Lors du comptage des voisins, nous vérifions que les coordonnées restent dans les limites de la grille et que la cellule étudiée n'est pas comptée parmi ses propres voisines.

### 7.4. Règles d'évolution

Fichiers concernés :

•	RegleEvolution.hpp
•	RegleConway.hpp et RegleConway.cpp

Nous avons choisi de séparer les règles d'évolution de la classe Jeu.
La classe abstraite RegleEvolution définit la méthode calculerProchainEtat(), qui reçoit l'état actuel d'une cellule et son nombre de voisines vivantes.
La classe RegleConway hérite de cette classe et implémente les règles du jeu de la vie présentées en haut.
Cette séparation permet d'ajouter de nouvelles règles sans modifier le fonctionnement de la classe Jeu.

### 7.5. Gestion des itérations

Fichiers concernés : Jeu.hpp et Jeu.cpp.

La classe Jeu permet de gérer le déroulement de la simulation. Elle possède une grille, une règle d'évolution, un compteur d'itérations, un nombre maximal d'itérations.

La méthode effectuerIteration() réalise les étapes suivantes :
1.	Créer une nouvelle grille de mêmes dimensions.
2.	Parcourir toutes les cellules de la grille actuelle.
3.	Compter les voisines vivantes de chaque cellule.
4.	Calculer le nouvel état à l'aide de la règle d'évolution.
5.	Enregistrer cet état dans la nouvelle grille.
6.	Comparer les deux grilles pour détecter une stabilisation.
7.	Remplacer l'ancienne grille par la nouvelle.
8.	Incrémenter le compteur d'itérations.

Nous utilisons deux grilles afin de ne pas modifier les états des cellules pendant le calcul. Toutes les cellules évoluent ainsi à partir de la même génération.
La méthode estTermine() permet de vérifier si la grille est stable ou si le nombre maximal d'itérations est atteint.

### 7.6. Gestion des fichiers

Fichiers concernés : GestionFichier.hpp et GestionFichier.cpp.

La classe GestionFichier permet de gérer la lecture et l'écriture des fichiers texte.
Elle possède deux méthodes statiques :

•	chargerGrille() : permet de lire un fichier, de récupérer les dimensions de la grille et d'initialiser les cellules.
•	sauvegarderGrille() : permet d'enregistrer les dimensions et les états des cellules dans un fichier texte.

Nous avons également mis en place une gestion des erreurs afin de détecter les fichiers inexistants, les dimensions invalides et les valeurs différentes de 0 ou 1.

### 7.7. Modes d'exécution

### Classe ModeExecution

Fichier concerné : ModeExecution.hpp.

Cette classe abstraite définit une méthode virtuelle pure commune aux deux modes :
virtual void executer(Jeu& jeu) = 0;
Les classes ModeConsole et ModeGraphique héritent de cette classe et implémentent chacune leur propre méthode d'exécution.

### Classe ModeConsole

Fichiers concernés : ModeConsole.hpp et ModeConsole.cpp.

Le mode console permet de lancer une simulation sans interface graphique.
À chaque itération, il demande à la classe Jeu de calculer une nouvelle grille, puis utilise GestionFichier pour enregistrer le résultat dans un fichier texte.
Le dossier de sortie est créé automatiquement. La boucle se termine lorsque les conditions d'arrêt du jeu sont atteintes.

### Classe ModeGraphique

Fichiers concernés : ModeGraphique.hpp et ModeGraphique.cpp.

Cette classe permet de visualiser l'évolution des cellules grâce à la bibliothèque SFML.
Nous avons adapté le code SFML fourni au début du projet afin de l'intégrer à notre architecture orientée objet.

Elle permet notamment de :
•	Créer une fenêtre adaptée aux dimensions de la grille.
•	Représenter les cellules vivantes par des carrés blancs.
•	Exécuter automatiquement les itérations.
•	Gérer les événements du clavier et de la fenêtre.
•	Modifier la vitesse de la simulation.

Une fois la simulation terminée, la fenêtre reste ouverte afin de permettre à l'utilisateur d'observer la dernière génération.

### 7.8. Menu interactif

Fichiers concernés : Terminal.hpp et Terminal.cpp.

Nous avons ajouté un menu interactif afin de faciliter l'utilisation du programme.
La classe Terminal permet de récupérer automatiquement les motifs disponibles dans le dossier motifs et de proposer différents choix à l'utilisateur.

Elle possède trois méthodes :

•	choisirMotif() : sélectionner un motif existant ou indiquer un autre fichier.
•	choisirMode() : sélectionner le mode console ou graphique.
•	choisirIterations() : définir le nombre maximal d'itérations.

Une vérification des saisies permet également d'éviter que l'utilisateur sélectionne une option invalide.

### 7.9. Programme principal

Le fichier main.cpp permet de réunir les différentes classes de notre application.
Il permet de récupérer les choix de l'utilisateur, de charger la grille initiale, de créer la règle de Conway et l'objet Jeu, puis de lancer le mode d'exécution sélectionné.
Il permet également de lancer les tests unitaires avec un argument spécifique.
Le programme principal ne contient pas directement les règles du jeu, celles-ci étant implémentées dans les classes correspondantes.

### 8. Utilisation de STL et de SFML

### 8.1. STL (Standard Template Library)

Nous avons utilisé plusieurs éléments de la bibliothèque standard du C++ au cours du développement :

std::vector	 : Stockage des cellules de la grille et des motifs disponibles.
std::string	 : Manipulation des noms de fichiers et des chemins.
std::sort	 : Tri des motifs proposés dans le menu.

Nous avons également utilisé d'autres fonctionnalités de la bibliothèque standard du C++ :

std::ifstream	 : Lecture des fichiers.
std::ofstream	 : Écriture des fichiers.
std::filesystem	 : Création des dossiers et récupération des fichiers disponibles.
std::runtime_error	 : Gestion des erreurs.
std::cin et std::cout	 : Interaction avec l'utilisateur dans le terminal.

### 8.2. La bibliothèque SFML

SFML (Simple and Fast Multimedia Library) est une bibliothèque permettant notamment de créer des applications graphiques en C++.
Dans notre projet, nous avons utilisé plusieurs classes de cette bibliothèque :

sf::RenderWindow	 : Création et gestion de la fenêtre graphique.
sf::RectangleShape	 : Représentation graphique des cellules vivantes.
sf::Vector2f	 : Définition des dimensions des rectangles.
sf::Event	 : Gestion des événements.
sf::Clock	 : Gestion du délai entre les itérations.
sf::Keyboard	 : Gestion des touches du clavier.
L'utilisation de SFML est limitée à la classe ModeGraphique, ce qui permet de conserver une séparation entre l'affichage et la logique du jeu comme demandé dans les contraintes.

### 9. Guide d'utilisation

### 9.1. Prérequis

Pour compiler et exécuter notre application, il est nécessaire de disposer des outils suivants :
•	Un compilateur compatible avec C++17.
•	Git.
•	Make.
•	La bibliothèque SFML (SFML 2 lors du développement du jeu).

### 9.2. Récupération du projet

Ouvrir un terminal et exécuter les commandes suivantes :
git clone https://github.com/ilianakouadriadev/Livrable-POO.git
cd Livrable-POO

### 9.3.Lancement du programme

Pour accéder au menu interactif, exécuter la commande suivante :
./main

Le programme demande ensuite à l'utilisateur de sélectionner :

1.	Le motif souhaité.
2.	Le mode d'exécution (console ou graphique).
3.	Le nombre maximal d'itérations.
Il est également possible de lancer directement le programme en indiquant le fichier et le mode d'exécution.

### Mode console :

./main motifs/clignotant.txt console
### Mode graphique :

./main motifs/planeur.txt graphique

Avec ces commandes directes, le nombre maximal d'itérations est fixé à 100 par défaut.

9.5. Les motifs disponibles

### Motif	:
Bloc : Structure stable qui ne change pas au cours des générations.
Clignotant : Structure oscillante qui alterne entre deux positions.
Planeur : Structure qui se déplace en diagonale au cours des générations.
L'utilisateur peut également créer son propre motif en respectant le format des fichiers d'entrée.

### 9.6. Format des fichiers d'entrée

Les fichiers d'entrée sont des fichiers texte (.txt).
La première ligne indique le nombre de lignes et le nombre de colonnes de la grille.
Les lignes suivantes contiennent les états des cellules :
•	0 : cellule morte.
•	1 : cellule vivante.

### 9.7. Utilisation du mode console

Le mode console crée automatiquement un dossier de sortie contenant les différentes générations du jeu.
Chaque fichier respecte le même format que le fichier d'entrée.

### 9.8. Utilisation du mode graphique

Le mode graphique ouvre une fenêtre permettant d'observer l'évolution des cellules en temps réel.
Les cellules vivantes sont représentées en blanc et les cellules mortes en noir.

### Commande :

Flèche : vers le haut	Accélérer la simulation.
Flèche : vers le bas	Ralentir la simulation.

La simulation s'arrête automatiquement lorsque la grille devient stable ou lorsque le nombre maximal d'itérations est atteint.

### 9.9. Lancement des tests unitaires

Pour lancer l'ensemble des tests unitaires, utiliser la commande suivante :
./main --tests
Le terminal affiche le résultat de chaque test ainsi que le nombre total de tests réussis et échoués.

### 10. Conclusion

Ce projet nous a permis de mettre en pratique les différentes notions de programmation orientée objet étudiées en cours.
Nous avons également appris à appliquer les principes SOLID, à utiliser STL et à intégrer une bibliothèque graphique externe comme SFML.
La séparation des responsabilités entre les classes nous a permis d'obtenir un jeu structuré.
Notre application permet de simuler le jeu de la vie à partir de différents motifs, en mode console ou en mode graphique. Les 18 tests unitaires réalisés ont permis de vérifier le bon fonctionnement des fonctionnalités.
Ce projet nous a également permis de développer nos compétences en gestion de projet, en utilisation de GitHub.
Parmi les améliorations possibles, nous pourrions ajouter de nouveaux motifs directement depuis l'interface graphique, permettre de modifier manuellement l'état des cellules ou proposer de nouvelles règles d'évolution.






