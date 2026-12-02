# DevIOIETRSII

## Introduction

L'interface **DEVIOIETRSII** permet l'intégration d'équipements utilisant le protocole **TRSII** dans l'environnement Dev I/O. Elle supporte les familles d'équipements **DOMINNO (ACS)**, **CLIP**, **EASY**, **REDY** et **FORCE** de la marque **WIT**.

> Dans Dev I/O, REDY est traité comme EASY.

Le protocole repose sur des échanges de messages ASCII entre un maître (le PC supportant Dev I/O) et des esclaves. Il autorise 4 types de requêtes :

| Type | Représentation | Exemple |
|---|---|---|
| Question | nom de la requête + `?` | `ETAT?` |
| Réponse | nom de la requête + `=` | `ETAT=` |
| Commande | nom de la requête + `!` | `ETAT!` |
| Statut | — | renseignement sur le dialogue |

**Fonctions supportées :** temps réel, historique, paramétrage, synchronisation horaire et découverte (autodécouverte).

> L'interface ne supporte pas l'émission de multiples requêtes vers un même équipement : les réponses sont traitées en mode **synchrone**, dans l'ordre des questions posées.

---

## Configuration

### 1. Déclaration de l'interface d'échanges (`IE_TRSII`)

**Étapes :**

1. Ouvrir le projet avec **Dev I/O Studio**.
2. Réaliser l'**import base binaire** si nécessaire.
3. Basculer le projet en **lecture/écriture**.
4. Clic droit sur **Interfaces d'échanges** → **Nouvelle interface d'échange**.

> **Attention :** le service Dev I/O doit être **arrêté** avant toute modification.

**Propriétés :**

| Champ | Valeur |
|---|---|
| Mnémonique | libre, ex. `IE_TRSII` |
| Description | libre (optionnel) |
| Exécutable | `DevioIETRSII.exe` |
| Services empilés | `3` |
| Temps attente réponse | `5000` |
| Réessais | `3` |

**Arguments :**

| Argument | Commentaire |
|---|---|
| `-LOG` | Active les traces de fonctionnement du protocole |
| `-IHDC` | Génère des items séparés pour les données temps réel et historiques (autodécouverte) |
| `-DIR X` | Lecture du journal d'alarme dans WIT et DOMINNO, direction téléphonique n°X (1 à 5) |
| `-WIT` | Lecture/écriture des états de ressources et des historiques des équipements configurés avec `DevIOIEWitNet.exe` |

### 2. Déclaration du modèle d'équipement

**Étapes :**

1. Ouvrir le projet avec **Dev I/O Studio** (si ce n'est pas déjà fait).
2. Réaliser l'**import base binaire** si nécessaire.
3. Basculer le projet en **lecture/écriture**.
4. Clic droit sur l'interface d'échanges **`IE_TRSII`** créée précédemment → **Nouvel équipement**.

> **Attention :** le service Dev I/O doit être **arrêté** avant toute modification.

**Propriétés :**

| Champ | Valeur |
|---|---|
| Mnémonique | libre, ex. `Equip_TRSII` |
| Description | libre (optionnel) |
| Adresse | identité de l'équipement sur **20 caractères** (compléter avec des espaces si besoin) |
| Temps attente réponse | `0` (ms, par défaut) |
| Réessais | `0` (par défaut) |

**Arguments :**

| Argument | Commentaire |
|---|---|
| `-TEQUI <type>` | Type d'équipement : `DOMINNO`, `CLIP`, `EASY` ou `FORCE` |
| `-CHECKSUM` | Active le checksum (impose alors le séparateur TAB, 0x09) |
| `-FINTRAME <CR\|ETX>` | Caractère de fin de trame à envoyer |
| `-PWD <code accès>` | Mot de passe à envoyer |
| `-SEPAR <ESP>` | Caractère séparateur de champ (`ESP` = 0x20 ; sinon TAB 0x09) |
| `-STIME` | Met à jour la date et l'heure dans l'équipement lors de la connexion |
| `-FASTC` | Connexion plus rapide en l'absence d'appels entrants |

---

### 3. Fichier d'import XML

Pour importer la configuration, créer un fichier xml et importer le dans le repertoire d'échange XML de votre projet **``..\Data\Base\<projet>_DB_BIN_XML\Update\Request``**

???- example "DevIOIETRSII"

    <a href="downloads/DevIOIETRSII.xml" download="DevIOIETRSII.xml" style="display: inline-block; padding: 8px 16px; background-color: #17a2b8; color: white; border-radius: 4px; text-decoration: none; font-weight: bold; margin-bottom: 15px;">Télécharger</a>

      ```xml

        <?xml version="1.0" encoding="UTF-8"?>
        <DevioDbUpdate DevIO="17.5" DLL="1.0">
          <IE Mnemonic="IE_WIT" Program="DevIOIETRSII.exe" Arguments="-LOG -IHDC" Services="3" Timeout="5000" Retries="3" />
          <IC Mnemonic="IC_Socket" Program="DevIOICSocket.exe" Arguments="-LOG" LinkType="1">
            <Channel Mnemonic="Canal_TCP" Address="Canal_TCP" ChannelParameters="Param_TCPIP">
              <In Interface="IE_WIT" Parameters="-TCP 50001" />
            </Channel>
          </IC>
          <Device Mnemonic="Modele_easy" Address="REDY_TECH" NumeroTelephone="??:50001">
            <DeviceParameters Parameters="-TEQUI EASY -CHECKSUM" Timeout="5000" Retries="3" />
            <Parameters>
              <Connection Channel="Canal_TCP" Parameters="Param_TCPIP" DeviceCall="-TCP S ?? 50001" />
            </Parameters>
          </Device>
        </DevioDbUpdate>
      ```

--- 

## Détails techniques

### Format des trames

```
<Nom_requête><ESPACE ou HT><DONNEES><ESPACE ou CHECKSUM><CR ou CR LF ou ETX>
```

| Mnémonique | Hex | Rôle |
|---|---|---|
| ESPACE | 20 | Séparateur de champ |
| HT (tabulation) | 09 | Séparateur de champ |
| ETX | 03 | Caractère de fin |
| CR | 0D | Caractère de fin |
| CR LF | 0A | Caractère de fin |

**Calcul du checksum** (facultatif, mais recommandé pour fiabiliser les échanges) :

1. Somme des valeurs ASCII de tous les caractères de la requête (hors CR/ETX final).
2. Modulo 64 de cette somme (reste de la division entière).
3. Complément à 64 du modulo obtenu.
4. Ajout de 64 au complément.

> Si la requête comporte un checksum, le séparateur de champ doit obligatoirement être le caractère HT (0x09).

**Niveaux d'accès :** 0 à 3 pour des fonctions limitées, 4 pour l'accès à toutes les fonctions.

**Paramétrage recommandé de la transmission série :** 9600 bauds, 7 bits de données, parité paire, 1 bit de stop.

### Requêtes TRSII supportées

| Fonction | EASY/REDY | CLIP | FORCE |
|---|:---:|:---:|:---:|
| Lecture niveau d'accès | `ACCES` | `ACCES` | `ACCES` |
| Lecture identité équipement | `IDENT?` | `IDENT?` | `IDENT?` |
| Écriture identité équipement | `IDENT!` | `IDENT!` | `IDENT!` |
| Lecture version logicielle | — | `REF?` | `REF?` |
| Lecture plus ancien événement non acquitté | `EVEN?` | `EVEN?` | `EVEN?` |
| Acquittement plus ancien événement | `EVEN!` | `EVEN!` | `EVEN!` |
| Lecture des événements | `J?` | `J?` | `J?` |
| Lecture état d'une ressource | `ETAT?` | `ETAT?` | `ETAT?` |
| Écriture état d'une ressource | `ETAT!` | `ETAT!` | `ETAT!` |
| Lecture/écriture date | `DATE?` / `DATE!` | `DATE?` / `DATE!` | `DATE?` / `DATE!` |
| Lecture/écriture heure | `TIME?` / `TIME!` | `TIME?` / `TIME!` | `TIME?` / `TIME!` |
| Lecture paramètres d'une ressource | `RESS?` | `RESS?` | `RESS?` |
| Trace (autodécouverte) | `TP?` | `TP?` | `TRACE?` |
| Trace (historique) | `T?` | `T?` | `TRACE?` |
| Planning horaire boucle | — | `PB?` / `PB!` | `PB?` / `PB!` |
| Planning horaire exception | — | `PE?` / `PE!` | `PE?` / `PE!` |
| Liste des ressources d'un planning annuel | — | `PA?` / `PA!` | `PA?` / `PA!` |
| Liste des plannings | `eRESSL?` | — | — |
| Liste des labels des plannings | `eRESS?` | — | — |
| Écriture planning quotidien/hebdomadaire | `eRESS!` | — | — |

> Numéros de ressource : 1 à 255 pour CLIP et DOMINNO, 0 à 127 pour FORCE, 0 à 999 pour EASY.

### Adressage des équipements

Le réseau TRSII peut être exploité en mode :

- **Parallèle** : l'identité de l'équipement est insérée avant le nom de la requête.
  Exemple : `<SYSTEME01><ESPACE><DATE?>`
- **Série** : il faut indiquer le chemin complet jusqu'à l'équipement visé.
  Exemple, pour atteindre `SYSTEME02` situé derrière `SYSTEME01` : `<SYSTEME01><ESPACE><SYSTEME02><ESPACE><DATE?>`

> Une commande transmise sans identité est comprise par tous les équipements reliés au réseau.

### Blocs, entrées/sorties

Chaque équipement est modélisé sous forme d'un ensemble d'entrées/sorties regroupées en **blocs**. Un bloc correspond à un ensemble d'E/S échangées simultanément dans une même trame TRSII.

**Règles générales :**

- Les blocs en lecture sont configurés en entrée, ceux en écriture en sortie ; les blocs supportant les deux peuvent être configurés en entrée/sortie.
- Les adresses des blocs doivent être différentes pour un même équipement.
- Il ne peut y avoir qu'un seul bloc `J` (lecture des événements) par équipement.
- Il est conseillé de ne pas dépasser 10 informations par bloc.

**Adresse d'un bloc de ressources :** constituée du plus petit et du plus grand numéro de ressource séparés par un tiret (ex. `1-10`).

**Cas particulier DOMINNO** — blocs regroupant certaines ressources spécifiques, adressés par préfixe :

| Préfixe | Type de bloc | Exemple |
|---|---|---|
| `P_` | PID | `P_13` |
| `C_` | Courbe de chauffe | `C_12` |
| `O_` | Optimiseur | `O_11` |

> Pour DOMINNO, l'écriture dans les ressources de type Optimiseur se fait uniquement via le module de configuration XML (écriture des programmes horaires).

**Correspondance requêtes / adresses (extrait) :**

| Requête TRSII | Adresse E/S | Type E/S |
|---|---|---|
| `ACCES` | `CODE_ACCES` | E |
| `IDENT?` | `IDENTITE_IDENT`, `VERSION_SOFT_IDENT`, `TYPE_EQT_IDENT`, `LIBELLE_EQT_IDENT` | E |
| `IDENT!` | `IDENTITE_IDENT` | S |
| `ETAT?` / `ETAT!` | N° de ressource | E/S |
| `RESS?` | N° de ressource | E |
| `EVEN?` | N° de ressource | E |
| `EVEN!` | N° de ressource | — |

> L'écriture de l'identité de l'équipement (`IDENT!`) n'est pas recommandée.

### Lecture d'historiques

Un historique est adressé dans l'équipement et regroupe des E/S identiques ou différentes ; chaque E/S est archivée avec une valeur, un état et un horodatage à la source.

| Requête (historique) | Requête (bloc) | Contenu |
|---|---|---|
| `EVEN? (J)` | `EVEN? (J)` | N° ressource |
| `J?` | `J?` | Index ou date du dernier événement connu (vide si aucun) |

### Mise à l'heure et lecture de l'horloge

Ce type d'entité n'appartient à aucun bloc réel : au sens de Dev I/O, il correspond à un « bloc fictif » géré via le paramétrage spécifique de l'entité **Datation**, sans adresse à renseigner.

**Champs de l'entité Datation :**

| Champ adresse | Valeur |
|---|---|
| Adr. Jour | `JOUR` |
| Adr. Mois | `MOIS` |
| Adr. Année | `ANNEE` |
| Adr. Heure | `HEURE` |
| Adr. Minute | `MINUTE` |
| Adr. Seconde | `SECONDE` |
| Adr. Jour Semaine | — |
| Adr. Num. Semaine | — |

### Historique (entité)

| Champ | Valeur |
|---|---|
| Mnémonique | doit être strictement `Journal` |
| Adresse | doit être strictement `Journal` |
| Paramètres | `-ALARMS` (optionnel) |

### Fichier — plannings horaires

| Champ | Valeur |
|---|---|
| Mnémonique | doit être strictement `Planning` |
| Adresse | doit être strictement `PLANNING` |
| Paramètres | adresses des données de plages horaires, préfixées par `A` (annuel), `H` (hebdomadaire) ou `O` (optimiseur, DOMINNO uniquement). Ex. `A43 H44 O12` — rempli automatiquement lors de l'autodécouverte DOMINNO |
| Répertoire source | chemin du fichier XML contenant les programmes horaires |

**Règles de nommage par gamme d'équipement :**

- **DOMINNO** : nom du planning sous la forme `O_<NumRessource>`, `H_<NumRessource>` ou `A_<NumRessource>` (ex. `O_12`). Le « mode verrouillé » d'un planning Optimiseur se trouve dans le champ `OffPeriodValue`. Une période non configurée porte la valeur `99` pour les heures/minutes de début et de fin.
- **CLIP** : 4 plannings numérotés de `01` à `04` (`IDPlanning`). Chaque exception suit le format `ListeXY_ExceptWZ` (ex. `List01_Except01`).
- **EASY** : le numéro de ressource doit apparaître dans le champ `Name`. Les périodes actives (`InPeriodValue`) et la valeur par défaut (`OffPeriodValue`) utilisent les labels associés.
- **FORCE** : ne supporte pas les plannings.

### Gestion des appels entrants

Un équipement peut initier une communication (alarme, historique saturé, etc.). Séquence de traitement :

1. Détection de l'appel entrant par l'interface canal (statut `DEVIO_INCOMING_CALL`).
2. Identification de l'équipement et connexion logique (`DEVIO_EQUIPMENT_CONNECTION`).
3. Lecture de l'historique des événements.
4. Démarrage de la lecture des données périodiques.

> La fin de communication est décidée par l'interface de gestion des canaux, après expiration d'un délai d'inactivité paramétrable.
>
> Chaque équipement doit posséder une identité unique pour être reconnu lors d'un appel entrant.

### Modes multistations, multicanaux

- **Multistations** : plusieurs équipements peuvent être raccordés à un même canal, en mode multipoints.
- **Multicanaux** : une même interface TRSII peut gérer simultanément plusieurs équipements répartis sur des canaux différents (RS485, modem, TCP/IP, convertisseurs TCP/IP–RS485).

> Rappel : les réponses restent traitées en mode synchrone, une seule requête en cours par équipement.

### Statuts et codes d'erreur

**Statut de l'interface :**

| Code | Description |
|---|---|
| `DEVIO_OK` | Interface opérationnelle |
| `DEVIO_WAIT_INIT` | Interface en cours d'initialisation |
| `DEVIO_SYSTEM_ERROR` | Erreur système irrémédiable |
| `DEVIO_BAD_CONFIG` | Configuration incorrecte (commande inconnue) |

**Statut d'un équipement :**

| Code | Description |
|---|---|
| `DEVIO_OK` | Équipement opérationnel |
| `DEVIO_EQUIPMENT_CONNECTION` | Connexion logique établie, cycles d'échange actifs |
| `DEVIO_EQUIPMENT_DISCONNECTION` | Déconnexion, plus aucun échange possible tant que non reconnecté |
| `DEVIO_ACCES_DENIED` | Code d'accès erroné ou manquant |

**État d'une donnée :**

| Code | Description |
|---|---|
| `DEVIO_OK` | Donnée correcte |
| `DEVIO_ILLEGAL` | Type de donnée incorrect |
| `DEVIO_TIMEOUT_RESPONSE` | Timeout sur donnée apériodique |
| `DEVIO_BUSY` | Système occupé |
| `DEVIO_CHECKSUM_ERROR` | Erreur de checksum |
| `DEVIO_ACCES_DENIED` | Commande rejetée |
| `DEVIO_BAD_PARAMETERS` | Erreur de paramétrage |
| `DEVIO_NO_OK` | Donnée invalide |

## FAQ et dépannage

### Problèmes courants

**Q : L'équipement ne répond pas**
- Vérifier la configuration série (vitesse, parité, bits)
- Contrôler l'adresse de l'équipement
- Tester la liaison physique

**Q : Erreurs de checksum**
- Vérifier que `-CHECKSUM` est activé des deux côtés
- Contrôler l'utilisation du séparateur HT
- Vérifier l'intégrité de la liaison

**Q : Problèmes de synchronisation horaire**
- Vérifier que `-STIME` est activé
- Contrôler les droits d'accès sur l'équipement
- Vérifier l'heure système du serveur DevIO

### Diagnostic

- Utiliser les traces (`-NBTR`) pour analyser les échanges
- Activer `-LOG` pour les logs détaillés
- Utiliser un analyseur de protocole sur la liaison série

---

## Annexes et références utiles

- Documentation technique des équipements Sofrel