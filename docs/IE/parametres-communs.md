---
module: Paramètres communs des interfaces d'échanges
version: '1.0'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Création ; paramètres extraits du code DevI/O 17.5
    version: '1.0'
---

# Documentation DevIO — Paramètres communs des interfaces d'échanges

*Paramètres traités par le serveur DevI/O pour toutes les interfaces d'échanges — DevI/O 17.5.*

Cette page décrit les options qui ne dépendent pas d'une interface d'échanges (IE) particulière. Elles sont interprétées soit par le serveur DevI/O (bibliothèque API, sources `DevIO\sources\api`), soit par le kit de développement commun aux IE (sources `DevIO\sources\ApiRessourcesKit`). Les options propres à une IE sont décrites dans la page de cette IE.

Les références entre parenthèses (fichier:ligne) renvoient aux sources DevI/O 17.5. Sauf mention contraire, les fichiers cités se trouvent dans `DevIO\sources\api`.

## 1. Principes

### 1.1 Niveaux de saisie

Chaque objet de la configuration possède sa propre chaîne d'options. Le serveur lit les options communes aux niveaux suivants :

| Niveau | Chaîne lue par le serveur | Options communes |
|---|---|---|
| Interface d'échanges | arguments de l'IE (`aucArguments`), ajoutés à la ligne de commande de l'IE (InterfaceEquipement.c:268-275) | `-NOP`, `-CNXONLY`, `-DW`, `-OVERWRITE`, `-EQS`, `-VISUAL`, `-IAA`, `-ISE`, `-OSET`, `-OSEC` |
| Équipement | paramètres de l'équipement (`aucParameters`) | `-AUTOCNX`, `-CYCNX`, `-SINGLEWRITE`, `-IAA`, `-ISE`, `-OSET`, `-OSEC` |
| Bloc | paramètres du bloc | `-SINGLEWRITE`, `-GRPn`, `-OVERWRITE`, `-ONTRGR` |
| Donnée | paramètres de la donnée | `-MEMO`, `-TRGR`, `-GRPn` (donnée hors bloc), `MOTO` |
| Historique | paramètres de l'historique | `-ALARMS`, `-HISTOALRM` |

Plusieurs options se placent dans la même chaîne, séparées par des espaces.

### 1.2 Reconnaissance des options par le serveur

Le serveur recherche chaque option par sous-chaîne (fonction C `strstr`) dans la chaîne de l'objet. Il en découle les règles suivantes :

- la position de l'option dans la chaîne est indifférente ;
- la recherche est sensible à la casse : `-nop` n'est pas reconnu comme `-NOP`. À l'inverse, les arguments du serveur DevI/O lui-même sont comparés sans tenir compte de la casse (Init.c:4352-5051) ;
- pour la plupart des options, le caractère qui suit la clé n'est pas contrôlé : une chaîne contenant la clé suivie d'autres caractères active l'option (par exemple `-DWX` active `-DW`). Seules les options suivantes exigent d'être suivies d'un espace ou de la fin de la chaîne :
    - `-NOP` (DBCompil.c:2589-2591, DBSet.c:1734-1736, Init.c:1690-1692, 1729-1731, 2168-2170) ;
    - `-EQS` (InterfaceEquipement.c:322, 482) ;
    - `-CYCNX` (ConnexionV6.c:2906) ;
    - `-VISUAL`, uniquement lors de l'arrêt de l'IE (InterfaceEquipement.c:537) ; au lancement, ce contrôle n'est pas fait (InterfaceEquipement.c:293).
- les options `-IAA`, `-ISE`, `-OSET` et `-OSEC` acceptent une valeur numérique placée après la clé, les espaces intermédiaires étant ignorés (ConnexionV6.c:297-301, 313-317, 356-360, 372-376) ; les autres options communes n'ont pas de valeur, sauf `-GRPn` dont le chiffre est accolé à la clé.

**Remarque** : en raison de la recherche par sous-chaîne, une option propre à une IE dont le nom commence par une option commune (par exemple un nom commençant par `-DW`) active aussi l'option commune.

### 1.3 Options propres aux IE : bibliothèque de paramètres du kit

Les IE qui utilisent la bibliothèque de paramètres du kit (`DevIO\include\DevIoKitParameter.h`) lisent leurs options propres selon les règles ci-dessous (DevIoKitParameter.cpp:47-205). L'utilisation de cette bibliothèque par une IE donnée est [à confirmer] dans la page de l'IE.

- **Ligne de commande de l'IE** : la clé doit être égale à un argument entier, en respectant la casse. Une option à valeur prend l'argument suivant ; si cet argument manque, l'option est considérée comme absente (DevIoKitParameter.cpp:47-75).
- **Chaînes de paramètres** (équipement, bloc, donnée…) : la clé est recherchée par sous-chaîne, en respectant la casse, et doit être suivie d'un espace ou de la fin de la chaîne ; une occurrence suivie d'un autre caractère est ignorée et la recherche se poursuit plus loin dans la chaîne (DevIoKitParameter.cpp:79-96). Le caractère qui précède la clé n'est pas contrôlé.
- **Option sans valeur** : sa présence suffit (DevIoKitParameter.cpp:98-102).
- **Valeur** : les espaces qui suivent la clé sont ignorés. Une valeur commençant par un guillemet `"` s'étend jusqu'au guillemet suivant et peut contenir des espaces (il n'existe pas de caractère d'échappement) ; sinon, elle s'arrête au premier espace. Une clé placée en fin de chaîne sans valeur est considérée comme absente (DevIoKitParameter.cpp:104-130).
- **Valeur par défaut** : si l'option n'est trouvée dans aucune source, la valeur par défaut déclarée par l'IE s'applique ; une option sans valeur par défaut est obligatoire (DevIoKitParameter.h, structure `DevIOParameterDescription`). Le comportement de l'IE lorsqu'une option obligatoire manque est propre à chaque IE [à confirmer].
- **Plusieurs sources** : une IE peut chercher une même option successivement dans plusieurs chaînes (par exemple paramètres de l'équipement puis arguments de l'IE) ; la première source où l'option est trouvée l'emporte. L'ordre des sources est fixé par chaque IE (DevIoKitParameter.h, méthode `orIn`).
- **Valeurs numériques** : la conversion se fait en base automatique (`strtoul`/`strtol` en base 0, DevIoKitParameter.cpp:160, 169) : un préfixe `0x` indique de l'hexadécimal, un `0` initial indique de l'octal (`010` vaut 8), sinon la valeur est décimale. La conversion s'arrête au premier caractère non valide et une valeur non numérique donne 0 sans erreur. Pour les types courts, la valeur est réduite au type attendu sans contrôle de dépassement (DevIoKitParameter.cpp:178-205).

### 1.4 Options du serveur associées

Plusieurs options communes ne prennent effet qu'avec un argument du serveur DevI/O, ou sont réglées par lui. Ces arguments du serveur sont rappelés ici pour mémoire.

| Option | Valeur | Description |
|---|---|---|
| `-NO_POLLING` | aucune | Désactive la scrutation pour tous les équipements ; prioritaire sur `-NOP` (Init.c:4625-4628). |
| `-SINGLEWRITE` | aucune | Écritures unitaires pour tous les blocs (Init.c:4601-4606) ; voir §4.1. |
| `-CNXINEQ` | aucune | Active `-IAA` et `-ISE` (Init.c:4806-4807). |
| `-CNXOUTEQ` | aucune | Active `-OSET` et `-OSEC` (Init.c:4809-4810). |
| `-CNXINACQALARM` | aucune | Applique le comportement de `-IAA` à tous les équipements (Init.c:4803-4804) ; voir §3.2. |
| `-IOCTRLALARM` | `<n>` | Commande IOCTRL par défaut lancée sur connexion entrante (Init.c:4812-4816). |
| `-NO_AUTOCNX` | aucune | Désactive la connexion automatique (`-AUTOCNX`) (Init.c:4630-4633, ConnexionV6.c:668). |
| `-ACP` | `<s>` | Période de la connexion automatique, en secondes ; 10 si absente ou nulle (Init.c:4818-4822, ConnexionV6.c:766). |
| `-ACD` | `<s>` | Délai avant le premier passage de la connexion automatique, en secondes (Init.c:4824-4828, ConnexionV6.c:665). |
| `-ACM` | `<n>` | Une valeur non nulle suspend la connexion automatique (Init.c:4830-4834, ConnexionV6.c:672-680). |
| `-MAC` | `<n>` | Surveillance des reconnexions rapprochées de la connexion automatique (Init.c:4640-4644) ; voir §3.1. |
| `-RNB` | aucune | Inclut les données hors bloc dans la lecture des données temps réel par IOCTRL (Init.c:4939-4943) ; voir §3.3. |

## 2. Arguments de l'interface d'échanges

Ces options se placent dans les arguments de l'IE et valent pour tous les équipements de l'IE.

| Option | Valeur | Description |
|---|---|---|
| `-NOP` | aucune | Désactive la scrutation (polling) des équipements de l'IE. Au démarrage du serveur, la scrutation de chaque équipement est désactivée (Init.c:2164-2174) et sa donnée `_Polling` est initialisée à 0 (Init.c:1686-1700, 1725-1739) ; un équipement créé ou mis à jour en exploitation reçoit une donnée `_Polling` à 0 (DBCompil.c:2586-2600). Écrire 1 dans `_Polling` active la scrutation, écrire 0 la désactive (readwritedata.c:2418-2431). Libellé Studio : « Désactiver le polling ». |
| `-CNXONLY` | aucune | Lors de la création ou de la mise à jour d'un équipement par le serveur en exploitation, seule la donnée automatique `_CNX` est créée : `_CNX_CMD`, `_CNX_IN`, `_CNX_OUT`, `_CNX_CHANNEL`, `_Polling`, `_IOCTRL`, `_IOCTRL_STATE`, `_IOCTRL_STATE_H`, `_ChannelState` et `_ChannelName` ne le sont pas (DBCompil.c:2584-2610). L'effet de l'option lors de la génération de la base par DevI/O Studio est [à confirmer]. Libellé Studio : « Création _CNX uniquement ». |
| `-DW` | aucune | Les requêtes de lecture et d'écriture de données sont transmises à l'IE même lorsque l'équipement n'est pas connecté (readwritedata.c:1873-1877). Sans cette option, seules les écritures émises par l'IE elle-même passent dans ce cas. Libellé Studio : « Ecriture sans connexion ». |
| `-OVERWRITE` | aucune | Mémorisation des consignes pour toutes les données de l'IE : les écritures sont faites en mémoire et transmises plus tard (readwritedata.c:2807-2813) ; voir §4.3. Libellé Studio : « Mémorisation consignes ». |
| `-EQS` | aucune | Les requêtes d'initialisation et d'arrêt envoyées par le serveur à l'IE contiennent la liste des équipements de l'IE, avec leurs adresses d'appel, canaux et paramètres de canal (InterfaceEquipement.c:125-160, 322-324, 482-483). Utile seulement pour les IE qui exploitent cette liste [à confirmer : IE concernées]. |
| `-VISUAL` | aucune | Mise au point d'une IE. Le serveur ne lance pas l'exécutable de l'IE et attend, sans limite de temps, que l'IE ouvre sa boîte aux lettres (InterfaceEquipement.c:293-317) : l'IE doit être lancée à la main, par exemple sous le débogueur, avec les arguments réservés du chapitre 7 [à confirmer : procédure de lancement]. À l'arrêt d'une IE qui n'a plus d'équipement, le serveur n'attend pas l'acquittement de l'arrêt (InterfaceEquipement.c:537-555). Réservé au développement. |
| `-IAA`, `-ISE` | `[<n>]` | Synchronisation sur connexion entrante ; voir §3.2. |
| `-OSET`, `-OSEC` | `[<n>]` | Synchronisation sur connexion sortante ; voir §3.2. |

**Remarque** : le catalogue d'options de DevI/O Studio propose aussi `-LOG` et `-IHDC` au niveau de l'IE (DevIOStudio\DevIO.Options.Compiled\options.xml, section `DefaultEquipmentInterface`). Ces options ne sont traitées ni par le serveur ni par le kit commun : chaque IE les interprète elle-même (par exemple `-IHDC` dans DevIOIEAK255\Interface.cpp:42). Se reporter à la page de l'IE.

## 3. Arguments de l'équipement

### 3.1 Connexion

| Option | Valeur | Description |
|---|---|---|
| `-AUTOCNX` | aucune | Connexion automatique de l'équipement. Une tâche du serveur demande périodiquement la connexion des équipements qui portent l'option, sont déconnectés, ont une adresse différente de `??` et n'ont pas été arrêtés par l'IOCTRL 25 (ConnexionV6.c:714-747). Période et délai initial : voir `-ACP`, `-ACD`, `-ACM` et `-NO_AUTOCNX` (§1.4). |
| `-CYCNX` | aucune | Alternance des canaux. Sans l'option, chaque nouvelle connexion recherche un canal libre à partir du premier canal déclaré pour l'équipement ; avec l'option, la recherche reprend au canal qui suit le dernier canal utilisé (ConnexionV6.c:2903-2907, 422-441). L'option est sans effet lorsque la demande de connexion impose un canal (ConnexionV6.c:2872-2899). Libellé Studio : « Alterner les canaux ». |
| `-SINGLEWRITE` | aucune | Écritures unitaires pour tous les blocs de l'équipement ; voir §4.1. |

**Arrêt et reprise de la connexion automatique.** L'IOCTRL 25 écrit dans `_IOCTRL` arrête la connexion automatique de l'équipement et le déconnecte ; l'IOCTRL 26 la rétablit (ConnexionV6.c:773-795, readwritedata.c:2591-2599). Toute demande de connexion explicite de l'équipement rétablit aussi la connexion automatique (ConnexionV6.c:3015).

**Reconnexions rapprochées.** Si l'argument serveur `-MAC <n>` est présent avec n non nul, le serveur compte les connexions automatiques successives d'un équipement intervenant moins de 5 périodes après la précédente (50 secondes avec la période par défaut). Au-delà de n, la connexion automatique de cet équipement est arrêtée ; un message est écrit dans les traces et l'IOCTRL 26 la rétablit (ConnexionV6.c:723-760).

### 3.2 Synchronisation à la connexion (IE ou équipement)

Ces options déclenchent automatiquement une commande IOCTRL lorsque la connexion d'un équipement est établie. Elles se placent dans les paramètres de l'équipement ou dans les arguments de l'IE.

| Option | Valeur | Description |
|---|---|---|
| `-IAA` | `[<n>]` | Sur connexion entrante : lance l'IOCTRL n, puis déconnecte l'équipement à la fin de la commande. Libellé Studio : « Synchronise et termine ». |
| `-ISE` | `[<n>]` | Sur connexion entrante : lance l'IOCTRL n ; la connexion est maintenue. Libellé Studio : « Synchronise et continue ». |
| `-OSET` | `[<n>]` | Sur connexion sortante : lance l'IOCTRL n, puis déconnecte l'équipement à la fin de la commande. Libellé Studio : « Synchronise et termine ». |
| `-OSEC` | `[<n>]` | Sur connexion sortante : lance l'IOCTRL n ; la connexion est maintenue. Libellé Studio : « Synchronise et continue ». |

Fonctionnement :

1. **Prérequis** : `-IAA` et `-ISE` ne sont lues que si le serveur est lancé avec `-CNXINEQ`, `-OSET` et `-OSEC` que s'il est lancé avec `-CNXOUTEQ` (ConnexionV6.c:290, 349 ; DBSet.c:1740, 1771).
2. **Déclenchement** : passage à 1 de la donnée `_CNX_IN` (connexion entrante) pour `-IAA`/`-ISE`, de `_CNX_OUT` (connexion sortante) pour `-OSET`/`-OSEC` (ConnexionV6.c:284, 347).
3. **Recherche de l'option** : d'abord dans les paramètres de l'équipement (`-IAA` puis `-ISE`, ou `-OSET` puis `-OSEC`), puis dans les arguments de l'IE (ConnexionV6.c:292-320, 351-379).
4. **Valeur n** : numéro de la commande IOCTRL, lu en décimal. Seules les valeurs 15 à 23 et 30 à 39 sont acceptées. Absente ou hors de ces plages, la valeur par défaut est 21 sur connexion entrante (ou la valeur de l'argument serveur `-IOCTRLALARM`) et 15 sur connexion sortante (ConnexionV6.c:263-264, 286-287, 323-327, 383-388).
5. **Exécution** : la scrutation de l'équipement est suspendue, puis la valeur n est écrite dans `_IOCTRL` (ConnexionV6.c:335-341, 390-396).
6. **Fin de la commande** : lorsque `_IOCTRL_STATE` prend l'état de fin de la commande en cours, le serveur écrit 0 dans `_CNX_CMD` (déconnexion) si `-IAA` est présente et `_CNX_IN` vaut 1, ou si `-OSET` est présente et `_CNX_OUT` vaut 1 (DBSet.c:1749-1801, readwritedata.c:2720-2740). Dans tous les cas, la scrutation est ensuite réactivée ; avec `-NOP` ou `-NO_POLLING`, elle ne l'est que si `_Polling` vaut 1 (DBSet.c:1803-1820).

Valeurs de n et commandes lancées (devio.h:219-271, readwritedata.c:2473-2633) :

| Valeur | Commande |
|---|---|
| 15 | Lecture de tous les historiques de l'équipement |
| 16 | Lecture des données temps réel de l'équipement (voir §3.3) |
| 17 | 15 puis 16 |
| 18 | Lecture des historiques portant `-HISTOALRM` (§5) |
| 19 | 18 puis 16 |
| 20 | Lecture des historiques portant `-ALARMS` (§5) |
| 21 | 20 puis 16 |
| 22 | Lecture des historiques ne portant pas `-ALARMS` |
| 23 | 22 puis 16 |
| 30 à 39 | Lecture des données temps réel du groupe 0 à 9 (`-GRP0` à `-GRP9`, §4.2) |

**Remarque** : en fin de commande, le serveur teste la présence de chaque option séparément dans les paramètres de l'équipement et dans les arguments de l'IE (DBSet.c:1741-1747, 1771-1779). Mélanger les niveaux peut donc combiner les comportements : par exemple `-OSEC` sur l'équipement et `-OSET` sur l'IE conduisent à la valeur n de l'équipement mais à une déconnexion en fin de commande.

**Remarque** : avec l'argument serveur `-CNXINACQALARM`, tous les équipements se comportent comme s'ils portaient `-IAA` avec la valeur par défaut ; les options `-IAA`/`-ISE` des équipements et des IE ne sont alors pas lues (ConnexionV6.c:289-290, DBSet.c:1739-1740).

**Arrêt de la déconnexion `-OSET`.** L'IOCTRL 28 déconnecte l'équipement et fait se comporter `-OSET` comme `-OSEC` (plus de déconnexion en fin de commande) ; l'IOCTRL 29 rétablit le comportement normal (ConnexionV6.c:797-819, DBSet.c:1781, readwritedata.c:2601-2609).

### 3.3 Lecture des données temps réel par IOCTRL

Les commandes de lecture lancées par IOCTRL (manuellement ou par les options du §3.2) sont placées dans la file de l'IE comme des accès « événement ». Elles sont exécutées dès que l'équipement est connecté, avant les accès périodiques, y compris lorsque la scrutation est désactivée (PeriodicRW.c:269-285, 120-123).

La lecture des données temps réel (IOCTRL 16, 17, 19, 21, 23) porte sur les blocs d'entrée ou d'entrée/sortie de l'équipement qui ont une périodicité non nulle et au moins une donnée. Les données hors bloc d'entrée ou d'entrée/sortie, dotées d'une périodicité et dont le nom ne commence pas par `_`, ne sont incluses qu'avec l'argument serveur `-RNB` (readwritedata.c:3100-3172). Lorsque le serveur utilise ses index (argument serveur `-UBI`), ces données hors bloc sont incluses sans condition (readwritedata.c:3117-3125, 3080-3097) [à confirmer : comportement attendu].

## 4. Arguments des blocs

### 4.1 Options des blocs

| Option | Valeur | Description |
|---|---|---|
| `-SINGLEWRITE` | aucune | Écritures unitaires : l'écriture d'une donnée du bloc envoie à l'IE une requête portant sur cette seule donnée, accompagnée de l'adresse et des paramètres du bloc ; sans l'option, c'est le bloc entier qui est écrit (readwritedata.c:1985-2018). Libellé Studio : « Écritures unitaires ». |
| `-GRP<n>` | n de 0 à 9, accolé | Groupe d'acquisition ; voir §4.2. Libellé Studio : « Groupe d'acquisition ». |
| `-OVERWRITE` | aucune | Mémorisation des consignes pour les données du bloc ; voir §4.3. |
| `-ONTRGR` | aucune | Autorise le déclenchement par `-TRGR` sans mémorisation des consignes ; voir §4.3. |

**Remarque** : `-SINGLEWRITE` est recherchée d'abord dans les paramètres du bloc, puis dans ceux de l'équipement, puis dans les arguments du serveur ; sa présence à l'un de ces niveaux suffit (utilitaires.c:5582-5614). Elle ne concerne que les données appartenant à un bloc.

**Remarque** : pour les écritures reçues par le serveur OPC DA de DevI/O sur une donnée de bloc, l'écriture n'est faite qu'en mémoire lorsque `-SINGLEWRITE` est absente, et transmise à l'équipement lorsqu'elle est présente (OPCDDERegister.c:1714-1722, 1751-1760).

### 4.2 Groupes d'acquisition `-GRPn`

L'option `-GRP<n>` (n de 0 à 9, sans espace, par exemple `-GRP3`) range un objet dans le groupe n. L'IOCTRL 30 + n écrit dans `_IOCTRL` de l'équipement lit (readwritedata.c:2611-2623, 3179-3260) :

- les blocs d'entrée ou d'entrée/sortie de l'équipement, non vides, dont les paramètres contiennent `-GRP<n>` ;
- les données hors bloc d'entrée ou d'entrée/sortie de l'équipement, dont le nom ne commence pas par `_` et dont les paramètres contiennent `-GRP<n>`.

La périodicité de l'objet n'intervient pas dans cette sélection. Les IOCTRL 30 à 39 peuvent aussi être lancés automatiquement à la connexion (§3.2).

### 4.3 Écritures mémorisées et déclenchement

Les options `-OVERWRITE` (IE ou bloc), `-ONTRGR` (bloc), `-MEMO` et `-TRGR` (donnée) modifient le traitement d'une écriture. Le serveur les évalue dans l'ordre suivant ; la première règle applicable s'impose (readwritedata.c:2798-2828) :

1. L'objet écrit porte `-MEMO`, ou l'équipement est rattaché à l'IE nulle : l'écriture est faite en mémoire uniquement et n'est jamais transmise à l'IE.
2. Les arguments de l'IE contiennent `-OVERWRITE` : l'écriture est mémorisée (voir ci-dessous) ; si la donnée appartient à un bloc et porte `-TRGR`, une lecture du bloc est déclenchée.
3. Les paramètres du bloc de la donnée contiennent `-OVERWRITE` : l'écriture est mémorisée ; si la donnée porte `-TRGR`, une lecture du bloc est déclenchée.
4. Les paramètres du bloc de la donnée contiennent `-ONTRGR` : l'écriture suit son traitement normal ; si la donnée porte `-TRGR` et que l'écriture est demandée en accès mémoire, une lecture du bloc est déclenchée (readwritedata.c:2880-2900). Une écriture synchrone ou asynchrone n'est pas concernée.
5. Sinon, l'écriture suit son traitement normal.

**Écriture mémorisée.** La valeur est écrite en mémoire et la donnée est marquée « écriture en attente » (readwritedata.c:2880-2881). La valeur n'est pas envoyée tout de suite : elle part dans la prochaine requête vers l'IE qui contient la donnée, avec l'état `DEVIO_TEMPORIZE` qui signale la valeur en attente (readwritedata.c:1196-1204, 1338-1347). L'exploitation de cet état dépend de l'IE [à confirmer selon l'IE].

**Déclenchement.** La lecture du bloc déclenchée par `-TRGR` est placée dans la file de l'IE comme un accès « événement » : elle est exécutée dès que l'équipement est connecté, avant les accès périodiques, même si la scrutation est désactivée (readwritedata.c:2894-2900, PeriodicRW.c:269-285). Les données du bloc en attente d'écriture y figurent avec l'état `DEVIO_TEMPORIZE`.

Options des données concernées :

| Option | Valeur | Description |
|---|---|---|
| `-MEMO` | aucune | Donnée mémoire uniquement : ses écritures ne sont jamais transmises à l'IE (readwritedata.c:2798-2805). Libellé Studio : « Donnée mémoire uniquement ». |
| `-TRGR` | aucune | Donnée déclencheur : une écriture mémorisée ou en accès mémoire de la donnée déclenche la lecture de son bloc, selon les règles ci-dessus (readwritedata.c:2811, 2822). Libellé Studio : « Déclencheur de lecture de bloc ». |

**Remarque** : `-MEMO` et `-TRGR` sont lues dans les paramètres de l'objet écrit (readwritedata.c:2801, 2811, 2822) ; le catalogue de DevI/O Studio les propose sur les données.

## 5. Paramètres des historiques

| Option | Valeur | Description |
|---|---|---|
| `-ALARMS` | aucune | Historique d'alarmes. Les IOCTRL 20 et 21 lisent les historiques de l'équipement qui portent l'option ; les IOCTRL 22 et 23 lisent ceux qui ne la portent pas (readwriteHisto.c:2043-2107, 2110-2171). Constante `DEVIO_PARAMETER_ALARMS` (DevIO\include\DevIoKit.h:144). Libellé Studio : « Historique d'alarmes ». |
| `-HISTOALRM` | aucune | Historique à lire en appel entrant. Les IOCTRL 18 et 19 lisent les historiques de l'équipement qui portent l'option (readwriteHisto.c:1977-2041). Constante `DEVIO_PARAMETER_HISTORICAL_INCOMING_CALL` (DevIO\include\DevIoKit.h:143). Libellé Studio : « Historique à lire en appel entrant ». |

**Remarque** : `-HISTOALRM` n'est pas lue automatiquement à chaque appel entrant. La lecture n'a lieu que si l'IOCTRL 18 ou 19 est lancé, manuellement ou par `-IAA`/`-ISE` avec la valeur 18 ou 19 (§3.2).

**Remarque** : les sources 17.5 contiennent une sélection des historiques par `-GRP<n>` (readwriteHisto.c:1844-1909), mais aucune commande ne l'appelle : `-GRP<n>` est sans effet sur les historiques. Les IOCTRL 30 à 39 ne lisent que des données temps réel (§4.2).

## 6. Codage des valeurs

Le kit de développement fournit aux IE des fonctions communes de codage et de décodage des trames : `DevIOPDUCommonEncoding`, `DevIOPDUCommonDecoding` et leurs variantes pour un seul objet (DevIO\sources\ApiRessourcesKit\DevIOPDUCodingDecoding.c:898-1132). Ce chapitre ne concerne que les IE qui utilisent ces fonctions. Les IE qui décodent elles-mêmes leurs trames peuvent interpréter `MOTO` et `INTEL` à leur façon [à confirmer selon l'IE].

**Taille des éléments.** L'adresse d'une donnée dans la trame peut commencer par `B`, `W` ou `D`, qui fixe la taille d'un élément à 1, 2 ou 4 octets ; sans préfixe, l'élément est l'octet (DevIOPDUCodingDecoding.c:140-152).

**Ordre des octets dans un élément.** Il est choisi par l'IE dans son code, à l'appel des fonctions communes (constantes `INTEL_CODING` et `MOTO_CODING`, DevIO\include\DevIoKit.h:239-240, et type `e_DevioPDUCoding`) ; il n'est pas réglable par paramètre. En codage Motorola, les octets de chaque élément sont lus et écrits dans l'ordre inverse (poids fort en tête) ; en codage Intel, ils sont pris dans l'ordre de la trame (DevIOPDUCodingDecoding.c:229-258). Par exemple, l'IE Modbus appelle ces fonctions en codage Motorola (DevIOIEModbus\DevIOIEModbusActionReadData.cpp:207) et l'IE Harwell G64 en codage Intel (DevIOIEHarwellG64\DevIOIEHarwellG64auto.c:1820).

**Ordre des éléments dans une valeur : `MOTO`.** Lorsque les paramètres d'une donnée contiennent la chaîne `MOTO` (sans tiret requis, recherche par sous-chaîne sensible à la casse), l'ordre des éléments qui composent la valeur est inversé (DevIOPDUCodingDecoding.c:928, 1048, 351, 629) :

| Option | Valeur | Description |
|---|---|---|
| (absente) | — | Le premier élément de la trame est la partie de poids faible de la valeur. |
| `MOTO` | aucune | Le premier élément de la trame est la partie de poids fort de la valeur. Exemple : une valeur de 4 octets adressée par mots (`W`) a ses deux mots permutés. Libellé Studio : « Format Big-endian (Motorola) ». |
| `INTEL` | aucune | Sans effet dans les fonctions communes de 17.5 : seule la présence de `MOTO` est testée. |

**Remarque** : le kit contient une fonction qui choisirait le codage d'après la présence de `MOTO` ou `INTEL` dans les paramètres de l'équipement, du bloc et de la donnée (DevIOPDUCodingDecoding.c:58-97). Elle n'est jamais appelée en 17.5, car la variable qui l'active est toujours fausse (DevIOPDUCodingDecoding.c:958, 971, 1078, 1096). Placer `MOTO` ou `INTEL` dans les paramètres d'un équipement ou d'un bloc est donc sans effet sur ces fonctions.

**Remarque** : le catalogue de DevI/O Studio propose l'option `MOTO` sur les données ; la forme exacte écrite par Studio (avec ou sans tiret) est [à confirmer]. La recherche par sous-chaîne reconnaît les deux formes.

## 7. Arguments réservés

Au lancement de chaque IE, le serveur construit la ligne de commande suivante, puis y ajoute les arguments saisis pour l'IE (InterfaceEquipement.c:268-275) :

`-SERVER <serveur> -NAME <serveur><mnémonique IE> -HANDLE <handle> -NUMBER <numéro> <arguments de l'IE>`

| Option | Valeur | Description |
|---|---|---|
| `-SERVER` | `<serveur>` | Nom du serveur DevI/O qui lance l'IE. |
| `-NAME` | `<serveur><mnémonique IE>` | Nom de la boîte aux lettres de l'IE : nom du serveur suivi, sans séparateur, du mnémonique de l'IE (InterfaceEquipement.c:265). |
| `-HANDLE` | `<handle>` | Identifiant de l'IE dans la base du serveur. |
| `-NUMBER` | `<numéro>` | Numéro de l'IE dans la table des IE du serveur. |

Ces options sont fournies par le serveur : elles ne doivent pas être saisies dans les arguments de l'IE.
