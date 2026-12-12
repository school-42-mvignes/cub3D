*This project has been created as part of the 42 curriculum by lyaberge and mvignes.*

# cub3D

Un moteur de rendu en fausse 3D écrit en C avec la MiniLibX, sur le principe du raycasting : on se déplace à la première personne dans un labyrinthe décrit par un fichier texte.
Projet réalisé à deux à l'École 42 Paris, avec Lyseron Abergel (`lyaberge`) : une galerie d'art avec portes, tableaux animés, minimap et affichage des touches pressées.

<p align="center">
	<img src="assets/demo.gif" alt="Parcours de la galerie avec le pavé de touches affiché" width="700">
</p>

> English version, as handed in at 42, with the detailed raycasting notes: [README.en.md](README.en.md)

## Sommaire

- [Fonctionnalités](#fonctionnalités)
- [Installation](#installation)
- [Utilisation](#utilisation)
- [Touches](#touches)
- [Démonstration](#démonstration)
- [Le fichier .cub](#le-fichier-cub)
- [Choix techniques](#choix-techniques)
- [Ajout après l'évaluation : le pavé de touches](#ajout-après-lévaluation--le-pavé-de-touches)
- [Répartition du travail](#répartition-du-travail)
- [Défauts connus](#défauts-connus)
- [Structure du projet](#structure-du-projet)
- [Ressources](#ressources)
- [Auteurs](#auteurs)

## Fonctionnalités

- Rendu en raycasting dans une fenêtre de 1400 × 800, avec une texture par face de mur (nord, sud, est, ouest), un sol et un plafond de couleur unie.
- Déplacements dans les quatre directions et rotation de la caméra, au clavier ou à la souris, avec un sprint.
- Collisions : le joueur est un carré, pas un point, il ne traverse ni les murs ni leurs coins.
- Portes qui s'ouvrent et se referment, avec une animation de carte passée devant la porte.
- Tableaux animés sur les murs de la galerie.
- Minimap complète, ou mini-carte centrée sur le joueur quand la map est trop grande pour l'écran.
- Pavé de touches à l'écran, qui montre en direct les touches enfoncées.
- Lecture et validation du fichier `.cub` : 33 fichiers invalides fournis dans `maps/bad`, tous refusés avec un message d'erreur.

## Installation

Le projet se compile sous Linux. Dépendances : `cc`, `make`, et les bibliothèques X11 de la MiniLibX.

```sh
sudo apt-get install gcc make libx11-dev libxext-dev libbsd-dev
```

La MiniLibX n'est pas versionnée dans le dépôt, il faut la cloner à l'endroit où le Makefile la cherche :

```sh
git clone https://github.com/school-42-mvignes/cub3D.git
cd cub3D
git clone https://github.com/42Paris/minilibx-linux.git libs/minilibx-linux
make
```

`make` compile la libft, la MiniLibX, puis le binaire `cub3D` avec `-Wall -Wextra -Werror`. Les autres cibles sont `clean`, `fclean` et `re`.

## Utilisation

```sh
./cub3D maps/good/complete_map.cub
```

Le programme prend un seul argument : un fichier `.cub`. Quelques maps de `maps/good` :

| Map | Ce qu'elle montre |
|---|---|
| `complete_map.cub` | la galerie complète : labyrinthe, portes, tableaux animés |
| `matrix.cub` | d'autres textures de murs |
| `big_map.cub` | une map de 97 lignes, trop haute pour la minimap complète : c'est la mini-carte centrée qui s'affiche |
| `subject_map.cub` | la map d'exemple du sujet |

En cas d'erreur (mauvais nombre d'arguments, mauvaise extension, texture introuvable, couleur hors de 0 à 255, map ouverte, zéro ou plusieurs joueurs), le programme écrit un message et sort avec le code 1.

## Touches

| Touche | Action |
|---|---|
| `W` `A` `S` `D` | avancer, aller à gauche, reculer, aller à droite |
| `←` `→` | tourner la caméra |
| `Shift` gauche (maintenu) | sprint : vitesse × 1,5 |
| `O` | ouvrir ou refermer la porte en face du joueur |
| `P` | lancer l'animation des tableaux (seulement avec les textures nord et sud de la galerie) |
| `M` | passer de la minimap complète à la mini-carte centrée, et inversement |
| `Ctrl` gauche | activer ou couper la visée à la souris (le pointeur est alors masqué et recentré) |
| `Alt` gauche | afficher ou cacher le pavé de touches |
| `Échap` ou la croix de la fenêtre | quitter |

## Démonstration

Le GIF en haut de page est une seule prise sur `complete_map.cub`, pavé de touches affiché :

1. quelques pas sans rien à l'écran, puis `Alt` affiche le pavé ;
2. `W` jusqu'à la porte, et un quart de tour dans le couloir aux tableaux ;
3. `P` : les tableaux du mur de gauche s'animent pendant qu'on avance et qu'on regarde de chaque côté ;
4. retour en marche arrière, face à la porte, `O` : la main présente la carte et la porte s'ouvre ;
5. on traverse en changeant de minimap avec `M` sans s'arrêter, puis un sprint avec `Shift` ;
6. `Alt` cache le pavé.

À chaque étape, la touche enfoncée s'assombrit sur le pavé en haut à droite.

## Le fichier .cub

```
NO ./textures/texture_gall/munch/wall_anim_0.xpm
SO ./textures/texture_gall/wall_mona/wall_mona_0.xpm
WE ./textures/texture_gall/wall_multiple_tab.xpm
EA ./textures/texture_gall/wall_multiple_tab2.xpm

C 206,205,203
F 176,145,95

1111111
1000001
1020N01
1111111
```

- `NO`, `SO`, `WE`, `EA` : une texture `.xpm` par face de mur.
- `F` et `C` : couleur du sol et du plafond, en RGB de 0 à 255.
- La map vient en dernier : `1` mur, `0` sol, `2` porte, `N` `S` `E` `W` position et orientation de départ du joueur (un seul joueur).
- La map doit être fermée : toute case où l'on peut marcher doit être entourée de cases valides, et rien ne doit suivre la map dans le fichier.

## Choix techniques

**Le raycasting par DDA.** Pour chaque colonne de l'écran, un rayon part du joueur. L'algorithme DDA le fait avancer de ligne de grille en ligne de grille, sans tester de points intermédiaires, jusqu'à toucher un mur ou une porte fermée. La distance donne la hauteur de la colonne à dessiner : `hauteur = hauteur_écran / distance`. Le champ de vision est de 60°. Ma première version du raycasting a été entièrement refaite en DDA le 21 juin.

**La correction du fisheye.** La distance brute fait paraître les murs bombés sur les côtés de l'écran. Elle est multipliée par le cosinus de l'écart entre le rayon et la direction du regard.

**Plusieurs touches à la fois.** Les événements clavier ne font que mettre des booléens à vrai ou à faux ; c'est la boucle de jeu qui lit ces booléens à chaque image. On peut donc avancer en diagonale et tourner en même temps.

**Un seul tampon d'image.** Les murs, la minimap, les mains et le pavé de touches sont tous écrits pixel par pixel dans la même image, envoyée une seule fois à la fenêtre par image affichée.

Le détail des calculs (pas du DDA, choix de la face touchée, coordonnée dans la texture) est dans la partie *Raycasting* du [README anglais](README.en.md#raycasting), que j'ai écrite pour le rendu.

## Ajout après l'évaluation : le pavé de touches

Le projet a été rendu le 11 juillet 2026. J'ai continué ensuite, seul, pour ajouter un affichage des touches : `Alt` fait apparaître en haut à droite un pavé avec les flèches, `W` `A` `S` `D`, la touche de porte, `Alt`, `P`, `Shift` et `Ctrl`. Chaque touche a deux images, relâchée et enfoncée.

- Le code est dans `src/mlx_win/gameplay/view_key_press.c`, les images dans `textures/key/xpm`.
- Tant que le pavé est affiché, chaque appui et chaque relâchement redessine l'écran, pour que l'état des touches soit toujours juste même quand le joueur ne bouge pas.
- Ce travail avait été fait sur Mac dans une branche à part ; je l'ai reporté ensuite sur la version évaluée (commit du 23 juillet 2026), puis j'ai ajouté la libération des 22 images à la sortie, qui manquait.

Vérifié avec valgrind après l'ajout : 0 octet encore alloué à la sortie, 0 erreur, aucun descripteur de fichier resté ouvert.

## Répartition du travail

Nous étions deux, avec une branche chacun et des fusions régulières par pull request. On a beaucoup repris le code l'un de l'autre, donc la répartition qui suit donne les grandes lignes, pas une frontière nette.

**Ma part :**

- l'extraction des informations du fichier `.cub` (textures, couleurs, map) et une partie des vérifications ;
- le raycasting : DDA, correction du fisheye, textures sur les murs ;
- la gestion des touches simultanées et la vitesse calée sur le temps ;
- l'intégration des portes dans le rendu ;
- la chasse aux fuites mémoire et aux descripteurs ouverts, la mise à la norme finale, les commentaires de fonctions ;
- le pavé de touches, après l'évaluation.

**La part de Lyseron :**

- la validation de la map (map fermée, joueur unique) ;
- l'ouverture de la fenêtre et les premiers affichages ;
- la minimap et la mini-carte centrée, avec les rayons dessinés dessus ;
- les collisions avec le carré du joueur ;
- les animations (mains, carte, tableaux), la visée à la souris et l'univers graphique de la galerie ;
- le rangement du projet en dossiers.

## Défauts connus

- **Le pavé affiche `E`, la porte s'ouvre avec `O`.** Les images du pavé ont été dessinées sur Mac, où la touche de porte était `E`. Sous Linux le code attend `O`, et c'est donc la case `e` qui s'assombrit quand on appuie sur `O`. Le README anglais d'origine indique lui aussi `E`. À corriger en choisissant une seule touche pour les deux systèmes et en refaisant l'image.
- **Le projet ne se compile plus sur macOS.** Le Makefile garde une branche `Darwin` qui pointe vers `libs/mlx_macos`, mais ce dossier et les codes de touches Mac ont été retirés pour le rendu. Il faudrait soit remettre les deux, soit retirer la branche du Makefile.
- **`view_key_press.c` n'est pas à la norme 42.** Le fichier a été écrit après l'évaluation : 22 lignes dépassent 80 colonnes, et les positions des touches sont des nombres écrits en dur. Un tableau de positions parcouru par une boucle remplacerait les deux longues fonctions.
- **Les positions du pavé sont en pixels fixes.** Elles sont calculées depuis le bord droit de la fenêtre avec des décalages constants : le pavé ne s'adapte pas à une autre taille de fenêtre.
- **La vitesse dépend du nombre d'images par seconde.** `update_time` devait caler le déplacement sur le temps écoulé, mais `get_time` renvoie des millisecondes et le résultat est comparé à 0,05 : le plafond s'applique presque toujours, et le joueur avance donc de 0,05 case par image. Mesuré dans mon conteneur de test : environ 100 images par seconde, soit 5 cases par seconde. La rotation est elle aussi comptée par image (0,02 radian). Il faudrait convertir le temps en secondes avant de le multiplier par la vitesse, et faire de même pour la rotation.
- **Certains messages d'erreur sortent en double**, par exemple `Error: Wrong map` deux fois pour une map ouverte : chaque niveau d'appel écrit son message. Un seul point d'écriture, au retour dans le `main`, suffirait.
- **L'animation des tableaux dépend des textures.** `P` n'a d'effet que si les textures nord et sud sont celles de la galerie ; avec d'autres textures la touche ne fait rien, sans message.

## Structure du projet

```
cub3D/
├── Makefile
├── includes/            en-têtes (structures, constantes, prototypes)
├── libs/libft/          ma libft
├── maps/good/           16 maps valides
├── maps/bad/            33 fichiers invalides pour tester le parsing
├── src/
│   ├── main.c
│   ├── parsing/checks/  validation du fichier et de la map
│   ├── parsing/init/    extraction des textures, couleurs, map, joueur
│   ├── mlx_win/raycasting/   DDA, dessin des colonnes, textures, portes
│   ├── mlx_win/gameplay/     touches, déplacements, collisions, pavé de touches
│   ├── mlx_win/mini_map/     minimap et mini-carte centrée
│   ├── mlx_win/animation/    mains, carte, tableaux
│   └── clean_exit/      libération des images et sortie
├── textures/            textures des murs, animations, touches
└── assets/              images des README
```

## Ressources

- MiniLibX : [documentation](https://harm-smits.github.io/42docs/libs/minilibx), [dessin de pixels](https://aurelienbrabant.fr/blog/pixel-drawing-with-the-minilibx)
- Raycasting : [Lode's Computer Graphics Tutorial](https://lodev.org/cgtutor/raycasting.html), [tutoriel de Permadi](https://permadi.com/1996/05/ray-casting-tutorial-table-of-contents/), [article d'Ismail Assil](https://ismailassil.medium.com/ray-casting-c-8bfae2c2fc13)
- Collisions : [tutoriel de Jonathan Whiting](https://jonathanwhiting.com/tutorial/collision/), [Zeste de Savoir](https://zestedesavoir.com/tutoriels/2835/theorie-des-collisions/collisions-en-2d/formes-simples/)

La liste complète est dans le [README anglais](README.en.md#resources).

Usage de l'IA pendant le projet : résolution de problèmes de clés SSH GitHub, explication de notions (raycasting, minimap, collisions, animations), correction de l'orthographe et de la mise en page du README.

## Auteurs

- Matthieu Vignes (`mvignes`), étudiant à l'École 42 Paris.
- Lyseron Abergel (`lyaberge`), étudiante à l'École 42 Paris.
