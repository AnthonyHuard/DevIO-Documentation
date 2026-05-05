# DEVIOIETRSII

## Introduction

L'interface **DEVIOIETRSII** permet l'intégration d'équipements utilisant le protocole TRSII dans l'environnement DevIO. Elle supporte les familles d'équipements **DOMINO (ACS)**, **CLIP**, **EASY**, **REDY** et **FORCE** de la marque **WIT**.

> Dans DevIO, REDY est traité comme EASY.

## Compatibilité

| Équipement | TRSII | SOFBUS | TCP/IP | RS485 | Modem |
|-----------|:------:|:------:|:------:|:-----:|:-----:|
| DOMINNO (ACS) | x | | x | x | x |
| CLIP | x | | x | x | x |
| EASY | x | | x | x | x |
| REDY | x (mode EASY) | | x | x | x |
| FORCE | x | | x | x | x |

> Dans DevIO, `REDY` est traité comme `EASY`.

---

## Fonctions supportées

| Type de données | Temps réel | Historique | Paramétrage | Synchronisation horaire | Découverte |
|-----------------|:----------:|:----------:|:-----------:|:------------------------:|:----------:|
| TRSII (EASY/REDY/CLIP/FORCE) | x | x | x | x | x |
| Checksum optionnel | x | | | | |
| Auto-découverte | x | | | | x |

---

## Paramètres et configuration

### Déclaration de l'interface d'échange

> **Comment déclarer l'interface d'échange ?**
>
> 1. Ouvrir votre projet avec **Dev I/O Studio**
> 2. Réaliser l'**import base binaire** si nécessaire
> 3. Basculer le projet en **lecture/écriture**
> 4. Cliquer-droit sur **Interfaces d'échanges** et sélectionner **Nouvelle interface d'échange**
>
> **Assurez-vous que le service Dev I/O soit arrêté.**

#### Propriétés

| Propriété | Valeur |
|----------|--------|
| Mnémonique | `IE_TRSII` |
| Description | `Interface TRSII` |
| Exécutable | `DevioIETRSII.exe` |
| Services empilés | `3` |
| Temps attente réponse | `5000` |
| Réessais | `3` |

#### Arguments

| Argument | Commentaire |
|----------|-------------|
| `-LOG` | active les traces de fonctionnement du protocole |
| `-IHDC` | génère des items séparés pour données temps réel et historiques (autodécouverte) |
| `-DIR X` | lecture du journal d'alarme dans WIT et DOMINNO, direction téléphonique n°X (1 à 5) |
| `-WIT` | lecture/écriture des états de ressources et historiques des équipements WitNet |

---

### Déclaration d'un modèle d'équipement

> **Comment déclarer un modèle d'équipement ?**
>
> 1. Ouvrir votre projet avec **Dev I/O Studio**
> 2. Réaliser l'**import base binaire** si nécessaire
> 3. Basculer le projet en **lecture/écriture**
> 4. Cliquer-droit sur l'interface d'échanges **DEVIOIETRSII** > **Nouvel équipement**
>
> **Assurez-vous que le service Dev I/O soit arrêté.**

#### Propriétés

| Propriété | Valeur |
|----------|-------|
| Mnémonique | `Equip_TRSII` |
| Description | `Modèle TRSII` |
| Adresse | Identité de l'équipement (20 caractères, compléter avec des espaces si besoin) |
| Temps attente réponse | `0` (ms, par défaut) |
| Réessais | `0` (par défaut) |

#### Arguments

| Argument | Commentaire |
|----------|-------------|
| `-TEQUI <type>` | type d'équipement : `DOMINNO`, `CLIP`, `EASY` ou `FORCE` |
| `-CHECKSUM` | active le checksum (impose le séparateur TAB 0x09) |
| `-FINTRAME <CR\|ETX>` | caractère de fin de trame à envoyer |
| `-PWD <code accès>` | mot de passe à envoyer |
| `-SEPAR <ESP>` | caractère séparateur de champ (`ESP` = 0x20 ; sinon TAB 0x09) |
| `-STIME` | met à jour date et heure dans l'équipement lors de la connexion |
| `-FASTC` | connexion plus rapide s'il n'y a pas d'appels entrants |

#### Appels sortants

Associer un ou plusieurs canaux disponibles (Socket, Modem, RS485). Se référer à la doc interface canal.

---

### Déclaration de l'interface canal (IC)

Chaque type de canal physique dispose de son propre exécutable :

| Canal | Exécutable |
|-------|-----------|
| RS232 / RS485 / RS422 | `DevIOICRs232Ex.exe` |
| Modem (TAPI Windows) | `DevIOICModem.exe` |
| TCP/IP (socket) | `DevIOICSocket.exe` |

#### Paramètres de transmission série

| Paramètre | Valeur |
|-----------|--------|
| Vitesse | 9600 bauds |
| Format | 7 bits de données |
| Parité | paire |
| Bit de stop | 1 |

#### Propriétés (exemple TCP/IP)

| Propriété | Valeur |
|-----------|--------|
| Mnémonique | `IC_Socket` |
| Exécutable | `DevIOICSocket.exe` |
| Liaison | `TCPIP` |
| Arguments | `-LOG` |
| Services empilés | `3` |
| Temps attente réponse | `5000` |
| Réessais | `3` |

---

### Déclaration du canal

#### Propriétés

| Propriété | Valeur |
|-----------|--------|
| Mnémonique | `Canal_TCP` |
| Adresse | `Canal_TCP` |
| Paramètres | (vide) |
| Arguments | `-LOG` |
| Paramètres entrants | `Param_TCPIP` |
| Famille d'événements | `4` |

#### Appels entrants

| Interface d'échanges | Paramètres |
|---------------------|-----------|
| `IE_WIT` | `-TCP 50001` |

---

## Protocole TRSII

### Échanges ASCII
- Maître ↔ esclaves
- Format : `<Requête><ESP/TAB><DONNEES>[<ESP>CHECKSUM]<CR|CRLF|ETX>`

### Contrôles
| Mnémonique | Hex | Rôle |
|-----------|-----|------|
| ESPACE | 20 | Séparateur |
| HT | 09 | Séparateur |
| ETX | 03 | Fin |
| CR | 0D | Fin |
| CR LF | 0A | Fin |

### Checksum
1. Somme des valeurs ASCII de tous les caractères (sauf CR/ETX de fin)
2. Modulo 64 (reste de la division entière)
3. Complément à 64 du modulo
4. Ajout de 64 au complément
5. Si checksum présent, le séparateur de champ doit être obligatoirement le caractère HT (0x09)

### Niveaux d'accès
- 0-3 : fonctions limitées
- 4 : toutes fonctions

### Requêtes TRSII

| Fonction | EASY/REDY | CLIP | FORCE |
|----------|:---------:|:----:|:-----:|
| Lecture niveau d'accès | `ACCES` | `ACCES` | `ACCES` |
| Lecture identité équipement | `IDENT?` | `IDENT?` | `IDENT?` |
| Écriture identité équipement | `IDENT!` | `IDENT!` | `IDENT!` |
| Lecture version logicielle | — | `REF?` | `REF?` |
| Lecture plus ancien événement non acquitté | `EVEN?` | `EVEN?` | `EVEN?` |
| Acquittement plus ancien événement | `EVEN!` | `EVEN!` | `EVEN!` |
| Lecture des événements | `J?` | `J?` | `J?` |
| Lecture état d'une ressource | `ETAT?` | `ETAT?` | `ETAT?` |
| Écriture état d'une ressource | `ETAT!` | `ETAT!` | `ETAT!` |
| Lecture de la date | `DATE?` | `DATE?` | `DATE?` |
| Écriture de la date | `DATE!` | `DATE!` | `DATE!` |
| Lecture de l'heure | `TIME?` | `TIME?` | `TIME?` |
| Écriture de l'heure | `TIME!` | `TIME!` | `TIME!` |
| Lecture paramètres d'une ressource | `RESS?` | `RESS?` | `RESS?` |
| Demande état d'une trace (autodécouverte) | `TP?` | `TP?` | `TRACE?` |
| Demande état d'une trace (historique) | `T?` | `T?` | `TRACE?` |
| Demande planning horaire d'une boucle | — | `PB?` | `PB?` |
| Écriture planning horaire d'une boucle | — | `PB!` | `PB!` |
| Demande planning horaire d'une exception | — | `PE?` | `PE?` |
| Écriture planning horaire d'une exception | — | `PE!` | `PE!` |
| Demande liste des ressources d'un planning | — | `PA?` | `PA?` |
| Écriture ressources d'un planning annuel | — | `PA!` | `PA!` |
| Demande liste des plannings | `eRESSL?` | — | — |
| Demande liste des labels des plannings | `eRESS?` | — | — |
| Écriture planning quotidien/hebdomadaire | `eRESS!` | — | — |

> Numéros de ressource : 1–255 pour CLIP et DOMINNO, 0–127 pour FORCE, 0–999 pour EASY.

---

## Mise en service et supervision

- Démarrage auto (DevIO) ou manuel CLI
- Vérifier état connexion, trames et codes de statut équipement
- Debug : activer `-LOG` sur l'interface d'échanges et analyser les traces écran

## Annexes utiles
- [DevIO Studio - Gestion des interfaces](../../about.md)