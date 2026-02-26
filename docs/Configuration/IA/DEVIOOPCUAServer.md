# DEVIO OPC UA Server

## TL;DR — Mise en service rapide (5 minutes)

1. **Arrêter** le service **Dev I/O**.  
2. Ouvrir **Dev I/O Studio** → *Serveur → Propriétés → Onglet OPC* → **cocher “Serveur UA”** (ou ajouter `-UASM`).  
3. Laisser le **port 2525** (par défaut) ou choisir un autre port libre.  
4. **Redémarrer** le service **Dev I/O**🔁.  
5. Depuis un client OPC UA (UAExpert / script Python), se connecter à :  
   `opc.tcp://<hôte>:2525`  
6. Si le client refuse le certificat : **approuver** les certificats (voir § Sécurité).  
7. (Option) Activer l’**authentification** et créer le `secret.xml` pour les logins.

---

### Sommaire

- [Activer l’interface OPC UA](#activer-linterface-opc-ua)
- [Paramètres](#parametres)
- [Sécurité & Certificats (auto-signé vs PKI)](#securite-certificats-auto-signe-vs-pki)
- [Authentification (interdire l’anonyme)](#authentification-interdire-lanonyme)
- [Paramètres applicatifs complets](#parametres-applicatifs-complets)
- [Exemples de connexion (UAExpert / Python)](#exemples-de-connexion-uaexpert-python)
- [Dépannage rapide / FAQ](#depannage-rapide-faq)

---

## Activer l’interface OPC UA

!!! tip "Avant de commencer"
    - Arrêtez le **service Dev I/O** ⚙️.
    - Assurez-vous d’avoir les droits d’écriture sur le projet (Mode Admin).

**Étapes :**

1. Ouvrir le projet dans **Dev I/O Studio**  
2. *(Si besoin)* effectuer **l’import base binaire**  
3. Basculer le projet en **Lecture/Écriture**  
4. **Clic droit** : *Serveur → Propriétés*  
5. Onglet **OPC** → **cocher “Serveur UA”**  
   - *Alternative ligne de commande* : ajouter `-UASM` aux **arguments additionnels**  

**Schéma Arborescence**

```
Projet Dev I/O
└── Serveur
    └── Propriétés
        └── Onglet OPC
            ├── [] Serveur OPC DA
            ├── [✔] Serveur UA
            ├── [ ] Arrêt automatique en OPC DA
            ├── [ ] Désactivation historique
            ├── [ ] Désactivation OPC 
            ├── [ ] Inhibition notification
            ├── [ ] Écritures identiques
            ├── [ ] Événementiel
            ├── [ ] Fichier d'attente historique
            ├── [ ] Gestion de la variable_IOCTRL_STATE_H
            └── [ ] Heure locale
```

---

## Paramètres 

| Paramètre | Description |
|---|---|
| **Serveur OPC DA** | Expose un serveur OPC DA hérité pour compatibilité avec d’anciens clients (COM/DCOM). À laisser **désactivé** sauf contrainte legacy. |
| **Serveur UA** | Expose un serveur OPC UA sécurisé et interopérable pour les clients modernes (SCADA, MES, IoT, scripts). À **activer**. |
| **Arrêt automatique en OPC DA** | Met en pause/arrêt le serveur UA dès qu’un client DA se connecte. À **désactiver**, sauf conflit avéré UA/DA. |
| **Désactivation historique** | Coupe l’historisation des données pour n’opérer qu’en temps réel (charge réduite). À **activer** uniquement si aucune archive n’est requise. |
| **Désactivation OPC** | Coupe tous les endpoints OPC (UA/DA) pour maintenance/arrêt contrôlé. À **laisser désactivé** (usage ponctuel). |
| **Inhibition notification** | Gèle ou réduit les notifications de changements (tests, pics de charge). Activation **temporaire** uniquement. |
| **Écritures identiques** | Force les écritures même sans changement de valeur (trafic accru). À **désactiver**, sauf exigence. |
| **Événementiel** | Active le canal d’événements OPC UA (alarmes, journaux, états). À **activer** si nécessaire, sinon **désactivé**. |
| **Fichier d’attente historique** | Persiste sur disque la file d’attente des historiques pour une reprise après redémarrage. À **activer** si la continuité est critique. |
| **Gestion de la variable_IOCTRL_STATE_H** | Orchestre pause/reprise/état des historiques via une variable applicative. **Désactivé** par défaut ; activer pour intégrations avancées. |
| **Heure locale** | Horodatage en heure locale (non‑UTC). Préférer **UTC** ; laisser **désactivé** sauf exigence spécifique. |

---

## Sécurité & Certificats (auto-signé vs PKI)

### 1. Auto-signé (par défaut, simple & rapide)

- DevIO crée et stocke automatiquement ses certificats dans :  
  `%CommonApplicationData%\OPC Foundation\CertificateStores` *(souvent `C:\ProgramData\...`)*
  `%CommonApplicationData%` est une variable d'environnement Windows (typiquement, elle vaut C:\ProgramData)🗂️ .

Ce mode requiert que les certificats clients OPC UA et DevIO OPCUA Server se fasse confiance mutuellement (Trust). Les certificats auto-signés sont pratiques pour les environnements internes ou de test où la gestion manuelle de la confiance est acceptable

L'arborescence des certificats se compose de la manière suivante

**Arborescence :**
```
C:\PROGRAMDATA\OPC FOUNDATION\CERTIFICATESTORES
+---PrivateKeys
|   +---certs       (certificat serveur .der)
|   \---private     (clé privée .pfx)
\---TrustList
    \---certs       (certificats clients approuvés)
```
`PrivateKeys/certs` : Dossier où est stocké le certificat DevIO OPCUA Server au format .der.
`PrivateKeys/private` : Dossier où est stockée la clé privée de DevIO OPCUA Server au format .pfx.
`TrustList/certs` : Contient les certificats de confiance au format .der. (typiquement, les certificats clients OPC UA autorisé à se connecter)

**Approuver un client ?**  
→ Placer le **certificat du client** dans `TrustList/certs` du serveur (format `.der`).  
→ Côté client, approuver le **certificat du serveur** (dépend du client OPC UA).

**Chemins configurables** dans `DevIOOpcUAServer.config.xml` :

Si vous souhaitez modifier les chemins d'accès, éditez le fichier DevIOOpcUAServer.config.xml

```xml
<SecurityConfiguration>
  <ApplicationCertificate>
    <StoreType>Directory</StoreType>
    <StorePath>%CommonApplicationData%\OPC Foundation\CertificateStores\PrivateKeys</StorePath>
    <SubjectName>DevIO OPCUA Server</SubjectName>
  </ApplicationCertificate>
  <TrustedIssuerCertificates>
    <StoreType>Directory</StoreType>
    <StorePath>%CommonApplicationData%\OPC Foundation\CertificateStores\CertificateAuthorities</StorePath>
  </TrustedIssuerCertificates>
  <TrustedPeerCertificates>
    <StoreType>Directory</StoreType>
    <StorePath>%CommonApplicationData%\OPC Foundation\CertificateStores\TrustList</StorePath>
  </TrustedPeerCertificates>
</SecurityConfiguration>
```

!!! important "Confiance **mutuelle**"
    Le **client** et le **serveur** doivent **approuver** le certificat de l’autre.  
    Des **horloges désynchronisées** font souvent échouer la confiance.

---

### 2. Certificats signés par une CA (PKI d’entreprise)

Pour simplifier la gestion des certificats et/ou dans le cas d'une application nécessitant une confiance externe, il est préférable d'utiliser des certificats signés par une autorité de certification. Dans ce cas, le certificat délivré par votre PKI doit respecter les pré-requis suivants:

- **CommonName (CN)** : `DevIO OPCUA Server` *(doit correspondre au `SubjectName` du .config)*  
- **KeyUsage** : `digitalSignature`, `nonRepudiation`, `keyEncipherment`, `dataEncipherment`  
- **SubjectAlternativeName (SAN)** : `URL=urn:<hostname>:DevIOOPCUA:Server`  
  *(remplacer `<hostname>` par le nom de la machine ou l'IP du serveur où se trouve Dev I/O)*

**Générer une CSR avec `certreq` (Windows)**

1) Fichier `DevIOOPCUAServer.inf` :
```ini
[Version]
Signature="$Windows NT$"

[NewRequest]
Subject = "CN=DevIO OPCUA Server"
KeySpec = 1
KeyLength = 2048
Exportable = TRUE
MachineKeySet = TRUE
SMIME = FALSE
PrivateKeyArchive = FALSE
UserProtected = FALSE
UseExistingKeySet = FALSE
ProviderName = "Microsoft RSA SChannel Cryptographic Provider"
ProviderType = 12
RequestType = PKCS10
KeyUsage = 0xF0
HashAlgorithm = SHA256

[EnhancedKeyUsageExtension]
OID=1.3.6.1.5.5.7.3.1
OID=1.3.6.1.5.5.7.3.2

[Extensions]
2.5.29.17 = "{text}"
_continue_ = "URL=urn:<hostname>:DevIOOPCUA:Server&DNS=<hostname>"
2.5.29.19 = "{text}"
_continue_ = "CA=FALSE"
```

2) Commande (**PowerShell Admin**) :
```powershell
certreq -new "DevIOOPCUAServer.inf" "DevIOOPCUAServer.csr"
```

**Utiliser le Store Windows** (pour déploiement via GPO/Intune, etc.)
```xml
<SecurityConfiguration>
  <ApplicationCertificate>
    <StoreType>X509Store</StoreType>
    <StorePath>LocalMachine\My</StorePath>
    <SubjectName>DevIO OPCUA Server</SubjectName>
  </ApplicationCertificate>
  <TrustedIssuerCertificates>
    <StoreType>X509Store</StoreType>
    <StorePath>LocalMachine\CA</StorePath>
  </TrustedIssuerCertificates>
  <TrustedPeerCertificates>
    <StoreType>X509Store</StoreType>
    <StorePath>LocalMachine\UA Applications</StorePath>
  </TrustedPeerCertificates>
</SecurityConfiguration>
```

!!! tip "Scope du magasin"
    `LocalMachine` recommandé. `CurrentUser` si le service Dev I/O tourne **sans** le compte **SYSTEME** et doit isoler ses certificats.

---

## Authentification (interdire l’anonyme)

**Activer la demande d’identifiants** dans `DevIOOpcUAServer.exe.config` :
```xml
<setting name="RequireLogin" serializeAs="String">
  <value>True</value>
</setting>
<setting name="SecretFile" serializeAs="String">
  <value>%DEVIO_PATH_BASE%\secret.xml</value>
</setting>
```

**Définir les comptes autorisés** (`secret.xml`) :
```xml
<?xml version="1.0" encoding="utf-8"?>
<!-- IdProperty = RegExp pour extraire un code depuis les paramètres (-CID <code>) -->
<SecretFile IdProperty="(?:^| )-CID ([^ ]*)(?:$| )">
  <Connections>
    <!-- Utiliser DevIOPasswordEncryption pour encoder les mots de passe -->
    <Connection ConnectionId="Client1" Password="bvqHuLGAh0NNJVKx44bJvw==" />
    <Connection ConnectionId="Client2" Password="5hmwc3ML5D3+M6v641mRCA==" />
  </Connections>
</SecretFile>
```

!!! warning "Mots de passe"
    **Jamais en clair**. Utilisez **DevIOPasswordEncryption** pour générer les valeurs chiffrées🚫.

---

## Paramètres applicatifs complets

??? abstract "DevIOOpcUA.Server.Properties.Settings (valeurs par défaut)"

    | Nom du paramètre               | Type   | Valeur par défaut               |
    |---                             |---     |---                              |
    | TcpPort                        | String | 2525                             |
    | IpAddressOrHostName            | String | localhost                        |
    | KeepAliveTime                  | String | 5000                             |
    | DevIOServers                   | Xml    | DEVIOSRV.OPCServer               |
    | Legacy                         | String | False                            |
    | ForceNotificationQueueSize     | String | 0                                |
    | ConfigNodes                    | String | False                            |
    | PlanningNodes                  | String | False                            |
    | IoctrlDelay                    | String | 5000                             |
    | CleanDatabasePeriod_Hour       | String | 0                                |
    | DeleteReadOnce                 | String | False                            |
    | MaxTotalSampleCount            | String | 100000000                        |
    | MaxSampleLifetime_Day          | String | 90                               |
    | PlanningPerEquipmentNodes      | String | False                            |
    | EssaisReconnexion              | String | 3                                |
    | TempsReconnexion               | String | 60000                            |
    | AutoConfig                     | String | False                            |
    | Upgraded                       | String | False                            |
    | ForceMonitoring                | String | False                            |
    | RequireLogin                   | String | False                            |
    | SecretFile                     | String | %DEVIO_PATH_BASE%\secret.xml     |
    | UncertainAtStart               | String | None                             |

---

## Exemples de connexion (UAExpert / Python)

**UAExpert (Windows)**  
1. *File → Add Server* 🖥️ <br>
2. Endpoint :
```
opc.tcp://<adresse_ip_ou_nom_machine>:2525
```
3. Accepter / importer le **certificat serveur** si demandé  
4. Si **authentification** activée : saisir **identifiant** + **mot de passe**

**Python (opcua-client)**  
```python
from opcua import Client

url = "opc.tcp://localhost:2525"
client = Client(url)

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

## Dépannage rapide / FAQ

- **Le client refuse le certificat**  
  → Ajouter le **certificat du client** dans `TrustList/certs` côté serveur.  
  → Vérifier **date/heure** sur les deux machines (NTP)⏱️.

- **L’authentification échoue**  
  → Vérifier le **chemin** `SecretFile` et la présence du `secret.xml`.  
  → Régénérer les mots de passe via **DevIOPasswordEncryption**.

- **Le port 2525 est occupé/bloqué**  
  → Changer `TcpPort` (ex. 4840) et **ouvrir** le port entrant dans le pare-feu.

- **Pas d’historiques**  
  → S’assurer que **Désactivation historiques** est **décoché**.  
  → Activer **Sauvegarde historiques UA** si nécessaire.  
  → Ajuster **Temporisation historiques** selon le volume📈.

---