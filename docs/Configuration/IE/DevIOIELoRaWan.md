# DevIOIELoRaWan

## Introduction

L'interface **DevIOIELoRaWan** permet l'intégration d'équipements IoT LoRaWAN dans l'environnement DevIO. Elle gère la communication avec les réseaux LoRaWAN (The Things Network, Orange, Bouygues, etc.), la collecte des données des capteurs, le décodage des trames et la gestion des commandes descendantes.

> **Rappel LoRaWAN important :** la plupart des capteurs sont des équipements de **Classe A**. Un capteur de Classe A n'ouvre une fenêtre de réception (`RX1` puis `RX2`) que **juste après avoir émis un uplink** ; il est ensuite en sommeil. Un downlink programmé côté serveur n'est donc **jamais livré instantanément** à un capteur de Classe A : il reste en attente jusqu'à la prochaine trame montante du capteur. Seuls les équipements de Classe B (fenêtres planifiées supplémentaires) ou C (fenêtre quasi permanente) permettent un downlink à faible latence.

**Cas d'usage typiques** :
- Intégration de capteurs IoT longue portée (température, humidité, comptage, etc.)
- Surveillance d'infrastructures distantes sans réseau filaire
- Collecte de données environnementales sur de grandes zones
- Monitoring d'équipements mobiles ou difficiles d'accès

---

## Compatibilité et prérequis

- **Versions supportées** : DevIO v6.0 et supérieures
- **Environnements** : Windows (toutes versions compatibles DevIO)
- **Dépendances** : 
  - Accès à un serveur d'applications LoRaWAN (TTN, ChirpStack, etc.)
  - Connectivité Internet pour l'accès aux APIs
  - Certificats et identifiants d'authentification

> **Limites réseau à connaître** : sur un réseau public partagé comme TTN, une politique d'usage équitable (*Fair Use Policy*) limite le trafic — par exemple un nombre de downlinks par jour et par capteur, et un temps d'antenne (*Time on Air*) maximal en uplink. En bande **EU868**, la réglementation impose par ailleurs un **duty cycle** (typiquement 1 %) limitant le temps d'émission autorisé. Ces limites peuvent expliquer l'absence de remontée de données ou l'échec d'un downlink sans qu'il s'agisse d'un problème de configuration DevIO.

---

## Fonctionnalités supportées

- **Connexion multi-réseaux** : Support TTN, ChirpStack, Actility, Orange, etc.
- **Décodage automatique** : Décodage des trames selon le type d'équipement
- **Downlink** : Envoi de commandes vers les capteurs LoRaWAN (soumis aux contraintes de classe d'équipement, voir ci-dessus)
- **Auto-découverte** : Découverte automatique des équipements
- **Gestion des modèles** : Support de différents fabricants de capteurs
- **Historiques** : Récupération d'historiques avec gestion temporelle

---

## Configuration de l'interface

### Paramètres de ligne de commande

| Paramètre | Description | Valeur par défaut |
|-----------|-------------|-------------------|
| `-SERVER` | Nom du serveur DevIO | (obligatoire) |
| `-NAME` | Nom interne de l'interface | (obligatoire) |
| `-BASEURL` | URL de base du serveur LoRaWAN | - |
| `-USER` | Nom d'utilisateur pour l'authentification | - |
| `-PWD` | Mot de passe pour l'authentification | - |
| `-TAG` | Tag pour filtrer les équipements | - |
| `-VERBOSE` | Mode verbeux pour les logs | (flag) |
| `-LP` | Log pretty (formatage amélioré) | (flag) |
| `-IT` | Timeout d'inactivité équipement (s) | `60` |
| `-IOC` | Contrôle I/O | `DEVIO_READ_ALL_ALARMS_HISTORICALS` |
| `-DT` | Topic downlink | `in/${ea}` |
| `-FR` | Description en français | (flag) |
| `-ONE` | Un device par équipement | (flag) |
| `-FORCEONE` | Forcer un device par équipement | (flag) |
| `-DOWNLINK` | Activer le downlink | (flag) |
| `-ETYPE` | Type d'équipement | - |
| `-PORT` | Port applicatif (`FPort`) utilisé pour le downlink | `1` |
| `-QOS` | Qualité de service **MQTT** du flux vers le network server (0/1/2) — propre au transport DevIO ↔ serveur, sans lien avec un mécanisme radio LoRaWAN | `1` |
| `-MAXD` | Nombre maximum de jours d'historique | `0` |
| `-RXWND` | Fenêtre de réception ciblée (`RX1`/`RX2`) pour la livraison du downlink | `0` |
| `-ACKRETRY` | Nombre de renvois **applicatifs** de la commande downlink tant qu'aucun ACK n'est reçu (n'agit pas sur les retransmissions internes au device, qui restent à sa discrétion) | `0` |
| `-NOACK` | Désactiver les accusés de réception (utilise un downlink non confirmé plutôt que confirmé) | (flag) |
| `-WMC` | Configuration WMC pour la découverte | - |
| `-LW` | Chemin du fichier d'import LoRaWAN | - |
| `-M` | Modèle de bloc | (vide) |
| `-LOG` | Activer les logs détaillés | (flag) |

> **`-PORT` (FPort)** : selon la spécification LoRaWAN, le champ `FPort` peut prendre les valeurs `1` à `223` (usage applicatif libre, à convenir avec le décodeur du capteur), `0` est réservé aux commandes MAC internes au protocole, `224` au test MAC et `225-255` sont réservés à des extensions standardisées. La valeur `1` n'a donc rien d'imposé par le protocole : c'est une simple convention de configuration, à faire correspondre au port réellement attendu par le capteur/décodeur.

### Exemple de configuration

```bash
DevIOIELoRaWan.exe -SERVER MonServeurDevIO -NAME LoRa_Interface1 -BASEURL "https://eu1.cloud.thethings.network" -USER "mon-app" -PWD "NNSXS.XXXX" -DOWNLINK -ONE
```

---

## Configuration du modèle d'équipement dans DevIO Studio

### Création de l'équipement

1. **Créer un nouvel équipement** dans DevIO Studio
2. **Sélectionner le type** : Interface d'échange
3. **Choisir l'interface** : DevIOIELoRaWan
4. **Configurer les paramètres** :
   - **BASEURL** : URL du serveur LoRaWAN
   - **USER/PWD** : Identifiants d'authentification
   - **ETYPE** : Type de capteur (selon fabricant)

### Configuration des canaux

- **Adresse canal** : EUI du device (`DevEUI`) ou nom logique du capteur
- **Type de données** : Correspondant aux données du capteur (FLOAT, BOOL, etc.)
- **Port** : Port applicatif (`FPort`) LoRaWAN pour le downlink — doit correspondre au port attendu par le capteur, pas nécessairement `1`

---

## Utilisation et supervision

### Démarrage de l'interface

L'interface se lance automatiquement avec DevIO ou peut être démarrée manuellement :

```bash
DevIOIELoRaWan.exe -SERVER MonServeur -NAME LoRa_Interface -BASEURL "https://eu1.cloud.thethings.network" -USER "my-app" -PWD "NNSXS.XXXX"
```

### Surveillance des connexions

- **État de connexion** : Visible dans DevIO Studio
- **Logs LoRaWAN** : Utiliser `-VERBOSE` pour les traces détaillées
- **Qualité des données** : Monitoring de la réception des trames

---

## FAQ et dépannage

### Problèmes courants

**Q : L'interface ne se connecte pas au serveur LoRaWAN**
- Vérifier l'URL de base (-BASEURL)
- Contrôler les identifiants d'authentification (-USER, -PWD)
- Tester la connectivité Internet

**Q : Les données des capteurs ne remontent pas**
- Vérifier que les capteurs sont bien enregistrés sur le réseau
- Contrôler le type d'équipement (-ETYPE)
- Vérifier les filtres (-TAG)
- Sur un réseau public (TTN Community, etc.), vérifier que le quota d'usage équitable (*Fair Use Policy*) n'est pas atteint

**Q : Le downlink ne fonctionne pas**
- Vérifier que `-DOWNLINK` est activé
- Contrôler le port de downlink (`-PORT` / `FPort`) : il doit correspondre à celui attendu par le capteur, pas forcément `1`
- **Vérifier la classe LoRaWAN du capteur** : pour un capteur de **Classe A** (le cas le plus courant), le downlink ne peut être livré que dans la fenêtre `RX1`/`RX2` suivant un uplink du capteur — il ne part pas « en push » à la demande. Si le capteur n'émet que rarement, le délai de livraison peut donc être long, ce qui est normal et non un défaut de configuration.
- Sur un réseau public, vérifier le quota de downlinks par jour imposé par la politique d'usage équitable
- Si un ACK est attendu (`-NOACK` non activé), vérifier que le nombre de renvois applicatifs (`-ACKRETRY`) est cohérent avec la fréquence d'émission réelle du capteur

### Diagnostic

- Utiliser `-VERBOSE` pour activer les traces détaillées
- Consulter les logs du serveur LoRaWAN
- Vérifier la configuration réseau des capteurs
- Vérifier la classe LoRaWAN (A/B/C) et la fréquence d'émission du capteur en cas de downlink lent ou absent

---

## Annexes et références utiles

- [The Things Network Documentation](https://www.thethingsnetwork.org/docs/)
- [ChirpStack Documentation](https://www.chirpstack.io/docs/)
- [DevIO Studio - Gestion des interfaces](../../about.md)
- [Données IoT — Formats par fournisseur](../../Références/dataIoT.md)
- Spécifications LoRaWAN Alliance