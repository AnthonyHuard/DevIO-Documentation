---
module: Prérequis
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Reprise sur le squelette de la documentation en ligne ; vérification sur les kits DevI/O 17.5
    version: '17.5'
---

# Prérequis

Cette page liste ce que le poste doit fournir avant l'installation de DevI/O 17.5.

## Système d'exploitation

DevI/O s'exécute uniquement sous Windows **64 bits** : les programmes d'installation refusent de s'exécuter sur un système 32 bits.

| Système d'exploitation |
|---|
| Windows 10 |
| Windows 11 |
| Windows Server 2016 |
| Windows Server 2019 |
| Windows Server 2022 |
| Windows Server 2025 |

**Remarque** : les programmes d'installation n'imposent pas de version minimale de Windows. La liste ci-dessus est celle des systèmes pris en charge par Technilog [à confirmer].

## Configuration matérielle

| Composant | Configuration minimale |
|---|---|
| Processeur | 2,3 GHz, 64 bits, 2 cœurs recommandés |
| Mémoire | 8 Go minimum, 16 Go recommandés |
| Espace disque | 100 Go ou plus |

**Remarque** : ces valeurs sont des recommandations de dimensionnement [à confirmer]. Le besoin réel dépend du nombre d'équipements, de la fréquence d'acquisition et de la durée de conservation des journaux et des archives.

## Droits

L'installation doit être lancée par un compte **administrateur** du poste : elle installe un service Windows, écrit dans le registre de l'ordinateur et peut modifier le chemin système.

## Composants Windows

| Composant | Utilisé par | Installation |
|---|---|---|
| Redistribuable Visual C++ 2013 (x64) | Serveur DevI/O | Installé automatiquement par `setup_DevIO` |
| Redistribuable Visual C++ 2015 (x64) | Serveur DevI/O | Installé automatiquement par `setup_DevIO` |
| .NET Framework 4.7.2 ou supérieur | DevI/O Studio, icône de notification, DevI/O Configuration XML | **Non installé par les kits** : à installer au préalable s'il est absent |

## Réseau

Ouvrez dans le pare-feu les ports utilisés par votre projet : ports des équipements interrogés, ports d'écoute des appels entrants, ports des interfaces applicatives (OPC UA, MQTT…). Ils sont décrits dans la page de chaque interface.

## Étape suivante

[Installation](Installation.md)
