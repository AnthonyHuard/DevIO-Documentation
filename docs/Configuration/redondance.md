# Redondance

## Introduction

Le module de redondance de DevI/O est un module complémentaire permettant de basculer intégralement un poste principal vers un poste de secours en cas de défaillance.

!!! note
    Le module de redondance assure ainsi la **haute disponibilité** du serveur d'acquisition DevI/O.

---

## Prérequis

- [7zip.exe](https://www.7-zip.org/) installé sur les postes principal et de secours.
- **DevI/O** et l'ensemble des exécutables (interfaces) installés sur les deux postes.
- Le compte de service exécutant le service DevI/O **`<devioUser>`** doit être **commun** aux postes principal et de secours.

!!! warning
    **Le lancement de DevI/O par un client OPC doit être désactivé.** À l'exception du premier lancement, c'est le module de redondance qui gère les arrêts et relances du serveur DevI/O.

---

## Principes de fonctionnement

### Concept général

Le module repose sur une messagerie TCP/IP établie entre le ou les postes principaux et le ou les postes de secours. Les différents postes doivent donc être connectés en réseau.

Un poste de secours peut redonder plusieurs postes principaux (selon la volumétrie). Le module fonctionne en mode client/serveur : le poste de secours est serveur TCP/IP, et chaque poste principal est client TCP/IP.

!!! note
    Contrairement au modèle maître/esclave où les rôles peuvent s'inverser, les rôles principal/secours restent fixes. Un poste principal reprend la main dès qu'il en a la possibilité, et un poste de secours conserve toujours ce rôle.

---

### Schémas de redondance

``` mermaid
graph TD
    subgraph "Redondance 1-n"
        C[Serveur Principal 1] --> D[Serveur de Secours]
        E[Serveur Principal 2] --> D
        F[Serveur Principal n] --> D
    end
    subgraph "Redondance 1-1"
        A[Serveur Principal] --> B[Serveur de Secours]
    end
```

!!! warning
    Dans le cadre d'une **redondance 1-n**, le poste de secours ne peut prendre en charge qu'un seul des n serveurs principaux défaillants.
    Si plusieurs serveurs principaux tombent en même temps, seul le premier défaillant sera redondé au niveau applicatif. Les autres serveurs principaux actifs continueront d'être redondés en termes de transfert de configuration et de valeurs d'entités.

---

### Fonctionnement

``` mermaid
sequenceDiagram
    participant Principal as Poste Principal
    participant Studio as DevI/O Studio
    participant Autoconf as Autoconfiguration
    participant Secours as Poste de Secours

    Studio->>Principal: Modification des paramètres
    Autoconf->>Principal: Ajout / Suppression / Mise à jour d'équipement

    Principal->>Principal: Archivage .zip
    Principal->>Secours: Transfert de l'archivage .zip
    Secours->>Secours: Décompression de l'archivage .zip

    Principal->>Secours: Envoi des valeurs des entités via messages
    Secours->>Secours: Mise à jour des entités pour démarrage à chaud
```

#### Mode nominal

Sur un poste principal, le processus du module de redondance s'exécute en parallèle de DevI/O et des interfaces canaux et d'échanges.

Sur un poste de secours, seul le processus du module de redondance est actif. Chaque poste principal établit une connexion physique avec le module de redondance du poste de secours.

!!! note "Retour en mode nominal"
    Le mode nominal se réactive dès que le poste de secours détecte à nouveau la présence et le bon fonctionnement du serveur DevI/O sur le poste principal.

#### Mode dégradé

Lorsque le module de redondance du poste de secours détecte une défaillance d'un poste principal, le poste de secours prend intégralement le relais applicatif.

!!! note "Sources de basculement vers le mode dégradé"
    - Défaillance matérielle du poste principal
    - Défaillance réseau du poste principal
    - Défaillance du serveur DevI/O sur le poste principal
    - Défaillance du module de redondance sur le poste principal
    - Défaillance réseau du poste de secours

    !!! note
        En cas de défaillance réseau du poste de secours, celui-ci prend en charge le premier serveur principal perdu. Cependant, le serveur DevI/O fonctionnant alors en parallèle du serveur principal sera inactif.

    !!! warning
        Un arrêt normal du serveur DevI/O sur le poste principal **n'entraîne pas** de basculement vers le poste de secours.

---

### Transfert et synchronisation

Lors de la connexion entre deux modules de redondance, une synchronisation est effectuée entre les bases de configuration DevI/O, sur la base de leur horodatage, afin de toujours disposer de la base la plus récente.

#### Paramétrage

La synchronisation est déclenchée par :

- une modification de paramétrage via DevI/O Studio,
- une modification de paramétrage via le module d'autoconfiguration.

Elle s'effectue comme suit :

1. Compression (ZIP) du répertoire de la base la plus récente.
2. Transfert vers le poste disposant de la base la moins récente.
3. Décompression de la base sur le poste destinataire.

#### Valeurs d'entités

En cours de fonctionnement, les changements de valeurs des entités sur le poste principal peuvent être transférés vers le poste de secours, afin de permettre des démarrages à chaud. Ce transfert s'effectue par messagerie entre les modules de redondance.

!!! warning
    Le transfert des modifications de configuration est possible sans le transfert des valeurs d'entités. En revanche, le transfert des valeurs d'entités est impossible sans le transfert préalable des modifications de configuration.

---

## Paramétrage

### Configuration du poste principal

#### Propriétés du serveur

!!! tip "Depuis DevI/O Studio"
    Clic droit sur **Server** > **Propriétés** > section **Redondance**

| Paramètre                    | Libellé              | Description                                                                                                         |
| ---------------------------- | -------------------- | ------------------------------------------------------------------------------------------------------------------- |
| `-RDDBARCH`                  | Archivage secours    | Active l'archivage des bases transférées vers le poste de secours.                                                  |
| `-RDPORT <tcp_port>`         | Port TCP             | Port TCP de communication des modules de redondance. Valeur par défaut : `801`.                                     |
| `-RDHOST <hostname_secours>` | Poste de secours     | Hostname du poste de secours.                                                                                       |
| `-RDWD <keepalive>`          | Surveillance serveur | Période de surveillance du serveur DevI/O par le module de redondance (valeur en secondes, > `0`).                  |
| `-RDC <type_redondance>`     | Type de redondance   | `0` : désactivée — `1` : configuration uniquement — `2` : configuration et temps réel.                             |

---

#### Fichier DevioRedundancy.ini

Éditez **`..\DevIO\Bin\DevioRedundancy.ini`** avec un éditeur de texte.

=== "Définition"
    ``` ini
    -RDDB "<PATH_BASE_DB_BIN_poste_secours>"
    -EXCMDUNZ "<path_7z.exe>" x -y "%s" -o"%s"
    -EXCMDZ "<path_7z.exe>" a -y -r -xr!History* "%s"\"%s" -ssw "%s\*"
    ```

=== "Exemple"
    ``` ini
    -RDDB "C:\Program Files\DevIO\Data\Bases\DEMO\DEMO_DB_BIN"
    -EXCMDUNZ "C:\Program Files\7-Zip\7z.exe" x -y "%s" -o"%s"
    -EXCMDZ "C:\Program Files\7-Zip\7z.exe" a -y -r -xr!History* "%s"\"%s" -ssw "%s\*"
    ```

---

#### Création et partage DEVIORDSHARE

=== "Mode interactif"

    **Étape 1 — Création du dossier**

    1. Créez un dossier **DEVIORDSHARE** sur le poste principal.
       Exemple : `C:\Program Files\DevIO\Data\DEVIORDSHARE`
    2. Clic droit sur le dossier > **Propriétés**.

    ---

    **Étape 2 — Configurer le partage**

    3. Allez dans l'onglet **Partage**.
    4. Cliquez sur **Partage avancé…**
    5. Cochez **Partager ce dossier**.
    6. Entrez le nom de partage : **DEVIORDSHARE**.
    7. Cliquez sur **Autorisations**.
    8. Accordez le **Contrôle total** au compte de service **`<devioUser>`**.
    9. Validez avec **OK**.

    ---

    **Étape 3 — Configurer les permissions de sécurité**

    10. Allez dans l'onglet **Sécurité**.
    11. Cliquez sur **Modifier…**
    12. Ajoutez l'utilisateur **`<devioUser>`**.
    13. Accordez-lui le **Contrôle total**.
    14. Validez avec **OK**.

=== "PowerShell"

    ``` powershell
    # Configuration
    $folderPath = Read-Host "Chemin du dossier (défaut : C:\Program Files\DevIO\Data\DEVIORDSHARE)"
    if ([string]::IsNullOrWhiteSpace($folderPath)) {
        $folderPath = "C:\Program Files\DevIO\Data\DEVIORDSHARE"
    }
    $devioUser = Read-Host "Compte de service devioUser"
    $shareName = "DEVIORDSHARE"

    # Création du dossier
    if (!(Test-Path $folderPath)) {
        New-Item -Path $folderPath -ItemType Directory | Out-Null
    }

    # Configuration du partage
    net share $shareName=$folderPath /GRANT:$devioUser,FULL

    # Configuration des permissions NTFS
    $acl = Get-Acl -Path $folderPath
    $accessRule = New-Object System.Security.AccessControl.FileSystemAccessRule(
        $devioUser, "FullControl", "ContainerInherit,ObjectInherit", "None", "Allow"
    )
    $acl.SetAccessRule($accessRule)
    Set-Acl -Path $folderPath -AclObject $acl

    Write-Host "Configuration du partage DEVIORDSHARE terminée."
    ```

---

### Configuration du poste de secours

#### Copie du projet DevI/O

Copiez le projet DevI/O configuré sur le poste principal vers le poste de secours.
Exemple : `C:\Program Files\DevIO\Data\Bases\DEMO`

---

#### Fichier DevioRedundancy.ini

Éditez **`..\DevIO\Bin\DevioRedundancy.ini`** avec un éditeur de texte.

=== "Définition"
    ``` ini
    -EXCMDUNZ "<path_7z.exe>" x -y "%s" -o"%s"
    -EXCMDZ "<path_7z.exe>" a -y -r -xr!History* "%s"\"%s" -ssw "%s\*"
    ```

=== "Exemple"
    ``` ini
    -EXCMDUNZ "C:\Program Files\7-Zip\7z.exe" x -y "%s" -o"%s"
    -EXCMDZ "C:\Program Files\7-Zip\7z.exe" a -y -r -xr!History* "%s"\"%s" -ssw "%s\*"
    ```

---

#### Création et partage DEVIORDSHARE

=== "Mode interactif"

    **Étape 1 — Création du dossier**

    1. Créez un dossier **DEVIORDSHARE** sur le poste de secours.
       Exemple : `C:\Program Files\DevIO\Data\DEVIORDSHARE`
    2. Clic droit sur le dossier > **Propriétés**.

    ---

    **Étape 2 — Configurer le partage**

    3. Allez dans l'onglet **Partage**.
    4. Cliquez sur **Partage avancé…**
    5. Cochez **Partager ce dossier**.
    6. Entrez le nom de partage : **DEVIORDSHARE**.
    7. Cliquez sur **Autorisations**.
    8. Accordez le **Contrôle total** au compte de service **`<devioUser>`**.
    9. Validez avec **OK**.

    ---

    **Étape 3 — Configurer les permissions de sécurité**

    10. Allez dans l'onglet **Sécurité**.
    11. Cliquez sur **Modifier…**
    12. Ajoutez l'utilisateur **`<devioUser>`**.
    13. Accordez-lui le **Contrôle total**.
    14. Validez avec **OK**.

=== "PowerShell"

    ``` powershell
    # Configuration
    $folderPath = Read-Host "Chemin du dossier (défaut : C:\Program Files\DevIO\Data\DEVIORDSHARE)"
    if ([string]::IsNullOrWhiteSpace($folderPath)) {
        $folderPath = "C:\Program Files\DevIO\Data\DEVIORDSHARE"
    }
    $devioUser = Read-Host "Compte de service devioUser"
    $shareName = "DEVIORDSHARE"

    # Création du dossier
    if (!(Test-Path $folderPath)) {
        New-Item -Path $folderPath -ItemType Directory | Out-Null
    }

    # Configuration du partage
    net share $shareName=$folderPath /GRANT:$devioUser,FULL

    # Configuration des permissions NTFS
    $acl = Get-Acl -Path $folderPath
    $accessRule = New-Object System.Security.AccessControl.FileSystemAccessRule(
        $devioUser, "FullControl", "ContainerInherit,ObjectInherit", "None", "Allow"
    )
    $acl.SetAccessRule($accessRule)
    Set-Acl -Path $folderPath -AclObject $acl

    Write-Host "Configuration du partage DEVIORDSHARE terminée."
    ```

---

#### Création et partage DEVIORDSHARE_[POSTE_PRINCIPAL]

À réaliser pour **chaque base redondée** présente sur le poste de secours (exemple : `C:\Program Files\DevIO\Data\Bases\DEMO\DEMO_DB_BIN`).

=== "Mode interactif"

    **Étape 1 — Configurer le partage**

    1. Clic droit sur le dossier de la base > **Propriétés** > onglet **Partage**.
    2. Cliquez sur **Partage avancé…**
    3. Cochez **Partager ce dossier**.
    4. Entrez le nom de partage : **DEVIORDSHARE_[`HOSTNAME_POSTE_PRINCIPAL`]**.
    5. Cliquez sur **Autorisations**.
    6. Accordez le **Contrôle total** au compte de service **`<devioUser>`**.
    7. Validez avec **OK**.

    ---

    **Étape 2 — Configurer les permissions de sécurité**

    8. Allez dans l'onglet **Sécurité**.
    9. Cliquez sur **Modifier…**
    10. Ajoutez l'utilisateur **`<devioUser>`**.
    11. Accordez-lui le **Contrôle total**.
    12. Validez avec **OK**.

=== "PowerShell"

    ``` powershell
    # Configuration
    $basePath = Read-Host "Chemin de la base DB_BIN (ex : C:\Program Files\DevIO\Data\Bases\DEMO\DEMO_DB_BIN)"
    $hostnamePrincipal = Read-Host "Hostname du poste principal"
    $devioUser = Read-Host "Compte de service devioUser"
    $shareName = "DEVIORDSHARE_$hostnamePrincipal"

    # Vérification du dossier
    if (!(Test-Path $basePath)) {
        Write-Host "Erreur : le dossier $basePath n'existe pas." -ForegroundColor Red
        exit 1
    }

    # Configuration du partage
    net share $shareName=$basePath /GRANT:$devioUser,FULL

    # Configuration des permissions NTFS
    $acl = Get-Acl -Path $basePath
    $accessRule = New-Object System.Security.AccessControl.FileSystemAccessRule(
        $devioUser, "FullControl", "ContainerInherit,ObjectInherit", "None", "Allow"
    )
    $acl.SetAccessRule($accessRule)
    Set-Acl -Path $basePath -AclObject $acl

    Write-Host "Configuration du partage $shareName terminée."
    ```

---

## Lancement des postes

!!! note
    Lors du premier lancement de l'application complète (postes principaux et de secours), l'ordre de démarrage n'a pas d'importance si les bases sont vierges.
    En revanche, si le premier lancement s'effectue avec des bases déjà paramétrées, les postes principaux doivent être opérationnels avant le démarrage du poste de secours, qui se synchronisera alors au lancement.

!!! warning
    La redondance n'est pas active pour les bases DevI/O en cours de configuration dans DevI/O Studio.