---
module: ICSocket
version: '1.0'
executable: DevIOICSocket.exe
kit: setup_DevIO
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; options vérifiées sur DevI/O 17.5
    version: '1.0'
---

# DevIOICSocket

## Introduction

**DevIOICSocket** est l'interface canal TCP/IP de DevI/O. Elle transporte les trames des interfaces d'échanges sur le réseau, en **TCP**, en **UDP** ou en **TLS** (TCP chiffré). Elle est livrée avec le kit principal de DevI/O (`setup_DevIO`).

**Fonctions supportées :**

| Fonction | TCP | UDP | TLS |
|---|---|---|---|
| Connexion sortante vers un équipement | Oui | Oui | Oui |
| Écoute d'un port et appels entrants | Oui | Oui | Oui |
| Filtrage des appelants (`-IGN`) | Oui | Oui | Oui |
| Maintien de connexion TCP (`-KAT`, `-KAI`) | Oui | Non | Oui |
| Nom d'hôte de l'appelant (`-R`, `-RD`) | Oui | Non | Oui |

**Prérequis :**

-   Une interface d'échanges qui communique par un canal (par exemple Modbus, Lacbus, TRSII).
-   Pour TLS : un certificat installé dans le magasin de certificats Windows « Personnel » de l'utilisateur qui exécute DevI/O, ou de l'ordinateur local avec `-LM`.
-   Les ports TCP ou UDP utilisés ouverts dans le pare-feu.

### Principe de fonctionnement

**Un processus par canal** : le serveur DevI/O lance `DevIOICSocket.exe` une fois pour chaque canal utilisé. La ligne de commande contient les arguments de l'interface canal, suivis des arguments du canal. Une option peut donc être placée sur l'interface canal (elle vaut pour tous ses canaux) ou sur un canal (elle ne vaut que pour lui). Si une option figure aux deux endroits, c'est la valeur de l'interface canal qui est retenue.

**Appels sortants** : lorsqu'un équipement est connecté, le canal ouvre une connexion vers l'adresse d'appel de l'équipement (`-TCP S <hôte> <port>`, `-TLS S <hôte> <port>` ou `-UDP S <hôte> <port>`). Les trames de l'interface d'échanges sont émises sur cette connexion et les données reçues lui sont transmises.

**Appels entrants** : chaque appel entrant déclaré sur le canal associe une interface d'échanges à un port en écoute (`-TCP <port>`, `-UDP <port>` ou `-TLS <port>`). Lorsqu'un appelant se connecte, ou envoie sa première trame en UDP, le canal crée une connexion entrante d'adresse `-TCP S <appelant> <port>` (ou `-TLS S`, `-UDP S`), où `<port>` est le port local en écoute. Il prévient ensuite l'interface d'échanges, le serveur DevI/O ou les deux selon `-IN_DEVIO`. Les données reçues sont transmises à l'interface d'échanges de l'appel entrant.

**Fin de connexion** : une connexion se termine à la demande de l'interface d'échanges, à la fermeture par l'autre partie ou à l'échéance d'un délai du jeu de paramètres canal (voir « Durée de session et délai d'inactivité »). Une fermeture par l'autre partie est signalée au serveur DevI/O par le statut `DEVIO_DISCONNECTION` (14).

## Configuration

Les paramètres communs aux interfaces d'échanges sont décrits dans [Paramètres communs des interfaces d'échanges](../IE/parametres-communs.md). Les arguments `-SERVER`, `-NAME`, `-HANDLE` et `-NUMBER` sont ajoutés par le serveur DevI/O : ils ne sont pas à saisir.

### 1. Déclaration de l'interface canal

**Étapes :**

1.  Dans DevI/O Studio, créer une interface canal (**Nouvelle interface canal**).
2.  Choisir l'exécutable `DevIOICSocket.exe`.
3.  Saisir dans **Arguments** les options communes à tous les canaux de l'interface canal (voir le tableau ci-dessous).

#### Arguments de l'interface canal et des canaux

Ces options se placent dans les arguments de l'interface canal ou dans ceux d'un canal.

**Traces et identification des appelants :**

| Option | Description | Valeur par défaut |
|---|---|---|
| `-LOG` | Enregistre les traces du canal dans un fichier journal. Si **Traces écran** est coché sur le canal, les traces sont aussi affichées. | sans valeur |
| `-ASCII` | Affiche les données des traces en ASCII au lieu de l'hexadécimal. | sans valeur |
| `-Q` | Retire l'adresse d'appel de l'en-tête des lignes de données dans les traces ; seul le numéro de socket reste affiché. | sans valeur |
| `-QQ` | Retire l'adresse d'appel et le numéro de socket de l'en-tête des lignes de données dans les traces. | sans valeur |
| `-NOL` | Retire du journal les traces détaillées des entrées-sorties asynchrones. | sans valeur |
| `-R` | Pour un appelant TCP ou TLS, remplace son adresse IP par son nom d'hôte sans domaine dans l'adresse d'appel de la connexion entrante, si la résolution inverse aboutit. | sans valeur |
| `-RD` | Comme `-R`, avec le nom d'hôte complet (domaine compris). | sans valeur |

**Appels entrants et connexions :**

| Option | Description | Valeur par défaut |
|---|---|---|
| `-IN_DEVIO` | Destinataire de la notification d'une connexion entrante : 0, 1, 2 ou 3 (voir « Notification des appels entrants »). Toute autre valeur empêche le démarrage. | 0 |
| `-NBCNX` | Nombre maximal de sockets ouverts par le canal (ports en écoute, connexions entrantes et sortantes). Une fois ce nombre atteint, la connexion d'un équipement est refusée avec le statut `DEVIO_NOT_AVAILABLE` (31) ; les connexions entrantes ne sont pas limitées. 0 : pas de limite. | 0 |
| `-KAT` | Délai, en millisecondes, sans échange sur une connexion TCP ou TLS avant le premier test de présence TCP (keep-alive). N'est appliqué que si `-KAI` est aussi renseigné. | 0 |
| `-KAI` | Intervalle, en millisecondes, entre deux tests de présence TCP sans réponse. N'est appliqué que si `-KAT` est aussi renseigné. | 0 |
| `-IGN` | Appelants ignorés : une adresse IP (`192.168.1.20`) ou une plage au format `<adresse>/<longueur du masque>` (`192.168.1.0/24`). La connexion d'un appelant ignoré est acceptée, mais ni l'interface d'échanges ni le serveur DevI/O n'en sont prévenus et ses données ne sont pas transmises. Une seule adresse ou plage ; une longueur de masque non numérique désactive l'option. | aucune |
| `-MIR` | Avec `-IGN` : renvoie à un appelant ignoré les données qu'il envoie. | sans valeur |

**TLS :**

| Option | Description | Valeur par défaut |
|---|---|---|
| `-CERT` | Nom du certificat du canal : le certificat retenu est le premier du magasin « Personnel » dont le sujet contient `CN=<nom>`. Obligatoire pour les connexions TLS sortantes ; pour un port TLS en écoute, il est utilisé si l'appel entrant ne précise pas son propre `-CERT`. | aucune |
| `-LM` | Utilise les magasins de certificats de l'ordinateur local au lieu de ceux de l'utilisateur, pour `-CERT` et pour le contrôle de révocation. | sans valeur |
| `-MCV` | Le certificat de l'autre partie est vérifié par l'interface et non par Windows (voir « Vérification des certificats »). Sur un port en écoute, l'appelant doit alors présenter un certificat. | sans valeur |
| `-MODE` | `sofrel` (majuscules ou minuscules) : vérification comme avec `-MCV`, avec deux tolérances décrites dans « Vérification des certificats ». Toute autre valeur est sans effet. | aucune |
| `-NOCRL` | Pas de contrôle de révocation des certificats : Windows ignore l'absence de contrôle de révocation et l'indisponibilité du serveur de révocation, et l'interface ne contrôle pas la liste de révocation. | sans valeur |
| `-DCRL` | Avec `-MCV` ou `-MODE sofrel` : contrôle la révocation de toute la chaîne de certificats par Windows, au lieu de la liste de révocation de l'émetteur présente dans le magasin « Autorités de certification racines de confiance ». | sans valeur |

**Entrées-sorties :**

| Option | Description | Valeur par défaut |
|---|---|---|
| `-NOV` | Désactive les entrées-sorties asynchrones : un seul thread traite tous les sockets du canal, dans la limite de 63 connexions. `-WT` et `-NBA` sont alors sans effet. | sans valeur |
| `-WT` | Nombre de threads de traitement des entrées-sorties asynchrones. -1 ou 0 : deux fois le nombre de processeurs. | -1 |
| `-NBA` | Nombre de demandes d'acceptation de connexion maintenues en attente sur chaque port TCP ou TLS en écoute. 0 vaut 1. | 1 |

**Remarque** : les options `-TCP`, `-UDP` et `-TLS` placées dans les arguments de l'interface canal ou du canal ne sont pas lues : le port en écoute se déclare dans les appels entrants du canal (étape 3).

### 2. Déclaration des canaux

**Étapes :**

1.  Créer un canal (**Nouveau canal**) rattaché à l'interface canal.
2.  Renseigner **Mnémonique** et **Adresse**.
3.  Saisir dans **Arguments** les options propres à ce canal (même liste que ci-dessus), par exemple `-CERT` lorsque chaque canal utilise son propre certificat.
4.  Choisir dans **Paramètres entrants** le jeu de paramètres canal appliqué aux connexions entrantes du canal (voir « Durée de session et délai d'inactivité »).
5.  Cocher **Traces écran** pour afficher les traces du canal.

### 3. Appels entrants

Le groupe **Appels entrants** du canal contient jusqu'à 8 appels entrants. Chacun associe une interface d'échanges à des paramètres qui désignent le port en écoute.

| Paramètre de l'appel entrant | Description |
|---|---|
| `-TCP <port>` | Écoute le port TCP `<port>`. |
| `-UDP <port>` | Écoute le port UDP `<port>`. Ce port sert aussi aux appels UDP sortants (étape 4). |
| `-TLS <port>` | Écoute le port TCP `<port>` en TLS. |
| `-CERT <nom>` | Avec `-TLS` : certificat de ce port en écoute ; à défaut, le `-CERT` du canal ou de l'interface canal est utilisé. Sans certificat, les connexions TLS entrantes échouent. |

Si le port est déjà utilisé, le canal le signale (« bind error ... Retrying... ») et réessaie de l'ouvrir.

#### Notification des appels entrants (`-IN_DEVIO`)

| Valeur | Connexion entrante | Déconnexion de l'appelant |
|---|---|---|
| 0 | L'interface d'échanges de l'appel entrant est prévenue. | L'interface d'échanges et le serveur DevI/O sont prévenus. |
| 1 | L'interface d'échanges et le serveur DevI/O sont prévenus. | L'interface d'échanges et le serveur DevI/O sont prévenus. |
| 2 | Le serveur DevI/O reçoit une demande de connexion non sollicitée portant l'adresse d'appel de la connexion entrante. | Le serveur DevI/O est prévenu. |
| 3 | En version 17.5, ni l'interface d'échanges ni le serveur DevI/O ne sont prévenus. | Le serveur DevI/O est prévenu. |

Dans tous les cas, les données reçues d'un appelant non ignoré sont transmises à l'interface d'échanges de l'appel entrant.

### 4. Adresse d'appel des équipements

Dans la fenêtre de l'équipement, le groupe **Appels sortants** associe à chaque canal un jeu de paramètres canal et une adresse d'appel :

| Adresse d'appel | Description |
|---|---|
| `-TCP S <hôte> <port>` | Connexion TCP vers `<hôte>` (adresse IPv4 ou nom), port `<port>`. |
| `-TLS S <hôte> <port>` | Connexion TLS vers `<hôte>`, port `<port>`. Le canal doit avoir un certificat (`-CERT`). Avec `-MCV` ou `-MODE sofrel`, `<hôte>` est le nom attendu dans le certificat du serveur. |
| `-UDP S <hôte> <port>` | Échange UDP avec `<hôte>`, port `<port>`. Le canal doit avoir un appel entrant `-UDP <port>` avec le même numéro de port : les trames sont émises depuis ce port local. |

### 5. Durée de session et délai d'inactivité

Le jeu de paramètres canal (fenêtre **Paramètres canal**) appliqué à une connexion est celui de l'appel sortant de l'équipement pour une connexion sortante, et celui des **Paramètres entrants** du canal pour une connexion entrante.

| Champ ou paramètre | Description |
|---|---|
| **Durée session maximum** (s) | Durée maximale d'une connexion. À l'échéance, le statut `DEVIO_TIMEOUT_SESSION` (17) est signalé et la connexion est fermée. 0 : pas de limite. |
| **Délai inactivité** (s) | Délai maximal sans réception de données ; il repart à chaque réception. À l'échéance, le statut `DEVIO_TIMEOUT_ACTIVITY` (18) est signalé et la connexion est fermée. 0 : pas de surveillance. |
| `-WS <n>` (champ **Paramètres**) | Signale le statut `DEVIO_WARNING_SESSION_TIME` (78) lorsque `<n>` % de la durée de session sont écoulés (`<n>` de 1 à 99). |
| `-WI <n>` (champ **Paramètres**) | Signale le statut `DEVIO_WARNING_INACTIVITY_TIME` (79) lorsque `<n>` % du délai d'inactivité sont écoulés (`<n>` de 1 à 99). |

### 6. Exemple de fichier d'import XML

Interface canal avec un canal TCP qui écoute le port 502 pour l'interface d'échanges `IE_MODBUS`, et un équipement joint en TCP :

```xml
<IC Mnemonic="IC_Socket" Program="DevIOICSocket.exe" Arguments="-LOG" LinkType="1">
  <Channel Mnemonic="Canal_TCP" Address="Canal_TCP" Arguments="" ChannelParameters="_CParam_NULL" Trace="1">
    <In Interface="IE_MODBUS" Parameters="-TCP 502"/>
  </Channel>
</IC>
...
<Connection Channel="Canal_TCP" Parameters="_CParam_NULL" DeviceCall="-TCP S 192.168.1.10 502"/>
```

Canal TLS avec un certificat propre au canal, magasin de l'ordinateur local, vérification `sofrel` sans contrôle de révocation :

```xml
<Channel Mnemonic="Canal_TCP_Secure" Address="Canal_TCP_Secure" Arguments="-LOG -CERT scada.devIO -MODE sofrel -LM -NOCRL" ChannelParameters="_CParam_NULL" Trace="1">
  <In Interface="IE_LACBUS_TLS" Parameters="-TLS 802"/>
</Channel>
...
<Connection Channel="Canal_TCP_Secure" Parameters="Param_TCPIP" DeviceCall="-TLS S 192.168.1.20 802"/>
```

## Détails techniques

### Vérification des certificats

**Sans `-MCV` ni `-MODE sofrel`** : en connexion sortante, le certificat du serveur est vérifié par Windows lors de l'établissement de la session TLS. Sur un port en écoute, aucun certificat n'est demandé à l'appelant.

**Avec `-MCV`** :

-   **Connexion sortante** : l'interface vérifie la chaîne du certificat du serveur et la correspondance de son nom avec `<hôte>` de l'adresse d'appel, puis sa révocation (sauf `-NOCRL`).
-   **Port en écoute** : l'appelant doit présenter un certificat. L'interface vérifie sa période de validité, sa chaîne, puis sa révocation (sauf `-NOCRL`).
-   **Contrôle de révocation** : par défaut, la liste de révocation de l'émetteur doit se trouver dans le magasin « Autorités de certification racines de confiance » et être en cours de validité, et le certificat ne doit pas y figurer. Avec `-DCRL`, la révocation de toute la chaîne est contrôlée par Windows.

**Avec `-MODE sofrel`** : mêmes vérifications qu'avec `-MCV`, avec deux tolérances :

-   un certificat de serveur dont le nom ne correspond pas à `<hôte>` est accepté si son sujet contient `product.` ;
-   une liste de révocation dont la date de validité est dépassée est acceptée.

### Certificat utilisé

Le certificat est cherché dans le magasin « Personnel » de l'utilisateur qui exécute DevI/O, ou de l'ordinateur local avec `-LM`. Le premier certificat dont le sujet contient `CN=<nom>` est retenu ; le journal affiche son sujet complet (« findCertificate ... : `<sujet>` »).

| Usage | Certificat |
|---|---|
| Connexion TLS sortante | `-CERT` de l'interface canal ou du canal (obligatoire) |
| Port TLS en écoute | `-CERT` de l'appel entrant, sinon `-CERT` de l'interface canal ou du canal |

### Maintien de connexion TCP

Sur les ports TCP et TLS en écoute, le test de présence TCP du système est toujours activé. `-KAT` et `-KAI` (tous deux non nuls) fixent son délai et son intervalle, en millisecondes, sur les ports en écoute et sur les connexions sortantes. En cas d'échec du réglage, le journal affiche « Error setting keepalive values » et la connexion continue.

### Appels entrants UDP

En UDP, il n'y a pas de connexion : la première trame reçue d'une adresse IP crée une connexion entrante d'adresse `-UDP S <adresse IP> <port local>`. Les trames suivantes de la même adresse IP sont rattachées à cette connexion. `-R` et `-RD` ne s'appliquent pas à UDP.

## FAQ et dépannage

### Problèmes courants

**L'interface canal ne démarre pas : « Error: Bad parameters » ou « Error: Bad -IN_DEVIO parameter ».**
La valeur de `-IN_DEVIO` n'est pas numérique ou n'est pas 0, 1, 2 ou 3. Corriger l'argument de l'interface canal ou du canal.

**Le canal passe en `DEVIO_SYSTEM_ERROR` (6) au démarrage : « TCP/IP initialisation error ».**
La couche réseau de Windows n'a pas pu être initialisée sur le poste. Vérifier la configuration réseau du poste.

**La connexion d'un équipement est refusée avec `DEVIO_NOT_AVAILABLE` (31).**
Le nombre de sockets ouverts par le canal a atteint `-NBCNX`. Augmenter la valeur, ou mettre 0 pour ne pas limiter.

**La connexion échoue : « Error connecting ».**
L'équipement n'est pas joignable à l'adresse et au port de l'adresse d'appel. Vérifier l'adresse d'appel (`-TCP S <hôte> <port>`), le réseau et le pare-feu.

**Une connexion UDP sortante échoue immédiatement.**
Le canal n'a pas d'appel entrant `-UDP <port>` avec le port de l'adresse d'appel. Ajouter cet appel entrant au canal.

**Un port n'est pas ouvert en écoute : « bind error ... Retrying... ».**
Le port est déjà utilisé par une autre application ou un autre canal. Libérer le port ou en choisir un autre.

**Une connexion TLS échoue : « secureConnect(Empty Certificate Name) » ou « initAccept(Empty Certificate Name) ».**
Aucun certificat n'est indiqué. Ajouter `-CERT <nom>` au canal, à l'interface canal ou à l'appel entrant.

**Une connexion TLS échoue : « findCertificate(CertFindCertificateInStore) ».**
Aucun certificat dont le sujet contient `CN=<nom>` n'a été trouvé. Vérifier le nom, le magasin « Personnel » utilisé (utilisateur ou ordinateur local avec `-LM`) et le compte qui exécute DevI/O.

**Une connexion TLS échoue au contrôle du certificat : « clientVerifyCertificate », « ServerVerifyCertificate » ou « staticCRLCertificateValidation ».**
Le certificat de l'autre partie, sa chaîne ou sa liste de révocation n'est pas valide (voir « Vérification des certificats »). Installer la chaîne et la liste de révocation, ou utiliser `-NOCRL` si le contrôle de révocation n'est pas souhaité.

**Un appelant se connecte, mais l'interface d'échanges ne reçoit rien : « Unsolicited connection ignored ».**
L'adresse de l'appelant correspond à `-IGN`. Corriger l'adresse ou la plage de `-IGN`.

**Les connexions entrantes ne sont pas prises en compte avec `-IN_DEVIO 3`.**
En version 17.5, la valeur 3 ne prévient ni l'interface d'échanges ni le serveur DevI/O d'une connexion entrante. Utiliser 0, 1 ou 2.

**Une connexion est fermée avec « session timeout » ou « inactivity timeout ».**
La durée de session maximum ou le délai d'inactivité du jeu de paramètres canal est écoulé (statuts `DEVIO_TIMEOUT_SESSION` (17) et `DEVIO_TIMEOUT_ACTIVITY` (18)). Augmenter ces valeurs ou mettre 0.

### Diagnostic

-   Activer `-LOG` sur le canal pour conserver les traces dans le journal, et cocher **Traces écran** pour les suivre en direct.
-   Les traces affichent l'ouverture des connexions (« connected on local port ... »), l'acceptation des connexions entrantes (« Accepting new connection on ... ») et leur notification (« notifyUnsolicitedConnection ... »).
-   `-ASCII` facilite la lecture des protocoles texte ; `-Q` et `-QQ` allègent l'en-tête des lignes de données.

## Annexes et références utiles

-   [Paramètres communs des interfaces d'échanges](../IE/parametres-communs.md)
-   [DevIOIEModbus](../IE/DEVIOIEModbus.md) et [DevIOIELacbus](../IE/DEVIOIELacbus.md) : exemples d'interfaces d'échanges utilisant DevIOICSocket
-   [Statuts DevI/O](../../reference/Status.md)
