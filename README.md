# Projet Documentation DevIO

## Prérequis

### Python :

1. Téléchargez l'installateur pour Windows.
2. Exécutez le fichier téléchargé et suivez les instructions de l'assistant d'installation.
3. Assurez-vous de cocher l'option "Add Python to PATH" pendant l'installation.
4. Vérifier l'installation depuis un terminal `python --version`

```sh
python --version
```

### MkDocs :

1. Installation
```sh
pip install pymdown-extensions mkdocs mkdocs mkdocs-material 
```
2. Cette commande démarre le serveur de développement intégré.
Accédez à http://127.0.0.1:8000/ pour voir la page d'accueil par défaut.
```sh
pip mkdocs serve
```
3. Cette commande génère le site statique dans le dossier site.

```sh
pip mkdocs build
```

## Git

- `git init` : Initialise un nouveau dépôt Git.

- `git clone [url]` : Clone un dépôt existant à partir d'une URL.


- `git add [fichier]` : Ajoute un fichier à l'index (staging area).


- `git commit -m "message"` : Enregistre les modifications dans le dépôt avec un message descriptif.


- `git status` : Affiche l'état des fichiers dans le répertoire de travail.


- `git push` : Envoie les modifications locales vers un dépôt distant.


- `git pull` : Récupère les modifications d'un dépôt distant et les fusionne avec le dépôt local.

- `git branch` : Liste, crée ou supprime des branches.
- `git checkout [branche]` : Change de branche ou restaure des fichiers.
- `git merge [branche]` : Fusionne une branche dans la branche courante.

---
