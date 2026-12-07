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
    modification: Mise au gabarit commun ; paramètres extraits du code DevI/O 17.5
    version: '2.0'
---

# Documentation DevIO — Interface d'échanges Modbus

*Interface d'échanges Modbus — DevI/O 17.5.*

## 1. Présentation

L'interface d'échanges `DevIOIEModbus.exe` met en œuvre le protocole Modbus dans DevI/O. Elle dialogue en maître (client) avec des équipements esclaves (serveurs) et permet :

- la lecture et l'écriture unitaires de bits (bobines, entrées discrètes) et de mots (registres) ;
- la lecture et l'écriture de blocs de bits ou de mots, avec éclatement des données du bloc vers des données DevI/O de tout format ;
- le choix de l'ordre des mots pour les données sur plusieurs mots (réels, doubles mots) ;
- l'envoi de requêtes de diagnostic (fonction 8) ;
- la réponse, en esclave, aux requêtes d'un maître Modbus qui se connecte à DevI/O (appel entrant) ;
- la lecture d'historiques sous forme de fichiers texte sur le serveur FTP de l'équipement.

Le transport des trames est confié à une bibliothèque de liaison chargée au démarrage (argument `-DLL`) :

- `DevIOIEDLLModbusTCPIP.dll` : Modbus TCP (valeur par défaut) ;
- `DevIOIEDLLModbusRTUMaster.dll` : Modbus RTU maître sur liaison série.

Limites connues dans le code DevI/O 17.5 :

- une donnée lue ou écrite unitairement (hors bloc) doit être de type BOOL, SHORT ou USHORT ;
- l'interface ne contrôle pas la quantité d'objets d'un bloc : elle doit rester compatible avec la taille maximale d'un message Modbus ;
- la lecture des historiques par FTP n'aboutit pas (voir paragraphe 3.5) ;
- l'interface ne propose pas d'autodécouverte.

## 2. Prérequis

Le kit `setup_DevIOIEModbus` installe dans le répertoire `Bin` de DevI/O :

| Fichier | Rôle |
|---|---|
| `DevIOIEModbus.exe` | Interface d'échanges |
| `DevIOIEDLLModbusTCPIP.dll` | Couche liaison Modbus TCP (`-DLL TCPIP`) |
| `DevIOIEDLLModbusRTUMaster.dll` | Couche liaison Modbus RTU maître (`-DLL RTUMaster`) |
| `libcurl.dll` | Bibliothèque FTP, utilisée pour les historiques (`-HASFTP`) |

La bibliothèque de liaison est chargée depuis le répertoire indiqué par la valeur de registre `HKLM\Software\TECHNILOG\DevIOParameters\PATH_BIN`. Elle doit être signée : dans le cas contraire, l'interface affiche « Modbus layer ... not signed or invalid certificate » et son initialisation est interrompue.

Les trames sont émises et reçues sur le canal associé à l'équipement, par l'intermédiaire de l'interface canal de ce canal. Le commentaire d'en-tête des bibliothèques de liaison cite DevIOICTCPIP, DevIOICRs232 et DevIOICTapi ; l'exemple du chapitre 8 utilise DevIOICSocket. La configuration de l'interface canal et du canal est décrite dans la documentation de l'interface canal choisie.

## 3. Principe de fonctionnement

### 3.1 Couches de liaison

**Modbus TCP (`-DLL TCPIP`)** : chaque requête est précédée de l'en-tête MBAP (identifiant de transaction incrémenté à chaque requête, identifiant de protocole 0, longueur, identifiant d'unité égal à l'adresse `-MOD` de l'équipement). Les réponses sont associées aux requêtes par l'identifiant de transaction ; une réponse dont l'identifiant de protocole n'est pas 0 est rejetée. Sans réponse dans le délai « Attente réponse » de l'équipement, la requête est réémise ; le nombre total d'émissions est égal au nombre de reprises de l'équipement (au moins une). Au-delà, les données concernées passent à l'état DEVIO_MAX_ECHANGES.

**Modbus RTU maître (`-DLL RTUMaster`)** : les trames comportent l'adresse de l'esclave, le code fonction, les données et un CRC. La fin d'une trame reçue est détectée sur expiration du délai inter-caractères (`-TFLOW`, 50 ms par défaut). Le délai de réponse est celui de l'équipement, ou 500 ms s'il vaut 0. Les arguments `-WAIT` et `-WSLAVE` règlent les temporisations entre échanges.

### 3.2 Connexion et déconnexion

À la connexion d'un équipement, l'interface lit ses paramètres (`-MOD`, `-ONE`, `-NDE`, `-ADDR`, `-NET`) puis l'enregistre auprès de la couche de liaison. Aucun échange Modbus n'a lieu à la connexion. Une adresse `-MOD` égale à 0 fait échouer la connexion.

Lorsque le canal signale une déconnexion non sollicitée, l'interface demande au serveur DevI/O la déconnexion de l'équipement. Les requêtes en cours se terminent en erreur et, jusqu'à la déconnexion, les nouvelles demandes de lecture ou d'écriture sont annulées (état DEVIO_MAX_ECHANGES).

Par défaut, chaque demande de lecture ou d'écriture est transmise à la couche de liaison dès sa réception, plusieurs demandes pouvant être en cours pour un même équipement. Avec l'argument `-1`, les demandes d'un équipement sont traitées une par une.

### 3.3 Lecture et écriture

Le code fonction Modbus est déterminé par la lettre de l'adresse (bloc ou donnée unitaire) et par le sens de l'accès :

| Lettre | Objets Modbus | Lecture | Écriture unitaire | Écriture de bloc |
|---|---|---|---|---|
| `C` | Bits de sortie (*coils*) | 1 | 5 | 15 |
| `D` | Bits d'entrée (*discrete inputs*) | 2 | refusée | refusée |
| `H` | Mots de sortie (*holding registers*) | 3 | 6 | 16 |
| `I` | Mots d'entrée (*input registers*) | 4 | refusée | refusée |
| `G` | Diagnostic | 8 (bloc seulement) | refusée | 8 (bloc seulement) |

Une adresse refusée ou incohérente donne l'état DEVIO_BAD_CONFIG aux données concernées.

Une écriture périodique sur un bloc ou une donnée de type Entrée/Sortie n'émet aucune trame : seule la lecture est effectuée pour ces objets.

Les valeurs sont transmises poids fort en tête à l'intérieur de chaque mot. Pour les données sur plusieurs mots, l'ordre des mots est réglé par le mot-clé `MOTO` du champ Paramètres de la donnée (voir paragraphe 4.4).

### 3.4 Requêtes reçues d'un maître Modbus

Lorsqu'un équipement se connecte à DevI/O (appel entrant signalé par la couche de liaison), l'interface demande au serveur DevI/O une connexion non sollicitée de l'équipement correspondant à l'adresse d'appel, ou son rappel avec l'argument `-CB`. Un appel entrant provenant d'une adresse d'appel déjà connectée est ignoré.

Les requêtes Modbus reçues de cet équipement sont alors traitées en esclave :

| Fonction reçue | Traitement par l'interface |
|---|---|
| 1, 2, 3, 4 (lecture) | Demande au serveur DevI/O la valeur de chaque objet sous l'adresse `C<n>`, `D<n>` (type BOOL), `H<n>` ou `I<n>` (type USHORT), puis répond au maître quand toutes les valeurs sont obtenues |
| 5, 15 (écriture de bits) | Transmet au serveur DevI/O la valeur de chaque bit sous l'adresse `C<n>` (type BOOL) et répond au maître |
| 6, 16 (écriture de mots) | Transmet au serveur DevI/O la valeur de chaque mot sous l'adresse `H<n>` (type USHORT) et répond au maître |
| Autre fonction | Réponse d'exception 01 |

`<n>` est l'adresse Modbus reçue, augmentée de 1 si `-ONE` est actif. Une requête dont l'adresse d'unité diffère de l'adresse `-MOD` de l'équipement reçoit l'exception 02 ; une requête de longueur incohérente reçoit l'exception 03. Si le serveur ne fournit pas toutes les valeurs demandées, la requête de lecture est abandonnée sans réponse au bout d'environ deux fois le délai « Attente réponse » de l'équipement.

### 3.5 Historiques par FTP

Avec l'argument `-HASFTP`, une demande de lecture d'historique déclenche le téléchargement, par FTP, du ou des fichiers texte désignés par le chemin du fichier de l'historique sur l'équipement (caractères génériques acceptés). L'adresse du serveur FTP est calculée à partir de l'adresse IPv4 de l'équipement et des paramètres `-ADDR` et `-NET` ; l'utilisateur et le mot de passe de l'équipement servent d'identifiants. Pendant le transfert, l'interface envoie environ toutes les 5 secondes une lecture d'un registre à l'adresse 1 (fonction 3) pour maintenir la liaison Modbus. Le format des fichiers est décrit au paragraphe 4.5.

**Attention** : dans le code DevI/O 17.5, l'adresse IP de l'équipement utilisée pour calculer l'adresse du serveur FTP n'est jamais renseignée. Toute lecture d'historique se termine par le message « Invalid equipment call address. Only numerical IPV4 addresses are supported » et l'état DEVIO_BAD_CONFIG.

### 3.6 Gestion des erreurs

- Réponse d'exception de l'équipement : le message « Modbus error (`<code>`): `<texte>` » est tracé et les données passent à l'état DEVIO_NO_OK.
- Erreur de la couche de liaison en lecture (par exemple absence de réponse après les reprises) : les données prennent l'état retourné par la couche et l'interface demande au serveur la déconnexion de l'équipement, sauf si le paramètre `-NDE` est présent sur l'équipement.
- Erreur de la couche de liaison en écriture : les données prennent l'état retourné par la couche, sans demande de déconnexion.

## 4. Configuration dans DevI/O Studio

Les paramètres communs à toutes les interfaces d'échanges (synchronisation, groupes de lecture, `-SINGLEWRITE`, etc.)
sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

### 4.1 Interface d'échanges

![](<Images/Modbus/interface-echanges.png>){width=450px}

- Exécutable associé

    `DevIOIEModbus.exe`.

- Argument(s)

    arguments décrits dans le tableau ci-dessous, séparés par des espaces (par exemple `-DLL TCPIP -LOG`).

- Attente réponse par défaut, Nb reprises

    lus par la couche Modbus TCP pour l'enregistrement initial d'un équipement entrant (paragraphe 3.4) ; un équipement connecté utilise ses propres valeurs.

- Trace (Écran)

    affiche les messages de trace de l'interface (chapitre 7).

#### Arguments de l'interface d'échanges

| Option | Valeur par défaut | Description |
|---|---|---|
| `-1` | sans valeur | Mode séquentiel : les demandes adressées à un même équipement sont mises en file et traitées une par une. Par défaut, chaque demande est transmise à la couche de liaison dès sa réception et plusieurs demandes peuvent être en cours simultanément pour un même équipement. |
| `-CB` | sans valeur | Sur appel entrant signalé par la couche Modbus, demande au serveur DevI/O le rappel de l'équipement au lieu d'une connexion non sollicitée. Les requêtes Modbus reçues d'un équipement entrant non encore identifié ne sont alors pas traitées. |
| `-DLL` | `TCPIP` | Couche liaison Modbus : l'interface charge `DevIOIEDLLModbus<valeur>.dll` depuis le répertoire Bin de DevI/O. Valeurs correspondant aux DLL livrées par le kit : `TCPIP` (Modbus TCP, valeur par défaut) et `RTUMaster` (Modbus RTU maître). La DLL doit être signée, sinon l'initialisation est interrompue. |
| `-FFR` | sans valeur | Historiques FTP : interdit la réutilisation d'une connexion FTP après un transfert (option libcurl CURLOPT_FORBID_REUSE). |
| `-FMC` | -1 | Historiques FTP : nombre maximum de connexions conservées par libcurl (CURLMOPT_MAXCONNECTS) ; -1 laisse la valeur de la bibliothèque. Dans le code 17.5, la valeur est appliquée à un descripteur libcurl remplacé au démarrage du traitement des transferts : son effet n'est pas assuré. Ne pas écrire `-FMC -1` : la chaîne `-1` serait aussi reconnue comme l'argument `-1`. |
| `-FUFA` | sans valeur | Historiques FTP : ouvre une nouvelle connexion FTP pour chaque lecture d'historique (option libcurl CURLOPT_FRESH_CONNECT). |
| `-FUFF` | sans valeur | Historiques FTP : ouvre une nouvelle connexion FTP pour le premier historique lu depuis la connexion de l'équipement (option libcurl CURLOPT_FRESH_CONNECT). |
| `-HASFTP` | sans valeur | Active la lecture des historiques par FTP : initialise la bibliothèque libcurl et démarre le traitement des transferts. Sans cet argument, les paramètres FTP des équipements (`-ADDR`, `-NET`) sont ignorés. |
| `-LOG` | sans valeur | Enregistre les messages de trace de l'interface dans un fichier journal portant le nom interne de l'interface, dans le répertoire des journaux DevI/O. |
| `-ONE` | sans valeur | Adressage à partir de 1 : l'adresse Modbus émise est l'adresse configurée diminuée de 1 (blocs et données unitaires, sauf diagnostic `G`) et une adresse 0 est refusée (« Illegal null base address for `-ONE` »). Pour une requête reçue d'un maître, l'adresse reçue est augmentée de 1. Placé sur l'interface, s'applique à tous ses équipements. Lu aussi au niveau : Équipement. |
| `-USEADR` | sans valeur | Lu à l'initialisation et affiché dans les traces (« Use address : Yes/No »). Dans le code 17.5, la valeur n'est utilisée par aucun autre traitement : l'argument est sans effet. |
| `-TFLOW` | 50 | DLL RTUMaster uniquement : délai inter-caractères en millisecondes au-delà duquel une trame reçue est considérée comme terminée. Le paramètre de l'équipement est utilisé s'il est présent et différent de 50, sinon l'argument de l'interface. Valeur séparée de la clé par un seul espace. |
| `-WAIT` | 0 | DLL RTUMaster uniquement : temporisation en millisecondes après chaque échange avec un équipement, avant l'échange suivant sur le canal (0 : pas d'attente). Valeur séparée de la clé par un seul espace. |
| `-WSLAVE` | 50 | DLL RTUMaster uniquement : temporisation en millisecondes entre un dialogue où l'interface répond en esclave et la reprise du dialogue maître (0 : pas d'attente). Valeur séparée de la clé par un seul espace. |

### 4.2 Équipements

![](<Images/Modbus/equipement.png>){width=490px}

- Adresse

    chaîne libre et unique. L'interface ne l'analyse pas : elle sert uniquement à identifier l'équipement. L'adresse Modbus de l'équipement est donnée par le paramètre `-MOD`.

- Paramètres

    paramètres décrits dans le tableau ci-dessous.

- Attente réponse par défaut, Nb reprises

    délai de réponse et nombre d'émissions d'une requête (paragraphe 3.1).

- Utilisateur et mot de passe

    identifiants FTP pour la lecture des historiques (paragraphe 3.5).

- Canaux

    canal de communication et adresse d'appel de l'équipement, au format de l'interface canal utilisée. Pour une interface canal TCP/IP, renseigner l'adresse IP et le port TCP de l'équipement. L'interface reconnaît les adresses d'appel commençant par `-TCP S ` ou `-TCP C ` (appels entrants).

L'adresse Modbus vaut 255 si `-MOD` est absent. Le commentaire du code DevI/O destine les adresses 1 à 247 aux esclaves individuels, 0 étant l'adresse de diffusion (refusée par l'interface) et 248 à 255 des adresses réservées.

#### Arguments de l'équipement

| Option | Valeur par défaut | Description |
|---|---|---|
| `-ADDR` | aucune | Historiques FTP : adresse IPv4 `a.b.c.d` combinée avec l'adresse IP de l'équipement selon `-NET` pour former l'adresse du serveur FTP. L'utilisateur et le mot de passe de l'équipement servent alors d'identifiants FTP. |
| `-MOD` | 255 | Adresse Modbus de l'équipement (identifiant d'unité en Modbus TCP, adresse d'esclave en RTU), placée dans toutes les requêtes. La valeur 0 (diffusion) est refusée : la connexion échoue avec le message « Bad equipment modbus address ». Une requête reçue d'un maître avec une autre adresse est rejetée (exception 02). |
| `-NDE` | sans valeur | Ne pas déconnecter sur erreur : une erreur de la couche Modbus lors d'une lecture (par exemple absence de réponse après les reprises) ne provoque pas de demande de déconnexion de l'équipement. Sans ce paramètre, l'interface demande au serveur la déconnexion de l'équipement. |
| `-NET` | aucune | Historiques FTP : nombre de bits (0 à 32) de l'adresse IP de l'équipement conservés pour former l'adresse du serveur FTP, les bits restants étant pris dans `-ADDR`. Pris en compte seulement avec `-ADDR` et l'argument `-HASFTP` de l'interface. |
| `-ONE` | sans valeur | Adressage à partir de 1 : l'adresse Modbus émise est l'adresse configurée diminuée de 1 (blocs et données unitaires, sauf diagnostic `G`) et une adresse 0 est refusée (« Illegal null base address for `-ONE` »). Pour une requête reçue d'un maître, l'adresse reçue est augmentée de 1. Placé sur l'interface, s'applique à tous ses équipements. Lu aussi au niveau : Interface. |
| `-TFLOW` | 50 | DLL RTUMaster uniquement : délai inter-caractères en millisecondes au-delà duquel une trame reçue est considérée comme terminée. Le paramètre de l'équipement est utilisé s'il est présent et différent de 50, sinon l'argument de l'interface. Valeur séparée de la clé par un seul espace. |

#### Mots-clés de l'adresse de l'équipement

Sans objet.

### 4.3 Blocs

Un bloc correspond à un message échangé avec l'équipement : la lecture ou l'écriture (synchrone ou asynchrone) d'une donnée du bloc lit ou écrit toutes les données du bloc en un seul message. Pour préparer des valeurs sans déclencher d'échange, écrire ou lire la valeur en mémoire.

L'adresse d'un bloc est de la forme :

```
<lettre><adresse Modbus>/<quantité>
```

- `<lettre>` : `C`, `D`, `H`, `I` ou `G` (tableau du paragraphe 3.3) ;
- `<adresse Modbus>` : adresse du premier objet (diminuée de 1 à l'émission si `-ONE` est actif) ;
- `<quantité>` : nombre d'objets consécutifs (bits pour `C` et `D`, mots pour `H` et `I`).

Exemples : `C1000/45` (45 bits de sortie à partir du bit 1000), `H0/16` (16 mots de sortie à partir du mot 0), `I100/70` (70 mots d'entrée à partir du mot 100).

Les blocs `D` et `I` ne peuvent être que lus : une demande d'écriture sur ces blocs est refusée (DEVIO_BAD_CONFIG).

La quantité n'est pas contrôlée par l'interface. Elle doit respecter les limites du protocole, rappelées dans l'en-tête des bibliothèques de liaison : 2000 bits en lecture de bits, 125 mots en lecture de mots, 123 mots en écriture de mots. Les données à écrire dans un bloc sont limitées à 247 octets.

**Forme numérique** : si l'adresse commence par un chiffre, elle est lue comme `<code fonction><séparateur><adresse Modbus>/<quantité>` (séparateur : un caractère quelconque, par exemple `3:0/16`). Le code fonction indiqué est alors émis tel quel, en lecture comme en écriture.

**Bloc de diagnostic** : l'adresse `G<sous-fonction>/<quantité>` émet la fonction 8 avec la sous-fonction indiquée, suivie des valeurs des données du bloc ; la quantité est obligatoire dans l'adresse mais n'est pas transmise, et `-ONE` ne s'applique pas. Les données de la réponse sont décodées à partir de l'octet qui suit la sous-fonction.

**Écriture unitaire dans un bloc (`-SINGLEWRITE`)** : quand le champ Paramètres du bloc contient `-SINGLEWRITE` et qu'une demande d'écriture du bloc (Sortie ou Entrée/Sortie) ne porte que sur une donnée, l'interface écrit seulement cette donnée :

| Bloc | Type de la donnée | Adresse de la donnée | Fonction émise | Adresse Modbus écrite |
|---|---|---|---|---|
| `C<a>/<q>` | BOOL | `[<n>/<b>]` | 5 | `<a>` + 8 × `<n>` + `<b>` |
| `H<a>/<q>` | SHORT, USHORT | `[W<n>]` (ou `[D<n>]`, `[B<n>]`, `[<n>]` alignée sur un mot) | 6 (refusée si `<q>` vaut 1) | `<a>` + rang du mot |
| `H<a>/<q>` | INT, UINT, LONG, ULONG, FLOAT | idem | 16 sur 2 mots | `<a>` + rang du mot |
| `H<a>/<q>` | DOUBLE | idem | 16 sur 4 mots | `<a>` + rang du mot |

L'adresse Modbus écrite est diminuée de 1 si `-ONE` est actif. Dans ce mode, le mot-clé `MOTO` de la donnée inverse l'ordre des mots écrits. Toute autre combinaison (par exemple un BOOL dans un bloc `H`, ou une adresse de mot impaire en octets) est refusée avec l'état DEVIO_BAD_CONFIG. Les demandes portant sur plusieurs données écrivent le bloc entier.

**Remarque** : DevI/O Studio ajoute au champ Paramètres des blocs un paramètre `-BTYPE` selon le type de bloc choisi ; ce paramètre n'est pas lu par l'interface, seule l'adresse du bloc détermine la fonction Modbus.

#### Arguments des blocs

| Option | Valeur par défaut | Description |
|---|---|---|
| `-SINGLEWRITE` | — | Écriture unitaire dans un bloc Sortie ou Entrée/Sortie : quand une demande d'écriture du bloc ne porte que sur une donnée, seule cette donnée est écrite (fonction 5 pour un BOOL d'un bloc `C`, fonction 6 pour un SHORT/USHORT d'un bloc `H` de plus d'un mot, fonction 16 pour un type sur 2 ou 4 mots d'un bloc `H`). Une donnée non éligible (par exemple un BOOL dans un bloc `H`) est alors refusée avec l'état DEVIO_BAD_CONFIG. Voir le paragraphe 4.3. |

#### Mots-clés de l'adresse des blocs

Sans objet.

### 4.4 Données

**Données d'un bloc** : l'adresse situe la donnée dans les octets de données du message (hors code fonction et compteur d'octets), les rangs étant comptés à partir de 0 depuis le début des données du bloc :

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

Le format de la donnée (champ Format) détermine le nombre d'éléments occupés : une donnée FLOAT ou ULONG d'adresse `[W2]` occupe les mots 2 et 3 du bloc. Le numéro de bit est compté à partir du bit de poids faible de l'élément ; la forme à trois champs extrait `<nombre de bits>` bits à partir de ce bit.

- Bloc de mots (`H`, `I`) : utiliser l'élément `W`, par exemple `[W3]` pour le quatrième mot ou `[W0/15]` pour le bit de poids fort du premier mot. Chaque mot est lu poids fort en tête.
- Bloc de bits (`C`, `D`) : les bits sont regroupés par octets dans le message ; `[<n>/<b>]` désigne le bit 8 × `<n>` + `<b>` du bloc, par exemple `[1/0]` pour le neuvième bit. Des données de format quelconque peuvent être extraites des octets ainsi formés, si le bloc contient assez de bits.

**Ordre des mots** : pour une donnée sur plusieurs mots adressée avec `W`, le premier mot est par défaut le poids faible (convention « INTEL »). Le mot-clé `MOTO` dans le champ Paramètres de la donnée place le premier mot en poids fort (convention « MOTOROLA »). Avec l'élément `D`, chaque double mot est lu poids fort en tête.

**Attention** : sans élément (ou avec `B`) et sans le mot-clé `MOTO`, une donnée sur plusieurs octets est assemblée avec le premier octet en poids faible, contrairement à l'ordre des octets Modbus. Dans un bloc de mots, adresser les données numériques avec `W` ou `D`.

![](<Images/Modbus/donnee-registre.png>){width=520px}

![](<Images/Modbus/donnee-booleen.png>){width=520px}

**Données unitaires** (hors bloc) : l'adresse est de la forme `<lettre><adresse Modbus>`, sans quantité, par exemple `C1000` (bit de sortie 1000) ou `H0` (mot de sortie 0). La forme numérique `<code fonction><séparateur><adresse Modbus>` est également acceptée. Le type de la donnée doit correspondre à l'objet accédé :

| Lettre | Types acceptés | Lecture | Écriture |
|---|---|---|---|
| `C` | BOOL | fonction 1 | fonction 5 |
| `D` | BOOL | fonction 2 | refusée |
| `H` | SHORT, USHORT | fonction 3 | fonction 6 |
| `I` | SHORT, USHORT | fonction 4 | refusée |

Le mécanisme de conversion des blocs ne s'applique pas aux données unitaires ; une adresse unitaire comportant une quantité est refusée (DEVIO_BAD_CONFIG).

#### Paramètres des données

| Option | Valeur par défaut | Description |
|---|---|---|
| `MOTO` | — | Mot-clé du champ Paramètres de la donnée : inverse l'ordre des éléments (mots) d'une donnée sur plusieurs mots, le premier mot devenant le poids fort. Sans ce mot-clé, le premier mot est le poids faible (adresse avec l'élément `W`). Mot-clé sans tiret, recherché tel quel. |

#### Mots-clés de l'adresse des données

Sans objet.

### 4.5 Historiques et alarmes

La lecture des historiques nécessite l'argument `-HASFTP` sur l'interface et les paramètres `-ADDR` et `-NET` sur l'équipement (voir l'avertissement du paragraphe 3.5).

Le chemin du fichier de l'historique sur l'équipement désigne le ou les fichiers sur le serveur FTP, à partir de la racine du serveur ; les caractères génériques sont acceptés. Avec `-DEL`, les fichiers lus sont supprimés dans le répertoire de ce chemin.

L'adresse des données de l'historique est de la forme `[<bloc>][<variable>]` : `<variable>` est le nom recherché dans le fichier, `<bloc>` est recopié comme adresse de bloc des enregistrements. Une donnée dont l'adresse n'a pas cette forme est ignorée.

Format des fichiers :

- une ligne par date, la première colonne contenant la date et l'heure, les colonnes étant séparées par `-SEP` (virgule par défaut) ;
- avec `-HEAD`, la première ligne donne, à partir de la deuxième colonne, le nom des variables de chaque colonne ; sans `-HEAD`, chaque ligne contient, après la date, une suite de couples nom de variable, valeur ;
- formats de date acceptés : `AAAA-MM-JJ hh:mm:ss` (suivi éventuellement de `AM` ou `PM`), `JJ/MM/AAAA hh:mm:ss`, `JJ <mois> AAAA hh:mm:ss` avec un mois abrégé ou complet en anglais (`Jan`, `January`…) ou en français (`janv.`, `janvier`…).

Seules les lignes postérieures à la dernière date traitée sont enregistrées. Cette date est conservée dans le contexte de l'historique au format `AAAA-MM-JJ hh:mm:ss`.

#### Paramètres des historiques

| Option | Valeur par défaut | Description |
|---|---|---|
| `-ALARMS` | sans valeur | Les enregistrements d'historique produits sont de type alarme au lieu de mesure. |
| `-DEC` | `.` | Séparateur décimal des valeurs : une valeur qui le contient est lue comme un nombre réel, sinon comme un entier. |
| `-DEL` | sans valeur | Après traitement, supprime sur le serveur FTP les fichiers lus (commandes FTP DELE). |
| `-HEAD` | sans valeur | La première ligne de chaque fichier donne les noms des variables (une colonne par variable après la date). Sans ce paramètre, chaque ligne alterne nom de variable et valeur après la date. |
| `-RNT` | aucune | Lu (chemin de renommage des fichiers après traitement) mais non exploité par le code 17.5 : aucun renommage n'est effectué. |
| `-SEP` | `,` | Séparateur de colonnes des fichiers d'historique. |

### 4.6 Arguments à classer

#### Arguments dont le niveau n'est pas établi par le code

Sans objet.

## 5. Autodécouverte et autoconfiguration

L'interface ne traite pas de demande d'autodécouverte : seules les demandes d'initialisation, de connexion et déconnexion d'équipement, de lecture, d'écriture, de lecture d'historique et d'arrêt sont prises en charge ; toute autre demande reçoit l'état DEVIO_NOT_SUPPORTED et met fin à la boucle de traitement des demandes de l'interface.

#### Arguments d'autodécouverte

Sans objet.

## 6. Statistiques et variables internes

Sans objet.

## 7. Diagnostic

Les messages de trace sont affichés lorsque la case « Trace (Écran) » de l'interface est cochée. L'argument `-LOG` les enregistre en outre dans un fichier journal portant le nom interne de l'interface, dans le répertoire des journaux DevI/O. Avec la couche Modbus TCP, les trames émises et reçues sont tracées en hexadécimal (« MODBUS IP sending », « MODBUS IP receiving »).

Au démarrage, l'interface affiche la bibliothèque de liaison utilisée (« MODBUS layer : `<nom de la DLL>` »).

| Message | Signification |
|---|---|
| `Modbus layer <...> not signed or invalid certificate !!` | La bibliothèque de liaison n'est pas signée : l'initialisation de l'interface est interrompue |
| `Modbus layer not found !!` | La bibliothèque désignée par `-DLL` est introuvable (état DEVIO_ERROR_LOAD) |
| `Bad equipment modbus address: <n>` | Adresse `-MOD` nulle après conversion (0, valeur non numérique…) : connexion refusée |
| `Equipment not connected` | Demande reçue pour un équipement non connecté |
| `Illegal null base address for -ONE` | Adresse 0 utilisée alors que `-ONE` est actif |
| `Bad IO Type for input` | Sens d'accès incompatible avec le bloc ou la donnée (DEVIO_BAD_CONFIG) |
| `Modbus error (<code>): <texte>` | Réponse d'exception de l'équipement : `Undefined function` (01), `Incorrect address` (02), `Incorrect data` (03), sinon `Unknown modbus error` |
| `ERROR: MODBUS Time Out <...>` | Pas de réponse dans le délai (couche Modbus TCP) |
| `Invalid (<n>) protocol received in MBAP` | Réponse Modbus TCP dont l'identifiant de protocole n'est pas 0 |
| `Bad modbus address <n>` | Requête d'un maître avec une adresse d'unité différente de `-MOD` |
| `Equipment(<adresse>): waiting for disconnection - Action cancelled` | Demande annulée, l'équipement étant en cours de déconnexion |
| `Equipment not configured to support FTP Historicals` | Historique demandé sans `-ADDR` et `-NET` valides, ou sans `-HASFTP` |
| `Invalid equipment call address. Only numerical IPV4 addresses are supported` | Adresse du serveur FTP non calculable (paragraphe 3.5) |
| `Unable to initialize the FTP layer !!` | Échec d'initialisation de libcurl avec `-HASFTP` |
| `Transfer ended with error <...>` | Échec du transfert FTP |

## 8. Exemples

Équipement Modbus TCP lu par deux blocs, l'un de 50 mots de sortie, l'autre de 50 bits de sortie, avec écriture unitaire :

| Objet | Champ | Valeur |
|---|---|---|
| Interface d'échanges | Argument(s) | `-LOG -DLL TCPIP -ONE` |
| Équipement | Paramètres | `-MOD 255` |
| Bloc REGISTRES | Adresse / Paramètres | `H1/50` / `-SINGLEWRITE` |
| Donnée REGISTRE1 (USHORT) | Adresse | `[W0]` (mot Modbus 0, `-ONE` étant actif) |
| Bloc BOOLEENS | Adresse / Paramètres | `C1/50` / `-SINGLEWRITE` |
| Donnée BOOLEEN1 (BOOL) | Adresse | `[0/0]` (bit Modbus 0) |

Fichier d'import XML correspondant (extrait), à déposer dans le répertoire d'échange `..\Data\Base\<projet>_DB_BIN_XML\Update\Request` du projet :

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

**Remarque** : dans cet exemple, `-AUTOCNX` est un paramètre traité par le serveur DevI/O (connexion automatique de l'équipement), et non par l'interface Modbus. `Type="12"` et `Type="8"` correspondent aux formats USHORT et BOOL.

## 9. Annexes

**Codes fonction Modbus émis par l'interface** : 1, 2, 3, 4 (lecture), 5, 6, 15, 16 (écriture), 8 (diagnostic). En esclave, l'interface répond aux fonctions 1, 2, 3, 4, 5, 6, 15 et 16.

**Codes d'exception émis en esclave** : 01 (fonction non prise en charge), 02 (adresse d'unité incorrecte), 03 (données incorrectes).

**Écarts avec le catalogue DevI/O Studio** : le catalogue de DevI/O Studio 17.5 propose pour l'équipement les options `-ADR` (adresse FTP), `-USR` (utilisateur FTP) et `-PWD` (mot de passe), qui ne sont pas lues par l'interface : l'adresse FTP se règle avec `-ADDR` et les identifiants FTP sont l'utilisateur et le mot de passe de l'équipement. L'option `-TFLOW` du catalogue n'est lue que par la bibliothèque `DevIOIEDLLModbusRTUMaster.dll`. Le paramètre de bloc `-BTYPE` n'est pas lu.
