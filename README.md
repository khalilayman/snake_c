# Snake SDL2

## Présentation du projet

Un jeu de Snake développé en C avec rendu SDL2.

La grille est un tore (les bords sont connectés), le serpent grandit en mangeant et accélère au fil du score.

## Prérequis

- Un compilateur C `gcc`
- `make`
- SDL2 (développement)

## Installation des dépendances

Installation selon la distribution Linux :

```sh
# Arch / Manjaro
sudo pacman -S sdl2

# Debian / Ubuntu
sudo apt install libsdl2-dev

# Fedora
sudo dnf install SDL2-devel
```

## Compilation

Pour compiler le projet :

```sh
make
```

Autres commandes disponibles :

```sh
make clean    # Supprime build/ et bin/
make re       # Nettoyage + recompilation complète
```
## Exécuter les tests :

```sh
make test_snake
make test_game
make test_food

ou

make tests
```

## Exécution

Lancer le jeu avec :

```sh
make run
```

Ou directement :

```sh
./bin/snake
```

## Contrôles

| Touche | Action |
|---|---|
| ↑ | Déplacer le serpent vers le haut |
| ↓ | Déplacer le serpent vers le bas |
| ← | Déplacer le serpent vers la gauche |
| → | Déplacer le serpent vers la droite |
| Échap | Quitter le jeu |

## Structure du projet

```text
snake/
├── README.md      Présentation et usage
├── LICENSE        Licence MIT
├── Makefile       Build, run, clean, re
├── .gitignore     Exclut bin/, build/ et lib/
├── src/           Code source (.c)
│   ├── main.c     Point d'entrée
│   ├── game.c     Types, utils, init
│   ├── snake.c    Déplacement du serpent
│   ├── food.c     Nourriture et score
│   └── render.c   Affichage SDL2
├── include/       En-têtes (.h)
│   ├── game.h
│   ├── snake.h
│   ├── food.h
│   └── render.h
├
├── bin/           Exécutables compilés (hors git)
└── build/         Fichiers objets (hors git)
```

## Auteurs

- Ayman
- Gabriel

## Licence

Ce projet est distribué sous licence MIT. Voir le fichier `LICENSE` pour plus d'informations.