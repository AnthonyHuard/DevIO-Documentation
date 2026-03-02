
# Exemple complet : Configuration Dev I/O pour un S4 Sofrel en LACBUS

Ce guide présente un exemple fonctionnel de configuration Dev I/O pour communiquer avec un automate **Sofrel S4** via le protocole **LACBUS** ⚙️.

---

## Pré-requis

### Installation Dev I/O et interfaces
Dev I/O doit être installé avec les composants nécessaires :  
• **Dev I/O**<br>
• **DevIO Studio**<br> 
• **Interfaces d’échanges** (ex : `DevIO_LacBus.exe`), selon le kit fourni  <br>
  Voir : [Installation](Commencer.md)

### Licence activée
Une licence active est requise pour le fonctionnement en mode service et pour éviter les limitations du mode console 🔑.  
Voir : [Activer licence](ActivateLicence.md)

---

## Création du projet

1. Lancer **Dev I/O Studio** en administrateur.  
2. Onglet *Général* → **Nouveau projet**.  
3. Nom recommandé : `Projet_S4_Sofrel`  
4. Emplacement recommandé : `<repertoire DevIO>/Data/Bases/`

---

## Paramètre serveur

1. Clic droit sur **Serveur** → **Propriétés…**  
2. Dans **Arguments additionnels**, laisser vide ou ajouter uniquement ce qui est nécessaire.  
   Liste complète :  
   [Variables internes](../Exploitation/Variables%20internes.md)
   ou via **Référence → Variable interne**.  
3. Cliquer sur **Remplacer** pour définir la base courante.  
4. Cliquer sur **Appliquer**.

---

## Création de l’Interface Canal (IC) – Canal de communication

Cet exemple utilise une communication **TCP** avec le S4 Sofrel 🌐.

1. Aller dans *Interfaces / Canaux*  
2. Clic droit → **Nouvelle interface / canal**

### Paramètres de l’interface canal (IC) :
• **Mnémonique :** `IC_TCPIP`  
• **Exécutable :** `DevIOICSocket.exe`  
• **Arguments :** `-LOG` 📝  
• **Liaison :** `TCPIP`  
• **Options disponibles :** Serveur OPC, Archives, Dernière valeur  
• **Action :** Cliquer sur **Appliquer**

### Paramètres du canal :  
• **Mnémonique :** `Canal_S4`  
• **Adresse :** `Canal_S4`  
• **Traces écran :** activé (conseillé pour les tests) ✔️  
• **Options disponibles :** Serveur OPC, Archives, Dernière valeur

---

## Création de l’Interface d’Échange (IE) – LACBUS

1. Aller dans *Interfaces d’échanges*  
2. Clic droit → **Nouvelle Interface d’Échange**

### Paramètres de l’IE : 
• **Mnémonique :** `IE_LACBUS_S4`  
• **Programme / Exécutable :** `DevIOIELacbus.exe`  
• **Arguments :** `-PC 1 -LOG`  
• **Timeout :** `5000 ms`  
• **Réessais :** `3`  
• **Services empilés :** `3`  
• **Traces écran :** activé ✔️  
• **Options disponibles :** Serveur OPC, Archives, Dernière valeur  
• **Action :** Cliquer sur **Appliquer**

---

## Déclaration de l’équipement S4

1. Clic droit sur l’IE → **Nouvel équipement**

### Paramètres de l’équipement : `-UPDTIME -FULLHISTO -ACQALARM -EQPT S4`
• **Mnémonique :** `S4_Test`  
• **Adresse :** `S4_Test`  
• **Identifiants :** si requis  
• **Timeout / Réessais :** valeurs par défaut  
• **Liaison :** `Canal_S4`  
• **Adresse canal sortant :** ex. `192.168.1.50:502` 📡  
• **Options disponibles :** Serveur OPC, Archives, Dernière valeur  
• **Action :** Cliquer sur **Appliquer**

---

## Association Équipement → Canal

Dans les propriétés du canal `Canal_S4` :  
1. Sélectionner `IE_LACBUS_S4`  
2. Cliquer sur **→**  
3. Adresse d’appel : `192.168.1.50`  
4. Cliquer sur **Appliquer**

---

## Tests en mode console

Via l’icône DevIO Tray :  
• **Lancer Dev I/O sur le bureau**

Ce mode permet d’afficher les traces LACBUS et facilite le débogage 🧪.  
Voir : [Démarrer votre projet](Demarrer%20votre%20projet.md)

---

## Passage en mode service (production)

Via l’icône DevIO Tray :  
• **Démarrer le service Dev I/O**

Recommandé pour l’exploitation continue 🚀. Licence nécessaire.  
Voir : [Activer votre licence](ActivateLicence.md)

---

## Exemples

Ci-dessous un exemple de fichier XML minimal pour configurer une communication LACBUS.  
Pour l’utiliser, créer un fichier `.xml` et le placer dans :
**`..\Data\Base<projet>_DB_BIN_XML\Update\Request`**

Ce fichier constitue un modèle : il faudra adapter les paramètres dans DevIO Studio.

!!! warning
    **⚠️ Ne pas exécuter ces QuickStart en production.** 
    Les choix de mnémoniques et de paramètres peuvent impacter une base existante.

???- example "DevIOIELacbus"
    Configuration minimale pour le dialogue avec les équipements S500, S4W et S4TH de LACROIX SOFREL.
    ```xml
    <?xml version="1.0" encoding="UTF-8" standalone="yes"?>
    <DevioDbUpdate DevIO="17.5.16008" DLL="1.0" DateTime="2026/02/24 10:52:31" ResultatDecouverte="0">
      <IE Mnemonic="IE_LACBUS" Description="" Program="DevIOIELacbus.exe" Arguments="-LOG -IHDC -IAA 17 -DLL TCPIP -PC 1" Services="3" Trace="1" Timeout="5000" Retries="3" Event="5" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0"/>
      <IC Mnemonic="IC_TCPIP" Description="" Program="DevIOICSocket.exe" Arguments="-LOG" LinkType="1" Event="1" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
        <Channel Mnemonic="Canal_TCPIP" Description="" Address="Canal_TCPIP" Parameters="" Arguments="" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0"/>
          <In Interface="IE_LACBUS" Parameters="-TCP 502" ResultatDecouverte="0"/>
        </Channel>
      </IC>
      <Device Mnemonic="S500_LACBUS_IP" Address="??" Modele="S500_LACBUS_IP" Interface="DEVIOSRVIE_LACBUS" NumeroTelephone="??:502" ResultatDecouverte="0">
        <DeviceParameters Description="" Parameters="-UPDTIME -FULLHISTO -ACQALARM -EQPT S500" Timeout="5000" Retries="3" Event="6" OPC="1" Archive="0" LastValue="0" SNMP="0"/>
        <Parameters>
          <Connection Channel="Canal_TCPIP" Parameters="Param_TCPIP" DeviceCall="-TCP S ?? 502" ResultatDecouverte="0"/>
        </Parameters>
        <NoBlocks/>
      </Device>
      <Device Mnemonic="S4_LACBUS_IP" Address="??" Modele="S4_LACBUS_IP" Interface="DEVIOSRVIE_LACBUS" NumeroTelephone="??:502" ResultatDecouverte="0">
        <DeviceParameters Description="" Parameters="-UPDTIME -FULLHISTO -ACQALARM -EQPT S4" Timeout="5000" Retries="3" Event="6" OPC="1" Archive="0" LastValue="0" SNMP="0"/>
        <Parameters>
          <Connection Channel="Canal_TCPIP" Parameters="Param_TCPIP" DeviceCall="-TCP S ?? 502" ResultatDecouverte="0"/>
        </Parameters>
        <NoBlocks/>
      </Device>
    </DevioDbUpdate>
    ```