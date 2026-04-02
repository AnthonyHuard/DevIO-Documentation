# DEVIOIETRSII

## Introduction

Ceci est un guide pratique pour paramétrer l'interface **DEVIOIETRSII**.

Elle permet de connecter des équipements TRSII à DevIO : DOMINO (ACS), CLIP, EASY, REDY, FORCE.

> Dans DevIO, REDY est traité comme EASY.

## Objectif

Installer et configurer rapidement, avec les points essentiels sans théorie inutile.

## Compatibilité

| Équipement | TRSII | SOFBUS | TCP/IP | RS485 | Modem |
|-----------|:------:|:------:|:------:|:-----:|:-----:|
| DOMINO (ACS) | x | | x | x | x |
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

### Exemple Configuration XML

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

> Note : pour importer la configuration, déposer le fichier dans le répertoire d’échange XML du projet :
> `..\Data\Base\<projet>_DB_BIN_XML\Update\Request`

---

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
| Mnémonique | `IE_WIT` |
| Description | `Interface TRSII` |
| Exécutable | `DevIOIETRSII.exe` |
| Services empilés | `3` |
| Temps attente réponse | `5000` |
| Réessais | `3` |

#### Arguments

| Argument | Commentaire |
|----------|-------------|
| `-DLL <RTUMaster> \| <TCPIP>` | variante de transport | 
| `-IHDC` | sépare TR/HIST | 
| `-LOG` | active logs | 
| `-DESC` | découverte avec libellé | 
| `-TEQUI EASY/CLIP/FORCE/DOMINO` | type équipement | 
| `-CHECKSUM` | checksum obligatoire | 
| `-STIME` | synchronisation horaire | 
| `-WIT` | décodage Witnet |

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
| Mnémonique | `Modele_easy` |
| Description | `Modèle TRSII` |
| Adresse | `REDY_TECH` |
| Temps attente réponse | `5000` |
| Réessais | `3` |
| Utilisateur | (si nécessaire) |
| Mot de passe | (si nécessaire) |

#### Arguments

| Argument | Commentaire |
|----------|-------------|
| `-TEQUI EASY` | type d'équipement | 
| `-CHECKSUM` | active checksum | 
| `-IHDC` | TR/HIST séparé | 
| `-LOG` | active logs |

#### Appels sortants

Associer un ou plusieurs canaux disponibles (Socket, Modem, RS485). Se référer à la doc interface canal.

---

### Déclaration de l'interface canal (IC)

#### Propriétés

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
1. Somme ASCII (sans CR/ETX)
2. Modulo 64
3. Complément 64 + 64
4. Si checksum du message, séparateur TAB obligatoire

### Niveaux d'accès
- 0-3 : fonctions limitées
- 4 : toutes fonctions

### Requêtes TRSII

| Fonction | EASY/REDY | CLIP | FORCE |
|----------|-----------|------|-------|
| Accès | ACCES | ACCES | ACCES |
| Identité | IDENT? | IDENT? | IDENT? |
| Version | - | REF? | REF? |
| Événement | EVEN?/EVEN! | etc.
| État | ETAT?/ETAT! | ... |
| Date | DATE?/DATE! | ... |
| Heure | TIME?/TIME! | ... |
| Paramètres | RESS? | ... |
| Traces | TP?/T? | TRACE? |
| Planification | eRESS etc. | PB/PE/PA ... |

---

## Mise en service et supervision

- Démarrage auto (DevIO) ou manuel CLI
- Vérifier état connexion, trames et KAP/KAM
- Debug : `-LOG`, `-NBTR`, analyser logs

## FAQ dépannage rapide

- Équipement non répond : vérifier adresse, liaison, paramètres série
- Checksum KO : vérifier flags, séparateur TAB
- Synchro horaire KO : vérifier `-STIME`, droits devIO

## Annexes utiles
- [DevIO Studio - Gestion des interfaces](../../about.md)
- [Configuration des canaux série](../IC/IC.md)
