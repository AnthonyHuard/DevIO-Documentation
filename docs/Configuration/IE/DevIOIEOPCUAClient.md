---
module: OPCUAClient
version: '1.0'
executable: DevIOIEOPCUAClient.exe
kit: setup_DevIOIEOPCUAClient
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; options et comportement vérifiés sur DevI/O 17.5
    version: '1.0'
---

# DevIOIEOPCUAClient

## Introduction

L'interface d'échanges **DevIOIEOPCUAClient** est un client **OPC UA** : elle se connecte à des serveurs OPC UA (automates, passerelles, SCADA, autres serveurs DevI/O) pour en lire et écrire les variables, appeler des méthodes, recevoir des alarmes et lire des historiques. Chaque équipement DevI/O correspond à un nœud (branche) de l'espace d'adresses d'un serveur OPC UA.

L'interface communique directement avec le serveur OPC UA, sans interface canal.

**Fonctions supportées :**

| Fonction | Support |
|---|:---:|
| Lecture par abonnement (valeurs notifiées par le serveur) | x |
| Lecture à la demande (`-READ`) | x |
| Écriture de données (unitaire ou par bloc) | x |
| Appel de méthodes (`-M`) | x |
| Réception des alarmes et conditions (`-EVT`) | x |
| Lecture des historiques du serveur | x |
| Autodécouverte | x |
| Sécurité (signature, chiffrement, certificats) et authentification par utilisateur | x |
| Connexion à l'initiative du serveur (reverse connect, `-R`) | x |
| Transfert de fichiers | partiel (voir « Fichiers ») |

**Prérequis :**

-   Le kit `setup_DevIOIEOPCUAClient` installe dans le répertoire Bin de DevI/O l'exécutable `DevIOIEOPCUAClient.exe`, le fichier de configuration OPC UA `DevIOIEOPCUAClient.config.xml` et les bibliothèques OPC UA de l'OPC Foundation.
-   La tâche « Installer les redistribuables » du kit installe les « OPC UA Sample Applications 1.02 » de l'OPC Foundation ; elle est cochée par défaut si l'outil `Opc.Ua.CertificateGenerator.exe` n'est pas déjà présent sur le poste.
-   Un serveur OPC UA joignable depuis le poste DevI/O.

### Principe de fonctionnement

**Sessions.** À la connexion d'un équipement, l'interface ouvre une session OPC UA avec le serveur désigné par l'adresse de l'équipement. Les équipements qui utilisent le même serveur (même URL) avec la même identité partagent une seule session.

**Lecture.** Par défaut, l'interface crée **un abonnement par équipement** : chaque donnée lue par le serveur DevI/O devient un élément surveillé de cet abonnement. Le serveur OPC UA notifie les changements de valeur ; l'interface les transmet au serveur DevI/O sous forme de lectures non sollicitées, bloc par bloc, à la période `-PP` (45 ms par défaut). Avec `-READ`, chaque lecture du serveur DevI/O est au contraire une lecture directe des valeurs sur le serveur OPC UA.

**Écriture.** Chaque écriture du serveur DevI/O est transmise au serveur OPC UA par le service d'écriture ; une écriture sur un bloc méthode (`-M`) appelle la méthode.

**Perte de connexion.** L'interface surveille la session. Si le serveur ne répond plus, chaque équipement de la session est signalé déconnecté au serveur DevI/O (« unsollicited disconnection ») et la session est fermée. L'interface ne se reconnecte pas d'elle-même : la reconnexion est demandée par le serveur DevI/O (par exemple avec `-AUTOCNX`, voir [Paramètres communs des interfaces d'échanges](parametres-communs.md)).

## Configuration

Les paramètres communs à toutes les interfaces d'échanges (connexion automatique, groupes de lecture, écriture unitaire, etc.) sont décrits dans [Paramètres communs des interfaces d'échanges](parametres-communs.md).

**Lecture des paramètres.** Sur la ligne de commande de l'interface, chaque argument est séparé des autres par des espaces et suivi de sa valeur éventuelle (par exemple `-SERVEROPC opc.tcp://{$m} -PI 500 -LOG`). Dans les paramètres d'un équipement, d'un bloc ou d'une donnée, chaque mot-clé doit être suivi d'un espace ou terminer le texte ; une valeur contenant des espaces peut être placée entre guillemets.

### 1. Fichier de configuration OPC UA et certificats

L'interface lit un fichier de configuration OPC UA au démarrage, cherché dans cet ordre :

1.  le fichier indiqué par l'argument `-CF` ;
2.  `<nom de l'interface>.config.xml` dans la base du projet DevI/O, s'il existe ;
3.  `DevIOIEOPCUAClient.config.xml` dans le répertoire Bin de DevI/O (fichier livré par le kit).

Le fichier chargé est indiqué par le message « Loading configuration from file ». Le fichier livré définit notamment :

| Élément | Valeur livrée |
|---|---|
| Nom de l'application | `DevIO Client Interface` |
| URI de l'application | `urn:localhost:TECHNILOG:DevIOOPCUAClient` |
| Magasins de certificats (répertoires) | `%CommonApplicationData%\Technilog\OPC UA\CertificateStores\` : `PrivateKeys` (certificat de l'interface), `TrustList` (certificats approuvés), `CertificateAuthorities`, `RejectedCertificates` |
| Certificats SHA-1 refusés ; taille de clé minimale | oui ; 2048 bits |
| Délai des opérations | 600 000 ms |
| Délai de session par défaut | 60 000 ms |
| Connexion à l'initiative du serveur (`ReverseConnect`) | section présente en commentaire, inactive |

**Certificat de l'interface.** Au démarrage, l'interface vérifie son certificat d'application dans le magasin `PrivateKeys`. Sa création automatique lorsqu'il n'existe pas relève de la bibliothèque OPC UA `[à confirmer]`.

**Certificat du serveur.** Lorsqu'un serveur présente un certificat qui n'est pas dans la liste des certificats approuvés, la connexion est refusée, sauf avec l'argument `-AU`. Pour approuver durablement un serveur sans `-AU`, placer son certificat dans le magasin `TrustList` `[à confirmer]`.

Lorsque **`-SEC`** est présent, l'interface demande un point de terminaison sécurisé ; le certificat de l'interface doit alors être approuvé par le serveur OPC UA (opération faite sur le serveur) `[à confirmer]`.

### 2. Déclaration de l'interface d'échanges

**Étapes :**

1.  Ouvrir le projet avec **DevI/O Studio**.
2.  Basculer le projet en **lecture/écriture**.
3.  Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échanges**.
4.  Choisir l'exécutable `DevIOIEOPCUAClient.exe` et renseigner les arguments.

**Propriétés de l'interface :**

-   **Exécutable** : `DevIOIEOPCUAClient.exe`.
-   **Argument(s)** : arguments du tableau ci-dessous. **`-SERVEROPC` est obligatoire**, même si toutes les adresses d'équipement sont des URL complètes : sans lui, l'interface affiche « OPCUA Server url not found » et s'arrête. Exemple : `-SERVEROPC opc.tcp://{$m} -AU -LOG`.
-   **Trace (Écran)** : affiche les messages de trace de l'interface (voir « Diagnostic »).

**Remarque** : DevI/O Studio affiche certains arguments sous un libellé qui ne décrit pas leur effet réel : `-PP` (« Période de scrutation des données ») est la période de transmission des valeurs reçues au serveur DevI/O, et non une scrutation du serveur OPC UA ; `-DT` (« Timeout de découverte ») est le délai de recherche des points de terminaison à la connexion et n'intervient pas dans l'autodécouverte ; `-AU` (« Accepter les certificats auto-signés ») accepte tout certificat non approuvé.

**Remarque** : DevI/O Studio propose aussi `-NOP`, qui n'est pas un argument de l'interface (voir [Paramètres communs des interfaces d'échanges](parametres-communs.md)).

#### Arguments de l'interface d'échanges

| Option | Description | Valeur par défaut |
|---|---|---|
| `-AID` | L'adresse d'une donnée est son chemin complet depuis le dossier Objects (préfixé de `-APATH`), sans y ajouter la branche de l'équipement ni l'adresse du bloc. En autodécouverte, les adresses produites sont de la forme `branche<SEP>bloc<SEP>nom`. | sans valeur |
| `-APATH` | Chemin placé devant toutes les adresses traduites en chemin de navigation (branche de l'équipement, blocs, données), à partir du dossier Objects du serveur ; niveaux séparés par `-SEP`. | chaîne vide |
| `-AU` | Accepte un certificat de serveur non approuvé (absent de la liste des certificats approuvés, par exemple auto-signé). Seule l'erreur « certificat non approuvé » est acceptée : un certificat expiré, révoqué ou invalide reste refusé. Sans cet argument, tout certificat en erreur est refusé. | sans valeur |
| `-CD` | Demande la vérification du domaine du certificat du serveur à la création de la session : le nom de machine de l'URL doit figurer dans le certificat publié par le serveur. | sans valeur |
| `-CF` | Fichier de configuration OPC UA (`.config.xml`) à utiliser. Sans cet argument : `<base DevI/O>\<nom de l'interface>.config.xml` s'il existe, sinon `DevIOIEOPCUAClient.config.xml` du répertoire Bin de DevI/O. | chaîne vide |
| `-CS` | À la déconnexion demandée d'un équipement, ferme la session OPC UA si aucun autre équipement connecté ne l'utilise (message « close session »). Sans cet argument, la session reste ouverte jusqu'à l'arrêt de l'interface. Sans effet avec `-NUS`. | sans valeur |
| `-DBA` | Bande morte absolue : une nouvelle valeur n'est notifiée que si elle s'écarte de la précédente de plus de cette valeur (point ou virgule décimale). Ne s'applique qu'aux données numériques (BYTE à DOUBLE, ou tableau de ces types). La valeur la plus proche s'applique : donnée, puis bloc, puis équipement, puis interface ; 0 supprime la bande morte héritée. Si le serveur refuse le filtre, la donnée est abonnée sans bande morte (« deadband refused… subscribing without filter »). Également accepté au niveau : Équipement, Bloc, Donnée. | aucune (pas de bande morte) |
| `-DE` | Autodécouverte : inclut les sources d'événements (HasProperty, HasEventSource, HasNotifier). Un bloc abonnable aux événements reçoit l'argument `-EVT` et ne garde que les champs d'événement connus (Message, EventType, Severity, ActiveState, AckedState…). | sans valeur |
| `-DM` | Autodécouverte : inclut les méthodes exécutables par l'utilisateur ; chacune devient un bloc avec l'argument `-M`, une donnée `StatusCode` et ses arguments `In_<i>` et `Out_<i>` (ces derniers seulement avec `-DP` ou `-DE`). | sans valeur |
| `-DP` | Autodécouverte : inclut les propriétés OPC UA (référence HasProperty) sous l'équipement et dans chaque bloc ; elles deviennent des données. Nécessaire pour découvrir les arguments des méthodes (`-DM`). | sans valeur |
| `-DT` | Délai, en millisecondes, de la recherche des points de terminaison du serveur à la connexion (connexion directe et `-RE`). Malgré le libellé de DevI/O Studio, cet argument n'intervient pas dans l'autodécouverte. | 15000 |
| `-IHDC` | Autodécouverte : chaque variable historisée est aussi placée dans un bloc supplémentaire de même adresse (description suivie de `_H`, périodicité 0, type Entrée), sous le nom `<nom>_H` ; c'est cette copie que vise l'historique créé. Sans cet argument, l'historique vise la donnée elle-même. | sans valeur |
| `-IT` | Délai d'inactivité, en secondes (0 : pas de surveillance). Le délai démarre à la création de l'abonnement d'un équipement et repart à chaque notification reçue. À son expiration, l'interface rattache l'abonnement à la session, le recrée sur le serveur s'il n'existe plus et y replace les données surveillées ; les actions en attente de l'équipement sont annulées. | 0 |
| `-LOG` | Enregistre les messages de trace de l'interface dans un fichier journal `<nom de l'interface>_<horodatage>_log<NNNN>.txt` du répertoire `log` de DevI/O ; un nouveau fichier est ouvert tous les 65 535 messages. | sans valeur |
| `-MAXD` | Profondeur, en jours, de la première lecture d'historique (aucune lecture précédente mémorisée). Les lectures suivantes reprennent au dernier horodatage transmis. | 30 |
| `-MR` | Nombre maximal de valeurs demandées au serveur par requête de lecture d'historique. L'interface enchaîne les requêtes tant que le serveur indique qu'il reste des valeurs : ce n'est pas un plafond global. | 10100 |
| `-NCP` | Autodécouverte : n'exploite que la première réponse du serveur à chaque parcours de nœud, sans demander la suite (points de continuation). Sans effet sur les historiques. | sans valeur |
| `-NID` | Adresses en identifiants de nœud : l'adresse de l'équipement (branche), et celle des données, sont utilisées telles quelles au lieu d'être traduites en chemin de navigation. Activé automatiquement lorsque l'adresse de l'équipement commence par `ns=`. Dans les paramètres d'une donnée, `-NID` a un autre sens (voir les paramètres des données). Également accepté au niveau : Équipement. | sans valeur |
| `-NINDEX` | Index d'espace de noms placé devant chaque niveau des chemins de navigation (`/<index>:nom`). La valeur la plus proche s'applique : donnée, puis bloc, puis équipement, puis interface. Le préfixe `-APATH` utilise toujours l'index de l'interface. Également accepté au niveau : Équipement, Bloc, Donnée. | `2` |
| `-NUS` | À la déconnexion demandée de l'équipement, ne supprime pas l'abonnement et ne ferme pas la session : l'équipement passe déconnecté mais les valeurs notifiées par le serveur OPC UA continuent d'être transmises au serveur DevI/O. À la reconnexion, les anciens abonnements de l'équipement sont supprimés avant d'en créer un nouveau. Actif s'il est présent sur l'interface ou sur l'équipement. Également accepté au niveau : Équipement. | sans valeur |
| `-PI` | Intervalle de publication, en millisecondes, demandé pour l'abonnement de chaque équipement (le serveur peut le réviser ; la valeur retenue est affichée dans le message « subscription created CurrentPublishingInterval »). | 1000 |
| `-PP` | Période, en millisecondes, du traitement des notifications reçues du serveur OPC UA : à chaque période, les valeurs reçues sont transmises au serveur DevI/O bloc par bloc. Il ne s'agit pas d'une scrutation du serveur OPC UA. | 45 |
| `-QS` | Taille de la file d'attente de chaque donnée surveillée sur le serveur (les valeurs les plus anciennes sont écartées), et nombre de valeurs d'une même donnée conservées par l'interface entre deux transmissions au serveur DevI/O. La valeur la plus proche s'applique : donnée, puis bloc, puis équipement, puis interface ; 0 signifie « non renseigné », et 1 est retenu si aucun niveau n'est renseigné. Également accepté au niveau : Équipement, Bloc, Donnée. | 0 |
| `-READ` | Lecture à la demande au lieu d'un abonnement : à chaque lecture du bloc par le serveur DevI/O, les données sont lues une à une sur le serveur OPC UA et leurs valeurs renvoyées dans la réponse. Actif s'il est présent sur l'interface, l'équipement ou le bloc. Également accepté au niveau : Équipement, Bloc. | sans valeur |
| `-SEC` | Connexion directe : demande le choix d'un point de terminaison sécurisé parmi ceux publiés par le serveur. Sans cet argument, un point de terminaison sans sécurité est demandé. La règle de choix est celle de la bibliothèque OPC UA. Également utilisé par `-RE`. | sans valeur |
| `-SEP` | Séparateur des niveaux dans les adresses : chaque occurrence est remplacée par `/<index>:` pour former le chemin de navigation. Si le séparateur n'est pas le point, un point présent dans un nom s'écrit `&.`. | `.` |
| `-SERVEROPC` | Obligatoire. Modèle d'URL du serveur OPC UA, par exemple `opc.tcp://{$m}/{$p}` : `{$m}` est remplacé par `hôte:port` tiré de l'adresse d'appel de l'équipement, `{$p}` par l'argument `-UD` de l'équipement. Le modèle donne l'URL lorsque l'adresse de l'équipement n'est pas une URL ; il fournit aussi le protocole par défaut. Sans cet argument, l'interface affiche « OPCUA Server url not found » et s'arrête. | aucune |
| `-SPATH` | Répertoire contenant le fichier du certificat du serveur `<SPATH>\<SC>.der` (argument `-SC` de l'équipement). Un chemin commençant par `%` est développé (ex. `%CommonApplicationData%`). Vide : répertoire `certs` du magasin des certificats approuvés (TrustedPeerCertificates) du fichier de configuration OPC UA. | chaîne vide |
| `-TM` | Masque des traces de la bibliothèque OPC UA. Les traces dont le masque a au moins un bit commun avec cette valeur sont affichées et enregistrées sous la forme `XXXX message` (masque en hexadécimal), en rouge pour les erreurs, en jaune sinon. | 1 |

### 3. Déclaration de l'équipement

**Propriétés de l'équipement :**

-   **Adresse** : serveur OPC UA et branche de l'équipement (voir ci-dessous).
-   **Adresse d'appel** : `<hôte>:<port>` (ou `-TCP S <hôte> <port>`) du serveur OPC UA ; utilisée pour remplacer `{$m}` dans le modèle `-SERVEROPC`, et pour le port lorsque l'adresse de l'équipement n'en donne pas.
-   **Utilisateur et mot de passe** : identité OPC UA de la session. Si l'utilisateur est renseigné, la session est ouverte avec ce nom d'utilisateur et ce mot de passe ; sinon elle est anonyme.
-   **Timeout** : utilisé uniquement en connexion à l'initiative du serveur (`-R`), comme délai d'attente de l'appel du serveur.
-   **Paramètres** : paramètres du tableau ci-dessous.

**Adresse de l'équipement.** Deux formes sont acceptées :

-   **Nom de branche**, sans `//` (ex. `Usine.Ligne1`) : l'URL du serveur est le modèle `-SERVEROPC`, où `{$m}` est remplacé par l'adresse d'appel `hôte:port` et `{$p}` par le paramètre `-UD` de l'équipement ; la branche de l'équipement est l'adresse entière.
-   **URL** de la forme `[protocole]://hôte[:port][/chemin][|branche]` (ex. `opc.tcp://192.168.1.10:4840/UA/Server|Usine.Ligne1`) :
    -   protocole : celui de l'adresse, sinon le paramètre `-P`, sinon celui du modèle `-SERVEROPC` ;
    -   port : celui de l'adresse, sinon celui de l'adresse d'appel ;
    -   chemin : celui de l'adresse, sinon le paramètre `-UD` ;
    -   branche : la partie qui suit le caractère `|`, sinon le paramètre `-B`.

**Exemple** : avec `-SERVEROPC opc.tcp://{$m}/{$p}`, l'adresse d'appel `192.168.1.10:4840`, le paramètre d'équipement `-UD UA/Server` et l'adresse `Usine.Ligne1`, l'interface se connecte à `opc.tcp://192.168.1.10:4840/UA/Server` et l'équipement correspond au nœud `Usine` → `Ligne1`.

**Attention** : indiquer toujours un port, dans l'adresse ou dans l'adresse d'appel ; sans port, l'URL construite se termine par `hôte:/`. Un nom d'hôte ne peut pas contenir `:`, `/` ni `|` : une adresse IPv6 littérale n'est pas acceptée.

**Branche.** La branche est traduite en nœud OPC UA à partir du dossier `Objects` du serveur : `-APATH` est placé devant, chaque séparateur `-SEP` (point par défaut) sépare deux niveaux, et chaque niveau reçoit l'index d'espace de noms `-NINDEX` (2 par défaut). Ainsi `Usine.Ligne1` désigne le chemin `Objects/2:Usine/2:Ligne1`. Une branche qui commence par `ns=` (par exemple `ns=2;s=Machine1`) est un identifiant de nœud utilisé tel quel : `-NID` est alors activé automatiquement.

**Connexion de l'équipement.** À la connexion demandée par le serveur DevI/O :

1.  l'interface réutilise la session ouverte vers le même serveur avec la même identité, ou en crée une (recherche du point de terminaison selon `-SEC`, dans le délai `-DT`) ;
2.  elle cherche le nœud de la branche ;
3.  l'équipement est déclaré connecté si ce nœud existe **et possède au moins un nœud enfant** ; sinon la connexion échoue avec le message « Branch (address equipment) not found or doesnt exist ».

**Déconnexion.** À la déconnexion demandée par le serveur DevI/O, l'abonnement de l'équipement est supprimé. La session reste ouverte, sauf avec `-CS` si aucun autre équipement ne l'utilise. Avec `-NUS`, l'abonnement est conservé et les valeurs continuent d'être transmises.

**Connexion à l'initiative du serveur (reverse connect).** Avec `-R`, c'est le serveur OPC UA qui appelle l'interface ; celle-ci attend l'appel pendant le **timeout** de l'équipement. Cette fonction nécessite une section `ReverseConnect` active dans le fichier de configuration OPC UA (le port d'écoute de l'interface y est défini) ; elle est en commentaire dans le fichier livré. Le point de terminaison est alors défini par les paramètres `-SM` (mode de sécurité), `-SP` (politique de sécurité) et `-SC` (certificat du serveur), ou découvert avec `-RE`.

**Remarque** : `-SM`, `-SP` et `-SC` ne servent qu'en connexion à l'initiative du serveur. En connexion directe, le point de terminaison est choisi uniquement selon `-SEC` ; un `-SM` différent de `None_1` exige toutefois `-SC`, sans quoi la connexion est refusée.

**Délai d'inactivité.** Avec `-IT`, si aucune notification n'est reçue pendant le délai, l'interface vérifie l'abonnement de l'équipement et le recrée sur le serveur s'il a disparu ; les actions en attente de l'équipement sont annulées.

#### Arguments de l'équipement

| Option | Description | Valeur par défaut |
|---|---|---|
| `-B` | Branche de l'équipement (nœud de départ dans l'espace d'adresses du serveur) lorsque l'adresse de l'équipement est une URL qui n'indique pas de branche. | chaîne vide |
| `-CU` | Avec `-SW` : utilise le magasin de l'utilisateur courant au lieu de celui de l'ordinateur local. | sans valeur |
| `-DBA` | Bande morte absolue : une nouvelle valeur n'est notifiée que si elle s'écarte de la précédente de plus de cette valeur (point ou virgule décimale). Ne s'applique qu'aux données numériques (BYTE à DOUBLE, ou tableau de ces types). La valeur la plus proche s'applique : donnée, puis bloc, puis équipement, puis interface ; 0 supprime la bande morte héritée. Si le serveur refuse le filtre, la donnée est abonnée sans bande morte (« deadband refused… subscribing without filter »). Également accepté au niveau : Interface, Bloc, Donnée. | aucune (pas de bande morte) |
| `-NID` | Adresses en identifiants de nœud : l'adresse de l'équipement (branche), et celle des données, sont utilisées telles quelles au lieu d'être traduites en chemin de navigation. Activé automatiquement lorsque l'adresse de l'équipement commence par `ns=`. Dans les paramètres d'une donnée, `-NID` a un autre sens (voir les paramètres des données). Également accepté au niveau : Interface. | sans valeur |
| `-NINDEX` | Index d'espace de noms placé devant chaque niveau des chemins de navigation (`/<index>:nom`). La valeur la plus proche s'applique : donnée, puis bloc, puis équipement, puis interface. Le préfixe `-APATH` utilise toujours l'index de l'interface. Également accepté au niveau : Interface, Bloc, Donnée. | `2` |
| `-NUS` | À la déconnexion demandée de l'équipement, ne supprime pas l'abonnement et ne ferme pas la session : l'équipement passe déconnecté mais les valeurs notifiées par le serveur OPC UA continuent d'être transmises au serveur DevI/O. À la reconnexion, les anciens abonnements de l'équipement sont supprimés avant d'en créer un nouveau. Actif s'il est présent sur l'interface ou sur l'équipement. Également accepté au niveau : Interface. | sans valeur |
| `-P` | Protocole de l'URL (ex. `opc.tcp`) lorsque l'adresse de l'équipement commence par `//`. À défaut, le protocole du modèle `-SERVEROPC` est utilisé. | chaîne vide |
| `-QS` | Taille de la file d'attente de chaque donnée surveillée sur le serveur (les valeurs les plus anciennes sont écartées), et nombre de valeurs d'une même donnée conservées par l'interface entre deux transmissions au serveur DevI/O. La valeur la plus proche s'applique : donnée, puis bloc, puis équipement, puis interface ; 0 signifie « non renseigné », et 1 est retenu si aucun niveau n'est renseigné. Également accepté au niveau : Interface, Bloc, Donnée. | 0 |
| `-R` | Connexion à l'initiative du serveur OPC UA (reverse connect) : l'interface attend que le serveur l'appelle, pendant le timeout de l'équipement. Nécessite une section `ReverseConnect` dans le fichier de configuration OPC UA. Le point de terminaison est construit à partir de `-SM`, `-SP` et `-SC`. | sans valeur |
| `-RE` | Comme `-R`, avec découverte des points de terminaison : une première connexion du serveur sert à lire ses points de terminaison et à en choisir un selon `-SEC` ; la session est créée sur une seconde connexion. Implique `-R`. | sans valeur |
| `-READ` | Lecture à la demande au lieu d'un abonnement : à chaque lecture du bloc par le serveur DevI/O, les données sont lues une à une sur le serveur OPC UA et leurs valeurs renvoyées dans la réponse. Actif s'il est présent sur l'interface, l'équipement ou le bloc. Également accepté au niveau : Interface, Bloc. | sans valeur |
| `-SC` | Certificat du serveur, utilisé en connexion à l'initiative du serveur (`-R`) : nom commun (CN) du certificat avec `-SW`, sinon nom du fichier `.der` sans extension (voir `-SPATH`). Obligatoire si `-SM` est différent de `None_1` : sans lui, « certificate CN/File name not found » et la connexion est refusée. | chaîne vide |
| `-SM` | Mode de sécurité du point de terminaison en connexion à l'initiative du serveur (`-R`) : `None_1`, `Sign_2` ou `SignAndEncrypt_3`, en respectant la casse. Une autre valeur est ignorée (mode None). Un mode autre que `None_1` exige `-SC`, y compris en connexion directe où il n'a pas d'autre effet. | `None_1` |
| `-SP` | Politique de sécurité du point de terminaison en connexion à l'initiative du serveur (`-R`) : `None`, `Basic128Rsa15`, `Basic256`, `Aes128_Sha256_RsaOaep`, `Basic256Sha256` ou `Aes256_Sha256_RsaPss`. Sans effet en connexion directe. | `None` |
| `-SW` | Cherche le certificat `-SC` dans le magasin Windows « Personnel » (My) de l'ordinateur local, par nom de sujet ; si plusieurs certificats correspondent, le premier valide à la date du jour est retenu. | sans valeur |
| `-UD` | Chemin de l'URL du serveur : remplace `{$p}` dans le modèle `-SERVEROPC`, ou sert de chemin lorsque l'adresse de l'équipement est une URL sans chemin. | chaîne vide |

### 4. Blocs et données

**Adresses.** Par défaut, le nœud d'une donnée est désigné par le chemin `branche` + `bloc` + `donnée`, chaque partie pouvant contenir plusieurs niveaux séparés par `-SEP`, et chaque niveau recevant l'index d'espace de noms `-NINDEX` (la valeur de la donnée, sinon celle du bloc, de l'équipement, puis de l'interface).

| Configuration | Nœud OPC UA désigné |
|---|---|
| Équipement `Machine1`, bloc `Axes`, donnée `X.Pos` | `Objects/2:Machine1/2:Axes/2:X/2:Pos` |
| Même chose avec `-APATH Usine.L1` | `Objects/2:Usine/2:L1/2:Machine1/2:Axes/2:X/2:Pos` |
| Bloc d'adresse `BlocD`, donnée `Temp` | `Objects/2:Machine1/2:Temp` (le bloc `BlocD` désigne les variables placées directement sous l'équipement) |
| Donnée `Temp` avec le paramètre `-NINDEX 3` | `Objects/2:Machine1/2:Axes/3:Temp` |
| Donnée d'adresse `ns=2;s=Ligne1.Temp` | ce nœud, désigné par son identifiant |
| Avec `-AID`, donnée `Machine1.Axes.Temp` | `Objects/2:Machine1/2:Axes/2:Temp` (l'adresse de la donnée est le chemin complet) |

Une adresse qui commence par `ns=` est toujours un identifiant de nœud ; sa syntaxe (`ns=2;s=…`, `ns=2;i=…`) est celle de la bibliothèque OPC UA. Les formes `i=…` sans `ns=` et `nsu=…` ne sont pas reconnues comme identifiants. Si `-SEP` n'est pas le point, un point contenu dans un nom s'écrit `&.`.

**Lecture par abonnement (par défaut).**

-   La première lecture d'un bloc par le serveur DevI/O crée l'abonnement de l'équipement (s'il n'existe pas encore) et y ajoute les données du bloc. L'abonnement utilise l'intervalle de publication `-PI` ; chaque donnée utilise la taille de file `-QS` et, pour les données numériques, la bande morte `-DBA`.
-   Cette première lecture ne renvoie pas de valeur (statut `DEVIO_NO_BD_REFRESH` (22) si l'abonnement réussit, `DEVIO_NO_OK` (1) s'il échoue, `DEVIO_BAD_CONFIG` si le nœud est introuvable). Les valeurs arrivent ensuite par notification et sont transmises au serveur DevI/O à la période `-PP`, accompagnées de l'horodatage source (à défaut, celui du serveur OPC UA).
-   Une donnée déjà abonnée n'est pas abonnée une seconde fois.
-   L'abonnement est supprimé à la déconnexion de l'équipement (sauf `-NUS`) ; il n'y a pas de désabonnement bloc par bloc.

**Lecture à la demande (`-READ`).** Aucun abonnement n'est créé : chaque lecture du bloc lit ses données une à une sur le serveur OPC UA et renvoie les valeurs. La lecture s'arrête à la première donnée en erreur.

**Écriture.** Chaque donnée écrite est convertie dans le type OPC UA correspondant à son type DevI/O (voir « Conversion des types ») et envoyée par le service d'écriture. Un refus du serveur donne le statut `DEVIO_NO_OK` (1).

**Sens d'accès.** Une lecture d'un bloc ou d'une donnée de type Sortie est refusée (« Bad IO Type for input »), une écriture d'un bloc ou d'une donnée de type Entrée aussi (« Bad IO Type for output »), avec le statut `DEVIO_ILLEGAL` (7).

**Bloc méthode (`-M`).** L'adresse du bloc est le nom de la méthode, placée sous le nœud de l'équipement. L'appel est déclenché par une **écriture** sur le bloc :

-   les données d'adresse `In_0`, `In_1`, … sont les arguments d'entrée, dans l'ordre de leur numéro ;
-   les données d'adresse `Out_0`, `Out_1`, … reçoivent les arguments de sortie ;
-   la donnée d'adresse `StatusCode` reçoit le code de retour de l'appel ;
-   la lecture du bloc ne fait rien.

En cas de refus d'un argument ou de code de retour en erreur, seule `StatusCode` est mise à jour. L'autodécouverte (`-DM`) crée ces blocs et ces données.

**Bloc d'alarmes (`-EVT`).** L'adresse du bloc désigne le nœud OPC UA qui émet les événements. Seuls les événements de type condition (alarmes) sont traités. Une donnée reçoit un champ de condition lorsque son adresse contient `<source><SEP><condition>` suivi d'un des suffixes :

| Suffixe (après `-SEP`) | Champ reçu |
|---|---|
| `Message` | message de l'alarme |
| `EventType` | type d'événement |
| `Severity` | sévérité (UInt16) |
| `Retain` | indicateur de conservation |
| `EventId` | identifiant de l'événement (16 octets) |
| `EnabledState`, `EnabledState<SEP>Id`, `EnabledState<SEP>EffectiveDisplayName` | état d'activation |
| `DialogState`, `Prompt`, `DefaultResponse`, `LastResponse`, `OkResponse`, `CancelResponse` | conditions de dialogue |

Les valeurs sont horodatées par l'heure de l'événement. La taille de file d'un bloc d'alarmes est celle du bloc (`-QS`). `ActiveState` et `AckedState`, proposés par l'autodécouverte, ne sont pas alimentés en 17.5.

**Attention** : sur un même équipement, ne pas mélanger blocs de données et blocs d'alarmes : le premier bloc lu fixe le traitement des notifications de l'abonnement de l'équipement, et les blocs de l'autre sorte ne reçoivent plus de valeurs.

#### Arguments des blocs

| Option | Description | Valeur par défaut |
|---|---|---|
| `-DBA` | Bande morte absolue : une nouvelle valeur n'est notifiée que si elle s'écarte de la précédente de plus de cette valeur (point ou virgule décimale). Ne s'applique qu'aux données numériques (BYTE à DOUBLE, ou tableau de ces types). La valeur la plus proche s'applique : donnée, puis bloc, puis équipement, puis interface ; 0 supprime la bande morte héritée. Si le serveur refuse le filtre, la donnée est abonnée sans bande morte (« deadband refused… subscribing without filter »). Également accepté au niveau : Interface, Équipement, Donnée. | aucune (pas de bande morte) |
| `-EVT` | Bloc d'événements : l'interface s'abonne aux événements du nœud désigné par l'adresse du bloc. Les données reçoivent les champs des conditions (alarmes) selon leur adresse. | sans valeur |
| `-FMI` | Bloc de fichiers : index d'espace de noms des méthodes de fichier (Open, Read, Write, Close, CreateFile, createDirectory, Delete). Sans cet argument, l'index `-NINDEX` de l'interface est utilisé (la valeur 0 déclarée n'est pas appliquée). | `-NINDEX` de l'interface |
| `-M` | Bloc méthode : l'adresse du bloc est le nom d'une méthode de l'objet équipement. Une écriture sur le bloc appelle la méthode avec les données `In_<n>` comme arguments d'entrée ; les données `Out_<n>` et `StatusCode` reçoivent les résultats. La lecture du bloc ne fait rien. | sans valeur |
| `-NINDEX` | Index d'espace de noms placé devant chaque niveau des chemins de navigation (`/<index>:nom`). La valeur la plus proche s'applique : donnée, puis bloc, puis équipement, puis interface. Le préfixe `-APATH` utilise toujours l'index de l'interface. Également accepté au niveau : Interface, Équipement, Donnée. | `2` |
| `-QS` | Taille de la file d'attente de chaque donnée surveillée sur le serveur (les valeurs les plus anciennes sont écartées), et nombre de valeurs d'une même donnée conservées par l'interface entre deux transmissions au serveur DevI/O. La valeur la plus proche s'applique : donnée, puis bloc, puis équipement, puis interface ; 0 signifie « non renseigné », et 1 est retenu si aucun niveau n'est renseigné. Également accepté au niveau : Interface, Équipement, Donnée. | 0 |
| `-READ` | Lecture à la demande au lieu d'un abonnement : à chaque lecture du bloc par le serveur DevI/O, les données sont lues une à une sur le serveur OPC UA et leurs valeurs renvoyées dans la réponse. Actif s'il est présent sur l'interface, l'équipement ou le bloc. Également accepté au niveau : Interface, Équipement. | sans valeur |

#### Paramètres des données

| Option | Description | Valeur par défaut |
|---|---|---|
| `-DBA` | Bande morte absolue : une nouvelle valeur n'est notifiée que si elle s'écarte de la précédente de plus de cette valeur (point ou virgule décimale). Ne s'applique qu'aux données numériques (BYTE à DOUBLE, ou tableau de ces types). La valeur la plus proche s'applique : donnée, puis bloc, puis équipement, puis interface ; 0 supprime la bande morte héritée. Si le serveur refuse le filtre, la donnée est abonnée sans bande morte (« deadband refused… subscribing without filter »). Également accepté au niveau : Interface, Équipement, Bloc. | aucune (pas de bande morte) |
| `-NINDEX` | Index d'espace de noms placé devant chaque niveau des chemins de navigation (`/<index>:nom`). La valeur la plus proche s'applique : donnée, puis bloc, puis équipement, puis interface. Le préfixe `-APATH` utilise toujours l'index de l'interface. Également accepté au niveau : Interface, Équipement, Bloc. | `2` |
| `-QS` | Taille de la file d'attente de chaque donnée surveillée sur le serveur (les valeurs les plus anciennes sont écartées), et nombre de valeurs d'une même donnée conservées par l'interface entre deux transmissions au serveur DevI/O. La valeur la plus proche s'applique : donnée, puis bloc, puis équipement, puis interface ; 0 signifie « non renseigné », et 1 est retenu si aucun niveau n'est renseigné. Également accepté au niveau : Interface, Équipement, Bloc. | 0 |
| `-DT` | Donnée STRING : la valeur est écrite comme date et heure (DateTime), après analyse du texte. Ajouté par l'autodécouverte (longueur 19). Distinct de l'argument `-DT` de l'interface. | — |
| `-UID` | Donnée STRING : la valeur est écrite comme identifiant unique (Guid). | — |
| `-NID` | Donnée STRING : la valeur est écrite comme identifiant de nœud (NodeId). | — |
| `-ENID` | Donnée STRING : la valeur est écrite comme identifiant de nœud étendu (ExpandedNodeId). | — |
| `-QN` | Donnée STRING : la valeur est écrite comme nom qualifié (QualifiedName). | — |
| `-LT` | Donnée STRING : la valeur est écrite comme texte localisé (LocalizedText). | — |
| `-ST` | Donnée ULONG : la valeur est écrite comme code d'état OPC UA (StatusCode) au lieu d'un entier non signé 32 bits. Ajouté par l'autodécouverte aux variables de type StatusCode. | — |
| `-I8` | Donnée ARRAY, en écriture : 8 octets sont écrits comme un entier signé 64 bits (Int64), un multiple de 8 octets comme un tableau d'Int64 ; une autre taille provoque l'erreur « Type not found ». | — |
| `-U8` | Comme `-I8`, pour des entiers non signés 64 bits (UInt64). | — |

### 5. Conversion des types

**Du serveur OPC UA vers DevI/O.** La valeur reçue est convertie dans le type de la donnée déclaré dans DevI/O Studio :

| Type OPC UA | Conversion |
|---|---|
| Boolean, SByte, Byte, Int16, UInt16, Int32, UInt32, Int64, UInt64, Float, Double, StatusCode | conversion numérique ; vers STRING : texte ; vers ARRAY : élément par élément |
| Tableau d'un de ces types | vers ARRAY (`DEVIO_BAD_CONFIG` si le tableau dépasse la taille de la donnée) ; vers un type simple, seulement s'il n'a qu'un élément |
| ByteString | octets |
| String, DateTime, Guid, NodeId, ExpandedNodeId, QualifiedName, LocalizedText | texte, tronqué à la taille de la donnée (format du texte `[à confirmer]`) ; vers un type numérique, valeur analysée |
| Autres types (structures, énumérations, tableaux de textes…) | non supportés : message « Type not supported », statut `DEVIO_NO_OK` (1) |

**Remarque** : les types LONG et ULONG de DevI/O font 32 bits : une valeur Int64 ou UInt64 lue dans une telle donnée est tronquée.

**De DevI/O vers le serveur OPC UA (écriture) :**

| Type DevI/O | Type OPC UA écrit |
|---|---|
| BOOL | Boolean |
| BYTE | Byte |
| CHAR, UCHAR | SByte |
| SHORT / USHORT | Int16 / UInt16 |
| INT / UINT | Int32 / UInt32 |
| LONG | Int32 |
| ULONG | UInt32 ; StatusCode avec `-ST` |
| FLOAT / DOUBLE | Float / Double |
| STRING | String ; avec un mot-clé : DateTime (`-DT`), Guid (`-UID`), NodeId (`-NID`), ExpandedNodeId (`-ENID`), QualifiedName (`-QN`), LocalizedText (`-LT`) |
| ARRAY | tableau du type des éléments ; Int64 ou UInt64 avec `-I8` ou `-U8` |

Le type OPC UA écrit doit correspondre au type de la variable sur le serveur : choisir le type DevI/O en conséquence (par exemple USHORT pour une variable UInt16).

**Statut des valeurs.** Le code d'état OPC UA de chaque valeur est traduit ainsi : Good → `DEVIO_OK` (0), Uncertain → `DEVIO_ILLEGAL` (7), Bad → `DEVIO_NO_OK` (1). En lecture à la demande (`-READ`), Uncertain n'est pas distingué.

### 6. Historiques

L'interface lit les historiques des variables historisées du serveur OPC UA (lecture des valeurs brutes, horodatage source). Chaque lien de l'historique DevI/O désigne une donnée par l'adresse de son bloc et son adresse (format `[bloc][donnée]`, sinon statut `DEVIO_BAD_PARAMETERS`).

-   **Première lecture** : depuis `-MAXD` jours (30 par défaut) jusqu'à l'instant présent. **Lectures suivantes** : depuis le dernier horodatage transmis. Les dates de début et de fin éventuellement indiquées dans la demande ne sont pas utilisées.
-   Les valeurs sont demandées par paquets de `-MR` (10 100 par défaut) ; l'interface enchaîne les demandes jusqu'à la dernière valeur.
-   Seules les valeurs de qualité Good sont transmises, en enregistrements de type mesures/états.
-   Une donnée introuvable ou en erreur est ignorée sans faire échouer la lecture.

### 7. Autodécouverte et configuration XML

L'autodécouverte d'un équipement connecté parcourt l'espace d'adresses du serveur OPC UA à partir de la branche de l'équipement. Elle est lancée par le serveur DevI/O à la demande de l'outil de configuration XML : voir [AutoConfiguration](../../Exploitation/Autoconfiguration.md). Le serveur DevI/O doit être démarré.

**Ce qui est créé :**

-   les variables placées directement sous l'équipement : bloc `BlocD` ;
-   chaque objet placé sous l'équipement : un bloc d'adresse égale à son nom de navigation (son identifiant avec `-NID`), de période 1000 ms, de type Entrée, ou Entrée/Sortie avec `-SINGLEWRITE` s'il contient une donnée accessible en écriture ; les objets de type fichier, catégorie d'alias et serveur sont ignorés ;
-   dans chaque bloc, toutes les variables, à toute profondeur, nommées `B<n>_<chemin>` (chemin des noms de navigation séparés par `-SEP`), d'adresse `<chemin>` ;
-   pour chaque variable historisée, un historique `B<n>_H_<k>` (ou `H_<k>` dans `BlocD`) lié à la donnée (avec `-IHDC`, à sa copie dans un bloc `_H`).

**Sens d'accès** : lecture et écriture → Entrée/Sortie ; écriture seule → Sortie ; lecture ou historique → Entrée ; une variable sans droit d'accès est ignorée.

**Types** : Boolean → BOOL, SByte → CHAR, Byte → BYTE, Int16 → SHORT, UInt16 → USHORT, Int32 → INT, UInt32 → UINT, Int64 → LONG, UInt64 → ULONG, StatusCode → ULONG (`-ST`), Float → FLOAT, Double → DOUBLE, String → STRING (255), DateTime → STRING (19, `-DT`), Guid → STRING (36, `-UID`), NodeId → STRING (`-NID`), ExpandedNodeId → STRING (`-ENID`), QualifiedName → STRING (`-QN`), LocalizedText → STRING (`-LT`), ByteString → tableau de BYTE. Les tableaux à une dimension deviennent des ARRAY ; les tableaux de textes et les autres types sont ignorés (message « devio data type not found »).

Les arguments `-DP` (propriétés), `-DE` (alarmes, blocs `-EVT`) et `-DM` (méthodes, blocs `-M`) étendent la découverte ; `-NCP` la limite à la première réponse du serveur pour chaque nœud. Les unités et les bornes des variables ne sont pas découvertes.

**Attention** : en 17.5, avec `-DM`, dès qu'un bloc contient une méthode, ce bloc et les blocs suivants ne sont pas créés. Avec `-DE`, la découverte des blocs peut échouer (« readBlocAttributes failed »), et le paramètre d'un bloc d'alarmes peut être produit sous la forme `-EVT-NINDEX <n>`, qui n'est pas reconnue : ajouter l'espace manquant.

### 8. Fichiers

L'interface traite les demandes de fichiers du serveur DevI/O sur un bloc de type Sortie ou Entrée/Sortie (même pour une lecture) : lecture (`DEVIO_UNLOAD`), écriture (`DEVIO_LOAD`) et suppression (`DEVIO_DEL`), en appelant les méthodes de fichier du serveur OPC UA (Open, Read, Write, Close, CreateFile, Delete). L'index d'espace de noms de ces méthodes est le paramètre de bloc `-FMI`, sinon `-NINDEX` de l'interface.

-   **Bloc d'adresse `SINUMERIK`** : chemins côté équipement `\MPF.DIR\<fichier>` (programmes pièces), `\SPF.DIR\<fichier>` (sous-programmes) ou `\WKS.DIR\<pièce>\<fichier>` (pièces), traduits vers `Sinumerik\FileSystem\…` ; autre chemin : « Bad sinumerik Dir ».
-   **Autre bloc** : chemin `\<dossier>\<fichier>` relatif au nœud de l'équipement ; le nom du fichier ne peut contenir que des lettres, des chiffres, `_` et `.`.

**Attention** : en 17.5, cette fonction n'est pas exploitable en l'état : l'écriture transmet le chemin du fichier source au lieu de son contenu, le statut final des opérations sur fichier n'est pas fiable, et un point dans le nom du fichier est interprété comme un séparateur de niveaux avec `-SEP` par défaut. Une donnée d'adresse `-FT` dans le bloc est lue mais sans effet.

## Détails techniques

### Abonnements

Réglages fixes de l'abonnement de chaque équipement : compteur de maintien 10, durée de vie 10 000 intervalles de publication, 1000 notifications au plus par publication, priorité 100. L'intervalle d'échantillonnage demandé pour chaque donnée est 0. La valeur d'intervalle de publication retenue par le serveur est affichée dans le message « subscription created CurrentPublishingInterval ».

Entre deux transmissions au serveur DevI/O (période `-PP`), l'interface conserve pour chaque donnée au plus `-QS` valeurs ; au-delà, la plus ancienne est écartée. Si une donnée reçoit une nouvelle valeur alors que son bloc attend d'être transmis, ce bloc est transmis d'abord.

Si le serveur refuse la bande morte d'une donnée, l'interface l'abonne sans bande morte (message « deadband refused… subscribing without filter »).

### Traces de la bibliothèque OPC UA

L'argument `-TM` (1 par défaut) sélectionne les traces de la bibliothèque OPC UA à afficher : une trace est affichée si son masque a au moins un bit commun avec `-TM`. La signification de chaque bit est celle des masques de trace de la bibliothèque de l'OPC Foundation `[à confirmer]` ; DevI/O Studio limite la valeur à 1023.

## FAQ et dépannage

### Problèmes courants

**L'interface s'arrête au démarrage avec « OPCUA Server url not found ».**
L'argument `-SERVEROPC` est absent de la ligne de commande ; il est obligatoire.

**« Error: Initializing an OPCUA client session(...) ».**
Le serveur est injoignable à l'URL construite (vérifier l'adresse, l'adresse d'appel et le port), aucun point de terminaison ne convient (`-SEC`), le délai `-DT` est dépassé, ou, avec `-R`, la section `ReverseConnect` est absente du fichier de configuration.

**« Exception creating session » suivi de « Server not connected or doesnt exist ».**
Le serveur refuse la session : certificat de l'interface non approuvé par le serveur, certificat du serveur non approuvé (ajouter `-AU` ou approuver le certificat), utilisateur ou mot de passe refusé, ou domaine du certificat différent avec `-CD`.

**« Branch (address equipment) not found or doesnt exist ».**
Le nœud de la branche n'existe pas (vérifier `-APATH`, `-SEP`, `-NINDEX`) ou n'a aucun nœud enfant.

**Une donnée ne reçoit jamais de valeur.**
Vérifier le message « monitoredItem failed(node Id not found …) » (adresse incorrecte). Après un échec d'abonnement, la donnée n'est pas réabonnée tant que l'équipement n'est pas déconnecté puis reconnecté. Vérifier aussi qu'un bloc d'alarmes n'est pas mélangé à des blocs de données sur le même équipement.

**L'écriture d'une donnée est refusée par le serveur.**
Le type OPC UA écrit (voir « Conversion des types ») ne correspond pas au type de la variable : adapter le type de la donnée DevI/O ou ajouter le mot-clé de type.

**L'équipement est déconnecté sans demande (« unsollicited disconnection »).**
La session OPC UA ne répond plus. L'interface ne se reconnecte pas seule : utiliser la connexion automatique du serveur DevI/O.

### Diagnostic

Les messages de trace sont affichés lorsque la case « Trace (Écran) » de l'interface est cochée. L'argument `-LOG` les enregistre en outre dans un fichier `<nom de l'interface>_<horodatage>_log<NNNN>.txt` du répertoire `log` de DevI/O.

| Message | Signification |
|---|---|
| `OPCUA Server url not found` | `-SERVEROPC` absent : l'interface s'arrête |
| `Loading configuration from file <fichier>` | Fichier de configuration OPC UA chargé |
| `Error: Initializing an OPCUA client session(<...>)` | Échec de la recherche du point de terminaison ou de la connexion à l'initiative du serveur |
| `Exception creating session: <...>` | Session refusée par le serveur (certificat, identité, sécurité) |
| `Server not connected or doesnt exist` | Échec de la connexion à la session |
| `invalid session (<code>), creating a new session` | Session réutilisée invalidée par le serveur : une nouvelle session est créée |
| `Finding equipment(<...>) in <url>` | Recherche de la branche de l'équipement |
| `Branch (address equipment) not found or doesnt exist` | Branche introuvable ou sans enfant : connexion refusée |
| `Exception Parse path: <...>` | Chemin de navigation invalide |
| `certificate CN/File name not found` | `-SM` différent de `None_1` sans `-SC` |
| `certificate store path not found` | Aucun répertoire de certificats pour `-SC` |
| `password unscramble Error` | Mot de passe de l'équipement illisible |
| `Waiting for reverse connection to <url>` | Attente de l'appel du serveur (`-R`) |
| `Error on Reverse Connect callback <...>` | Pas d'appel du serveur dans le timeout, ou erreur |
| `<équipement>: unsollicited disconnection` | Session perdue : équipement déconnecté |
| `close session` | Session fermée à la déconnexion (`-CS`) |
| `subscription created CurrentPublishingInterval(<n>)` | Abonnement créé ; intervalle retenu par le serveur |
| `monitoredItem failed(node Id not found <...>)` | Adresse de donnée introuvable |
| `subscribe failed for <...>` | Échec de l'abonnement d'un bloc |
| `Invalid -DBA value <...> (ignored)` | Bande morte illisible ou négative |
| `deadband refused… subscribing without filter` | Bande morte refusée par le serveur |
| `Error when reading data for <...>` | Échec d'une lecture à la demande (`-READ`) |
| `Failed to write data(<...>)` / `write data(<...>) failed(<...>)` | Écriture refusée par le serveur |
| `Type not found` | Type DevI/O non convertible en écriture (par exemple `-I8` sur une taille qui n'est pas multiple de 8) |
| `OpcVariantToDevio… Type not supported (<...>)` | Type OPC UA reçu non supporté |
| `call method(NodeId not found for <...>)` | Méthode introuvable (bloc `-M`) |
| `call method status code (<...>)` | Code de retour en erreur de la méthode |
| `Bad IO Type for input` / `Bad IO Type for output` | Sens d'accès incompatible avec le bloc ou la donnée |
| `historyRead(node Id not found for <...>)` | Donnée d'historique introuvable |
| `Bad data address` | Lien d'historique au mauvais format |
| `discovery no data found` | Autodécouverte sans résultat |
| `devio data type not found for(<...>)` | Variable de type non supporté ignorée par l'autodécouverte |
| `Equipment(<...>) : Beginning / Ending <action> with success / with error` | Suivi des actions (connexion, lecture, écriture, découverte, historique, fichier) |

## Annexes et références utiles

**Propriétés sans effet.** Le nombre d'essais de l'équipement n'est pas utilisé ; son timeout ne sert qu'en connexion à l'initiative du serveur (`-R`).

-   [Paramètres communs des interfaces d'échanges](parametres-communs.md)
-   [Interface applicative DevIOOPCUAServer](../IA/DEVIOOPCUAServer.md) : serveur OPC UA de DevI/O
-   [AutoConfiguration](../../Exploitation/Autoconfiguration.md)
