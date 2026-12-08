---
module: Activer la licence
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; libellés et comportements vérifiés sur DevI/O 17.5
    version: '17.5'
---

# Activer la licence

La licence DevI/O est liée au poste. Elle s'active en saisissant une **clé logicielle** fournie par Technilog, calculée à partir du **numéro de licence** du poste.

## Ouvrir l'outil d'activation

L'outil d'activation s'ouvre de deux façons :

-   pendant l'installation, si la tâche **Activer la licence** est cochée (voir [Installation](Installation.md)) ;
-   depuis le menu Démarrer : groupe `DevIO`, **Activer la licence**.

La licence est enregistrée pour l'ensemble de l'ordinateur : utilisez un compte administrateur et acceptez l'élévation de droits demandée par Windows.

## Fenêtre d'activation

La fenêtre s'intitule « Installation d'une clef / New Key's installation ». Ses libellés sont en français et en anglais.

| Champ | Contenu |
|---|---|
| Sélectionner le produit / Choose the product | Produit dont on gère la licence : choisir **DEVIO**. |
| Licence installée / Installed license | Numéro de licence du poste. C'est ce numéro qu'il faut transmettre à Technilog. |
| Clef installée / Installed Key | Clé actuellement enregistrée. `DEMO` si aucune clé n'a été saisie. |
| Etat / Status | État de la licence (voir ci-dessous). |
| Saisir la nouvelle clef logicielle / Enter the new key | Zone de saisie de la clé reçue. |

| Bouton | Effet |
|---|---|
| Valider/Apply | Enregistre la clé saisie et affiche le nouvel état. |
| Quitter/Close | Ferme l'outil. |

## Activer la licence

### Étape 1 : relever le numéro de licence

Dans **Sélectionner le produit / Choose the product**, choisissez **DEVIO**. Le numéro de licence du poste s'affiche dans **Licence installée / Installed license**.

### Étape 2 : demander la clé à Technilog

Faites la demande sur le [portail de support Technilog](https://technilog.atlassian.net/servicedesk/customer/portal/5/group/6/create/22), en indiquant :

-   le produit : DEVIO ;
-   le numéro de licence, copié depuis le champ **Licence installée / Installed license** ;
-   la société et le site ;
-   un contact (nom, téléphone) ;
-   le contexte : nouvelle installation, migration ou remplacement de poste.

### Étape 3 : saisir la clé

1.  Ouvrez l'outil d'activation et choisissez **DEVIO**.
2.  Collez la clé reçue dans **Saisir la nouvelle clef logicielle / Enter the new key**.
3.  Cliquez sur **Valider/Apply**.

### Étape 4 : vérifier l'état

Le champ **Etat / Status** doit afficher `OK`, et **Clef installée / Installed Key** la clé saisie.

## États de la licence

| État affiché | Signification | Fonctionnement du serveur DevI/O |
|---|---|---|
| `OK` | Clé valide pour ce poste. | Fonctionnement normal, en service comme sur le bureau. |
| `Démonstration de 60 minutes` | Aucune clé valide : mode démonstration. La durée affichée est celle enregistrée sur le poste (60 minutes à la première ouverture de l'outil). | Fonctionne uniquement lancé sur le bureau, et s'arrête à la fin de la durée de démonstration. Lancé en service, il s'arrête immédiatement. |
| `NOT OK` | Licence invalide. | Ne démarre pas. |

**Remarque** : en mode démonstration, le serveur lancé en service écrit dans son journal le message « DEMO mode incompatible with service mode. Stopping » puis s'arrête.

## Messages d'erreur de l'outil

| Message | Cause |
|---|---|
| Un produit doit être sélectionné / You must choose a product | **Valider/Apply** a été cliqué sans produit choisi. |
| Une clef logicielle doit être saisie / You must enter a key | **Valider/Apply** a été cliqué avec une zone de saisie vide. |

## Activer la licence en ligne de commande

L'outil `licenseutil.exe`, installé dans le dossier `Bin` de DevI/O, permet de consulter et d'enregistrer la licence sans interface graphique, par exemple sur un serveur administré à distance. Lancez-le depuis une invite de commandes ouverte en administrateur.

| Commande | Effet |
|---|---|
| `licenseutil get` | Affiche le numéro de licence, la clé installée et l'état. |
| `licenseutil set <clé>` | Enregistre la clé, puis affiche le numéro de licence, la clé et l'état. |

## Conseils

-   Conservez le message contenant la clé reçue.
-   Une clé n'est valable que pour le poste dont le numéro de licence a été transmis. Un changement de poste ou de matériel peut nécessiter une nouvelle demande [à confirmer].
-   Ne diffusez pas publiquement le numéro de licence ni la clé.

## Étape suivante

[Créer votre projet](../Commencer/Creation%20de%20votre%20projet.md)
