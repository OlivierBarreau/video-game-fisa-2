# Jeu Astéroïde

Notre jeu est le jeu astéroïde.

## Installation

### Bibliothèques et dépendances nécessaires :

- **Mac :** `make install_mac`
- **Linux :** `make install`

### Compilation et création de l'exécutable du jeu:

- `make game`

### Suppression des fichiers .o (nettoyage):

- `make clean`

### Suppression des fichiers .o et de l'exécutable (game):

- `make clean_all`

## Les tests unitaires

### Compilation :

- `make test`

### Lancement des tests :

- `make run_test`

## Utilisation

### Lancement du jeu :

- `make run`

## Règles du jeu

### Menu du jeu

Voici le menu de départ:
![Cat](images/menu.png)

Avec la souris,

- cliquer sur "Start Game" pour commencer à jouer

- cliquer sur "Resume" pour continuer à jouer
  ![Cat](images/menu_resume.png)

- cliquer sur "Restart" pour recommencer à jouer
  ![Cat](images/menu_restart.png)

- cliquer sur "Exit Game" pour quitter le jeu

### Les commandes

![Cat](images/clavier_indication.png)

### Modes de jeu

Il y a deux modes de jeu:

- Avec la camera
  ![Cat](images/fenetre_de_jeu_camera_on.png)

- Sans la caméra
  ![Cat](images/fenetre_de_jeu_camera_off.png)

## Déinstallation

### Déinstallation des bibliothèques et dépendances :

- **Mac :** `make uninstall_mac`
- **Linux :** `make uninstall`

---

_Note: Assurez-vous d'avoir les bibliothèques et les dépendances nécessaires installées avant de compiler le jeu._
