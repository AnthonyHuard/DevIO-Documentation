# DevIOIEOpenProtocol

## Introduction

L'interface **DevIOIEOpenProtocol** implémente le protocole **Open Protocol**, protocole ASCII de référence des outils et contrôleurs de vissage industriels (Atlas Copco, Desoutter, Setitec, etc.). Elle permet la communication entre le serveur Dev I/O et un contrôleur/outil Open Protocol, via une liaison réseau (Ethernet ou Wi‑Fi).

Cette interface permet :

- la lecture des résultats de vissage (serrage) ;
- la lecture des messages système et des alarmes du contrôleur/outil ;
- la mise à jour des paramètres de programme de serrage (`Pset`) ;
- l'abonnement à des événements (sélection de Pset, fin de lot, information Job, résultat de serrage, alarmes...) ;
- la lecture/écriture des identifiants de Pset et de Job, ainsi que des données outil.

> Ce module nécessite exclusivement une liaison réseau (Ethernet ou Wi‑Fi) avec le contrôleur ; il ne fonctionne pas en liaison série.

**Compatibilité et fonctions supportées :**

| Fonction | Support |
|---|:---:|
| Communication réseau (TCP/IP) | x |
| Lecture des résultats de vissage | x |
| Messages système / alarmes | x |
| Mise à jour des `Pset` (format historique) | x |
| Mise à jour des `Pset` (format JSON) | x |
| Abonnements aux événements (subscriptions) | x |
| Gestion multi-constructeurs (`Setitec`, `AtlasCopco`, `Desoutter`) | x |
| MID spécifiques Desoutter (courbes, cycles/phases...) | x |

**Prérequis :**

- Dev I/O installé sur un environnement Windows compatible.
- Contrôleur/outil compatible Open Protocol, accessible en réseau.
- Accès réseau entre le serveur Dev I/O et le contrôleur.
- Port TCP `4545` ouvert (port par défaut des contrôleurs Open Protocol).

**Cas d'usage typiques :** supervision de lignes de vissage, remontée des résultats de serrage et des alarmes, sélection/mise à jour à distance des programmes de serrage (`Pset`), suivi de production par `Job`.

### Principe de fonctionnement

À la connexion, DevIO envoie une requête `MID0001` (démarrage de communication) au contrôleur/outil. Si la requête est acceptée, le contrôleur répond par `MID0002` (avec son numéro de série) ; en cas de refus, il répond par `MID0004` (erreur). Il est alors nécessaire de vérifier les paramètres IP et de s'assurer que le contrôleur utilise bien le port `4545`.

Une fois la connexion établie, DevIO attend que le contrôleur transmette les données de serrage : à chaque vissage effectué, le contrôleur envoie le résultat correspondant. Si l'abonnement aux résultats de vissage a été fait avec accusé de réception, DevIO renvoie un `MID0005` à chaque résultat reçu.

Pour maintenir la communication active, DevIO échange un signal de vie (*Keep Alive*) avec le contrôleur au moins toutes les 15 secondes. Selon la catégorie des messages configurés, le contrôleur peut envoyer jusqu'à trois MID différents ; si la configuration Dev I/O inclut les messages système, le code, le texte et l'horodatage du message peuvent être affichés.

> **Remarque :** l'abonnement aux alarmes n'est pas disponible sur tous les types d'équipement.

---

## Configuration

### 1. Installation de l'interface d'échanges

Exécuter le programme d'installation `setup_DevIOIEOpenProtocol.exe`. Ce programme installe l'interface d'échanges ainsi que toutes ses dépendances sur le poste.

### 2. Déclaration de l'interface canal

**Étapes :**

1. Dans un projet existant ou nouveau, clic droit sur **Interfaces canaux** → **Nouvelle interface canal**.
2. Configurer l'interface canal :

| Champ | Valeur |
|---|---|
| Mnémonique | libre, nom de l'interface dans le projet |
| Exécutable | `DevIOICSocket.exe` |

3. Cliquer sur **Appliquer** pour enregistrer.
4. Clic droit sur l'interface créée → **Nouveau Canal**, puis renseigner :

| Champ | Valeur |
|---|---|
| Mnémonique | libre, nom du canal |
| Adresse | nom symbolique de l'adresse utilisée par le canal |
| Serveur OPC | à cocher |
| Trace écran | à cocher (optionnel, pour visualiser les échanges) |

5. Cliquer sur **Appliquer** pour enregistrer.

### 3. Déclaration de l'interface d'échanges (`IE_OPENPROTOCOL`)

**Étapes :**

1. Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échanges**.
2. Configurer l'interface :

| Champ | Valeur |
|---|---|
| Mnémonique | libre, nom de l'interface dans le projet |
| Exécutable | `DevIOIEOpenProtocol.exe` |
| Temps attente réponse | `500 ms` |
| Trace écran | à cocher (optionnel) |

**Arguments principaux :**

| Argument | Commentaire |
|---|---|
| `-LOG` | Enregistre les traces de l'interface dans des fichiers |
| `-REV <n>` | Numéro de révision utilisé pour établir la communication avec le contrôleur |
| `-RESV <n>` | Numéro de révision par défaut des MID, utilisé si aucune révision n'est précisée au niveau du bloc ou de la donnée |
| `-KA <n>` | Temporisation d'inactivité, en secondes (par défaut : `15`) |
| `-ALLWRITE` | Annule l'ajout automatique du paramètre `-SINGLEWRITE` lorsque le champ `Bloc Paramètre` est vide (blocs de type E/S) |

> Les arguments de l'interface d'échanges sont génériques à tous les équipements ; un paramètre redéfini au niveau d'un équipement prévaut sur celui de l'interface.

3. Cliquer sur **Appliquer** pour enregistrer.

### 4. Déclaration d'un équipement

**Étapes :**

1. Clic droit sur l'interface d'échanges **`IE_OPENPROTOCOL`** créée précédemment → **Nouvel équipement**.
2. Renseigner :

| Champ | Valeur |
|---|---|
| Mnémonique | libre, nom de l'équipement |
| Adresse | adresse de l'équipement utilisée par DevIO |

3. Sélectionner le canal à utiliser : dans le cadre **Appels sortants**, sélectionner le canal précédemment créé (ex. `CH_SOCK1`) puis cliquer sur la flèche orientée vers la droite ; le canal sélectionné apparaît alors dans le cadre central.
4. Renseigner :

| Champ | Valeur |
|---|---|
| IP ou nom | adresse IP du contrôleur Open Protocol cible |
| Port | `4545` (port par défaut des contrôleurs Open Protocol) |
| Serveur OPC | à cocher |

5. Cliquer sur **Appliquer** pour enregistrer.

**Arguments principaux :**

| Argument | Commentaire |
|---|---|
| `-AUTOCNX` | Connexion automatique de l'équipement au démarrage, maintenue jusqu'à l'arrêt du serveur OPC |
| `-OSEC <n>` | Synchronisation de la lecture des données |
| `-KA <n>` | Surcharge locale de la temporisation d'inactivité (par défaut : `15` s) |
| `-REV <n>` | Surcharge locale du numéro de révision de communication |
| `-RESV <n>` | Surcharge locale du numéro de révision par défaut des MID |
| `-MODEL <modèle>` | Modèle de l'outil : `Setitec`, `AtlasCopco`, `Desoutter` |
| `-MA` | Expose la réponse `MID0005` (commande acceptée) |
| `-INC` | (*Id Not Checked*) Accepte une connexion quelle que soit son adresse |

---

## Détails techniques

### Principe des trames MID

Open Protocol repose sur des trames ASCII appelées **MID**, réparties en 5 catégories :

- messages de requête (*Request message*) ;
- messages de réponse à une requête (*Request reply message*) ;
- abonnements à des événements (*Event subscription*) ;
- événements (*Events*) ;
- accusés de réception d'événements (*Events acknowledge*).

### Messages de requête (`Request message`)

| MID | Description |
|---|---|
| `MID0001` | Démarrage de communication |
| `MID0003` | Arrêt de communication |
| `MID0004` | Erreur de commande applicative |
| `MID0005` | Commande applicative acceptée |
| `MID0006` | Requête générique de donnée applicative |
| `MID0010` | Demande de la liste des identifiants de `Pset` |
| `MID0012` | Demande des données d'un `Pset` |
| `MID0018` | Sélection d'un `Pset` |
| `MID0019` | Réglage de la taille de lot du `Pset` |
| `MID0020` | Réinitialisation du compteur de lot du `Pset` |
| `MID0030` | Demande de la liste des identifiants de `Job` |
| `MID0032` | Demande des données d'un `Job` |
| `MID0038` | Sélection d'un `Job` |
| `MID0039` | Redémarrage d'un `Job` |
| `MID0040` | Demande des données de l'outil |
| `MID0042` / `MID0043` | Désactivation / activation de l'outil |
| `MID0044` | Demande de déconnexion de l'outil |
| `MID0045` | Réglage de la valeur d'étalonnage |
| `MID0046` | Réglage de l'outil principal |
| `MID0047` | Gestion de l'appairage d'outil |
| `MID0078` | Acquittement distant d'une alarme sur le contrôleur |
| `MID0080` / `MID0082` | Lecture / réglage de l'horloge du contrôleur |
| `MID0300` | Demande d'histogramme |

### Messages de réponse (`Request reply message`)

| MID | Description |
|---|---|
| `MID0002` | Accusé de démarrage de communication (contient le numéro de série) |
| `MID0011` | Réponse : liste des identifiants de `Pset` |
| `MID0013` | Réponse : données d'un `Pset` |
| `MID0031` | Réponse : liste des identifiants de `Job` |
| `MID0033` | Réponse : données d'un `Job` |
| `MID0041` | Réponse : données de l'outil |
| `MID0048` | Statut de changement d'appairage d'outil |
| `MID0081` | Réponse : lecture de l'horloge |

> Le nombre de `Pset` pouvant varier de 0 à 999, le contenu du `MID0011` est réparti sur un bloc de données Dev I/O par `Pset`. De même, pour un `Job`, chaque `Pset` associé (`MID0033`) est détaillé dans une section dédiée, adressée `[MID0033-1]` à `[MID0033-50]`.

### Abonnements aux événements (`Event subscription`)

Pour chaque type d'événement, un MID d'abonnement et un MID de désabonnement sont disponibles. Dev I/O permet toutefois d'utiliser uniquement le MID d'abonnement pour réaliser les deux actions (valeur `1` = abonnement, `0` = désabonnement).

| Événement | Abonnement | Désabonnement |
|---|:---:|:---:|
| Sélection de `Pset` | `MID0014` | `MID0017` |
| Fin de lot (*Lock at batch done*) | `MID0021` | `MID0024` |
| Information `Job` | `MID0034` | `MID0037` |
| Dernier résultat de vissage | `MID0060` | `MID0063` |
| Alarmes | `MID0070` | `MID0073` |

Autres MID génériques : `MID0008` (abonnement générique), `MID0009` (désabonnement générique).

### Événements (`Events`) et accusés de réception

| MID | Description |
|---|---|
| `MID0015` | `Pset` sélectionné |
| `MID0022` | Statut de fin de lot |
| `MID0035` | Information `Job` |
| `MID0061` | Résultat de dernier vissage |
| `MID0071` | Alarme |
| `MID0076` | Statut d'alarme déjà active à l'abonnement |
| `MID0016`, `MID0023`, `MID0036`, `MID0072`, `MID0074`, `MID0075`, `MID0077` | Accusés de réception associés — envoyés automatiquement par Dev I/O, sans configuration manuelle nécessaire |

### MID réservés Desoutter

Certains contrôleurs Desoutter (systèmes CVIxII / CVI3) exposent des MID spécifiques : abonnement/désabonnement aux résultats cycle/phase (`MID7402`/`MID7403`), courbe de dernier vissage (`MID7408`/`MID7409`), lecture/écriture des paramètres cycle/`Pset` (`MID7412`–`MID7414`), sélection de `Pset` dans une fenêtre temporelle (`MID7418`/`MID7419`, CVI3 uniquement), et suivi des changements d'informations (`MID7420`–`MID7427`).

### Configuration des MID dans Dev I/O

**Messages de requête :**

1. Dans l'équipement, créer un nouveau bloc (clic droit sur **Blocs** → **Nouveau bloc**) :

| Champ | Valeur |
|---|---|
| Mnémonique | libre, ex. `REQUEST_MESSAGES` |
| Adresse | `ADD_COMMAND_MIDS` |
| Paramètres | `-SINGLEWRITE` (voir note ci-dessous) |
| Serveur OPC | à cocher |

> `-SINGLEWRITE` permet d'écrire les commandes du bloc une par une, sans réémettre les commandes déjà transmises. En son absence, toutes les commandes du bloc sont réémises à chaque écriture.

2. Dans le bloc, créer une donnée numérique par MID à utiliser :

| Champ | Valeur |
|---|---|
| Mnémonique | libre, ex. `Select_PSET` |
| Adresse | code du MID, ex. `MID0018` |
| Paramètres | numéro de révision du MID, si applicable |
| Format | `UShort` |
| Serveur OPC | à cocher |

Les MID de requête suivants génèrent une réponse, qui doit être configurée dans un bloc de données dédié :

| Requête | Réponse |
|---|---|
| `MID0010` (liste `Pset`) | `MID0011` |
| `MID0012` (données `Pset`) | `MID0013` |
| `MID0030` (liste `Job`) | `MID0031` |
| `MID0032` (données `Job`) | `MID0033` |
| `MID0040` (données outil) | `MID0041` |
| `MID0080` (lecture horloge) | `MID0081` |

**Abonnements aux événements :** même principe — créer une donnée numérique au format `UShort`, adressée avec le code du MID d'abonnement (ex. `MID0014`), en indiquant si besoin le numéro de révision du rapport attendu. Écrire la valeur `1` déclenche l'abonnement, `0` le désabonnement.

---

## Mise à jour des programmes de serrage (`Pset`)

### Révision 1 — format historique (*legacy*)

> Ce format n'est plus supporté sur les équipements les plus récents.

Le mécanisme de mise à jour dynamique des `Pset` nécessite qu'un `Pset` d'identifiant `#1` et un `Job` d'identifiant `#1` lui étant associé soient préalablement enregistrés dans le contrôleur.

**Configuration dans Dev I/O :**

1. Dans l'équipement, clic droit sur **Données** → **Nouvelle donnée**, puis choisir le type adapté (Booléenne, Numérique, Chaîne, Tableau, Horodatage, Fichier).
2. Renseigner :

| Champ | Valeur |
|---|---|
| Mnémonique | libre — préfixer par `Ps_` ou `Pset_` pour faciliter le suivi |
| Bloc | à cocher si le paramètre doit être regroupé avec d'autres pour une écriture groupée |
| Adresse | code `PID` du paramètre (sans le zéro non significatif en tête) |
| Paramètres | code d'unité Open Protocol de la valeur |
| Format | `USHORT` dans la majorité des cas (y compris pour les booléens), `FLOAT` pour les valeurs décimales, `STRING` pour le reste |

> Tous les paramètres accessibles en écriture peuvent être configurés dans Dev I/O ; pour un paramètre en lecture seule, le contrôleur renvoie un accusé positif de réception sans effectuer l'écriture.

Les paramètres peuvent être regroupés en blocs (par exemple un bloc pour les valeurs de couple, un autre pour les valeurs d'angle) ou déclarés individuellement, sans bloc associé. Lorsqu'ils sont regroupés, l'écriture effective vers l'équipement s'effectue en positionnant le statut du bloc à `1`.

### Révision 2 — format JSON

Les `Pset` sont désormais décrits au format JSON, généré par le logiciel de configuration du fabricant. Il est possible de les lire ou de les écrire intégralement (programme complet), ou de modifier certains paramètres à la volée par lecture, modification puis réécriture.

**Configuration dans Dev I/O :**

- Les `Pset` sont configurés dans un bloc d'adresse `MID2500`. Deux approches sont possibles :
  - le bloc est dédié à un numéro de `Pset` donné, inclus dans l'adresse (ex. `MID2500/2`) ;
  - le numéro de `Pset` est défini au moment de l'exécution, via une donnée analogique d'adresse `PSET#` (format `USHORT`), à renseigner avant toute lecture ou écriture.
- Pour manipuler un `Pset` comme un programme complet, une donnée de type chaîne, membre du bloc `MID2500`, doit être créée avec l'adresse `content`.
- Le paramètre de bloc `-GRP9` permet à l'application cliente de déclencher la lecture du bloc via un `_IOCTRL 39` (le numéro de `Pset` devant être positionné au préalable, l'adresse du bloc ne le contenant pas).
- Pour écrire un programme complet, l'application cliente renseigne le contenu JSON dans la donnée `content`, puis écrit une valeur dans la donnée `_State` du bloc.
- Pour manipuler un `Pset` comme un ensemble de paramètres individuels, chaque paramètre est ajouté au bloc avec, pour adresse, le chemin **JSON Path** (syntaxe définie par Stephan Goessner) pointant vers l'élément du contenu JSON à modifier (ex. `$.steps[1].stepLoosenToAngle...`). Le bloc associé à un `Pset` donné (via `-GRPn`) peut alors être lu via `_IOCTRL n0` et écrit via la donnée `_State` du bloc `PSETn`.

> Un paramètre dont le type d'entrée/sortie est réglé sur `Input` n'est jamais modifié lors d'une écriture.

---

## Données unitaires — exemples de références

Les données de résultat de vissage, de programme (`Pset`) et de `Job` sont accessibles par leur code `PID`, avec leur type et longueur. Quelques exemples représentatifs :

| PID | Nom | Description |
|---|---|---|
| `00001` | Tightening Status | Statut global du vissage (`0` = NOK, `1` = OK) |
| `00030` | Tightening Identifier | Identifiant de vissage (10 caractères) |
| `01002` | Control Tightening program Strategy | Stratégie globale du programme de vissage |
| `01004` | Number of steps | Nombre d'étapes du programme |
| `02010` | Angle, target | Angle cible du vissage |
| `02011` | Angle, measured value | Angle mesuré du vissage |

> La liste complète des `PID` (statuts, identifiants, paramètres de programme, valeurs de couple/angle, données constructeur...) ainsi que la table des codes d'unité (`Table 5`) et des stratégies de vissage (`Table 2`) figurent dans la documentation technique complète DevIO OpenProtocol (support Technilog).

---

## FAQ et dépannage

### Problèmes courants

**Q : Le contrôleur refuse la connexion (accusé négatif)**

- Vérifier les paramètres IP de l'équipement dans Dev I/O.
- S'assurer que le contrôleur utilise bien le port `4545`.
- Contrôler que la révision demandée (`-REV`) est supportée par le contrôleur.

**Q : Aucune donnée de vissage reçue**

- Vérifier que l'abonnement au résultat de vissage (`MID0060`) est bien actif.
- Contrôler la configuration du bloc de réponse associé.
- Vérifier le signal de vie (`Keep Alive`, `-KA`) et la stabilité du lien réseau.

**Q : Écriture de paramètre `Pset` sans effet**

- Vérifier que le paramètre n'est pas en lecture seule sur le contrôleur.
- Pour le format JSON, vérifier la syntaxe du `JSON Path` utilisé.
- Vérifier que l'écriture du statut du bloc (`_State`) a bien été déclenchée après la mise à jour du contenu.

### Diagnostic

- Consulter les logs Dev I/O (`-LOG`) pour les erreurs de communication.
- Activer la trace écran de l'interface et du canal pour visualiser les échanges MID en temps réel.
- Analyser les trames avec un outil tiers compatible Open Protocol si nécessaire.

---

## Annexes et références utiles

- Documentation technique DevIO OpenProtocol (support Technilog)
- Spécification JSON Path — Stephan Goessner : [https://goessner.net/articles/JsonPath/](https://goessner.net/articles/JsonPath/)
- Support technique Technilog pour configuration avancée