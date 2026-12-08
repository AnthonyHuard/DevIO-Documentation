---
module: Paramètres communs des interfaces d'échanges
version: '1.1'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Rédaction utilisateur, sans référence au code
    version: '1.1'
  - date: 2026-12
    auteur: TECHNILOG
    modification: Création ; paramètres extraits du code DevI/O 17.5
    version: '1.0'
---

# Paramètres communs des interfaces d'échanges

*Paramètres traités par le serveur DevI/O pour toutes les interfaces d'échanges — DevI/O 17.5.*

## Introduction

Cette page décrit les options qui ne dépendent pas d'une interface d'échanges (IE) particulière : elles sont interprétées par le serveur DevI/O ou par le socle commun à toutes les IE, quelle que soit l'IE utilisée. Les options propres à une IE sont décrites dans la page de cette IE.

Les options se saisissent dans DevI/O Studio, dans la chaîne de paramètres de l'objet concerné :

| Niveau | Options communes |
|---|---|
| Interface d'échanges (arguments de l'IE) | `-NOP`, `-CNXONLY`, `-DW`, `-OVERWRITE`, `-EQS`, `-VISUAL`, `-IAA`, `-ISE`, `-OSET`, `-OSEC` |
| Équipement | `-AUTOCNX`, `-CYCNX`, `-SINGLEWRITE`, `-IAA`, `-ISE`, `-OSET`, `-OSEC` |
| Bloc | `-SINGLEWRITE`, `-GRPn`, `-OVERWRITE`, `-ONTRGR` |
| Donnée | `-MEMO`, `-TRGR`, `-GRPn` (donnée hors bloc), `MOTO` |
| Historique | `-ALARMS`, `-HISTOALRM` |

Plusieurs options se placent dans la même chaîne, séparées par des espaces.

## 1. Principes

### 1.1 Reconnaissance des options communes

- La position d'une option dans la chaîne est indifférente.
- Les options sont sensibles à la casse : `-nop` n'est pas reconnu comme `-NOP`. À l'inverse, les arguments du serveur DevI/O lui-même sont reconnus quelle que soit la casse.
- Le serveur recherche chaque option comme un morceau de texte dans la chaîne. Pour la plupart des options, le caractère qui suit n'est pas contrôlé : une chaîne contenant l'option suivie d'autres caractères active l'option (par exemple `-DWX` active `-DW`). Seules les options suivantes doivent être suivies d'un espace ou terminer la chaîne :
    - `-NOP` ;
    - `-EQS` ;
    - `-CYCNX` ;
    - `-VISUAL`, uniquement lors de l'arrêt de l'IE (au lancement, ce contrôle n'est pas fait).
- Les options `-IAA`, `-ISE`, `-OSET` et `-OSEC` acceptent une valeur numérique (en décimal) placée après l'option, avec ou sans espace. `-GRPn` prend un chiffre accolé à l'option. Les autres options communes n'ont pas de valeur.

**Remarque** : une option propre à une IE dont le nom commence par celui d'une option commune (par exemple un nom commençant par `-DW`) active aussi l'option commune. En tenir compte dans le choix des options d'une IE.

### 1.2 Options propres aux IE

La plupart des options propres aux IE suivent les conventions ci-dessous. Une IE peut s'en écarter : sa page le précise alors.

- **Arguments de l'IE** : l'option doit être écrite exactement (casse comprise) comme un mot isolé. Une option à valeur prend le mot suivant ; si ce mot manque, l'option est ignorée.
- **Paramètres d'équipement, de bloc, de donnée…** : l'option est sensible à la casse et doit être suivie d'un espace ou terminer la chaîne ; une occurrence suivie d'un autre caractère est ignorée.
- **Option sans valeur** : sa présence suffit.
- **Valeur** : les espaces qui suivent l'option sont ignorés. Une valeur entre guillemets `"` s'étend jusqu'au guillemet suivant et peut contenir des espaces (il n'existe pas de caractère d'échappement) ; sinon, elle s'arrête au premier espace. Une option placée en fin de chaîne sans valeur est ignorée.
- **Valeur par défaut** : si l'option est absente, la valeur par défaut indiquée dans la page de l'IE s'applique.
- **Option présente à plusieurs niveaux** : la page de l'IE indique quel niveau est lu en premier ; le premier niveau où l'option est trouvée l'emporte.
- **Valeurs numériques** : un préfixe `0x` indique une valeur hexadécimale (`0x1F`), un `0` initial une valeur octale (`010` vaut 8), sinon la valeur est décimale. La lecture s'arrête au premier caractère non valide ; une valeur non numérique vaut 0, sans message d'erreur. Ne pas écrire de zéro non significatif devant une valeur décimale.

### 1.3 Arguments du serveur associés

Plusieurs options communes ne prennent effet qu'avec un argument du serveur DevI/O, ou sont réglées par lui. Ces arguments sont rappelés pour mémoire.

| Option | Description | Valeur par défaut |
|---|---|---|
| `-NO_POLLING` | Désactive la scrutation de tous les équipements ; prioritaire sur `-NOP`. | absente |
| `-SINGLEWRITE` | Écritures unitaires pour tous les blocs (voir §4). | absente |
| `-CNXINEQ` | Nécessaire au fonctionnement de `-IAA` et `-ISE`. | absente |
| `-CNXOUTEQ` | Nécessaire au fonctionnement de `-OSET` et `-OSEC`. | absente |
| `-CNXINACQALARM` | Applique le comportement de `-IAA` à tous les équipements (voir §3.2). | absente |
| `-IOCTRLALARM <n>` | Commande lancée par défaut sur connexion entrante (voir §3.2). | 21 |
| `-NO_AUTOCNX` | Désactive la connexion automatique (`-AUTOCNX`). | absente |
| `-ACP <s>` | Période de la connexion automatique, en secondes. | 10 |
| `-ACD <s>` | Délai avant la première tentative de connexion automatique, en secondes. | 0 |
| `-ACM <n>` | Une valeur non nulle suspend la connexion automatique. | 0 |
| `-MAC <n>` | Limite des reconnexions automatiques rapprochées (voir §3.1) ; 0 = pas de limite. | 0 |
| `-RNB` | Inclut les données hors bloc dans la lecture des données temps réel par commande (voir §3.3). | absente |

## 2. Arguments de l'interface d'échanges

Ces options se placent dans les arguments de l'IE et valent pour tous ses équipements.

| Option | Description | Valeur par défaut |
|---|---|---|
| `-NOP` | Désactive la scrutation (polling) des équipements de l'IE. Au démarrage du serveur, et à la création d'un équipement en exploitation, la donnée `_Polling` de chaque équipement vaut 0. Écrire 1 dans `_Polling` active la scrutation, écrire 0 la désactive. Libellé Studio : « Désactiver le polling ». | absente : scrutation active |
| `-CNXONLY` | Lorsqu'un équipement est créé ou modifié par le serveur en exploitation (autoconfiguration, par exemple), seule la donnée automatique `_CNX` est créée ; `_CNX_CMD`, `_CNX_IN`, `_CNX_OUT`, `_CNX_CHANNEL`, `_Polling`, `_IOCTRL`, `_IOCTRL_STATE`, `_IOCTRL_STATE_H`, `_ChannelState` et `_ChannelName` ne le sont pas. L'effet de l'option sur une base générée par DevI/O Studio est [à confirmer]. Libellé Studio : « Création _CNX uniquement ». | absente : toutes les données automatiques sont créées |
| `-DW` | Les lectures et écritures de données sont transmises à l'IE même lorsque l'équipement n'est pas connecté. Libellé Studio : « Ecriture sans connexion ». | absente : transmises seulement si l'équipement est connecté |
| `-OVERWRITE` | Mémorisation des consignes pour toutes les données de l'IE : les écritures sont conservées en mémoire et transmises plus tard (voir §4.3). Libellé Studio : « Mémorisation consignes ». | absente |
| `-EQS` | Au démarrage et à l'arrêt, le serveur transmet à l'IE la liste de ses équipements (adresses d'appel, canaux, paramètres de canal). À n'utiliser que si la page de l'IE le demande. | absente |
| `-VISUAL` | Mise au point d'une IE, réservée au développement. Le serveur ne lance pas l'IE et attend, sans limite de temps, qu'elle soit démarrée à la main (sous un débogueur par exemple) avec les arguments réservés du chapitre 7 ; tant que l'IE n'est pas démarrée, le serveur reste en attente. | absente |
| `-IAA [n]`, `-ISE [n]` | Synchronisation sur connexion entrante (voir §3.2). | absente |
| `-OSET [n]`, `-OSEC [n]` | Synchronisation sur connexion sortante (voir §3.2). | absente |

**Remarque** : DevI/O Studio propose aussi `-LOG` (activation des traces) et `-IHDC` au niveau de l'IE. Leur effet dépend de chaque IE : se reporter à la page de l'IE.

## 3. Arguments de l'équipement

### 3.1 Connexion

| Option | Description | Valeur par défaut |
|---|---|---|
| `-AUTOCNX` | Connexion automatique. Le serveur tente périodiquement de connecter l'équipement lorsqu'il est déconnecté, sauf si son adresse vaut `??` ou si la connexion automatique a été arrêtée par la commande 25. Période, délai initial et suspension : arguments serveur `-ACP`, `-ACD`, `-ACM`, `-NO_AUTOCNX` (§1.3). Libellé Studio : « Connexion automatique ». | absente |
| `-CYCNX` | Alternance des canaux. Sans l'option, chaque connexion cherche un canal libre en commençant par le premier canal déclaré pour l'équipement ; avec l'option, elle commence au canal qui suit le dernier utilisé. Sans effet lorsque la demande de connexion impose un canal. Libellé Studio : « Alterner les canaux ». | absente |
| `-SINGLEWRITE` | Écritures unitaires pour tous les blocs de l'équipement (voir §4.1). | absente |

**Arrêt et reprise de la connexion automatique.** La valeur 25 écrite dans `_IOCTRL` arrête la connexion automatique de l'équipement et le déconnecte ; la valeur 26 la rétablit. Toute demande de connexion explicite de l'équipement la rétablit également.

**Reconnexions rapprochées.** Avec l'argument serveur `-MAC <n>` (n non nul), le serveur compte les connexions automatiques successives d'un équipement survenant moins de 5 périodes après la précédente (50 secondes avec la période par défaut). Au-delà de n, la connexion automatique de cet équipement est arrêtée et un message l'indique dans les traces ; la valeur 26 écrite dans `_IOCTRL` la rétablit.

### 3.2 Synchronisation à la connexion

Ces options lancent automatiquement une commande sur l'équipement lorsque sa connexion est établie. Elles se placent dans les paramètres de l'équipement ou dans les arguments de l'IE ; l'équipement est consulté en premier.

| Option | Description | Valeur par défaut |
|---|---|---|
| `-IAA [n]` | Sur connexion entrante : lance la commande n, puis déconnecte l'équipement lorsqu'elle est terminée. Libellé Studio : « Synchronise et termine ». Nécessite l'argument serveur `-CNXINEQ`. | n = 21, ou la valeur de `-IOCTRLALARM` |
| `-ISE [n]` | Sur connexion entrante : lance la commande n ; la connexion est maintenue. Libellé Studio : « Synchronise et continue ». Nécessite `-CNXINEQ`. | n = 21, ou la valeur de `-IOCTRLALARM` |
| `-OSET [n]` | Sur connexion sortante : lance la commande n, puis déconnecte l'équipement lorsqu'elle est terminée. Libellé Studio : « Synchronise et termine ». Nécessite `-CNXOUTEQ`. | n = 15 |
| `-OSEC [n]` | Sur connexion sortante : lance la commande n ; la connexion est maintenue. Libellé Studio : « Synchronise et continue ». Nécessite `-CNXOUTEQ`. | n = 15 |

Déroulement :

1. La connexion entrante (`_CNX_IN` passe à 1) déclenche `-IAA` ou `-ISE` ; la connexion sortante (`_CNX_OUT` passe à 1) déclenche `-OSET` ou `-OSEC`.
2. La scrutation de l'équipement est suspendue et la valeur n est écrite dans `_IOCTRL`.
3. Lorsque la commande est terminée (en succès ou en échec, voir `_IOCTRL_STATE`), l'équipement est déconnecté avec `-IAA` ou `-OSET`.
4. La scrutation reprend ensuite ; avec `-NOP` ou `-NO_POLLING`, elle ne reprend que si `_Polling` vaut 1.

Valeurs acceptées pour n (une valeur absente ou hors liste est remplacée par la valeur par défaut) :

| Valeur | Commande lancée |
|---|---|
| 15 | Lecture de tous les historiques de l'équipement |
| 16 | Lecture des données temps réel (voir §3.3) |
| 17 | Lecture de tous les historiques, puis des données temps réel |
| 18 | Lecture des historiques marqués `-HISTOALRM` (§5) |
| 19 | 18 puis lecture des données temps réel |
| 20 | Lecture des historiques d'alarmes (marqués `-ALARMS`, §5) |
| 21 | 20 puis lecture des données temps réel |
| 22 | Lecture des historiques non marqués `-ALARMS` |
| 23 | 22 puis lecture des données temps réel |
| 30 à 39 | Lecture des données temps réel du groupe 0 à 9 (`-GRP0` à `-GRP9`, §4.2) |

**Remarque** : la déconnexion de fin de commande est décidée en cherchant `-IAA` et `-OSET` séparément dans l'équipement et dans l'IE. Mélanger les niveaux combine donc les comportements : par exemple `-OSEC` sur l'équipement et `-OSET` sur l'IE donnent la valeur n de l'équipement, mais une déconnexion en fin de commande. Il est préférable de ne placer ces options qu'à un seul niveau.

**Remarque** : avec l'argument serveur `-CNXINACQALARM`, tous les équipements se comportent comme s'ils portaient `-IAA` avec la valeur par défaut ; les options `-IAA` et `-ISE` des équipements et des IE ne sont alors pas lues.

**Suspendre la déconnexion de `-OSET`.** La valeur 28 écrite dans `_IOCTRL` déconnecte l'équipement et fait se comporter `-OSET` comme `-OSEC` (plus de déconnexion en fin de commande) ; la valeur 29 rétablit le comportement normal.

### 3.3 Lecture des données temps réel par commande

Les lectures lancées par `_IOCTRL` (à la main ou par les options du §3.2) sont exécutées dès que l'équipement est connecté, en priorité sur la scrutation périodique, et même lorsque la scrutation est désactivée.

La lecture des données temps réel (valeurs 16, 17, 19, 21 et 23) porte sur les blocs d'entrée ou d'entrée/sortie de l'équipement qui ont une périodicité et au moins une donnée. Les données hors bloc d'entrée ou d'entrée/sortie dotées d'une périodicité (hors données automatiques dont le nom commence par `_`) ne sont lues qu'avec l'argument serveur `-RNB`. Lorsque le serveur est lancé avec l'argument `-UBI`, ces données hors bloc sont lues même sans `-RNB` [à confirmer : comportement attendu].

## 4. Arguments des blocs

### 4.1 Options des blocs

| Option | Description | Valeur par défaut |
|---|---|---|
| `-SINGLEWRITE` | Écritures unitaires : l'écriture d'une donnée du bloc envoie à l'IE cette seule donnée, accompagnée de l'adresse et des paramètres du bloc. Libellé Studio : « Écritures unitaires ». | absente : le bloc entier est écrit |
| `-GRPn` | Groupe d'acquisition n (0 à 9), voir §4.2. Libellé Studio : « Groupe d'acquisition ». | aucun groupe |
| `-OVERWRITE` | Mémorisation des consignes pour les données du bloc (voir §4.3). | absente |
| `-ONTRGR` | Permet aux données `-TRGR` du bloc de déclencher sa lecture, sans mémorisation des consignes (voir §4.3). | absente |

**Remarque** : `-SINGLEWRITE` est prise en compte si elle figure dans les paramètres du bloc, dans ceux de son équipement ou dans les arguments du serveur. Elle ne concerne que les données appartenant à un bloc.

**Remarque** : une écriture reçue par le serveur OPC DA de DevI/O sur une donnée de bloc n'est faite qu'en mémoire lorsque `-SINGLEWRITE` est absente ; elle est transmise à l'équipement lorsque l'option est présente. Sans `-SINGLEWRITE`, l'envoi des valeurs se fait par une écriture dans la donnée `_State` du bloc (voir la page « Variables internes »).

### 4.2 Groupes d'acquisition `-GRPn`

L'option `-GRPn` (n de 0 à 9, sans espace, par exemple `-GRP3`) range un objet dans le groupe n. La valeur 30 + n écrite dans `_IOCTRL` de l'équipement lit :

- les blocs d'entrée ou d'entrée/sortie de l'équipement, non vides, qui portent `-GRPn` ;
- les données hors bloc d'entrée ou d'entrée/sortie de l'équipement qui portent `-GRPn` (hors données automatiques dont le nom commence par `_`).

La périodicité de l'objet n'intervient pas. Les valeurs 30 à 39 peuvent aussi être lancées automatiquement à la connexion (§3.2).

### 4.3 Écritures mémorisées et déclenchement

Les options `-OVERWRITE` (IE ou bloc), `-ONTRGR` (bloc), `-MEMO` et `-TRGR` (donnée) modifient le traitement d'une écriture. Le serveur applique la première règle qui convient :

1. La donnée porte `-MEMO`, ou son équipement dépend de l'IE nulle : l'écriture est faite en mémoire uniquement et n'est jamais transmise à l'IE.
2. L'IE porte `-OVERWRITE` : l'écriture est mémorisée ; si la donnée appartient à un bloc et porte `-TRGR`, la lecture du bloc est déclenchée.
3. Le bloc de la donnée porte `-OVERWRITE` : l'écriture est mémorisée ; si la donnée porte `-TRGR`, la lecture du bloc est déclenchée.
4. Le bloc de la donnée porte `-ONTRGR` : l'écriture suit son traitement normal ; si la donnée porte `-TRGR` et que l'écriture est faite en mémoire (par exemple une écriture OPC DA sans `-SINGLEWRITE`), la lecture du bloc est déclenchée.
5. Sinon, l'écriture suit son traitement normal.

**Écriture mémorisée.** La valeur est conservée en mémoire sans être envoyée tout de suite. Elle part dans la prochaine requête vers l'IE qui contient la donnée (lecture ou écriture du bloc), où elle est signalée comme en attente d'écriture. L'utilisation de cette information dépend de l'IE : se reporter à la page de l'IE.

**Déclenchement.** La lecture du bloc déclenchée par `-TRGR` est exécutée dès que l'équipement est connecté, en priorité sur la scrutation périodique et même si la scrutation est désactivée. Les données du bloc en attente d'écriture y sont transmises.

## 5. Paramètres des données

| Option | Description | Valeur par défaut |
|---|---|---|
| `-MEMO` | Donnée mémoire uniquement : ses écritures ne sont jamais transmises à l'IE (§4.3). Libellé Studio : « Donnée mémoire uniquement ». | absente |
| `-TRGR` | Donnée déclencheur : son écriture mémorisée, ou faite en mémoire, déclenche la lecture de son bloc selon les règles du §4.3. Libellé Studio : « Déclencheur de lecture de bloc ». | absente |
| `-GRPn` | Groupe d'acquisition d'une donnée hors bloc (§4.2). | aucun groupe |
| `MOTO` | Ordre des parties de la valeur dans la trame (§7). Libellé Studio : « Format Big-endian (Motorola) ». | absente |

## 6. Paramètres des historiques

| Option | Description | Valeur par défaut |
|---|---|---|
| `-ALARMS` | Historique d'alarmes. Les valeurs 20 et 21 écrites dans `_IOCTRL` lisent les historiques de l'équipement qui portent l'option ; les valeurs 22 et 23 lisent ceux qui ne la portent pas. Libellé Studio : « Historique d'alarmes ». | absente |
| `-HISTOALRM` | Historique à lire en appel entrant. Les valeurs 18 et 19 écrites dans `_IOCTRL` lisent les historiques de l'équipement qui portent l'option. Libellé Studio : « Historique à lire en appel entrant ». | absente |

**Remarque** : `-HISTOALRM` ne provoque pas à elle seule la lecture à chaque appel entrant. La lecture n'a lieu que si la commande 18 ou 19 est lancée, à la main ou par `-IAA 18`, `-IAA 19`, `-ISE 18` ou `-ISE 19` (§3.2).

**Remarque** : en DevI/O 17.5, `-GRPn` est sans effet sur les historiques ; les valeurs 30 à 39 ne lisent que des données temps réel.

## 7. Codage des valeurs

Ce chapitre concerne les IE qui décodent les trames avec les fonctions communes du socle DevI/O (Modbus, par exemple). Les IE qui décodent elles-mêmes leurs trames peuvent traiter `MOTO` et `INTEL` différemment : se reporter à la page de l'IE.

**Taille des éléments.** L'adresse d'une donnée dans la trame peut commencer par `B`, `W` ou `D`, qui fixe la taille d'un élément à 1, 2 ou 4 octets ; sans préfixe, l'élément est l'octet.

**Ordre des octets dans un élément.** Il est propre à chaque IE et n'est pas réglable : par exemple, l'IE Modbus place l'octet de poids fort en tête de chaque élément (codage Motorola), l'IE Harwell G64 l'octet de poids faible (codage Intel).

**Ordre des éléments dans une valeur.** Il se règle par donnée :

| Option | Description | Valeur par défaut |
|---|---|---|
| `MOTO` | Le premier élément de la trame est la partie de poids fort de la valeur. Exemple : une valeur de 4 octets adressée par mots (`W`) a ses deux mots permutés par rapport au fonctionnement par défaut. L'option est reconnue avec ou sans tiret (`MOTO` ou `-MOTO`), en majuscules. | absente : le premier élément est la partie de poids faible |
| `INTEL` | Sans effet en DevI/O 17.5 : seule la présence de `MOTO` est prise en compte. | — |

**Remarque** : `MOTO` et `INTEL` placés dans les paramètres d'un équipement ou d'un bloc sont sans effet ; seule l'option portée par la donnée compte.

## 8. Arguments réservés

Au lancement de chaque IE, le serveur place en tête de sa ligne de commande les options suivantes, puis ajoute les arguments saisis pour l'IE :

`-SERVER <serveur> -NAME <serveur><mnémonique IE> -HANDLE <identifiant> -NUMBER <numéro> <arguments de l'IE>`

| Option | Description | Valeur par défaut |
|---|---|---|
| `-SERVER` | Nom du serveur DevI/O qui lance l'IE. | fournie par le serveur |
| `-NAME` | Nom de communication de l'IE : nom du serveur suivi, sans séparateur, du mnémonique de l'IE. | fournie par le serveur |
| `-HANDLE` | Identifiant de l'IE dans la base du serveur. | fournie par le serveur |
| `-NUMBER` | Numéro de l'IE dans la liste des IE du serveur. | fournie par le serveur |

Ces options sont fournies par le serveur : ne pas les saisir dans les arguments de l'IE.

## FAQ et dépannage

**Une option commune semble ignorée.** Vérifier la casse (les options sont sensibles à la casse) et le niveau de saisie (tableau de l'introduction).

**`-IAA`, `-ISE`, `-OSET` ou `-OSEC` n'ont aucun effet.** Vérifier que le serveur est lancé avec `-CNXINEQ` (connexion entrante) ou `-CNXOUTEQ` (connexion sortante).

**Une option propre à l'IE active un comportement inattendu.** Son nom commence peut-être par celui d'une option commune (par exemple `-DW…`, voir §1.1).

**La connexion automatique s'est arrêtée seule.** L'équipement a dépassé la limite de reconnexions rapprochées fixée par `-MAC` (§3.1) : corriger la cause des déconnexions, puis écrire 26 dans `_IOCTRL` de l'équipement.

**La scrutation ne reprend pas après une synchronisation.** Avec `-NOP` ou `-NO_POLLING`, la scrutation ne reprend que si `_Polling` vaut 1.

## Annexes et références utiles

- Page « Variables internes » (Exploitation) : données automatiques `_CNX`, `_CNX_CMD`, `_Polling`, `_IOCTRL`, `_IOCTRL_STATE`, `_State`.
- Pages des interfaces d'échanges : options propres à chaque IE.
