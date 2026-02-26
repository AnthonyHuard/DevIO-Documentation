# DevIOIEOneToo

## Introduction

L'interface **DevIOIEOneToo** permet l'intégration d'équipements de vissage industriel avec clés dynamométriques dans l'environnement DevIO. Cette interface spécialisée gère la communication avec des systèmes de vissage automatisés, incluant la gestion des séquences de serrage, le contrôle des clés dynamométriques (wrench), la lecture des paramètres de couple et la supervision des opérations de vissage.

**Cas d'usage typiques** :
- Intégration de clés dynamométriques industrielles
- Supervision de lignes de vissage automatisées
- Gestion de séquences de serrage programmables
- Contrôle qualité des opérations de vissage
- Monitoring de paramètres de couple et d'angle
- Réarmement automatique des clés dynamométriques

---

## Compatibilité et prérequis

- **Versions supportées** : DevIO v6.0 et supérieures (version interface V1.0)
- **Environnements** : Windows (toutes versions compatibles DevIO)
- **Dépendances** : 
  - Équipements de vissage compatibles OneToo
  - Clés dynamométriques avec interface de communication
  - Connectivité réseau ou série vers les équipements
  - Support des protocoles de vissage industriels
  - Système de gestion de séquences de serrage

---

## Fonctionnalités supportées

- **Gestion des clés dynamométriques** : Contrôle et supervision des wrench
- **Séquences de serrage** : Ajout, suppression, démarrage de séquences
- **Réarmement automatique** : Reset des clés dynamométriques
- **Lecture des paramètres** : Couple, angle, statuts de vissage
- **Gestion des résultats** : Collecte des données de serrage
- **Notifications** : Alertes et événements de vissage
- **Streaming de données** : Transmission en temps réel des mesures
- **Protocole versioning** : Support de différentes versions de protocole
- **Discovery automatique** : Détection des équipements de vissage
- **Mode verbeux** : Diagnostic avancé des communications

---

## Configuration de l'interface

### Paramètres de ligne de commande

| Paramètre | Description | Valeur par défaut |
|-----------|-------------|-------------------|
| `-SERVER` | Nom du serveur DevIO | (obligatoire) |
| `-NAME` | Nom interne de l'interface | (obligatoire) |
| `-IHDC` | Création de points séparés pour données temps réel et historiques | (flag) |
| `-VERBOSE` | Mode verbeux pour diagnostic | (flag) |
| `-ICA` | Ignorer l'adresse d'appel | (flag) |
| `-KA` | Timeout d'inactivité keep-alive (s) | `15` |
| `-SID` | Numéro de séquence par défaut | `1` |
| `-SN` | Nom de séquence par défaut | `SequenceDevIO` |
| `-NOT` | Type de notification | `RES` |
| `-V` | Version du protocole | `1` |
| `-LOG` | Activer les logs détaillés | (flag) |

### Exemple de configuration

```bash
DevIOIEOneToo.exe -SERVER MonServeurDevIO -NAME OneToo_Interface1 -VERBOSE -KA 30 -SID 10 -V 2
```

---

## Configuration du modèle d'équipement dans DevIO Studio

### Création de l'équipement

1. **Créer un nouvel équipement** dans DevIO Studio
2. **Sélectionner le type** : Interface d'échange
3. **Choisir l'interface** : DevIOIEOneToo
4. **Configurer les paramètres** :
   - **Adresse équipement** : Identifiant de la clé dynamométrique
   - **Séquences** : Configuration des séquences de serrage
   - **Protocole** : Version du protocole de communication
   - **Notifications** : Type d'alertes et événements

### Configuration des canaux

- **Adresse canal** : Identifiant de la donnée de vissage
- **Type de données** : FLOAT pour couple/angle, STRING pour statuts, BOOL pour états
- **Mode** : Lecture pour mesures, écriture pour paramètres de séquence
- **Séquences** : Configuration des programmes de serrage
- **Résultats** : Paramétrage de la collecte des données de vissage

---

## Utilisation et supervision

### Démarrage de l'interface

L'interface se lance automatiquement avec DevIO ou peut être démarrée manuellement :

```bash
DevIOIEOneToo.exe -SERVER MonServeur -NAME OneToo_Interface -VERBOSE -KA 15
```

### Surveillance des connexions

- **État de connexion** : Visible dans DevIO Studio
- **Keep-Alive** : Surveillance automatique de l'activité des clés
- **Discovery** : Découverte automatique des nouveaux équipements
- **Streaming** : Monitoring des données de vissage en temps réel
- **Séquences** : Suivi de l'exécution des programmes de serrage

### Gestion des opérations de vissage

- **Réarmement des clés** : Reset automatique ou manuel des wrench
- **Séquences de serrage** : Création, modification, exécution
- **Lecture des paramètres** : Couple, angle, vitesse de rotation
- **Résultats de vissage** : Collecte des données qualité
- **Notifications** : Alertes de fin de cycle, erreurs, alarmes

---

## FAQ et dépannage

### Problèmes courants

**Q : La clé dynamométrique ne répond pas**
- Vérifier la connectivité physique (série, réseau)
- Contrôler le timeout keep-alive (-KA)
- Vérifier la version du protocole (-V)
- Tester la communication directe avec l'équipement

**Q : Erreurs de séquences de serrage**
- Vérifier l'ID de séquence (-SID)
- Contrôler le nom de séquence (-SN)
- Vérifier la programmation des séquences sur l'équipement
- Utiliser -VERBOSE pour diagnostic

**Q : Pas de données de vissage**
- Vérifier que le streaming est activé
- Contrôler les notifications (-NOT)
- Vérifier la configuration des canaux
- Contrôler les droits d'accès aux données

**Q : Discovery ne trouve pas les équipements**
- Utiliser -VERBOSE pour diagnostic
- Vérifier les adresses réseau ou série
- Contrôler les paramètres de communication
- Vérifier la compatibilité du protocole

**Q : Problèmes de réarmement des clés**
- Vérifier l'état de la clé dynamométrique
- Contrôler les séquences en cours d'exécution
- Vérifier les conditions de sécurité
- Utiliser le mode manuel si nécessaire

### Diagnostic

- Utiliser `-VERBOSE` pour activer le mode verbeux
- Utiliser `-LOG` pour les traces détaillées
- Contrôler les logs de communication avec les équipements
- Vérifier les codes d'erreur spécifiques au vissage
- Analyser les séquences et leurs paramètres

---

## Annexes et références utiles

- [Standards de vissage industriel](https://www.iso.org/standard/45544.html)
- [Clés dynamométriques - Bonnes pratiques](https://www.techniques-ingenieur.fr/base-documentaire/mesures-analyses-th1/metrologie-dimensionnelle-42385210/cles-dynamometriques-r1810/)
- [Protocoles de vissage automatisé](https://www.vdi.de/richtlinien/details/vdi-2230-blatt-1-systematische-berechnung-hochbeanspruchter-schraubenverbindungen-zylindrische-einschraubenverbindungen)
- [DevIO Studio - Gestion des interfaces](../../about.md)
- [Configuration des canaux industriels](../IC/IC.md)
- Normes ISO 6789 pour clés dynamométriques
- Standards industriels de contrôle qualité vissage
- Support technique Technilog pour configuration avancée 