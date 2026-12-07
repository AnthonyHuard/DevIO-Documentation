---
module: Modbus
version: '2.0'
executable: DevIOIEModbus.exe
kit: setup_DevIOIEModbus
famille: à valider
revisions:
  - date: 2024-03
    auteur: TECHNILOG
    modification: Mise à jour majeure du document
    version: '1.0'
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; options vérifiées sur DevI/O 17.5
    version: '2.0'
---

# DevIOIEModbus

## Introduction

L'interface d'échanges **DevIOIEModbus** met en œuvre le protocole **Modbus** dans DevI/O. Elle dialogue en maître (client) avec des équipements Modbus esclaves (serveurs), en Modbus TCP ou en Modbus RTU, et répond en esclave aux requêtes d'un maître Modbus qui appelle DevI/O.

Cette interface permet :

-   la lecture et l'écriture unitaires de bits et de mots ;
-   la lecture et l'écriture de blocs de bits ou de mots, avec éclatement du bloc en données de tout format ;
-   le choix de l'ordre des mots pour les données sur plusieurs mots (réels, doubles mots) ;
-   l'envoi de requêtes de diagnostic (fonction 8) ;
-   la réponse, en esclave, aux requêtes d'un maître Modbus (appel entrant) ;
-   la lecture d'historiques sous forme de fichiers texte sur un serveur FTP (non opérationnelle en version 17.5, voir « Historiques et alarmes »).

**Compatibilité et fonctions supportées :**

| Fonction | Support |
|---|:---:|
| Modbus TCP, maître | x |
| Modbus RTU, maître | x |
| Réponse en esclave à un maître Modbus (appel entrant) | x |
| Lecture de bits et de mots (fonctions 1, 2, 3, 4) | x |
| Écriture de bits et de mots (fonctions 5, 6, 15, 16) | x |
| Diagnostic (fonction 8) | x |
| Historiques par FTP | non opérationnel en 17.5 |
| Autodécouverte | |

**Prérequis :**

-   Le kit `setup_DevIOIEModbus` installe dans le répertoire Bin de DevI/O :
    -   `DevIOIEModbus.exe` : l'interface d'échanges ;
    -   `DevIOIEDLLModbusTCPIP.dll` : bibliothèque de liaison Modbus TCP (`-DLL TCPIP`, par défaut) ;
    -   `DevIOIEDLLModbusRTUMaster.dll` : bibliothèque de liaison Modbus RTU maître (`-DLL RTUMaster`) ;
    -   `libcurl.dll` : transferts FTP des historiques (`-HASFTP`).
-   La bibliothèque de liaison est chargée depuis le répertoire Bin de DevI/O et doit être signée : sinon, l'interface affiche « Modbus layer ... not signed or invalid certificate » et son initialisation est interrompue.
-   Une interface canal et un canal pour joindre chaque équipement : les trames Modbus sont émises et reçues sur le canal associé à l'équipement. L'exemple de ce document utilise l'interface canal DevIOICSocket (Modbus TCP).

### Principe de fonctionnement

**Connexion** : à la connexion d'un équipement, l'interface lit ses paramètres (`-MOD`, `-ONE`, `-NDE`, `-ADDR`, `-NET`) ; aucun échange Modbus n'a lieu à la connexion. Une adresse `-MOD` égale à 0 fait échouer la connexion.

**Lecture et écriture** : chaque lecture ou écriture d'un bloc ou d'une donnée unitaire donne lieu à une requête Modbus, dont le code fonction dépend de la lettre de l'adresse et du sens de l'accès (voir « Blocs et données »). Par défaut, chaque demande est émise dès sa réception, plusieurs demandes pouvant être en cours pour un même équipement ; avec l'argument `-1`, les demandes d'un équipement sont traitées une par une. Une écriture périodique sur un bloc ou une donnée de type Entrée/Sortie n'émet aucune trame : seule la lecture est effectuée pour ces objets.

**Répétitions** : en Modbus TCP, sans réponse dans le délai « Attente réponse » de l'équipement, la requête est réémise ; le nombre de reprises de l'équipement fixe le nombre total d'émissions. Au-delà, les données concernées passent au statut `DEVIO_MAX_ECHANGES` (16).

**Erreurs** :

-   réponse d'exception de l'équipement : le message « Modbus error (`<code>`): `<texte>` » est tracé et les données passent au statut `DEVIO_NO_OK` (1) ;
-   erreur de communication en lecture (par exemple absence de réponse après les reprises) : les données prennent le statut d'erreur et l'interface demande au serveur DevI/O la déconnexion de l'équipement, sauf si le paramètre `-NDE` est présent sur l'équipement ;
-   erreur de communication en écriture : les données prennent le statut d'erreur, sans demande de déconnexion.

**Déconnexion non sollicitée** : lorsque le canal signale la perte de la liaison, l'interface demande au serveur DevI/O la déconnexion de l'équipement. Les requêtes en cours se terminent en erreur et, jusqu'à la déconnexion, les nouvelles demandes de lecture ou d'écriture sont annulées (statut `DEVIO_MAX_ECHANGES`).

**Appels entrants** : lorsqu'un maître Modbus se connecte à DevI/O, l'interface demande au serveur DevI/O la connexion non sollicitée de l'équipement correspondant à l'adresse d'appel (ou son rappel avec l'argument `-CB`), puis répond en esclave aux requêtes de ce maître (voir « Requêtes reçues d'un maître Modbus »).

## Configuration

Les paramètres communs à toutes les interfaces d'échanges (synchronisation, groupes de lecture, écriture unitaire, etc.) sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 1. Déclaration de l'interface d'échanges (`IE_MODBUS`)

**Étapes :**

1.  Ouvrir le projet avec **DevI/O Studio**.
2.  Basculer le projet en **lecture/écriture**.
3.  Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échanges**.
4.  Choisir l'exécutable `DevIOIEModbus.exe` et renseigner les arguments.

**Propriétés de l'interface :**

-   **Exécutable** : `DevIOIEModbus.exe`.
-   **Argument(s)** : arguments du tableau ci-dessous, séparés par des espaces (par exemple `-DLL TCPIP -LOG`).
-   **Attente réponse par défaut, Nb reprises** : utilisés en Modbus TCP pour un équipement entrant non encore connecté ; un équipement connecté utilise ses propres valeurs.
-   **Trace (Écran)** : affiche les messages de trace de l'interface (voir « Diagnostic »).

**Remarque** : l'argument `-DLL` est facultatif : sans lui, l'interface utilise Modbus TCP. Les arguments traités par le serveur DevI/O pour toutes les interfaces (par exemple `-NOP`) sont décrits dans la page des paramètres communs.

#### Arguments de l'interface d'échanges

| Option | Description | Valeur par défaut |
|---|---|---|
| `-1` | Mode séquentiel : les demandes adressées à un même équipement sont mises en file et traitées une par une. Par défaut, chaque demande est émise dès sa réception et plusieurs demandes peuvent être en cours simultanément pour un même équipement. | sans valeur |
| `-CB` | Sur appel entrant, demande au serveur DevI/O le rappel de l'équipement au lieu d'une connexion non sollicitée. Les requêtes Modbus reçues d'un équipement entrant non encore identifié ne sont alors pas traitées. | sans valeur |
| `-DLL` | Bibliothèque de liaison Modbus : l'interface charge `DevIOIEDLLModbus<valeur>.dll` depuis le répertoire Bin de DevI/O. Valeurs possibles avec les bibliothèques livrées par le kit : `TCPIP` (Modbus TCP, valeur par défaut) et `RTUMaster` (Modbus RTU maître). La bibliothèque doit être signée, sinon l'initialisation de l'interface est interrompue. | `TCPIP` |
| `-FFR` | Historiques FTP : interdit la réutilisation d'une connexion FTP après un transfert. | sans valeur |
| `-FMC` | Historiques FTP : nombre maximum de connexions FTP conservées ouvertes ; -1 laisse la valeur de la bibliothèque FTP. En version 17.5, l'effet de ce réglage n'est pas garanti. Ne pas écrire `-FMC -1` : la chaîne `-1` serait aussi reconnue comme l'argument `-1`. | -1 |
| `-FUFA` | Historiques FTP : ouvre une nouvelle connexion FTP pour chaque lecture d'historique. | sans valeur |
| `-FUFF` | Historiques FTP : ouvre une nouvelle connexion FTP pour le premier historique lu depuis la connexion de l'équipement. | sans valeur |
| `-HASFTP` | Active la lecture des historiques par FTP (bibliothèque `libcurl.dll`). Sans cet argument, les paramètres FTP des équipements (`-ADDR`, `-NET`) sont ignorés. | sans valeur |
| `-LOG` | Enregistre les messages de trace de l'interface dans un fichier journal portant le nom interne de l'interface, dans le répertoire des journaux DevI/O. | sans valeur |
| `-ONE` | Adressage à partir de 1 : l'adresse Modbus émise est l'adresse configurée diminuée de 1 (blocs et données unitaires, sauf diagnostic `G`) et une adresse 0 est refusée (« Illegal null base address for `-ONE` »). Pour une requête reçue d'un maître, l'adresse reçue est augmentée de 1. Placé sur l'interface, s'applique à tous ses équipements. Également accepté au niveau : Équipement. | sans valeur |
| `-USEADR` | Sans effet en version 17.5 : sa présence est seulement indiquée dans les traces au démarrage (« Use address : Yes/No »). | sans valeur |
| `-TFLOW` | Modbus RTU (`-DLL RTUMaster`) uniquement : délai inter-caractères en millisecondes au-delà duquel une trame reçue est considérée comme terminée. Le paramètre de l'équipement est utilisé s'il est présent et différent de 50, sinon l'argument de l'interface. Valeur séparée de la clé par un seul espace. | 50 |
| `-WAIT` | Modbus RTU (`-DLL RTUMaster`) uniquement : temporisation en millisecondes après chaque échange avec un équipement, avant l'échange suivant sur le canal (0 : pas d'attente). Valeur séparée de la clé par un seul espace. | 0 |
| `-WSLAVE` | Modbus RTU (`-DLL RTUMaster`) uniquement : temporisation en millisecondes entre un dialogue où l'interface répond en esclave et la reprise du dialogue maître (0 : pas d'attente). Valeur séparée de la clé par un seul espace. | 50 |

### 2. Déclaration du modèle d'équipement

**Propriétés de l'équipement :**

-   **Adresse** : chaîne libre et unique. L'interface ne l'analyse pas : l'adresse Modbus de l'équipement est donnée par le paramètre `-MOD`.
-   **Paramètres** : paramètres du tableau ci-dessous, séparés par des espaces (par exemple `-MOD 1 -ONE`).
-   **Attente réponse, Nb reprises** : délai de réponse et nombre d'émissions d'une requête.
-   **Utilisateur et mot de passe** : identifiants FTP pour la lecture des historiques.
-   **Canaux** : canal de communication et adresse d'appel de l'équipement, au format de l'interface canal utilisée. Pour une interface canal TCP/IP, renseigner l'adresse IP et le port TCP de l'équipement (502 dans l'exemple de ce document).

L'adresse Modbus vaut 255 si `-MOD` est absent. La valeur 0, adresse de diffusion Modbus, est refusée.

**Remarque** : `-AUTOCNX` (connexion automatique de l'équipement), souvent placé dans les paramètres de l'équipement, est traité par le serveur DevI/O et non par l'interface Modbus : voir la page des paramètres communs.

#### Arguments de l'équipement

| Option | Description | Valeur par défaut |
|---|---|---|
| `-ADDR` | Historiques FTP : adresse IPv4 (notation pointée) combinée avec l'adresse IP de l'équipement selon `-NET` pour former l'adresse du serveur FTP. L'utilisateur et le mot de passe de l'équipement servent alors d'identifiants FTP. | aucune |
| `-MOD` | Adresse Modbus de l'équipement (identifiant d'unité en Modbus TCP, adresse d'esclave en RTU), placée dans toutes les requêtes. La valeur 0 (diffusion) est refusée : la connexion échoue avec le message « Bad equipment modbus address ». Une requête reçue d'un maître avec une autre adresse est rejetée (exception 02). | 255 |
| `-NDE` | Ne pas déconnecter sur erreur : une erreur de communication lors d'une lecture (par exemple absence de réponse après les reprises) ne provoque pas de demande de déconnexion de l'équipement. Sans ce paramètre, l'interface demande au serveur la déconnexion de l'équipement. | sans valeur |
| `-NET` | Historiques FTP : nombre de bits (0 à 32) de l'adresse IP de l'équipement conservés pour former l'adresse du serveur FTP, les bits restants étant pris dans `-ADDR`. Pris en compte seulement avec `-ADDR` et l'argument `-HASFTP` de l'interface. | aucune |
| `-ONE` | Adressage à partir de 1 : l'adresse Modbus émise est l'adresse configurée diminuée de 1 (blocs et données unitaires, sauf diagnostic `G`) et une adresse 0 est refusée (« Illegal null base address for `-ONE` »). Pour une requête reçue d'un maître, l'adresse reçue est augmentée de 1. Placé sur l'interface, s'applique à tous ses équipements. Également accepté au niveau : Interface. | sans valeur |
| `-TFLOW` | Modbus RTU (`-DLL RTUMaster`) uniquement : délai inter-caractères en millisecondes au-delà duquel une trame reçue est considérée comme terminée. Le paramètre de l'équipement est utilisé s'il est présent et différent de 50, sinon l'argument de l'interface. Valeur séparée de la clé par un seul espace. | 50 |

### 3. Blocs et données

**Objets Modbus et codes fonction** : la lettre de l'adresse d'un bloc ou d'une donnée unitaire désigne le type d'objet Modbus ; le code fonction émis dépend en outre du sens de l'accès.

| Lettre | Objets Modbus | Lecture | Écriture unitaire | Écriture de bloc |
|---|---|---|---|---|
| `C` | Bits de sortie (*coils*) | 1 | 5 | 15 |
| `D` | Bits d'entrée (*discrete inputs*) | 2 | refusée | refusée |
| `H` | Mots de sortie (*holding registers*) | 3 | 6 | 16 |
| `I` | Mots d'entrée (*input registers*) | 4 | refusée | refusée |
| `G` | Diagnostic | 8 (bloc seulement) | refusée | 8 (bloc seulement) |

Une adresse refusée ou incohérente donne le statut `DEVIO_BAD_CONFIG` (13) aux données concernées.

**Adresse d'un bloc** :

```
<lettre><adresse Modbus>/<quantité>
```

-   `<lettre>` : `C`, `D`, `H`, `I` ou `G` ;
-   `<adresse Modbus>` : adresse du premier objet (diminuée de 1 à l'émission si `-ONE` est actif) ;
-   `<quantité>` : nombre d'objets consécutifs (bits pour `C` et `D`, mots pour `H` et `I`).

Exemples : `C1000/45` (45 bits de sortie à partir du bit 1000), `H0/16` (16 mots de sortie à partir du mot 0), `I100/70` (70 mots d'entrée à partir du mot 100).

Les blocs `D` et `I` ne peuvent être que lus : une demande d'écriture sur ces blocs est refusée.

La quantité n'est pas contrôlée par l'interface : elle doit respecter les limites du protocole Modbus, soit 2000 bits en lecture de bits, 125 mots en lecture de mots et 123 mots en écriture de mots. Les données à écrire dans un bloc sont limitées à 247 octets.

**Forme numérique** : si l'adresse commence par un chiffre, elle est lue comme `<code fonction><séparateur><adresse Modbus>/<quantité>` (séparateur : un caractère quelconque, par exemple `3:0/16`). Le code fonction indiqué est alors émis tel quel, en lecture comme en écriture.

**Adresse d'une donnée dans un bloc** : l'adresse situe la donnée dans les octets de données du message, les rangs étant comptés à partir de 0 depuis le début du bloc, quelle que soit l'adresse Modbus du bloc :

```
[<élément><rang>]
[<élément><rang>/<numéro de bit>]
[<élément><rang>/<numéro de bit>/<nombre de bits>]
```

| `<élément>` | Taille de l'élément | Position du premier octet |
|---|---|---|
| `B` ou absent | 1 octet | `<rang>` |
| `W` | 1 mot (2 octets) | 2 × `<rang>` |
| `D` | 2 mots (4 octets) | 4 × `<rang>` |

Le champ **Format** de la donnée détermine le nombre d'éléments occupés : une donnée FLOAT ou ULONG d'adresse `[W2]` occupe les mots 2 et 3 du bloc. Le numéro de bit est compté à partir du bit de poids faible de l'élément ; la forme à trois champs extrait `<nombre de bits>` bits à partir de ce bit.

-   Bloc de mots (`H`, `I`) : utiliser l'élément `W`, par exemple `[W3]` pour le quatrième mot ou `[W0/15]` pour le bit de poids fort du premier mot. Chaque mot est lu poids fort en tête.
-   Bloc de bits (`C`, `D`) : les bits sont regroupés par octets dans le message ; `[<n>/<b>]` désigne le bit 8 × `<n>` + `<b>` du bloc, par exemple `[1/0]` pour le neuvième bit. Des données de format quelconque peuvent être extraites des octets ainsi formés, si le bloc contient assez de bits.

**Attention** : sans élément (ou avec `B`) et sans le mot-clé `MOTO`, une donnée sur plusieurs octets est assemblée avec le premier octet en poids faible, contrairement à l'ordre des octets Modbus. Dans un bloc de mots, adresser les données numériques avec `W` ou `D` (voir « Ordre des mots »).

**Donnée unitaire** (hors bloc) : l'adresse est de la forme `<lettre><adresse Modbus>`, sans quantité, par exemple `C1000` (bit de sortie 1000) ou `H0` (mot de sortie 0). La forme numérique `<code fonction><séparateur><adresse Modbus>` est également acceptée. Le type de la donnée doit correspondre à l'objet accédé :

| Lettre | Types acceptés | Lecture | Écriture |
|---|---|---|---|
| `C` | BOOL | fonction 1 | fonction 5 |
| `D` | BOOL | fonction 2 | refusée |
| `H` | SHORT, USHORT | fonction 3 | fonction 6 |
| `I` | SHORT, USHORT | fonction 4 | refusée |

Le mécanisme d'éclatement des blocs ne s'applique pas aux données unitaires ; une adresse unitaire comportant une quantité est refusée.

**Remarque** : DevI/O Studio ajoute au champ Paramètres des blocs un paramètre `-BTYPE` selon le type de bloc choisi ; ce paramètre n'est pas utilisé par l'interface : seule l'adresse du bloc détermine la fonction Modbus.

#### Arguments des blocs

| Option | Description | Valeur par défaut |
|---|---|---|
| `-SINGLEWRITE` | Écriture unitaire dans un bloc Sortie ou Entrée/Sortie : quand une demande d'écriture du bloc ne porte que sur une donnée, seule cette donnée est écrite (fonction 5 pour un BOOL d'un bloc `C`, fonction 6 pour un SHORT/USHORT d'un bloc `H` de plus d'un mot, fonction 16 pour un type sur 2 ou 4 mots d'un bloc `H`). Une donnée non éligible (par exemple un BOOL dans un bloc `H`) est alors refusée avec le statut `DEVIO_BAD_CONFIG` (13). Voir « Écriture unitaire dans un bloc » dans les détails techniques. | — |

#### Paramètres des données

| Option | Description | Valeur par défaut |
|---|---|---|
| `MOTO` | Mot-clé du champ Paramètres de la donnée : inverse l'ordre des éléments (mots) d'une donnée sur plusieurs mots, le premier mot devenant le poids fort. Sans ce mot-clé, le premier mot est le poids faible (adresse avec l'élément `W`). Mot-clé sans tiret, recherché tel quel. | — |

### 4. Historiques et alarmes

La lecture des historiques nécessite l'argument `-HASFTP` sur l'interface et les paramètres `-ADDR` et `-NET` sur l'équipement. L'adresse du serveur FTP est calculée à partir de l'adresse IPv4 de l'équipement et de ces deux paramètres ; l'utilisateur et le mot de passe de l'équipement servent d'identifiants FTP.

**Attention** : en version 17.5, la lecture des historiques par FTP n'aboutit pas : toute lecture d'historique se termine par le message « Invalid equipment call address. Only numerical IPV4 addresses are supported » et le statut `DEVIO_BAD_CONFIG` (13).

Le fonctionnement prévu est le suivant :

-   le chemin du fichier de l'historique sur l'équipement désigne le ou les fichiers sur le serveur FTP, à partir de la racine du serveur ; les caractères génériques sont acceptés ;
-   pendant le transfert, l'interface envoie environ toutes les 5 secondes une lecture d'un mot de sortie à l'adresse 1 (fonction 3) pour maintenir la liaison Modbus ;
-   l'adresse des données de l'historique est de la forme `[<bloc>][<variable>]` : `<variable>` est le nom recherché dans le fichier, `<bloc>` est recopié comme adresse de bloc des enregistrements ; une donnée dont l'adresse n'a pas cette forme est ignorée ;
-   seules les lignes postérieures à la dernière date traitée sont enregistrées ; cette date est conservée dans le contexte de l'historique au format `AAAA-MM-JJ hh:mm:ss` ;
-   avec `-DEL`, les fichiers lus sont supprimés du serveur FTP.

Format des fichiers :

-   une ligne par date, la première colonne contenant la date et l'heure, les colonnes étant séparées par `-SEP` (virgule par défaut) ;
-   avec `-HEAD`, la première ligne donne, à partir de la deuxième colonne, le nom des variables de chaque colonne ; sans `-HEAD`, chaque ligne contient, après la date, une suite de couples nom de variable, valeur ;
-   formats de date acceptés : `AAAA-MM-JJ hh:mm:ss` (suivi éventuellement de `AM` ou `PM`), `JJ/MM/AAAA hh:mm:ss`, `JJ <mois> AAAA hh:mm:ss` avec un mois abrégé ou complet en anglais (`Jan`, `January`…) ou en français (`janv.`, `janvier`…).

#### Paramètres des historiques

| Option | Description | Valeur par défaut |
|---|---|---|
| `-ALARMS` | Les enregistrements d'historique produits sont de type alarme au lieu de mesure. | sans valeur |
| `-DEC` | Séparateur décimal des valeurs : une valeur qui le contient est lue comme un nombre réel, sinon comme un entier. | `.` |
| `-DEL` | Après traitement, supprime sur le serveur FTP les fichiers lus (commandes FTP DELE). | sans valeur |
| `-HEAD` | La première ligne de chaque fichier donne les noms des variables (une colonne par variable après la date). Sans ce paramètre, chaque ligne alterne nom de variable et valeur après la date. | sans valeur |
| `-RNT` | Chemin de renommage des fichiers après traitement : accepté mais sans effet en version 17.5, aucun renommage n'est effectué. | aucune |
| `-SEP` | Séparateur de colonnes des fichiers d'historique. | `,` |

### 5. Autodécouverte et fichier d'import XML

L'interface ne prend pas en charge l'autodécouverte. Elle ne traite que les demandes d'initialisation, de connexion et de déconnexion d'équipement, de lecture, d'écriture, de lecture d'historique et d'arrêt : toute autre demande est refusée avec le statut `DEVIO_NOT_SUPPORTED` (5) et provoque l'arrêt de l'interface.

**Fichier d'import XML** : pour importer une configuration, déposer un fichier XML dans le répertoire d'échange XML du projet, `..\Data\Base\<projet>_DB_BIN_XML\Update\Request`.

L'exemple ci-dessous déclare un équipement Modbus TCP lu par deux blocs, l'un de 50 mots de sortie, l'autre de 50 bits de sortie, avec écriture unitaire :

| Objet | Champ | Valeur |
|---|---|---|
| Interface d'échanges | Argument(s) | `-LOG -DLL TCPIP -ONE` |
| Équipement | Paramètres | `-AUTOCNX -MOD 255` |
| Équipement | Adresse d'appel (canal) | `-TCP S localhost 502` |
| Bloc REGISTRES | Adresse / Paramètres | `H1/50` / `-SINGLEWRITE` |
| Donnée REGISTRE1 (USHORT) | Adresse | `[W0]` (mot Modbus 0, `-ONE` étant actif) |
| Bloc BOOLEENS | Adresse / Paramètres | `C1/50` / `-SINGLEWRITE` |
| Donnée BOOLEEN1 (BOOL) | Adresse | `[0/0]` (bit Modbus 0) |

```xml
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<DevioDbUpdate DevIO="17.5.16008" DLL="1.0" DateTime="2026/04/13 14:16:11" ResultatDecouverte="11">
  <IE Mnemonic="IE_Modbus" Description="" Program="DevIOIEModbus.exe" Arguments="-LOG -DLL TCPIP -ONE" Services="3" Trace="1" Timeout="5000" Retries="3" Event="5" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0"/>
  <IC Mnemonic="IC_Socket" Description="" Program="DevIOICSocket.exe" Arguments="" LinkType="1" Event="1" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
    <Channel Mnemonic="Canal_TCP" Description="" Address="Canal_TCP" Parameters="" Arguments="-LOG" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
      <In Interface="IE_Modbus" Parameters="" ResultatDecouverte="0"/>
    </Channel>
  </IC>
  <Device Mnemonic="Test" Address="Test" Modele="Test" NumeroTelephone="localhost:502" ResultatDecouverte="11">
    <DeviceParameters Description="" Parameters="-AUTOCNX -MOD 255" Timeout="5000" Retries="3" Event="6" OPC="1" Archive="0" LastValue="0" SNMP="0"/>
    <Parameters>
      <Connection Channel="Canal_TCP" Parameters="_CParam_NULL" DeviceCall="-TCP S localhost 502" ResultatDecouverte="0"/>
    </Parameters>
    <NoBlocks/>
    <AllBlocks>
      <Blocks Mnemonic="REGISTRES" Description="" Event="7" OPC="1" Archive="0" LastValue="0" Address="H1/50" Parameters="-SINGLEWRITE" Periodicity="2000" IOType="2" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0">
        <IO Mnemonic="REGISTRE1" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W0]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
        <IO Mnemonic="REGISTRE2" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W1]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
      </Blocks>
      <Blocks Mnemonic="BOOLEENS" Description="" Event="7" OPC="1" Archive="0" LastValue="0" Address="C1/50" Parameters="-SINGLEWRITE" Periodicity="2000" IOType="2" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0">
        <IO Mnemonic="BOOLEEN1" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/0]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
        <IO Mnemonic="BOOLEEN2" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/1]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
      </Blocks>
    </AllBlocks>
  </Device>
</DevioDbUpdate>
```

**Remarque** : dans cet exemple, `Type="12"` et `Type="8"` correspondent aux formats USHORT et BOOL.

## Détails techniques

### Option `-ONE`

Placée dans les arguments de l'interface d'échanges ou dans les paramètres d'un équipement, l'option `-ONE` numérote les objets Modbus à partir de **1** (pour tous les équipements de l'interface si elle est placée sur l'interface) : l'adresse émise est l'adresse configurée diminuée de 1, pour les blocs comme pour les données unitaires, sauf pour le diagnostic `G`. Une adresse 0 est alors refusée (« Illegal null base address for -ONE »). Pour une requête reçue d'un maître Modbus, l'adresse reçue est augmentée de 1. Sans `-ONE`, l'interface émet directement les adresses configurées.

### Notion de bloc

Un **bloc** correspond à un message échangé avec l'équipement : la lecture ou l'écriture (synchrone ou asynchrone) d'une donnée du bloc lit ou écrit toutes les données du bloc en un seul message. Pour préparer des valeurs sans déclencher d'échange, écrire ou lire la valeur en mémoire.

### Ordre des mots

Modbus transmet chaque mot poids fort en tête, mais ne fixe pas l'ordre des mots d'une donnée sur plusieurs mots (réels, doubles mots) :

-   pour une donnée adressée avec l'élément `W`, le premier mot est par défaut le poids faible (convention « INTEL ») ;
-   le mot-clé `MOTO` dans le champ **Paramètres** de la donnée place le premier mot en poids fort (convention « MOTOROLA ») ;
-   avec l'élément `D`, chaque double mot est lu poids fort en tête.

### Écriture unitaire dans un bloc (`-SINGLEWRITE`)

Quand le champ **Paramètres** du bloc contient `-SINGLEWRITE` et qu'une demande d'écriture du bloc (Sortie ou Entrée/Sortie) ne porte que sur une donnée, l'interface écrit seulement cette donnée :

| Bloc | Type de la donnée | Adresse de la donnée | Fonction émise | Adresse Modbus écrite |
|---|---|---|---|---|
| `C<a>/<q>` | BOOL | `[<n>/<b>]` | 5 | `<a>` + 8 × `<n>` + `<b>` |
| `H<a>/<q>` | SHORT, USHORT | `[W<n>]` (ou `[D<n>]`, `[B<n>]`, `[<n>]` alignée sur un mot) | 6 (refusée si `<q>` vaut 1) | `<a>` + rang du mot |
| `H<a>/<q>` | INT, UINT, LONG, ULONG, FLOAT | idem | 16 sur 2 mots | `<a>` + rang du mot |
| `H<a>/<q>` | DOUBLE | idem | 16 sur 4 mots | `<a>` + rang du mot |

L'adresse Modbus écrite est diminuée de 1 si `-ONE` est actif. Dans ce mode, le mot-clé `MOTO` de la donnée inverse l'ordre des mots écrits. Toute autre combinaison (par exemple un BOOL dans un bloc `H`, ou une adresse en octets qui ne tombe pas sur un début de mot) est refusée avec le statut `DEVIO_BAD_CONFIG` (13). Les demandes portant sur plusieurs données écrivent le bloc entier.

### Bloc de diagnostic

L'adresse `G<sous-fonction>/<quantité>` émet la fonction 8 avec la sous-fonction indiquée, suivie des valeurs des données du bloc. La quantité est obligatoire dans l'adresse mais n'est pas transmise, et `-ONE` ne s'applique pas. Les données de la réponse sont décodées à partir de l'octet qui suit la sous-fonction.

### Bibliothèques de liaison

**Modbus TCP (`-DLL TCPIP`)** : chaque requête est précédée de l'en-tête MBAP (identifiant de transaction incrémenté à chaque requête, identifiant de protocole 0, longueur, identifiant d'unité égal à l'adresse `-MOD` de l'équipement). Les réponses sont associées aux requêtes par l'identifiant de transaction ; une réponse dont l'identifiant de protocole n'est pas 0 est rejetée.

**Modbus RTU maître (`-DLL RTUMaster`)** : les trames comportent l'adresse de l'esclave, le code fonction, les données et un CRC. La fin d'une trame reçue est détectée par l'expiration du délai inter-caractères (`-TFLOW`, 50 ms par défaut). Le délai de réponse est celui de l'équipement, ou 500 ms s'il vaut 0. Les arguments `-WAIT` et `-WSLAVE` règlent les temporisations entre échanges.

### Requêtes reçues d'un maître Modbus

Un appel entrant provenant d'une adresse d'appel déjà connectée est ignoré. Les requêtes Modbus reçues de l'équipement connecté sont traitées en esclave :

| Fonction reçue | Traitement par l'interface |
|---|---|
| 1, 2, 3, 4 (lecture) | Demande au serveur DevI/O la valeur de chaque objet sous l'adresse `C<n>`, `D<n>` (type BOOL), `H<n>` ou `I<n>` (type USHORT), puis répond au maître quand toutes les valeurs sont obtenues |
| 5, 15 (écriture de bits) | Transmet au serveur DevI/O la valeur de chaque bit sous l'adresse `C<n>` (type BOOL) et répond au maître |
| 6, 16 (écriture de mots) | Transmet au serveur DevI/O la valeur de chaque mot sous l'adresse `H<n>` (type USHORT) et répond au maître |
| Autre fonction | Réponse d'exception 01 |

`<n>` est l'adresse Modbus reçue, augmentée de 1 si `-ONE` est actif. Une requête dont l'adresse d'unité diffère de l'adresse `-MOD` de l'équipement reçoit l'exception 02 ; une requête de longueur incohérente reçoit l'exception 03. Si le serveur ne fournit pas toutes les valeurs demandées, la requête de lecture est abandonnée sans réponse au bout d'environ deux fois le délai « Attente réponse » de l'équipement.

## FAQ et dépannage

### Problèmes courants

**La connexion de l'équipement échoue avec le message « Bad equipment modbus address ».**
Le paramètre `-MOD` vaut 0 ou n'est pas numérique. Indiquer une adresse Modbus non nulle.

**L'interface ne démarre pas : « Modbus layer not found » ou « not signed or invalid certificate ».**
La valeur de `-DLL` ne correspond à aucune bibliothèque `DevIOIEDLLModbus<valeur>.dll` du répertoire Bin (statut `DEVIO_ERROR_LOAD` (4)), ou la bibliothèque trouvée n'est pas signée. Utiliser `TCPIP` ou `RTUMaster` et les bibliothèques livrées par le kit.

**Les données passent au statut `DEVIO_BAD_CONFIG` (13).**
L'adresse du bloc ou de la donnée est refusée : écriture demandée sur un objet `D` ou `I`, type de donnée unitaire incompatible avec la lettre (BOOL pour `C` et `D`, SHORT ou USHORT pour `H` et `I`), quantité présente dans une adresse unitaire, adresse 0 avec `-ONE` (message « Illegal null base address for -ONE »), ou donnée non éligible à l'écriture unitaire avec `-SINGLEWRITE`.

**Les données passent au statut `DEVIO_NO_OK` (1) avec le message « Modbus error ».**
L'équipement a répondu par une exception : `Undefined function` (01, fonction non prise en charge par l'équipement), `Incorrect address` (02, adresse ou quantité refusée par l'équipement), `Incorrect data` (03, valeur refusée). Vérifier la lettre, l'adresse et la quantité du bloc, et l'option `-ONE`.

**Les valeurs sur plusieurs mots (réels, doubles mots) sont incohérentes.**
Vérifier l'ordre des mots : ajouter ou retirer le mot-clé `MOTO` dans le champ Paramètres de la donnée, et adresser la donnée avec l'élément `W` ou `D` (voir « Ordre des mots »).

**Les valeurs lues sont décalées d'un objet.**
Vérifier la numérotation : avec `-ONE`, l'adresse émise est l'adresse configurée diminuée de 1. Dans un bloc, les rangs des données sont toujours comptés à partir de 0.

**L'équipement est déconnecté après une absence de réponse.**
C'est le comportement par défaut en cas d'erreur de communication en lecture. Ajouter `-NDE` aux paramètres de l'équipement pour conserver la connexion.

**La lecture d'un historique échoue avec « Invalid equipment call address. Only numerical IPV4 addresses are supported » ou « Equipment not configured to support FTP Historicals ».**
En version 17.5, la lecture des historiques par FTP n'aboutit pas (voir « Historiques et alarmes »). Le second message indique en outre que `-HASFTP` manque sur l'interface ou que `-ADDR` et `-NET` sont absents ou invalides sur l'équipement.

### Diagnostic

Les messages de trace sont affichés lorsque la case « Trace (Écran) » de l'interface est cochée. L'argument `-LOG` les enregistre en outre dans un fichier journal portant le nom interne de l'interface, dans le répertoire des journaux DevI/O. En Modbus TCP, les trames émises et reçues sont tracées en hexadécimal (« MODBUS IP sending », « MODBUS IP receiving »).

Au démarrage, l'interface affiche la bibliothèque de liaison utilisée (« MODBUS layer : `<nom de la bibliothèque>` »).

| Message | Signification |
|---|---|
| `Modbus layer <...> not signed or invalid certificate !!` | La bibliothèque de liaison n'est pas signée : l'initialisation de l'interface est interrompue |
| `Modbus layer not found !!` | La bibliothèque désignée par `-DLL` est introuvable (statut `DEVIO_ERROR_LOAD` (4)) |
| `Bad equipment modbus address: <n>` | Adresse `-MOD` nulle ou non numérique : connexion refusée |
| `Equipment not connected` | Demande reçue pour un équipement non connecté |
| `Illegal null base address for -ONE` | Adresse 0 utilisée alors que `-ONE` est actif |
| `Bad IO Type for input` | Sens d'accès incompatible avec le bloc ou la donnée (statut `DEVIO_BAD_CONFIG` (13)) |
| `Modbus error (<code>): <texte>` | Réponse d'exception de l'équipement : `Undefined function` (01), `Incorrect address` (02), `Incorrect data` (03), sinon `Unknown modbus error` |
| `ERROR: MODBUS Time Out <...>` | Pas de réponse dans le délai (Modbus TCP) |
| `Invalid (<n>) protocol received in MBAP` | Réponse Modbus TCP dont l'identifiant de protocole n'est pas 0 |
| `Bad modbus address <n>` | Requête d'un maître avec une adresse d'unité différente de `-MOD` |
| `Equipment(<adresse>): waiting for disconnection - Action cancelled` | Demande annulée, l'équipement étant en cours de déconnexion |
| `Equipment not configured to support FTP Historicals` | Historique demandé sans `-ADDR` et `-NET` valides, ou sans `-HASFTP` |
| `Invalid equipment call address. Only numerical IPV4 addresses are supported` | Adresse du serveur FTP non calculable (voir « Historiques et alarmes ») |
| `Unable to initialize the FTP layer !!` | Échec d'initialisation de la bibliothèque FTP avec `-HASFTP` |
| `Transfer ended with error <...>` | Échec du transfert FTP |

## Annexes et références utiles

**Codes fonction Modbus émis par l'interface** : 1, 2, 3, 4 (lecture), 5, 6, 15, 16 (écriture), 8 (diagnostic). En esclave, l'interface répond aux fonctions 1, 2, 3, 4, 5, 6, 15 et 16.

**Codes d'exception émis en esclave** : 01 (fonction non prise en charge), 02 (adresse d'unité incorrecte), 03 (données incorrectes).

**Options proposées par DevI/O Studio et non utilisées par l'interface** : pour l'équipement, `-ADR` (adresse FTP), `-USR` (utilisateur FTP) et `-PWD` (mot de passe) ; l'adresse FTP se règle avec `-ADDR` et les identifiants FTP sont l'utilisateur et le mot de passe de l'équipement. Pour les blocs, `-BTYPE`. L'option `-TFLOW` ne concerne que Modbus RTU (`-DLL RTUMaster`).

-   [Paramètres communs des interfaces d'échanges](parametres-communs.md)
-   [Variables internes](../../Exploitation/Variables%20internes.md)
-   [Spécification du protocole Modbus (modbus.org)](https://modbus.org/docs/Modbus_Application_Protocol_V1_1b3.pdf)
