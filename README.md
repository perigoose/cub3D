# cub3D

# --------------------------------------------------- #

# PARSING :

## Résumé de la hiérarchie des fonctions

- `main` : point d'entrée du programme. Initialise la structure `t_cub`, met les couleurs par défaut à `-1`, lance le parsing et vérifie les données. C'est aussi le dernier relais avant la sortie en cas d'erreur.
- `init_cub` / `free_cub` : allouent et libèrent les ressources de `t_cub`, initialisent les pointeurs à NULL et les compteurs à 0.
- `parse_args` : vérifie le nombre d'arguments et le nom du fichier `.cub`, puis ouvre le fichier source.
- `parse_file` : lit le fichier ligne par ligne et répartit chaque ligne entre les différents parsers.
- `parse_texture` : identifie les préfixes `NO`, `SO`, `WE`, `EA`, contrôle le chemin de la texture, stocke la chaîne dans `t_cub` et valide l'existence du fichier.
- `parse_color` : gère `F` et `C`, extrait les trois composantes RGB, vérifie la plage 0-255 et compose la couleur en entier.
- `parse_map` : accumule les lignes de la carte après les identifiants, détecte les lignes vides, puis normalise la carte pour faciliter les vérifications.
- `check_map` : s'assure que la carte est fermée par des murs, qu'il n'y a qu'un seul point de départ, et qu'aucun caractère invalide n'est présent.
- `check_elements` : vérifie que toutes les informations obligatoires sont bien définies : 4 textures, 2 couleurs, carte non vide.
- Fonctions utilitaires : `ft_bzero`, `ft_memset`, `ft_split`, `ft_strdup`, `ft_strlen`, `ft_atoi`, `ft_isdigit`, et autres helpers gèrent l'initialisation des structures, la duplication de chaînes, la gestion des tableaux et l'analyse de chaînes.
- Fonctions d'erreur : `error_exit`, `print_error`, et les helpers associés formalisent la sortie en cas d'erreur, libèrent la mémoire et affichent un message explicite.

## Déroulement du parsing et de la validation

1. Chargement initial : `main` initialise `t_cub`, définit les couleurs à `-1`, et appelle `parse_args`.
2. Lecture du fichier : `parse_file` lit chaque ligne. S'il s'agit d'une ligne de configuration, elle est envoyée à `parse_texture` ou `parse_color`.
3. Analyse des textures : chaque préfixe `NO`, `SO`, `WE`, `EA` est vérifié. Si un fichier est manquant, si le paramètre est absent, ou si la ligne est mal formée, une erreur précise est déclenchée.
4. Analyse des couleurs : les lignes `F` et `C` sont séparées par des virgules, chaque composante est vérifiée. Les valeurs hors plage, les composants manquants ou les formats incorrects produisent un message d'erreur spécifique.
5. Lecture de la carte : dès que le parser détecte le début de la carte, toutes les lignes suivantes sont considérées comme carte. Les lignes vides interrompent la lecture et déclenchent une vérification de cohérence.
6. Normalisation : la carte est convertie en tableau rectangulaire avec des espaces pour les cellules hors carte, afin de simplifier les vérifications de fermeture.
7. Vérification de la carte : `check_map` parcourt la carte et vérifie que chaque case non vide est entourée de murs ou d'autres cases valides. Si une fuite est détectée, une erreur spécifique est levée.
8. Vérification finale : `check_elements` confirme que toutes les données obligatoires sont présentes et que la carte est valide.

## Fonctionnement des messages d'erreur

- Chaque erreur est accompagnée d'un message explicite : texture manquante, chemin invalide, couleur mal formatée, carte non fermée, caractère inconnu, ou position de départ incorrecte.
- Les messages incluent souvent le préfixe invalide (`NO`, `SO`, `WE`, `EA`, `F`, `C`) ou précisent la ligne de carte concernée.
- Les erreurs de parsing interrompent immédiatement la lecture du fichier et quittent proprement en libérant la mémoire allouée.
- Les erreurs de validation sont signalées après la lecture complète de la carte, afin de garantir que tous les éléments sont présents avant de valider la cohérence.
- Ce système permet aux développeurs de localiser rapidement l'origine d'un problème dans le fichier de configuration et aux évaluateurs de vérifier les conditions d'erreur attendues.
