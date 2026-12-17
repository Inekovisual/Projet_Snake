# Projet Snake (C++)

## Organisation du code et choix d'implémentation

Le projet est découpé par responsabilités pour éviter d'avoir toute la logique dans un seul fichier :
- `Grill` gère la taille du plateau (`width` et `height`) et la détection des murs (`isWall`).
- `Snake` gère la tête du serpent, son corps, sa longueur, le score, le déplacement et les tests de collision avec son propre corps (`isBody`).
- `Food` gère l'apparition de la nourriture sur des cases libres et la prise de points / croissance du serpent.
- `Enemy` gère l'apparition de l'ennemi et son déplacement (`move`).
- La boucle principale (`while (running)`) coordonne le déplacement, la détection de collision et le rendu de la grille.

## Fonctionnalités supplémentaires

- Un ennemi qui apparaît en jeu et cherche à rejoindre la tête du serpent.
- Un choix aléatoire de l'axe (`x` ou `y`) à chaque tour de déplacement de l'ennemi : au lieu de se rapprocher toujours sur le même axe, il tire un axe au hasard à chaque pas, ce qui laisse plus de liberté au joueur pour s'échapper.
- Un compteur d'attente (`waitCounter`) dans le déplacement de l'ennemi afin qu'il avance moins vite que le serpent et que le jeu reste jouable.

## Bilan : problèmes rencontrés et solutions

- Difficultés sur la croissance du serpent après avoir mangé plusieurs nourritures (tête qui semble sauter puis Game Over) : la solution a consisté à bien vérifier la gestion de la longueur et des indices du corps lors de l'avancement et des collisions.
- Ennemi trop collant ou bloquant quand il était aligné avec le serpent : tester toujours le même axe en priorité rendait la fuite difficile. Tirer l'axe (`x` ou `y`) aléatoirement à chaque tour et ralentir l'ennemi avec `waitCounter` a permis d'équilibrer la partie.
- Décalages ou inversions d'axes (`x` / `y` et `i` / `j`) et adaptation aux dimensions de la grille : les coordonnées horizontales et verticales de la grille et l'affichage devaient rester cohérents pour éviter des murs ou positions mal placés lorsque la taille du plateau varie. La solution a consisté à bien aligner les axes et à s'appuyer sur les dimensions et méthodes de `Grill` (`isWall`).
- Double affichage au moment de la mort / gestion de l'état de fin de partie : la détection de collision et l'affichage de fin de partie pouvaient se déclencher plusieurs fois ou dans un ordre peu clair. Centraliser la vérification dans `colision()` et contrôler proprement l'état de la boucle a permis d'avoir une fin de partie nette.
- Ennemi qui traverse les murs ou va dans toutes les directions : il fallait empêcher l'ennemi de sortir ou de traverser les murs et éviter un déplacement totalement aléatoire qui le faisait partir n'importe où plutôt que de poursuivre le serpent.
- Apparition de l'ennemi sur une case déjà occupée : faire apparaître l'ennemi sans précaution risquait de le placer sur un mur ou sur le corps du serpent. Vérifier les cases libres et la position du serpent avant de valider l'apparition a permis de régler ce problème.
- Séparation des responsabilités entre fichiers `.hpp` / `.cpp` : modifier les paramètres d'une méthode (comme passer `Grill` et `Snake` à `Enemy::move`) demandait de garder les déclarations et les appels cohérents entre les classes et `main.cpp`.
