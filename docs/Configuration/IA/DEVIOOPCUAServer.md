# DEVIOOPCUAServer

> **En quelques mots** : ce module expose les données Dev I/O via le protocole **OPC UA**, standard industriel pour l'échange de données entre équipements terrain et systèmes de supervision (SCADA, MES, IoT). Il remplace avantageusement l'ancien protocole OPC DA.

---

### Sommaire

- [Avant de commencer](#avant-de-commencer)
- [Paramètres et configuration](#parametres-et-configuration)
- [Sécurité et certificats](#securite-et-certificats)
- [Authentification](#authentification)
- [Se connecter depuis un client OPC UA](#se-connecter-depuis-un-client-opc-ua)
- [Dépannage](#depannage)
- [Référence avancée](#reference-avancee)

---

## Avant de commencer

Avant de démarrer, assurez-vous d'avoir :

- Dev I/O installé et fonctionnel avec un projet existant.  
- Une licence Dev I/O activée.  
- Un client OPC UA pour tester la connexion (ex : UAExpert, script Python).

---

## Paramètres et configuration

### Activation de l'interface applicative

??? question "Comment déclarer l'interface applicative ?"
    1. Ouvrez votre projet avec **Dev I/O Studio** en mode Administrateur 🛡️.
    2. Réalisez l'**import base binaire** si nécessaire.
    3. Basculez le projet en **Lecture/Écriture**.
    4. Clic droit sur **Serveur** → **Propriétés…** → onglet **OPC**.

    !!! warning "Assurez-vous que le service Dev I/O est arrêté avant de modifier la configuration."

Dans l'onglet **OPC**, cochez **Serveur UA**, puis cliquez sur **Appliquer**.

```
Serveur
└── Propriétés
    └── Onglet OPC
        ├── [ ] Serveur OPC DA
        ├── [✔] Serveur UA          ← à cocher
        └── ...
```

> Vous pouvez également ajouter `-UASM` aux **Arguments additionnels** du serveur.

Laissez le **port 2525** par défaut, ou choisissez un autre port libre.

??? abstract "Paramètres avancés"

    | Paramètre | Description |
    |---|---|
    | **Serveur OPC DA** | Expose un serveur OPC DA hérité pour compatibilité avec d'anciens clients (COM/DCOM). À laisser **désactivé** sauf contrainte legacy. |
    | **Arrêt automatique en OPC DA** | Met en pause le serveur UA dès qu'un client DA se connecte. À **désactiver** sauf conflit avéré UA/DA. |
    | **Désactivation historique** | Coupe l'historisation des données pour n'opérer qu'en temps réel. À activer uniquement si aucune archive n'est requise. |
    | **Désactivation OPC** | Coupe tous les endpoints OPC pour maintenance. Usage **ponctuel** uniquement. |
    | **Inhibition notification** | Gèle les notifications de changements. Activation **temporaire** uniquement. |
    | **Écritures identiques** | Force les écritures même sans changement de valeur. À **désactiver** sauf exigence spécifique. |
    | **Événementiel** | Active le canal d'événements OPC UA (alarmes, journaux, états). |
    | **Fichier d'attente historique** | Persiste sur disque la file d'attente des historiques pour reprise après redémarrage. |
    | **Heure locale** | Horodatage en heure locale (non UTC). Préférer **UTC** sauf exigence spécifique. |

---

## Sécurité et certificats

### Certificats auto-signés (par défaut)

Dev I/O crée et gère automatiquement ses certificats. C'est le mode le plus simple, adapté aux environnements internes ou de test.

Les certificats sont stockés dans :
```
C:\ProgramData\OPC Foundation\CertificateStores\
├── PrivateKeys\
│   ├── certs\      ← certificat serveur (.der)
│   └── private\    ← clé privée (.pfx)
└── TrustList\
    └── certs\      ← certificats clients approuvés (.der)
```

**Pour autoriser un client OPC UA à se connecter :**

1. Récupérez le certificat du client (format `.der`).
2. Placez-le dans `TrustList\certs` côté serveur.
3. Côté client, approuvez le certificat du serveur Dev I/O.

!!! important "Confiance mutuelle"
    Le client et le serveur doivent approuver le certificat de l'autre.  
    Des horloges désynchronisées font souvent échouer la confiance — vérifiez l'heure NTP ⏱️.

??? note "Modifier les chemins des certificats"
    Les chemins sont configurables dans `DevIOOpcUAServer.config.xml` :

    ```xml
    <SecurityConfiguration>
      <ApplicationCertificate>
        <StoreType>Directory</StoreType>
        <StorePath>%CommonApplicationData%\OPC Foundation\CertificateStores\PrivateKeys</StorePath>
        <SubjectName>DevIO OPCUA Server</SubjectName>
      </ApplicationCertificate>
      <TrustedPeerCertificates>
        <StoreType>Directory</StoreType>
        <StorePath>%CommonApplicationData%\OPC Foundation\CertificateStores\TrustList</StorePath>
      </TrustedPeerCertificates>
    </SecurityConfiguration>
    ```

### Certificats signés par une CA (PKI d'entreprise)

Pour les environnements nécessitant une gestion centralisée des certificats.

Le certificat délivré par votre PKI doit respecter :

- **CN** : `DevIO OPCUA Server`
- **KeyUsage** : `digitalSignature`, `nonRepudiation`, `keyEncipherment`, `dataEncipherment`
- **SAN** : `URL=urn:<hostname>:DevIOOPCUA:Server`

??? note "Générer une CSR avec certreq (Windows)"
    1. Créez le fichier `DevIOOPCUAServer.inf` :
    ```ini
    [Version]
    Signature="$Windows NT$"

    [NewRequest]
    Subject = "CN=DevIO OPCUA Server"
    KeySpec = 1
    KeyLength = 2048
    Exportable = TRUE
    MachineKeySet = TRUE
    RequestType = PKCS10
    KeyUsage = 0xF0
    HashAlgorithm = SHA256

    [Extensions]
    2.5.29.17 = "{text}"
    _continue_ = "URL=urn:<hostname>:DevIOOPCUA:Server&DNS=<hostname>"
    ```

    2. Exécutez en **PowerShell Admin** :
    ```powershell
    certreq -new "DevIOOPCUAServer.inf" "DevIOOPCUAServer.csr"
    ```

    3. Faites signer la CSR par votre CA, puis configurez le Store Windows dans `DevIOOpcUAServer.config.xml` :
    ```xml
    <ApplicationCertificate>
      <StoreType>X509Store</StoreType>
      <StorePath>LocalMachine\My</StorePath>
      <SubjectName>DevIO OPCUA Server</SubjectName>
    </ApplicationCertificate>
    ```

---

## Authentification

Par défaut, les connexions **anonymes** sont autorisées. Pour imposer un identifiant et un mot de passe :

1. Dans `DevIOOpcUAServer.exe.config`, activez le login :
```xml
<setting name="RequireLogin" serializeAs="String">
  <value>True</value>
</setting>
<setting name="SecretFile" serializeAs="String">
  <value>%DEVIO_PATH_BASE%\secret.xml</value>
</setting>
```

2. Créez le fichier `secret.xml` avec les comptes autorisés :
```xml
<?xml version="1.0" encoding="utf-8"?>
<SecretFile IdProperty="(?:^| )-CID ([^ ]*)(?:$| )">
  <Connections>
    <Connection ConnectionId="Client1" Password="bvqHuLGAh0NNJVKx44bJvw==" />
    <Connection ConnectionId="Client2" Password="5hmwc3ML5D3+M6v641mRCA==" />
  </Connections>
</SecretFile>
```

!!! warning
    Ne saisissez jamais un mot de passe en clair. Utilisez **DevIOPasswordEncryption** pour générer les valeurs chiffrées 🚫.

---

## Se connecter depuis un client OPC UA

L'endpoint de connexion est :
```
opc.tcp://<adresse_ip_ou_nom_machine>:2525
```

**UAExpert (Windows)**

1. *File → Add Server*
2. Renseignez l'endpoint ci-dessus.
3. Acceptez le certificat serveur si demandé.
4. Si authentification activée : saisissez identifiant + mot de passe.

**Python (opcua-client)**
```python
from opcua import Client

client = Client("opc.tcp://localhost:2525")

# Si authentification activée :
# client.set_user("Client1")
# client.set_password("votre_mot_de_passe")

client.connect()
try:
    root = client.get_root_node()
    print("Objets racine:", root)
finally:
    client.disconnect()
```

---

## Dépannage

- **Le client refuse le certificat**  
  → Placer le certificat du client dans `TrustList\certs` côté serveur.  
  → Vérifier la synchronisation date/heure sur les deux machines (NTP) ⏱️.

- **L'authentification échoue**  
  → Vérifier le chemin `SecretFile` et la présence du `secret.xml`.  
  → Régénérer les mots de passe via **DevIOPasswordEncryption**.

- **Le port 2525 est occupé ou bloqué**  
  → Changer `TcpPort` (ex : 4840) dans les paramètres applicatifs.  
  → Ouvrir le port entrant dans le pare-feu Windows.

- **Pas d'historiques disponibles**  
  → S'assurer que **Désactivation historiques** est décoché.  
  → Ajuster **Temporisation historiques** selon le volume de données 📈.

---

## Référence avancée

??? abstract "Paramètres applicatifs complets"

    | Paramètre | Valeur par défaut |
    |---|---|
    | `TcpPort` | `2525` |
    | `IpAddressOrHostName` | `localhost` |
    | `KeepAliveTime` | `5000` |
    | `RequireLogin` | `False` |
    | `SecretFile` | `%DEVIO_PATH_BASE%\secret.xml` |
    | `Legacy` | `False` |
    | `ForceNotificationQueueSize` | `0` |
    | `IoctrlDelay` | `5000` |
    | `CleanDatabasePeriod_Hour` | `0` |
    | `DeleteReadOnce` | `False` |
    | `MaxTotalSampleCount` | `100000000` |
    | `MaxSampleLifetime_Day` | `90` |
    | `EssaisReconnexion` | `3` |
    | `TempsReconnexion` | `60000` |
    | `AutoConfig` | `False` |
    | `ForceMonitoring` | `False` |
    | `UncertainAtStart` | `None` |