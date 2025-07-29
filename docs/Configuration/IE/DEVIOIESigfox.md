# DEVIOIESigfoxV2

## Présentation

L’interface d’échange **DevIOIESigfoxV2** permet d’intégrer des équipements Sigfox dans l’environnement DevI/O. Elle gère la communication avec l’API Sigfox, la collecte des messages, la gestion des acquittements, la configuration des équipements et le mapping des données vers DevI/O.

Cette version V2 apporte des options avancées pour la gestion multi-équipements, la personnalisation des URLs, la gestion des alarmes, la bidirectionnalité et l’optimisation des performances.

---

## Options principales

| Option           | Description                                                                 | Valeur par défaut / Exemple                |
|------------------|-----------------------------------------------------------------------------|--------------------------------------------|
| `-SERVER`        | Nom du serveur DevIO                                                        | Obligatoire                                |
| `-NAME`          | Nom de l’interface d’échange                                                | Obligatoire                                |
| `-LOG`           | Active la journalisation                                                    | (flag)                                     |
| `-IHDC`          | Points dédiés aux historiques                                               | (flag)                                     |
| `-BASEURL`       | URL de base de l’API Sigfox                                                 | `https://api.sigfox.com/v2/`               |
| `-BACKURL`       | URL de callback pour les acquittements                                      |                                            |
| `-LISTEN`        | URL d’écoute pour les messages entrants                                      |                                            |
| `-NUD`           | Désactive la réception de données non sollicitées                           | (flag)                                     |
| `-USER`          | Identifiant API Sigfox                                                      | Obligatoire                                |
| `-PWD`           | Mot de passe API Sigfox                                                     | Obligatoire                                |
| `-GRP`           | Groupe d’équipements                                                        |                                            |
| `-VERBOSE`       | Mode verbeux (logs détaillés)                                               | (flag)                                     |
| `-PL`            | Active le mode payload brut                                                 | (flag)                                     |
| `-ALM`           | Les données sont traitées comme des alarmes                                 | (flag)                                     |
| `-MISC`          | Timer ou paramètre additionnel                                              | `0`                                        |
| `-IT`            | Timeout d’inactivité équipements (secondes)                                 | `60`                                       |
| `-CBS`           | Callback service                                                            | `0`                                        |
| `-CBD`           | Callback data                                                               | `0`                                        |
| `-SIGFOX`        | Chemin du fichier d’import Sigfox                                           |                                            |
| `-FR`            | Description en français                                                     | (flag)                                     |
| `-MAXD`          | Nombre maximum de jours d’historique                                        | `0`                                        |
| `-MAXR`          | Nombre maximum d’enregistrements par jour                                   | `0`                                        |
| `-NG`            | Ignore les messages non conformes                                           | (flag)                                     |
| `-ONE`           | Un device par équipement                                                    | (flag)                                     |
| `-FORCEONE`      | Force un device par équipement même si fichier valide                       | (flag)                                     |
| `-BIDIR`         | Active la communication bidirectionnelle                                    | (flag)                                     |
| `-BID`           | Identifiant backend pour organisation avancée                               |                                            |
| `-ETYPE`         | Type d’équipement                                                           |                                            |
| `-M`             | Modèle de bloc                                                              |                                            |
| `-PROXY`         | Proxy HTTP                                                                  |                                            |

---

## Exemples de configuration

### Exemple minimal
```bash
DEVIOIESigfoxV2.exe -SERVER DevIOSRV -NAME SIGFOX1 -USER api_user -PWD api_pwd
```

### Exemple avancé (multi-équipements, logs, payload brut, bidirectionnel)
```bash
DEVIOIESigfoxV2.exe -SERVER DevIOSRV -NAME SIGFOX1 -USER api_user -PWD api_pwd -LOG -PL -BIDIR -BASEURL https://api.sigfox.com/v2/ -GRP Groupe1
```

---

## Conseils et bonnes pratiques

- Toujours sécuriser les identifiants API (`-USER` et `-PWD`)
- Utiliser `-LOG` et `-VERBOSE` pour le diagnostic lors de la mise en service
- Adapter `-IT`, `-MAXD`, `-MAXR` selon la volumétrie des messages attendus
- Utiliser `-BIDIR` uniquement si la communication descendante est requise
- Pour les architectures complexes, exploiter `-GRP`, `-BID`, `-PROXY` et les URLs personnalisées

---

## Limitations et compatibilité

- L’interface nécessite un accès réseau sortant vers l’API Sigfox
- Les options peuvent évoluer selon les versions DevI/O et Sigfox
- Bien vérifier la compatibilité des modèles d’équipements et des blocs

---

## Voir aussi

- [Documentation Sigfox V2 PDF (ancienne version)](../../resources/old documentation/Documentation DevIO - Interface d'Echanges Sigfox V2.pdf)
- [Outils d’administration DevI/O](../../about.md) 