# DevIOIELacbusPC

## Introduction

L'interface **DevIOIELacbusPC** permet l'intégration d'équipements utilisant le protocole **LACBUS-PC** dans l'environnement DevIO. Cette interface spécialisée gère la communication avec les **passerelles SOFREL FR4000** et équipements de télémétrie LACROIX, supportant les adresses FR1000 et FR4000 avec gestion des connexions sollicitées et non sollicitées.

**LACBUS-PC** est le protocole Ethernet utilisé par les passerelles SOFREL pour transmettre les données de télémétrie vers les systèmes SCADA industriels. La **passerelle FR4000** centralise jusqu'à 500 RTU SOFREL et data loggers pour la gestion des réseaux d'eau et d'infrastructure.

**Cas d'usage typiques** :
- Intégration de passerelles SOFREL FR4000 (LACROIX)
- Communication avec des RTU et data loggers SOFREL
- Supervision de réseaux d'eau potable et eaux usées
- Gestion de télémétrie industrielle via SCADA
- Collecte de données de réseaux APN privés/publics
- Monitoring d'infrastructures critiques d'eau et énergie

---

## Compatibilité et prérequis

- **Versions supportées** : DevIO v6.0 et supérieures (version interface V1.0)
- **Environnements** : Windows (toutes versions compatibles DevIO)
- **Dépendances** : 
  - Passerelles SOFREL FR4000 ou équipements compatibles LACBUS-PC
  - RTU SOFREL et data loggers de télémétrie
  - Connectivité Ethernet vers les passerelles
  - Support du protocole LACBUS-PC (LACROIX/SOFREL)
  - Configuration des adresses FR1000/FR4000
  - Réseaux APN privés ou publics pour la télémétrie

---

## Fonctionnalités supportées

- **Protocole LACBUS-PC** : Communication Ethernet SOFREL/LACROIX
- **Passerelles FR4000** : Intégration des passerelles SOFREL FR4000
- **Centralisation RTU** : Support jusqu'à 500 RTU SOFREL par passerelle
- **Data loggers** : Intégration illimitée de data loggers de télémétrie
- **Réseaux APN** : Support des réseaux privés et publics
- **Connexions sécurisées** : Gestion des tunnels VPN et sécurité
- **Discovery automatique** : Détection des équipements SOFREL
- **Mode verbeux** : Diagnostic avancé des communications
- **Gestion des connexions** : Contrôle des connexions sollicitées/non sollicitées
- **Points séparés** : Support IHDC pour séparer données temps réel et historiques
- **Télémétrie SCADA** : Intégration avec systèmes de supervision industrielle

---

## Configuration de l'interface

### Paramètres de ligne de commande

| Paramètre | Description | Valeur par défaut |
|-----------|-------------|-------------------|
| `-SERVER` | Nom du serveur DevIO | (obligatoire) |
| `-NAME` | Nom interne de l'interface | (obligatoire) |
| `-IHDC` | Création de points séparés pour données temps réel et historiques | (flag) |
| `-FR1000` | Adresse FR1000 (exclusif avec FR4000) | (obligatoire) |
| `-FR4000` | Adresse FR4000 (exclusif avec FR1000) | (obligatoire) |
| `-PC` | Numéro PC FR1000 | `1` |
| `-NUC` | Pas de connexion non sollicitée | (flag) |
| `-CT` | Temps de connexion commande (s) | `60` |
| `-LOG` | Activer les logs détaillés | (flag) |

### Contraintes de paramètres

- **Exclusivité FR1000/FR4000** : Les paramètres `-FR1000` et `-FR4000` ne peuvent pas être utilisés simultanément
- **Paramètre obligatoire** : Au moins un des paramètres `-FR1000` ou `-FR4000` doit être spécifié
- **Paramètre PC** : `-PC` est utilisé avec `-FR1000` pour spécifier le numéro de PC

### Exemple de configuration

```bash
DevIOIELacbusPC.exe -SERVER MonServeurDevIO -NAME LacbusPC_Interface1 -IHDC -FR1000 192.168.1.100 -PC 2 -CT 120
```

### Configuration FR4000

```bash
DevIOIELacbusPC.exe -SERVER MonServeurDevIO -NAME LacbusPC_Interface2 -FR4000 192.168.1.200 -NUC -CT 90
```

---

## Configuration du modèle d'équipement dans DevIO Studio

### Création de l'équipement

1. **Créer un nouvel équipement** dans DevIO Studio
2. **Sélectionner le type** : Interface d'échange
3. **Choisir l'interface** : DevIOIELacbusPC
4. **Configurer les paramètres** :
   - **Type de passerelle** : FR1000 ou FR4000 SOFREL (exclusif)
   - **Adresse passerelle** : Adresse IP de la passerelle SOFREL
   - **Numéro PC** : Pour FR1000, spécifier le numéro de PC (-PC)
   - **Connexions non sollicitées** : Contrôle via -NUC selon réseau APN
   - **Timeout commande** : Durée de connexion pour les commandes (-CT)

### Configuration des canaux

- **Adresse canal** : Adresse de la donnée dans le RTU ou data logger SOFREL
- **Type de données** : FLOAT pour mesures, STRING pour statuts, BOOL pour états
- **Mode** : Lecture pour télémétrie, écriture pour commandes SCADA
- **RTU source** : Identification du RTU SOFREL source des données
- **Data logger** : Configuration pour data loggers de télémétrie
- **Points séparés** : Utiliser -IHDC pour créer des points séparés temps réel/historique

---

## Utilisation et supervision

### Démarrage de l'interface

L'interface se lance automatiquement avec DevIO ou peut être démarrée manuellement :

```bash
DevIOIELacbusPC.exe -SERVER MonServeur -NAME LacbusPC_Interface -VERBOSE -PP 2000
```

### Surveillance des connexions

- **État de connexion** : Visible dans DevIO Studio
- **Keep-Alive** : Surveillance automatique de l'activité (-KA)
- **Discovery** : Découverte automatique des nouveaux équipements
- **Polling** : Monitoring des cycles de polling selon -PP
- **Retry** : Suivi des tentatives de reconnexion selon -MR
- **Timeouts** : Surveillance des réponses selon -RT

### Gestion du polling

- **Polling rapide** : Mode -PF pour données critiques
- **Polling lent** : Mode -PS pour données moins importantes
- **Offset de polling** : Décalage -PO pour éviter les collisions
- **Optimisation des trames** : Ajustement -MRSZ/-MRSSZ selon le réseau
- **Retry intelligent** : Délai -SRD entre tentatives

---

## FAQ et dépannage

### Problèmes courants

**Q : La passerelle SOFREL FR4000 ne répond pas**
- Vérifier la connectivité Ethernet vers la passerelle
- Contrôler l'adresse IP de la passerelle FR4000
- Vérifier le timeout de connexion commande (-CT)
- Tester l'accès direct à la passerelle SOFREL

**Q : Timeouts fréquents**
- Augmenter -RT selon la latence réseau
- Ajuster -SRD (délai entre retry)
- Vérifier la charge réseau
- Utiliser -VERBOSE pour diagnostic

**Q : Gestion des données temps réel et historiques**
- Activer -IHDC pour créer des points séparés temps réel/historique
- Vérifier la configuration des canaux pour données temps réel
- Contrôler la gestion des données historiques
- Configurer l'archivage selon les besoins

**Q : Collisions de polling**
- Utiliser -PO (offset de polling)
- Décaler les périodes entre équipements
- Ajuster -PP pour éviter les conflits
- Vérifier la synchronisation réseau

**Q : Discovery ne trouve pas les RTU SOFREL**
- Utiliser -VERBOSE pour diagnostic
- Vérifier la configuration de la passerelle FR4000
- Contrôler les RTU connectés à la passerelle
- Vérifier les réseaux APN et la connectivité

### Diagnostic

- Utiliser `-VERBOSE` pour activer le mode verbeux
- Utiliser `-LOG` pour les traces détaillées
- Analyser les timeouts et retry dans les logs
- Contrôler les tailles de trames échangées
- Surveiller les performances de polling
- Vérifier la latence réseau et les délais

---

## Annexes et références utiles

- [Passerelle SOFREL FR4000 - LACROIX Environment](https://www.lacroix-environment.com/fr/gestion-des-reseaux-d-eau/offre-gestion-des-reseaux-d-eau/passerelles-de-communication-interoperabilite/passerelle-de-communication-fr4000/)
- [Solutions SOFREL - Télémétrie industrielle](https://www.lacroix-environment.com/fr/gestion-des-reseaux-d-eau/)
- [LACROIX Environment - Gestion des réseaux d'eau](https://www.lacroix-environment.com/)
- [DevIO Studio - Gestion des interfaces](../../about.md)
- [Configuration des canaux industriels](../IC/IC.md)
- Standards de télémétrie industrielle
- Protocoles SCADA et supervision
- Gestion des réseaux APN et VPN
- Support technique Technilog pour configuration avancée 