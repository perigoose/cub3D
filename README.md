*Structure du projet cote Parsing*

## Table des Correspondances d'Erreurs (`errors.c`)

Toutes les anomalies sont centralisées et affichées sur la sortie d'erreur
standard (`stderr` / fd 2) via `parsing_error_hub(int idx)` :

| Index (`idx`) | Message d'erreur associé
| Cause du déclenchement

| **1** | `Usage: ./cub3D <path_to_map.cub>`
| Mauvais nombre d'arguments (`ac != 2`)

| **2** | `File : invalid file name.`
| Pointeur de chaîne `NULL`

| **3** | `File : not an existing file, or invalid access rights`
| Fichier introuvable ou `chmod 000` (`open` a échoué)

| **4** | `File : empty file.`
| Le fichier est vide ou est un répertoire (`read <= 0`)

| **5** | `File : invalid file. filename must be <*.cub>.`
| L'extension n'est pas strictement `.cub`

# Cub3D - Phase 1 : Validation de l'argument et du fichier d'entrée

## Architecture des Vérifications

### 1. Contrôle du nombre d'arguments (`main.c`)

- **Objectif** : S'assurer que le programme reçoit exactement
un paramètre (le chemin de la carte).
- **Logique** : Vérification de `ac == 2`. Si `ac != 2`, appel immédiat
de `parsing_error_hub(1)` (Usage) et arrêt du programme.

### 2. Validation du nom et de l'extension (`check_filename.c`)

- **Fonction principale** : `check_filename(char *s)`
- **Processus** :
  1. **Isolation du nom** : `get_filename_raw` (static function)
  parcourt la chaîne et isole tout ce qui se trouve après
  le dernier caractère `/`
  (gestion des chemins relatifs/absolus).
  2. **Mesure de taille** : Calcul de la longueur via `ft_strlen`. Le nom isolé
  doit faire au moins 5 caractères (ex: `a.cub`).
  3. **Vérification de l'extension** : Contrôle strict des 4 derniers caractères.
   Ils doivent correspondre exactement à `.cub`.
- **Gestion d'erreur** : En cas d'échec (nom invalide ou mauvaise extension),
appel de `parsing_error_hub(5)`.

### 3. Accessibilité et intégrité du fichier (`check_file_validity.c`)

- **Fonction** : `check_file_validity(char *filename)`
- **Processus** :
  1. **Tentative d'ouverture** : Appel à `open(filename, O_RDONLY)`.
     - Permet de valider instantanément l'existence du fichier ainsi que les
	 droits d'accès système (`chmod 000` renverra une erreur).
     - Si `fd < 0`, appel de `parsing_error_hub(3)`.
  2. **Détection de fichier vide ou dossier** : Appel à `read(fd, temp, 1)`
  pour tenter de lire le tout premier caractère.
     - Si `read` renvoie `0`, le fichier est vide.
     - Si `read` renvoie `-1`, il s'agit d'un dossier (un dossier possédant
	 l'extension `.cub` échouera au `read`).
     - Si `red <= 0`, fermeture du descripteur avec `close(fd)` et
	 appel de `parsing_error_hub(4)`.
  3. **Fermeture sécurisée** : Si le caractère est lu avec succès, le fichier
   est valide pour l'étape suivante, le descripteur est libéré proprement
   via `close(fd)`.
