---
module: Trend iQxxx
version: '2.0'
executable: DevioIETrendIQNet.exe
kit: setup_DevIOIETrendIQNet
famille: à valider
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; options vérifiées sur DevI/O 17.5
    version: '2.0'
  - date: 2026-12
    auteur: TECHNILOG
    modification: Option -AHB (historiques d’alarme rattachés au bloc de la donnée)
    version: '1.1'
  - date: 2024-03
    auteur: TECHNILOG
    modification: Mise à jour majeure du document
    version: '1.0'
---

# DevIOIETrendIQNet

## Introduction

L'interface d'échanges **Trend iQxxx** (exécutable `DevioIETrendIQNet.exe`) permet à DevI/O de dialoguer avec les contrôleurs IQ de la société Trend. Elle s'appuie sur la bibliothèque de communication Trend TCC, livrée par le kit : la connexion aux contrôleurs, aux cartes réseau Trend (3xtend, EINC) et aux modems Trend (TMNH, TMNE) est réalisée par cette bibliothèque.

Cette interface permet :

-   la lecture des données temps réel (capteurs, entrées logiques, drivers, boutons, commutateurs, horloge du contrôleur) ;
-   l'écriture des données temps réel (boutons, commutateurs, horloge, mise à l'heure du contrôleur) ;
-   la réception des alarmes émises par les contrôleurs et leur enregistrement dans un historique d'alarmes ;
-   la lecture des historiques de mesure (plots) ;
-   la lecture et l'écriture des programmes horaires ;
-   l'autodécouverte des contrôleurs.

**Compatibilité et fonctions supportées :**

| Fonction | Support |
|---|:---:|
| Liaison IP (directe ou via carte 3xtend / EINC) | x |
| Liaison par modem Trend (TMNH, TMNE) et appels entrants | x |
| Lecture et écriture temps réel | x |
| Écritures périodiques | — |
| Alarmes émises par les contrôleurs | x |
| Historiques de mesure | x |
| Programmes horaires | x |
| Autodécouverte | x |

La liste commerciale des contrôleurs pris en charge reprise de la documentation précédente (IQ21x, IQ22x, IQ23x, IQ241, IQ251, IQ3xcite, IQ3 BACnet) n'a pas pu être vérifiée : [à confirmer].

**Prérequis :**

-   Le kit `setup_DevIOIETrendIQNet`, qui installe :
    -   l'exécutable de l'interface `DevioIETrendIQNet.exe` ;
    -   l'interface canal virtuelle `DevioICVirtual.exe` ;
    -   les bibliothèques Trend TCC : `TccExePrivNet.dll`, `TccServer.dll`, `TccServices.dll`, `TcSupportBNET.dll`, `TcTuaCNET.dll`, `TpoLogA.dll`, `TpoTxtComms.dll` ;
    -   `LevelTCCTracer.dll`, utilisé par l'option `-TCCLOG` ;
    -   le fichier `TccServerNET.ini`, copié dans `C:\Windows` ;
    -   en option (tâche « Installer les fichiers debug de TCC »), les fichiers de débogage de la bibliothèque TCC.
-   Une interface canal pointant sur `DevioICVirtual.exe`, dont les canaux portent l'adresse de raccordement Trend (voir [2. Déclaration du modèle d'équipement](#2-declaration-du-modele-dequipement)).
-   Pour recevoir les alarmes : l'accès réseau des contrôleurs au port d'écoute des alarmes du serveur DevI/O, 2774 par défaut (option `-AP`). Le protocole de transport de cette écoute relève de la bibliothèque TCC : [à confirmer].
-   Licence : [à confirmer].

### Principe de fonctionnement

**Connexion.** Sur une demande de connexion, l'interface construit l'adresse Trend du contrôleur à partir de l'adresse du canal, de l'adresse d'appel et de l'adresse de l'équipement, puis lit l'horloge et la référence du contrôleur (requête `T(H,N,D,M,Y),R(C)`). Une réponse contenant l'heure valide la connexion. L'interface mémorise alors la famille du contrôleur et l'écart entre son horloge et l'heure du PC. Si l'adresse ne permet pas de joindre le contrôleur, la connexion est refusée (paramètres incorrects).

**Familles de contrôleurs.** La famille est déterminée d'après la réponse à la connexion :

| La réponse contient | Famille retenue | Historiques de mesure créés par l'autodécouverte |
|---|---|---|
| `IQ3` | IQ3 | par numéro de plot si la version du contrôleur (`Iss`) est supérieure ou égale à 2.1, sinon par numéro de capteur |
| `IQL`, `IQ2` ou `IQ1` | IQ2 (adresses de blocs avec le filtre `/?*`) | par numéro de capteur |
| autre réponse (cas prévu pour les IQ4 et IQeco32) | IQ3 | par numéro de plot |

**Lecture.** Les données sans bloc, ou d'un bloc d'adresse `FREE`, sont lues en une requête formée de leurs adresses séparées par des virgules. Pour un bloc, l'interface ne demande que les numéros des données configurées dans le bloc, regroupés par plages ; avec l'option `-OLDR`, l'adresse du bloc est envoyée telle quelle.

**Écriture.** La valeur est insérée dans l'adresse de la donnée après le premier caractère qui suit la parenthèse ouvrante (par exemple `K5(V)` devient `K5(V=21.500000)`). Formats : booléen `=I` / `=O`, entier `=n`, réel `=` suivi de la valeur décimale, chaîne entre guillemets. Les écritures sont précédées du code PIN de l'équipement lorsqu'il est renseigné.

**Alarmes.** Les alarmes émises par les contrôleurs sont reçues sur le port d'écoute des alarmes (option `-AP`). L'interface les traduit en données DevI/O d'après le type d'élément et le code d'alarme :

| Élément | Codes d'alarme | Donnée |
|---|---|---|
| Capteur (`S`) | `HIGH`, `CHIH` | `Sn(M0)` |
| Capteur (`S`) | `LOW`, `CLOW` | `Sn(M1)` |
| Capteur (`S`) | `OUTL`, `COUT` | `Sn(M2)` |
| Capteur (`S`) | `READ`, `O/OK` | `Sn(M3)` |
| Entrée logique (`I`) | `DI=1`, `CDI1`, `DI=0`, `CDI0` | `In(S)` |
| Boucle (`L`) | `SDEV`, `CSDV` | `Ln(M0)` (sans `-AHB` uniquement) |
| Boucle (`L`) | `PVFL`, `CPVF` | `Ln(M1)` (sans `-AHB` uniquement) |
| Driver (`D`) | `SDGT`, `CDGT` | `Dn(M0)` et `Dn(r1(S))` |
| Driver (`D`) | `MINT`, `CMNT` | `Dn(M1)` et `Dn(m1(S))` |

La valeur enregistrée vaut vrai à l'apparition et faux à la disparition ; l'horodatage est celui transmis par le contrôleur, converti en heure locale. L'alarme est attribuée à l'équipement dont l'adresse est `L<lan>O<station> <identifiant>` (voir [2. Déclaration du modèle d'équipement](#2-declaration-du-modele-dequipement)) et enregistrée dans l'historique `Histoalarms` de cet équipement.

Lorsque l'alarme ne provient pas d'un modem d'une carte 3xtend et qu'un canal IP est ouvert, l'interface signale une connexion non sollicitée de l'équipement avant l'enregistrement, puis une déconnexion non sollicitée, si l'équipement n'était pas déjà connecté.

**Appels entrants par modem.** Lorsqu'un modem Trend d'une carte 3xtend passe de l'état libre à l'état connecté, l'interface signale une connexion non sollicitée sur le canal correspondant, avec l'adresse d'appel `-PSTN <numéro>`. Le modem est raccroché à l'expiration du délai `-TIMEOUT` du canal.

**Historiques de mesure.** Ils ne sont lus que si l'équipement est connecté (voir [4. Historiques et alarmes](#4-historiques-et-alarmes)).

**Programmes horaires.** Les données fichier lancent la lecture ou l'écriture des programmes horaires du contrôleur ; le codage diffère entre les familles IQ2 et IQ3.

## Configuration

Les paramètres communs à toutes les interfaces d'échanges (synchronisation, groupes de lecture, écriture unitaire, etc.) sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 1. Déclaration de l'interface d'échanges (`IE_TRENDIQ`)

**Étapes :**

1.  Ouvrir le projet avec **DevI/O Studio**.
2.  Basculer le projet en **lecture/écriture**.
3.  Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échanges**.
4.  Choisir l'exécutable `DevioIETrendIQNet.exe` et renseigner les arguments.

**Propriétés de l'interface :**

-   **Exécutable** : `DevioIETrendIQNet.exe`.
-   **Arguments** : options du tableau ci-dessous. Les noms d'options ne tiennent pas compte de la casse, sauf `-IHDC` qui doit être écrit en majuscules ; `-AP` et `-MCD` attendent leur valeur dans l'argument suivant (exemple : `-AP 2775`).
-   **Trace (Écran)** : active l'affichage détaillé des messages de l'interface.

**Paramètre de canal `-TIMEOUT n`.** Pour un canal dont l'adresse désigne un modem Trend (`/TMN,` ou `/TMNE,`), le paramètre `-TIMEOUT` suivi d'un nombre de secondes, saisi dans les paramètres du canal, fixe le délai au bout duquel l'interface raccroche le modem après un appel entrant ou une alarme reçue par ce modem. Valeur par défaut : 120 s. Ce paramètre appartient au canal, pas à l'interface d'échanges.

#### Arguments de l'interface d'échanges

| Option | Description | Valeur par défaut |
|---|---|---|
| `-IHDC` | Autodécouverte : pour chaque historique de mesure, crée une donnée dédiée `<adresse>_H` (entrée, périodicité 0) et rattache le lien d'historique à cette donnée, sans bloc. À écrire en majuscules. | sans valeur |
| `-LOG` | Enregistre les messages de l'interface dans un fichier du répertoire des journaux DevI/O, nommé `<nom interne>_<horodatage>_logNNNN.txt`. | sans valeur |
| `-OLDR` | Lecture des blocs à l'ancien format : l'adresse du bloc est envoyée telle quelle au contrôleur, au lieu d'une requête limitée aux numéros des données du bloc. | sans valeur |
| `-OLDH` | Historiques de mesure : les adresses `P<n>,<période>` sont lues, comme les adresses `LOG,…`, par le journal de la bibliothèque TCC, au lieu des requêtes `P<n>(Y,T,P,R,C)`. | sans valeur |
| `-PH2ENGIE` | Programmes horaires : un fichier de version 2 ou plus est traité au format de la version 3 (format spécifique ENGIE). | sans valeur |
| `-AHB` | Historique d'alarmes : liens et enregistrements rattachés au bloc de la donnée d'alarme, adresse de la donnée sans suffixe `_AH` ; l'autodécouverte ne crée pas `BlocAlarms` et crée les blocs même pour un seul élément ; les alarmes de boucle ne sont pas historisées. Sans `-AHB` : bloc `BlocAlarms`, données `<adresse>_AH`. | sans valeur |
| `-AP` | `-AP <port>` : port d'écoute des alarmes émises par les contrôleurs. | 2774 |
| `-MCD` | `-MCD <n>` : écart d'horloge maximal toléré, en secondes. À la connexion logique de l'équipement, si l'horloge du contrôleur diffère de l'heure du PC de plus de n secondes, l'interface écrit l'heure du PC dans le contrôleur. 0 : pas de mise à l'heure. | 0 |
| `-TCCLOG` | Active les traces de la bibliothèque TCC au niveau le plus détaillé (Verbose), affichées dans les messages de l'interface avec le préfixe `TCCTRACER`. | sans valeur |

### 2. Déclaration du modèle d'équipement

**Propriétés de l'équipement :**

-   **Adresse** : `L<lan>O<station>[ <identifiant>]` :
    -   `<lan>` : numéro de LAN, entre `L` et `O` ;
    -   `<station>` : numéro de station (contrôleur), après `O` et jusqu'au premier espace ;
    -   `<identifiant>` : premier mot de l'identifiant du contrôleur. Les alarmes reçues sont attribuées à l'équipement d'adresse `L<lan>O<station> <identifiant>`, ou `L<lan>O<station>` si le contrôleur ne transmet pas d'identifiant : pour recevoir les alarmes, l'adresse de l'équipement doit être identique à cette forme.
    -   Exemple : `L1O20 IQ3_TEST`.
-   **Adresse d'appel** :
    -   `-PSTN <numéro>`, avec un canal dont l'adresse contient `/TMN,` ou `/TMNE,` : appel par modem Trend ;
    -   `-TCP S <adresse IP ou nom d'hôte> <port>` : liaison IP ; l'adresse et le port sont ajoutés à l'adresse du canal (canal `TCP,,,` : `TCP,,,192.168.1.54,10101`) ;
    -   `<adresse IP ou nom d'hôte>:<port>` : liaison IP, même traitement ;
    -   vide : liaison directe, l'adresse du canal est utilisée seule.
-   **Mot de passe** : code PIN du contrôleur. Il n'est pris en compte que s'il est numérique ; sinon il est ignoré avec le message `ignore PIN CODE malformated`. Le code PIN précède les écritures, la mise à l'heure et l'écriture des programmes horaires.

Pour une liaison IP, le numéro de LAN utilisé est 0, sauf avec l'argument d'équipement `-USELAN`.

**Adresse du canal.** Elle est transmise à la bibliothèque TCC comme point d'accès local. Lorsqu'elle contient `/TMN,` (modem TMNH) ou `/TMNE,` (modem TMNE), la partie qui précède désigne la carte 3xtend ou EINC, et la partie qui suit le modem, dont le numéro est donné par `,L<n>` ou `,I<n>`. Exemples :

-   canal IP : `TCP,,,` ;
-   canal modem : `TCP,,,192.168.1.54,10009/TMN,,L62`.

La syntaxe complète des adresses de raccordement relève de la bibliothèque Trend TCC : [à confirmer].

Plusieurs équipements de même adresse de canal et de même adresse d'appel (par exemple plusieurs contrôleurs derrière une même carte 3xtend) partagent la même communication ; à la déconnexion d'un équipement, le canal reste connecté tant qu'un autre de ces contrôleurs est connecté.

#### Arguments de l'équipement

| Option | Description | Valeur par défaut |
|---|---|---|
| `-USELAN` | Équipement joint en IP (adresse d'appel `-TCP S <hôte> <port>` ou `<hôte>:<port>`) : utilise le numéro de LAN de l'adresse de l'équipement au lieu du LAN 0. À écrire en majuscules. | sans valeur |

### 3. Blocs et données

**Blocs.** L'adresse d'un bloc commence par la lettre de l'élément et contient une parenthèse ouvrante ; le filtre `/?*` (famille IQ2) est conservé dans la requête de lecture. Un bloc d'adresse `FREE` est lu comme des données sans bloc.

**Données.** L'adresse d'une donnée est le mnémonique Trend de l'élément, transmis tel quel au contrôleur en lecture. Adresses créées par l'autodécouverte :

| Élément | Adresse de la donnée | Sens | Bloc IQ3 | Bloc IQ2 |
|---|---|---|---|---|
| Capteur | `Sn(V)` | Entrée | `S(V,S)` | `S/?*(V,S)` |
| Entrée logique | `In(S)` | Entrée | `I(S)` | `I/?*(S)` |
| Driver | `Dn(V)` | Entrée | `D(l,V)` | `D/?*(l,V)` |
| Bouton | `Kn(V)` | Entrée/sortie | `K(V)` | `K/?*(V)` |
| Commutateur | `Wn(S)` | Entrée/sortie | `W(S)` | `W/?*(S)` |

`n` est le numéro de l'élément (exemple : `S5(V)`). Le format de la donnée est déterminé à l'autodécouverte d'après la valeur renvoyée par le contrôleur : chaîne si elle contient des guillemets, réel si elle contient un point, booléen si elle contient `I` ou `O`, entier sinon ; réel par défaut. Une donnée d'adresse `(S)` est booléenne.

**Données d'alarme** créées par l'autodécouverte, toutes booléennes en entrée :

| Alarme | Adresse IQ2 | Adresse IQ3 | Bloc IQ2 | Bloc IQ3 |
|---|---|---|---|---|
| Capteur, seuil haut | `Sn(M0)` | `Sn(M0)` | `S/?*(M0,M1,M2,M3)` | `S(M0,M1,M2,M3)` |
| Capteur, seuil bas | `Sn(M1)` | `Sn(M1)` | idem | idem |
| Capteur, hors limites | `Sn(M2)` | `Sn(M2)` | idem | idem |
| Capteur, défaut matériel | `Sn(M3)` | `Sn(M3)` | idem | idem |
| Driver, relecture | `Dn(M0)` | `Dn(r1(S))` | `D/?*(M0,M1,M2,M3)` | `D(m1(S),r1(S))` |
| Driver, maintenance | `Dn(M1)` | `Dn(m1(S))` | idem | idem |
| Entrée logique | `In(K)` | `In(!)` | `I/?*(K)` | `I(!)` |

**Horloge et mise à l'heure :**

| Adresse | Format | Sens | Description |
|---|---|---|---|
| `T(H)` | entier | Entrée/sortie | heures de l'horloge du contrôleur |
| `T(N)` | entier | Entrée/sortie | minutes |
| `T(D)` | entier | Entrée/sortie | jour |
| `T(M)` | entier | Entrée/sortie | mois |
| `T(Y)` | entier | Entrée/sortie | année |
| `SYNCHROTIME` | booléen | Sortie | l'écriture de la valeur vrai, seule dans la requête, envoie l'heure locale du PC au contrôleur |

L'autodécouverte regroupe les données `T(…)` dans le bloc `T(H,N,D,M,Y)`.

**Programmes horaires.** Ils sont lus et écrits par une donnée fichier d'adresse `Planning`, en entrée/sortie, créée par l'autodécouverte.

### 4. Historiques et alarmes

**Historique d'alarmes.** Son adresse doit être exactement `Histoalarms` (en respectant la casse). Une demande de lecture de cet historique ne renvoie aucune donnée : il n'est alimenté que par les alarmes reçues. L'autodécouverte le crée avec le paramètre `-ALARMS`, qui n'est pas lu par l'interface.

Adresses des enregistrements d'alarme selon l'option `-AHB` de l'interface :

| Option | Bloc des liens et des enregistrements | Adresse de la donnée | Autodécouverte |
|---|---|---|---|
| sans `-AHB` (défaut) | `BlocAlarms` | adresse de la donnée d'alarme suivie de `_AH` (exemple : `S1(M0)_AH`) | crée le bloc `BlocAlarms` et ses données `…_AH` ; ne crée pas de bloc pour un type ne comptant qu'un élément |
| `-AHB` | bloc de la donnée d'alarme | adresse de la donnée d'alarme (exemple : `S1(M0)`) | ne crée pas `BlocAlarms` ; crée les blocs même pour un seul élément ; ne crée pas les données d'alarme des entrées logiques, dont les liens pointent sur `In(S)` |

**Attention** : changer l'option `-AHB` sur un site existant change l'adresse des liens de l'historique d'alarmes ; l'autodécouverte doit être refaite.

**Attention** : en famille IQ2 avec `-AHB`, les liens et les enregistrements d'alarme des drivers désignent le bloc `D/?*(M0, M1, M2, M3)`, écrit avec des espaces après les virgules, alors que l'autodécouverte crée le bloc `D/?*(M0,M1,M2,M3)`, sans espaces. Les deux adresses ne sont donc pas identiques ; l'effet sur l'historisation des alarmes de drivers IQ2 est [à confirmer].

**Historiques de mesure.** Deux formes d'adresse sont acceptées :

-   `LOG,<n° de capteur>,<période en s>` : lecture par le journal de la bibliothèque TCC ; périodes reconnues : 1, 60, 300, 600, 900, 1200, 1800, 3600, 21600 et 86400 s ;
-   `P<n° de plot>,<période en s>` : lecture du plot par requêtes `P<n>(Y,T,P,R,C)` ; avec l'option `-OLDH`, ces adresses sont lues par le journal de la bibliothèque TCC, comme la forme précédente.

Une adresse d'historique qui ne correspond à aucune de ces formes est refusée (configuration incorrecte). La lecture n'est possible que si l'équipement est connecté.

### 5. Autodécouverte et fichier d'import XML

L'autodécouverte s'applique à un équipement connecté. L'interface interroge successivement les capteurs, entrées logiques, boutons, commutateurs, drivers et plots du contrôleur, puis crée :

-   l'équipement, avec la version logicielle du contrôleur lorsqu'elle est connue ;
-   un bloc par type d'élément (descriptions `Sensors`, `Inputs`, `Drivers`, `Knobs`, `Switchs`) contenant les données décrites en [3. Blocs et données](#3-blocs-et-donnees) ; les blocs de boutons et de commutateurs portent le paramètre `-SINGLEWRITE` ; sans `-AHB`, un type ne comptant qu'un élément est créé sans bloc ;
-   les blocs et données d'alarme des capteurs, drivers et entrées logiques ;
-   un historique par plot, lié à la donnée échantillonnée : adresse `P<n>,<période>` lorsque le contrôleur est interrogé par numéro de plot (voir le tableau des familles de contrôleurs), `LOG,<n° de capteur>,<période>` sinon ;
-   l'historique `Histoalarms` (paramètre `-ALARMS`) et ses liens, plus le bloc `BlocAlarms` sans `-AHB` ;
-   le bloc `T(H,N,D,M,Y)` (description `TIME_IQ`, paramètre `-SINGLEWRITE`), la donnée `SYNCHROTIME` et le fichier `Planning`, toujours créés.

Périodes des plots : le code de période renvoyé par le contrôleur est converti en secondes : 0 → 3600, 1 → 900, 2 → 86400, 3 → 60, 4 → 300, 5 → 600, 6 → 1200, 7 → 1800, 8 → 21600, 9 → 1, autre → 0.

Avec l'option d'interface `-IHDC`, l'autodécouverte crée pour chaque historique de mesure une donnée dédiée d'adresse `<adresse de la donnée>_H` (entrée, périodicité 0) et rattache le lien d'historique à cette donnée, sans bloc.

**Mise en œuvre avec le module d'autoconfiguration (AC-XML).** Renseigner :

-   Équipement : mnémonique de l'équipement découvert ;
-   Modèle : modèle d'équipement (pour des contrôleurs joints en IP derrière une carte 3xtend, avec l'argument d'équipement `-USELAN`) ;
-   Mot de passe : code PIN numérique du contrôleur, facultatif ;
-   Adresse : `L<lan>O<station> <identifiant>`, exemple `L1O25 chauff` ;
-   N° d'appel : `-PSTN <numéro>` ou `-TCP S <adresse IP> <port>` selon le canal ;
-   Outil : Découverte, puis bouton **Découvrir**.

Le module propose ensuite l'autoconfiguration de l'équipement.

**Remarque** : l'adresse et les délais de session et d'inactivité du modèle d'équipement ne sont pas utilisés par l'interface ; les valeurs à y saisir sont [à confirmer].

## Détails techniques

### Mise à l'heure automatique

Avec l'option `-MCD n` (n > 0), à la connexion logique de l'équipement, si l'horloge du contrôleur diffère de l'heure du PC de plus de n secondes, l'interface écrit l'heure locale du PC dans le contrôleur. La donnée `SYNCHROTIME` permet la même mise à l'heure à la demande.

### Durée de vie de la communication

La communication avec un site est libérée après 120 s sans activité de la bibliothèque TCC.

### Processus de la bibliothèque TCC

Au démarrage de l'interface, puis en cas d'erreur non traitée, tout processus `TccExePriv.exe` en cours d'exécution est arrêté ; le nombre de processus arrêtés est affiché dans le message `<n> TccExePriv Kill`.

### Limites

-   Les écritures périodiques ne sont pas transmises au contrôleur : elles sont acquittées sans écriture.
-   Les commandes DevI/O de lecture et de mise à l'heure de l'équipement ne sont pas prises en charge ; l'horloge se lit et s'écrit par les données `T(…)` et `SYNCHROTIME`.
-   Les alarmes de boucle (`L`) ne sont historisées que sans l'option `-AHB`.

## FAQ et dépannage

### Problèmes courants

| Situation | Cause | Correction |
|---|---|---|
| Message `ignore PIN CODE malformated` | Mot de passe de l'équipement non numérique : il est ignoré. | Saisir un code PIN numérique ou laisser le champ vide. |
| Message `tua is not connectable`, connexion refusée | L'adresse du canal, l'adresse d'appel ou l'adresse de l'équipement ne permettent pas de joindre le contrôleur. | Vérifier ces trois adresses. |
| Message `CHANNEL NOT AVAILABLE` | Le modem Trend est déjà en communication avec un autre numéro. | Attendre la fin de la communication en cours (délai `-TIMEOUT` du canal). |
| Message `config Address histo Error`, historique refusé | Adresse d'historique de mesure ni `LOG,…` ni `P…`. | Corriger l'adresse (voir [4. Historiques et alarmes](#4-historiques-et-alarmes)). |
| Les alarmes ne sont pas enregistrées dans l'historique | L'adresse de l'équipement ne correspond pas à `L<lan>O<station> <identifiant>` transmis par le contrôleur, ou l'historique n'a pas l'adresse `Histoalarms`. | Corriger l'adresse de l'équipement ou de l'historique. |
| Les alarmes de boucle ne sont pas historisées | L'option `-AHB` est active. | Comportement prévu avec `-AHB`. |
| Une écriture périodique n'a pas d'effet | Les écritures périodiques ne sont pas transmises. | Utiliser des écritures ponctuelles. |

### Diagnostic

-   `-LOG` : enregistre les messages de l'interface dans un fichier du répertoire des journaux DevI/O, nommé `<nom interne>_<horodatage>_logNNNN.txt`.
-   **Trace (Écran)** de l'interface : affiche les messages détaillés des échanges.
-   `-TCCLOG` : affiche les traces de la bibliothèque TCC au niveau le plus détaillé, sous la forme `TCCTRACER(niveau|source|message)`.

## Annexes et références utiles

**Exemples de configuration.**

Contrôleur IQ3 joint en IP :

-   Interface d'échanges : exécutable `DevioIETrendIQNet.exe`, arguments `-LOG -AHB` ;
-   Canal (interface canal `DevioICVirtual.exe`) : adresse `TCP,,,` ;
-   Équipement : adresse `L1O25 chauff`, adresse d'appel `-TCP S 192.168.1.54 10101`, mot de passe `9999` ; argument `-USELAN` si le contrôleur doit être joint sur son LAN réel ;
-   Historique d'alarmes : adresse `Histoalarms`, paramètre `-ALARMS` ;
-   Historique de mesure : adresse `LOG,2,1800` (capteur 2, période 1800 s) ou `P2,1800` (plot 2).

Contrôleur joint par modem TMNH derrière une carte 3xtend :

-   Canal : adresse `TCP,,,192.168.1.54,10009/TMN,,L62`, paramètre de canal `-TIMEOUT 60` ;
-   Équipement : adresse d'appel `-PSTN <numéro>`.

**Références :**

-   [Paramètres communs des interfaces d'échanges](parametres-communs.md)
-   [Variables internes](../../Exploitation/Variables%20internes.md)
