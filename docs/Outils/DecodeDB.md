---
module: DecodeDB
version: '1.0'
executable: decodedb.exe
kit: setup_DevIO
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; comportement et format de sortie vérifiés sur DevI/O 17.5
    version: '1.0'
---

# DecodeDB

## Introduction

**DecodeDB** est un utilitaire en ligne de commande qui affiche, sous forme de texte, le contenu des fichiers binaires (`*.dvo`) d'une base DevI/O : interfaces, canaux, équipements, blocs, données, historiques, variables internes, alarmes, tâches et dictionnaire. Il sert au diagnostic : vérifier qu'un objet est bien présent dans la base compilée, retrouver ses références (équipement, bloc, interface), lire son adresse, ses paramètres et son dernier état connu.

**Prérequis :**

-   `decodedb.exe` est installé avec le serveur DevI/O (kit `setup_DevIO`), dans le répertoire Bin de DevI/O. L'option d'installation qui ajoute ce répertoire au PATH permet de le lancer depuis n'importe quelle invite de commandes.
-   Une base **compilée** DevI/O 17.5 (fichier `Version.dvo` de version 2).

### Principe de fonctionnement

DecodeDB lit les fichiers de la base, sans jamais les modifier, et écrit un enregistrement par ligne sur la sortie standard. Chaque ligne commence par un **préfixe** indiquant le type d'objet, suivi du **rang** de l'enregistrement dans son fichier : ce rang est le numéro de l'objet, par lequel les autres objets y font référence.

Les valeurs affichées sont celles **enregistrées dans les fichiers** : configuration issue de la compilation par DevI/O Studio, et dernier état connu (valeurs, statuts, dates, contexte d'historique) écrit par le serveur DevI/O. Voir « D'où viennent les valeurs ».

## Utilisation

### Dossier de la base

DevI/O Studio compile la base dans le dossier `<NomProjet>_DB_BIN`, à côté du fichier projet `<NomProjet>.pro` (par exemple `C:\Program Files\DevIO\Data\Bases\MONPROJET\MONPROJET_DB_BIN`). C'est ce dossier, qui contient `Version.dvo`, `Equipment.dvo`, etc., qu'il faut passer à DecodeDB. Le serveur DevI/O utilise le dossier enregistré dans la valeur `PATH_BASE` de sa configuration (registre) ou passé par son argument `-BASE`.

### Syntaxe

```
decodedb [<dossier de la base>] [-eq <n>] [-eq <n>] ...
```

| Élément | Rôle |
|---|---|
| `<dossier de la base>` | Dossier `..._DB_BIN`. Sans dossier, les fichiers sont cherchés dans le dossier courant. Le chemin ne doit pas commencer par `-`. |
| `-eq <n>` | N'affiche que ce qui concerne l'équipement de numéro `<n>` (rang `eq<n>`). L'option peut être répétée pour plusieurs équipements. |

Il n'y a pas d'autre option, ni d'aide en ligne ; une option inconnue est ignorée sans message.

**Exemples :**

```
decodedb "C:\Program Files\DevIO\Data\Bases\MONPROJET\MONPROJET_DB_BIN" > base.txt
```

```
decodedb "C:\Program Files\DevIO\Data\Bases\MONPROJET\MONPROJET_DB_BIN" -eq 2 > equipement2.txt
```

**Attention** : placer le dossier **avant** `-eq`, ou toujours donner une valeur à `-eq`. Dans `decodedb -eq C:\...`, le chemin est pris comme numéro d'équipement (0) et la base est cherchée dans le dossier courant.

### Ordre d'affichage

Sans filtre, DecodeDB affiche d'abord la ligne `{Version 2 }`, puis les fichiers dans cet ordre :

1.  `Dictionnary.dvo` (`Dico`)
2.  `CanalInterface.dvo` (`ci`), `CanalParameters.dvo` (`cp`), `Board.dvo` (`board`), `Canal.dvo` (`ch`)
3.  `EquipmentInterface.dvo` (`ei`), `Equipment.dvo` (`eq`)
4.  `Block.dvo` (`bloc`)
5.  données d'E/S : `DataBool`, `DataByte`, `DataUnsignedChar`, `DataChar`, `DataUnsignedShort`, `DataShort`, `DataUnsignedInt`, `DataInt`, `DataUnsignedLong`, `DataLong`, `DataFloat`, `DataDouble`, `DataArray`, `DataStructure`, `DataString`
6.  `DataHistorical.dvo` (`histo`), `HistoLink.dvo` (`Hlink`), `DataFile.dvo` (`file`)
7.  variables internes : `DataPhysical` (`VPhy`), `DataLogical` (`VLog`), `DataCounters` (`VCpt`), `DataChronometers` (`VChr`)
8.  `Task.dvo` (`Task`), `DataAlarm.dvo` (`VAlarm`), `DataAlarmInstance.dvo` (`ALInstance`), `TriggerConnection.dvo` (`Clink`)

Un fichier absent est ignoré sans message.

### Filtre par équipement

Avec `-eq`, DecodeDB affiche :

-   l'équipement demandé (`eq<n>`) ;
-   les données, historiques (et leurs liens `Hlink`), fichiers, variables internes et alarmes rattachés à cet équipement ;
-   **tous** les blocs, tâches, instances d'alarmes et déclencheurs de connexion (ils ne sont pas filtrés) ;
-   **à la fin**, l'interface d'échanges de l'équipement (`ei`) puis les entrées du dictionnaire des objets affichés.

Les interfaces canal, paramètres de canal, cartes et canaux ne sont pas affichés.

**Remarque** : si le numéro ne correspond à aucun équipement, la fin de la sortie contient toutes les interfaces d'échanges et tout le dictionnaire.

## Interpréter le résultat

### Lire une ligne

Chaque enregistrement est écrit entre accolades : `{<préfixe><rang> <champs> }`. Les champs sont séparés par des espaces, les textes sont entre apostrophes (`'...'`), les structures imbriquées sont entre accolades (`{header ...}`, `{headerIO ...}`, `{time ...}`).

**Le rang est le numéro de l'objet.** `eq3` est l'équipement numéro 3 ; une donnée dont l'en-tête d'E/S commence par `3` appartient à cet équipement. Les références entre objets se lisent donc ainsi :

| Champ | Renvoie vers |
|---|---|
| numéro d'équipement (donnée, historique, variable) | `eq<n>` |
| numéro de bloc (donnée) | `bloc<n>` |
| numéro d'interface d'échanges (équipement) | `ei<n>` |
| numéro d'historique (lien d'historique) | `histo<n>` |
| handle (en-tête) | `Dico<n>` (pour le dictionnaire, le nombre après `Dico` est le handle) |

**Valeurs particulières :**

| Valeur | Signification |
|---|---|
| `4294967295` | « aucun » (par exemple donnée sans bloc, emplacement de canal inutilisé, équipement non connecté sur un canal, variable sans équipement) |
| `65535` | « aucun » pour un champ sur 16 bits (par exemple pas de masque d'alarme) |
| `''` (nom vide) | enregistrement vide : objet supprimé, ou emplacement réservé non utilisé |
| `0000000000000000`, `0x...` | pointeur ou handle Windows : adresse mémoire dans le serveur DevI/O, sans signification hors de celui-ci |

### Préfixes

| Préfixe | Fichier | Objet |
|---|---|---|
| `Version` | `Version.dvo` | Version de la base (2 en 17.5) |
| `Dico` | `Dictionnary.dvo` | Dictionnaire : nom, type et numéro de chaque objet |
| `ci` | `CanalInterface.dvo` | Interface canal |
| `cp` | `CanalParameters.dvo` | Paramètres de canal (liaison série) |
| `board` | `Board.dvo` | Carte |
| `ch` | `Canal.dvo` | Canal |
| `ei` | `EquipmentInterface.dvo` | Interface d'échanges |
| `eq` | `Equipment.dvo` | Équipement |
| `bloc` | `Block.dvo` | Bloc |
| `dataB`, `dataBY`, `dataUC`, `dataC`, `dataUS`, `dataS`, `dataUI`, `dataI`, `dataUL`, `dataL`, `dataF`, `dataD` | `DataBool.dvo` … `DataDouble.dvo` | Donnée d'E/S BOOL, BYTE, UCHAR, CHAR, USHORT, SHORT, UINT, INT, ULONG, LONG, FLOAT, DOUBLE |
| `dataAr`, `dataSu`, `dataSt` | `DataArray.dvo`, `DataStructure.dvo`, `DataString.dvo` | Donnée d'E/S tableau, structure, chaîne |
| `histo` | `DataHistorical.dvo` | Historique |
| `Hlink` | `HistoLink.dvo` | Lien d'historique (donnée enregistrée par un historique) |
| `file` | `DataFile.dvo` | Fichier d'équipement |
| `VPhy`, `VLog`, `VCpt`, `VChr` | `DataPhysical.dvo`, `DataLogical.dvo`, `DataCounters.dvo`, `DataChronometers.dvo` | Variable interne physique, logique, compteur, chronomètre |
| `VAlarm` | `DataAlarm.dvo` | Alarme |
| `ALInstance` | `DataAlarmInstance.dvo` | Instance d'alarme |
| `Task` | `Task.dvo` | Tâche planifiée |
| `Clink` | `TriggerConnection.dvo` | Déclencheur de connexion d'équipement |

### En-tête commun

Tous les objets, sauf le dictionnaire, les liens d'historique, les instances d'alarmes et les déclencheurs, commencent par :

`{header '<nom>' <handle> 0x<clients> <famille> <extension> <callback> <statut> {time ...} <liens de sortie> }`

| Champ | Signification |
|---|---|
| `'<nom>'` | Nom court de l'objet |
| `<handle>` | Handle DevI/O de l'objet, égal à son rang dans le dictionnaire (`Dico<handle>`). Les handles 0 à 4 sont réservés aux objets « nuls » du serveur. |
| `0x<clients>` | Masque des options et abonnements de l'objet, en hexadécimal (voir ci-dessous) |
| `<famille>` | Famille d'événements : 0 aucun événement, 253 alarme, 254 interne, 255 toujours ; autre valeur : famille choisie dans DevI/O Studio |
| `<extension>`, `<callback>`, `<liens de sortie>` | Pointeurs internes du serveur, sans signification ici |
| `<statut>` | Statut DevI/O de l'objet (voir [Statuts](../Annexes/statuts.md)) : pour une donnée, statut de la dernière mise à jour (0 = OK) |
| `{time ...}` | Date de la dernière mise à jour de la valeur ou du statut |

**Masque `0x<clients>`** (somme des valeurs suivantes) :

| Valeur | Signification |
|---|---|
| `0x1` | Démarrage à froid : la valeur est remise à 0 au démarrage du serveur |
| `0x2` | Démarrage avec la valeur par défaut |
| `0x4` | Utilisée par le langage (variables internes) |
| `0x8` | DDE |
| `0x10` | Publiée en OPC |
| `0x20` | Routage TCP/IP |
| `0x40` | Archivée |
| `0x80` | Déclencheur d'inhibition |
| `0x100` | Suspendue |
| `0x200` | Abonnement OPC UA |
| `0x400` | Enregistrée par un historique |
| `0x800` | Lue périodiquement |
| `0x2000` | Premier accès |
| `0x4000` | Déclencheur d'écriture |
| `0x8000` | Déclencheur de script |
| `0x10000` | Déclencheur de tâche |
| `0x20000` | SNMP |
| `0x40000` | Déclencheur de capture de contexte |
| `0x80000` | Donnée d'une capture de contexte |
| `0x100000` | Liens de sortie inhibés |
| `0x200000` | Écriture en cours |
| `0x400000` | Déclencheur de lecture |
| `0x800000` | Archivage temps réel |
| `0x1000000` | Déclencheur de connexion |
| `0x2000000` | Cycles périodiques actifs |
| `0x4000000` | `-OSET` se comporte comme `-OSEC` |
| `0x8000000` | Connexion automatique désactivée |
| `0x10000000` | Modification par un client signalée à l'interface d'échanges |

Sans `0x1` ni `0x2`, la valeur est conservée au démarrage (démarrage à chaud). Exemple : `0x2812` = `0x2000` + `0x800` + `0x10` + `0x2` (premier accès, lecture périodique, OPC, démarrage avec la valeur par défaut).

### En-tête d'E/S

Les blocs, données d'E/S, historiques et fichiers ont ensuite :

`{headerIO <équipement> <bloc> '<adresse>' '<paramètres>' <type d'E/S> <période> }`

| Champ | Signification |
|---|---|
| `<équipement>` | Numéro de l'équipement (`eq<n>`) |
| `<bloc>` | Numéro du bloc (`bloc<n>`) ; `4294967295` = hors bloc |
| `'<adresse>'`, `'<paramètres>'` | Adresse et paramètres saisis dans DevI/O Studio |
| `<type d'E/S>` | 0 Entrée, 1 Sortie, 2 Entrée/Sortie |
| `<période>` | Période de lecture ou d'écriture, en millisecondes ; 0 = pas de cycle |

### Données d'E/S

`{dataF<n> {header ...} {headerIO ...} <électrique> <physique> <delta> <référence> <défaut> <sous-échantillonnage> <décalage> {time ...} <facteur> <offset> }`

| Champ | Signification |
|---|---|
| `<électrique>` | Dernière valeur lue dans l'équipement (ou à écrire, pour une sortie) |
| `<physique>` | Valeur après l'équation de conversion. Avec une équation, la valeur est stockée en double et l'affichage n'est exact que pour `dataD`. |
| `<delta>`, `<référence>` | Bande morte : un changement n'est signalé que si l'écart entre la valeur et la référence dépasse le delta ; la référence est alors mise à jour. |
| `<défaut>` | Valeur par défaut. Elle est enregistrée en double : l'affichage n'est exact que pour `dataD` (pour `dataB`, il vaut toujours 0). |
| `<sous-échantillonnage>` | Sous-échantillonnage des historiques : 0 = aucun ; sinon, valeur = unité × 256 + pas, avec l'unité 0 seconde, 1 minute, 2 heure, 3 jour. Exemple : 261 = 1 × 256 + 5, soit toutes les 5 minutes. |
| `<décalage>` | Décalage du sous-échantillonnage, en minutes ; 65535 = calculé automatiquement |
| `{time ...}` | Date de la dernière valeur historique retenue par le sous-échantillonnage |
| `<facteur>`, `<offset>` | Mise à l'échelle |

Les données BOOL (`dataB`) s'arrêtent après la valeur par défaut. Les données chaîne (`dataSt`) et tableau (`dataAr`) affichent, à la place des valeurs, cinq blocs `{buffer <type d'élément> <longueur max> <longueur> 0x<adresse> }` (longueurs en octets) : **le contenu des chaînes et des tableaux n'est pas affiché**. Les structures (`dataSu`) n'affichent que leurs en-têtes.

### Équipement

`{eq<n> {header ...} <interface> <type de liaison> <timeout> <essais> '<adresse>' '<paramètres>' '<utilisateur>' '<mot de passe>' {channel ...} <canal en cours> <indice> <état> <6 compteurs> <contexte canal> '<contexte histo>' {time ...} {time ...} <services max> <services en cours> }`

| Champ | Signification |
|---|---|
| `<interface>` | Numéro de l'interface d'échanges (`ei<n>`) |
| `<type de liaison>` | 0 direct, 1 Ethernet, 2 RNIS, 3 RTC, 4 LS, 5 sans interface (non renseigné par DevI/O Studio : 0) |
| `<timeout>`, `<essais>` | Attente réponse (ms) et nombre d'essais |
| `'<adresse>'`, `'<paramètres>'`, `'<utilisateur>'`, `'<mot de passe>'` | Champs de l'équipement, tels qu'enregistrés |
| `{channel { '<adresse d'appel>' <paramètres canal> <canal> } ... }` | 16 emplacements de canal : adresse d'appel, numéro de paramètres de canal (`cp`), numéro de canal (`ch`) ; `4294967295` = emplacement inutilisé |
| `<canal en cours>` | Canal utilisé ; `4294967295` = non connecté |
| `<état>` | État de connexion (statut DevI/O) : 2 occupé, 14 déconnecté, 15 connecté, 36 temporisation, 41 équipement déconnecté, 42 équipement connecté, 51 en cours |
| `<6 compteurs>` | Historiques puis lectures temps réel en cours, terminés et incomplets depuis la dernière commande |
| `<services max>`, `<services en cours>` | Régulation du nombre de requêtes |

**Attention** : le mot de passe de l'équipement est affiché tel qu'il est enregistré dans la base. Relire la sortie avant de la transmettre.

### Interfaces, canaux et cartes

| Préfixe | Champs après l'en-tête |
|---|---|
| `ei` | `'<exécutable>'` ; trace écran (0/1) ; handle Windows ; numéro de carte ; `'<arguments>'` ; services max ; services en cours ; pointeur ; `'<esclaves>'` ; attente réponse par défaut (ms) ; nombre d'essais |
| `ci` | `'<exécutable>'` ; handle Windows ; `'<arguments>'` ; type de liaison (0 direct, 1 TCP/IP, 2 RNIS, 3 RTC, 4 LS, 5 aucune, 6 RAS) ; trace écran |
| `ch` | numéro d'interface canal (`ci`) ; handle Windows ; trace écran ; `'<arguments>'` ; numéro de carte ; numéro de paramètres (`cp`) ; `'<paramètres>'` ; `'<adresse>'` ; `'<adresse d'appel>'` ; puis `{ic0 ...}` à `{ic7 ...}` : interfaces d'échanges (`ei`) et paramètres destinataires des appels entrants |
| `cp` | `'<paramètres>'` ; vitesse (bauds) ; parité (0 aucune, 1 impaire, 2 paire, 3 mark, 4 space) ; bits de stop (0 = 1, 1 = 1,5, 2 = 2) ; bits de données ; délais ; contrôles de flux RTS, CTS, DSR, DTR ; options et caractères Xon/Xoff |
| `board` | `'<adresse>'` ; `'<paramètres>'` ; type (0 UC, 1 ARTIC IBM, 2 aucune) |
| `bloc` | `{headerIO ...}` du bloc ; nombre de données ; pointeur |

### Historiques et fichiers

`{histo<n> {header ...} {headerIO ...} {histo <commande> '<stockage>' '<adresse>' {time début} {time fin} '<contexte>' }}`

| Champ | Signification |
|---|---|
| `<commande>` | Dernière commande d'historique : 0 démarrage, 1 arrêt (codes de commande DevI/O) |
| `'<stockage>'` | Stockage défini dans DevI/O Studio |
| `'<adresse>'` | Adresse de l'historique dans l'équipement |
| `'<contexte>'` | Dernier contexte de lecture renvoyé par l'interface d'échanges (par exemple date ou rang du dernier enregistrement lu) : il sert de point de reprise à la lecture suivante |

`{Hlink<n> <historique> <type> <numéro> '<adresse de bloc>' '<adresse de donnée>' }` : la donnée de type `<type>` (code d'objet, voir « Dictionnaire ») et de numéro `<numéro>` est enregistrée par l'historique `histo<historique>`.

`{file<n> ... {file <commande> '<source>' '<adresse>' <taille> <position haute> <position basse> <dernier accès> }}` : fichier d'équipement.

### Variables internes

| Préfixe | Champs après l'en-tête |
|---|---|
| `VPhy` | numéro d'équipement ; valeur ; delta ; référence ; valeur par défaut |
| `VLog` | numéro d'équipement ; valeur ; référence ; valeur par défaut (0/1) |
| `VCpt` | numéro d'équipement ; front (0 montant, 1 descendant, 2 les deux) ; valeur ; puis valeur, delta, référence et valeur par défaut du totalisateur sans limite de durée |
| `VChr` | numéro d'équipement ; front de démarrage ; front d'arrêt ; valeur ; puis valeur, delta, référence et valeur par défaut du totalisateur sans limite de durée |

Les totaux par seconde, minute, heure, jour, semaine, mois et année des compteurs et chronomètres ne sont pas affichés.

### Alarmes

`{VAlarm<n> {header ...} <équipement> <valeur> <référence> <défaut> { <détail> } }`

| Champ du détail | Signification |
|---|---|
| type, numéro, handle de la source | Objet surveillé |
| état d'alarme | 0 alarme sur l'état 0, 1 sur l'état 1, −1 sur front |
| front montant, front descendant | 0/1 |
| acquittement, fin d'intervention | 1/1 acquittement avec fin d'intervention, 1/0 acquittement sans fin d'intervention, 0/−1 sans acquittement |
| borne inférieure, borne supérieure | Comparaison (0 aucune, 1 égal, 2 différent, 3 strict, 4 strict ou égal) suivie du seuil |
| opérateur | 0 aucun, 1 ET, 2 OU |
| type, numéro, handle du masque | 65535 4294967295 4294967295 = pas de masque |
| délais d'activation et de désactivation | Délais de l'alarme |
| `'<message actif>'`, `'<message inactif>'` | Textes de l'alarme |
| réinitialisation des instances | 0/1 |

`{ALInstance<n> <alarme> <instance> {time changement} <état> {time source} <valeur source> {time activation} }` : instance d'une alarme (`VAlarm<alarme>`). Les premiers enregistrements sont la première instance de chaque alarme, au même rang que l'alarme.

### Tâches et déclencheurs

`{Task<n> {header ...} <type> '<fichier>' '<arguments>' '<répertoire>' <contrôle> <synchrone> {daytime début} {daytime fin} <handle> <périodique> <fuseau> }`

| Champ | Signification |
|---|---|
| `<type>` | 1 programme Windows, 2 script, 3 inhibition, 4 lecture, 5 connexion |
| `{daytime {time ...} <jour> <mois> <année> <heure> <minute> <seconde> <jour de semaine> <semaine> }` | Planification de début et de fin (année 65535 = toutes) |
| `<fuseau>` | 0 heure GMT, 1 heure locale |

`{Clink<n> {objlnk <type origine> <numéro origine> <type destination> <numéro destination> } <essais> <intervalle> }` : déclencheur de connexion ; la destination est l'équipement (type 6), l'intervalle est en millisecondes.

### Dictionnaire

`{Dico<handle> '<nom>' <type> <numéro> <handle> }` : le dictionnaire associe chaque nom à un type d'objet et à son numéro dans le fichier de ce type.

| Type | Objet | Type | Objet |
|---|---|---|---|
| 0 | serveur | 18 | donnée FLOAT |
| 1 | interface canal | 19 | donnée DOUBLE |
| 2 | paramètres de canal | 20 | donnée tableau |
| 3 | carte | 21 | donnée structure |
| 4 | canal | 22 | donnée chaîne |
| 5 | interface d'échanges | 23 | date et heure d'équipement |
| 6 | équipement | 24 | historique |
| 7 | bloc | 25 | enregistrements d'historique |
| 8 | donnée BOOL | 26 | fichier |
| 9 | donnée BYTE | 27 | variable physique |
| 10 | donnée UCHAR | 28 | variable logique |
| 11 | donnée CHAR | 29 | compteur |
| 12 | donnée USHORT | 30 | chronomètre |
| 13 | donnée SHORT | 31 | tâche |
| 14 | donnée UINT | 32 | groupe |
| 15 | donnée INT | 33 | script |
| 16 | donnée ULONG | 34 | groupe de contexte |
| 17 | donnée LONG | 35 | alarme |

Exemple : `{Dico27 'TEMP_EAU' 18 12 27 }` désigne la donnée FLOAT numéro 12, c'est-à-dire la ligne `dataF12`.

### Dates

Les dates sont affichées `{time jj/mm/aaaa hh:mm:ss.mmm }`, converties à l'**heure locale du poste** qui exécute DecodeDB. Une date jamais renseignée (0) s'affiche le 01/01/1970 à 00:00 UTC, convertie en heure locale (par exemple `01:00:00.000` en France l'hiver). `{time ERROR ...}` indique une valeur qui n'est pas une date valide.

### D'où viennent les valeurs

| Fichiers | Contenu |
|---|---|
| Blocs, données d'E/S, historiques | Fichiers utilisés directement en mémoire par le serveur en fonctionnement : valeurs, statuts, dates et contextes d'historique sont les **derniers connus**, y compris pendant que le serveur tourne. |
| Équipements | État au dernier arrêt du serveur lancé avec `-PACM` ; sinon, état de la dernière compilation. L'état de connexion est remis à « déconnecté » à chaque démarrage. |
| Autres fichiers (interfaces, canaux, variables internes, alarmes, tâches…) | État au **dernier arrêt** du serveur (sauvegarde pour le démarrage à chaud), ou de la dernière compilation |

À la compilation, DevI/O Studio déplace l'ancienne base dans `<NomProjet>_DB_BIN_BAK` et, si la récupération des données est active (par défaut), reprend dans la nouvelle base les valeurs courantes des données, variables, alarmes, instances d'alarmes et contextes d'historique.

### Exemple commenté

Exemple fictif d'une donnée FLOAT :

```
{dataF12 {header 'TEMP_EAU' 27 0x2812 255 0000000000000000 0000000000000000 0 {time 09/12/2026 14:32:05.120 } 0000000000000000 } {headerIO 0 3 'R5' '' 0 5000 } 18.5 18.5 0.1 18.5 0 0 0 {time 01/01/1970 01:00:00.000 } 1 0 }
```

-   `dataF12` : donnée FLOAT numéro 12 ; son handle est 27 (`Dico27`).
-   `0x2812` : premier accès, lue périodiquement, publiée en OPC, démarrage avec la valeur par défaut ; `255` : événements toujours transmis.
-   statut `0`, dernière mise à jour le 09/12/2026 à 14:32:05.
-   `{headerIO 0 3 'R5' '' 0 5000 }` : équipement `eq0`, bloc `bloc3`, adresse `R5`, sans paramètre, Entrée, lue toutes les 5000 ms.
-   valeurs : électrique 18,5, physique 18,5, bande morte 0,1 autour de la référence 18,5 ; pas de sous-échantillonnage d'historique.

## Détails techniques

-   **Contrôle de version.** DecodeDB lit d'abord `Version.dvo`. Si la version n'est pas 2, il affiche `****ERROR: incorrect DB version. Expected: 2` et s'arrête. Si `Version.dvo` est absent, aucun contrôle n'est fait.
-   **Fichiers non décodés.** `DataDayTime`, `Group`, `Script` et `Context` ne sont pas affichés. `Description`, `DictionnaryEq`, `OutputLink`, `Inhibition`, `TriggerRead`, `EquationLink`, `TaskLink`, `Grouplink`, `ContextLink`, `Interpole`, `Abaque` et `Algorithm` ne sont pas lus.
-   **Champs non affichés.** Les masques de clients étendus et d'archives de l'en-tête, le contenu des chaînes et tableaux, les totaux périodiques des compteurs et chronomètres, et les bornes variables des alarmes ne sont pas affichés.
-   **Format 64 bits.** Les fichiers de base DevI/O 17.5 sont au format 64 bits ; `decodedb.exe` livré est une application 64 bits.
-   **Lecture seule.** DecodeDB ouvre les fichiers en lecture seule ; il peut être utilisé pendant que le serveur fonctionne.
-   **Code retour.** 0, sauf erreur de version (−1). Un dossier inexistant ne produit aucune sortie et renvoie 0.

## FAQ et dépannage

### Problèmes courants

**DecodeDB n'affiche rien.**
Le dossier est inexistant ou ne contient pas de fichiers `.dvo`. Vérifier le chemin (dossier `..._DB_BIN`, entre guillemets s'il contient des espaces) et qu'il est placé avant `-eq`.

**Le message `****ERROR: incorrect DB version. Expected: 2` s'affiche.**
La base n'est pas au format DevI/O 17.5. Utiliser le DecodeDB de la version de DevI/O correspondante, ou recompiler la base avec DevI/O Studio 17.5.

**Les valeurs sont incohérentes (noms vides, dates `{time ERROR ...}`, nombres très grands).**
La base n'a pas de `Version.dvo` (base d'une version antérieure) ou n'est pas au même format que DecodeDB : les enregistrements sont alors mal découpés. Utiliser le DecodeDB de la version de DevI/O qui a produit la base.

**Une donnée n'apparaît pas.**
Rechercher son nom dans les lignes `Dico` : le type et le numéro indiquent la ligne à consulter. Avec `-eq`, seules les données de l'équipement demandé sont affichées.

**La valeur par défaut affichée est 0 alors qu'une valeur est saisie dans DevI/O Studio.**
La valeur par défaut est enregistrée en double : elle n'est affichée correctement que pour les données DOUBLE (`dataD`).

**Comment trouver toutes les données d'un équipement ?**
Utiliser `-eq <n>`, `<n>` étant le rang de l'équipement (`eq<n>`), retrouvé dans le dictionnaire (type 6).

### Conseils

-   Rediriger la sortie vers un fichier (`> base.txt`) et la consulter avec un éditeur de texte.
-   Avant de transmettre la sortie au support, vérifier les mots de passe d'équipement qu'elle contient.

## Annexes et références utiles

-   [Statuts DevI/O](../Annexes/statuts.md)
-   [ChangeDB](ChangeDB.md)
