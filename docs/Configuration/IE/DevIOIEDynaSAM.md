# DevIOIEDynaSAM

## Introduction

L'interface **DevIOIEDynaSAM** permet l'intégration de clés dynamométriques intelligentes DynaSAM (Smart Tools) dans l'environnement DevIO. Cette interface spécialisée gère la communication avec des outils de vissage connectés WiFi, incluant la gestion des boutons programmables, la synchronisation date/heure, le streaming automatique de données et la configuration réseau avancée.

**DynaSAM** représente une gamme de clés dynamométriques intelligentes avec connectivité WiFi, interface utilisateur avec boutons et capacités de streaming temps réel des données de serrage.

**Cas d'usage typiques** :
- Intégration de clés dynamométriques DynaSAM Smart Tools
- Supervision d'outils de vissage connectés WiFi
- Gestion de boutons programmables sur les clés
- Streaming automatique de données de serrage
- Synchronisation temporelle des équipements
- Configuration réseau des outils connectés
- Collecte de données de fichiers sur les équipements

---

## Compatibilité et prérequis

- **Versions supportées** : DevIO v6.0 et supérieures (version interface v3.5.4)
- **Environnements** : Windows (toutes versions compatibles DevIO)
- **Dépendances** : 
  - Clés dynamométriques DynaSAM avec connectivité WiFi
  - Réseau WiFi configuré (SSID: SAM_SMART_TOOL par défaut)
  - Connectivité TCP/IP vers les équipements (port 5000 par défaut)
  - Support des protocoles de streaming temps réel
  - Configuration réseau avec adressage IP statique ou DHCP

---

## Fonctionnalités supportées

- **Clés dynamométriques intelligentes** : Intégration DynaSAM Smart Tools
- **Connectivité WiFi** : Communication sans fil avec les équipements
- **Boutons programmables** : Gestion des interfaces utilisateur sur les clés
- **Streaming automatique** : Transmission temps réel des données de serrage
- **Synchronisation temporelle** : Mise à jour date/heure des équipements
- **Gestion de fichiers** : Lecture/écriture de données de configuration
- **Discovery automatique** : Détection des équipements sur le réseau
- **Configuration réseau** : Paramétrage IP, masque, passerelle
- **Mode serveur TCP** : Communication bidirectionnelle
- **Incoming calls** : Réception d'appels entrants des équipements

---

## Configuration de l'interface

### Paramètres de ligne de commande

| Paramètre | Description | Valeur par défaut |
|-----------|-------------|-------------------|
| `-SERVER` | Nom du serveur DevIO | (obligatoire) |
| `-NAME` | Nom interne de l'interface | (obligatoire) |
| `-IHDC` | Création de points séparés pour données temps réel et historiques | (flag) |
| `-VERBOSE` | Mode verbeux pour diagnostic | (flag) |
| `-KA` | Timeout d'inactivité keep-alive (s) | `15` |
| `-CCA` | Vérifier l'adresse d'appel | (flag) |
| `-CP` | Chemin de configuration | (vide) |
| `-BE` | Activer les boutons | `0` |
| `-BC` | Nombre de boutons | `0` |
| `-AS` | Streaming automatique | (flag) |
| `-LOG` | Activer les logs détaillés | (flag) |

### Configuration réseau DynaSAM

D'après l'analyse du code, la configuration réseau type inclut :

```
SSID WiFi: SAM_SMART_TOOL
PSK: SamSmartTool4.0
IP Clé: 192.168.43.15
Masque: 255.255.255.0
Passerelle: 192.168.43.1
Port TCP: 5000
Mode serveur: 1 client max
```

### Exemple de configuration

```bash
DevIOIEDynaSAM.exe -SERVER MonServeurDevIO -NAME DynaSAM_Interface1 -VERBOSE -AS -BE 1 -BC 4 -KA 30
```

---

## Configuration du modèle d'équipement dans DevIO Studio

### Création de l'équipement

1. **Créer un nouvel équipement** dans DevIO Studio
2. **Sélectionner le type** : Interface d'échange
3. **Choisir l'interface** : DevIOIEDynaSAM
4. **Configurer les paramètres** :
   - **Adresse IP** : Adresse de la clé DynaSAM (ex: 192.168.43.15)
   - **Port TCP** : Port de communication (défaut: 5000)
   - **Boutons** : Nombre et configuration des boutons
   - **Streaming** : Activation du mode automatique

### Configuration des canaux

- **Adresse canal** : Identifiant de la donnée de vissage ou bouton
- **Type de données** : FLOAT pour couple/angle, STRING pour statuts, BOOL pour boutons
- **Mode** : Lecture pour mesures, écriture pour commandes boutons
- **Streaming** : Configuration pour données temps réel
- **Fichiers** : Paramétrage pour lecture/écriture de fichiers de configuration

---

## Utilisation et supervision

### Démarrage de l'interface

L'interface se lance automatiquement avec DevIO ou peut être démarrée manuellement :

```bash
DevIOIEDynaSAM.exe -SERVER MonServeur -NAME DynaSAM_Interface -VERBOSE -AS
```

### Surveillance des connexions

- **État de connexion** : Visible dans DevIO Studio
- **Connectivité WiFi** : Surveillance de la liaison sans fil
- **Keep-Alive** : Surveillance automatique de l'activité des clés
- **Discovery** : Découverte automatique des nouveaux équipements
- **Streaming** : Monitoring des données de vissage en temps réel
- **Boutons** : Suivi des interactions utilisateur

### Gestion des clés DynaSAM

- **Synchronisation temporelle** : Mise à jour automatique date/heure
- **Configuration réseau** : Paramétrage WiFi et TCP/IP
- **Boutons programmables** : Configuration des interfaces utilisateur
- **Streaming automatique** : Collecte continue des données de serrage
- **Gestion de fichiers** : Lecture/écriture de configurations
- **Incoming calls** : Traitement des appels entrants

---

## FAQ et dépannage

### Problèmes courants

**Q : La clé DynaSAM ne se connecte pas en WiFi**
- Vérifier le SSID (SAM_SMART_TOOL) et le PSK
- Contrôler la configuration réseau IP/masque/passerelle
- Vérifier la portée WiFi et la qualité du signal
- Utiliser -VERBOSE pour diagnostic réseau

**Q : Pas de streaming de données**
- Vérifier que -AS (streaming automatique) est activé
- Contrôler la connectivité TCP sur le port 5000
- Vérifier la configuration serveur (1 client max)
- Contrôler le timeout keep-alive (-KA)

**Q : Les boutons ne répondent pas**
- Vérifier que -BE est activé (valeur 1)
- Contrôler le nombre de boutons (-BC)
- Vérifier la configuration des canaux boutons
- Tester l'interface utilisateur de la clé

**Q : Erreurs de synchronisation temporelle**
- Vérifier la connectivité réseau
- Contrôler les droits d'écriture date/heure
- Vérifier la configuration du fuseau horaire
- Utiliser le mode verbeux pour diagnostic

**Q : Discovery ne trouve pas les équipements**
- Vérifier la configuration réseau (plage IP)
- Contrôler les ports TCP ouverts
- Vérifier la connectivité WiFi des clés
- Utiliser -CCA pour vérifier les adresses d'appel

### Diagnostic

- Utiliser `-VERBOSE` pour activer le mode verbeux
- Utiliser `-LOG` pour les traces détaillées
- Contrôler les logs de connectivité WiFi
- Vérifier les paramètres réseau TCP/IP
- Analyser les données de streaming en temps réel
- Surveiller les interactions boutons utilisateur

---

## Annexes et références utiles

- [DynaSAM Smart Tools](https://www.dynasam.com/smart-tools/)
- [Configuration WiFi industrielle](https://www.ieee802.org/11/)
- [Protocoles TCP/IP pour outils connectés](https://tools.ietf.org/html/rfc793)
- [Standards de vissage intelligent](https://www.iso.org/standard/45544.html)
- [DevIO Studio - Gestion des interfaces](../../about.md)
- [Configuration des canaux industriels](../IC/IC.md)
- Normes ISO 6789 pour clés dynamométriques
- Standards WiFi industriel IEEE 802.11
- Protocoles de streaming temps réel
- Support technique Technilog pour configuration avancée 