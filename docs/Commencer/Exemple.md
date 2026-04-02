# Quickstart

## Dev I/O Studio

Exécutez **Dev I/O Studio** en mode **Administrateur**.

## Nouveau projet

1. Dans l'onglet **Général**, cliquez sur **Nouveau projet**.
2. Choisissez un emplacement et un nom pour votre projet.

> Par convention, créez votre projet dans `<repertoire d'installation>/Data/Bases`.

## Paramètres serveur

1. Clic droit sur **Serveur** > **Propriétés...**.
2. Dans **Arguments additionnels**, renseignez :
   ```
   -LOG -NO_POLLING -CNXINEQ -CNXOUTEQ -OPCSH -UASM -WD 0 5 -NO_TZ
   ```
3. Cliquez sur **Remplacer** pour déclarer le projet en tant que base courante.
4. Cliquez sur **Appliquer**.

## Exemples

Configurations modèles "préconfigurées" à titre d'exemple. Pour importer, créez un fichier XML et déposez-le dans :

```
..\Data\Base\<projet>_DB_BIN_XML\Update\Request
```

> **Attention** : ne pas utiliser sur un environnement de production. Les mnémoniques et la configuration peuvent impacter un projet existant.

### DevIOIELacbus

Configuration minimale pour le dialogue avec les équipements S500, S4W et S4TH de LACROIX SOFREL.

```xml
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<DevioDbUpdate DevIO="17.5.15287" DLL="1.0" DateTime="2025/03/25 01:58:31" ResultatDecouverte="0">
  <IE Mnemonic="IE_LACBUS" Description="" Program="DevIOIELacbus.exe" Arguments="-LOG -IHDC -IAA 17 -DLL TCPIP -PC 1" Services="3" Trace="1" Timeout="5000" Retries="3" Event="5" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0"/>
  <IC Mnemonic="IC_TCPIP" Description="" Program="DevIOICSocket.exe" Arguments="-LOG" LinkType="1" Event="1" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
    <Channel Mnemonic="Canal_TCPIP_S" Description="" Address="Canal_TCPIP_S" Parameters="" Arguments="" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0"/>
    <Channel Mnemonic="Canal_TCPIP_E" Description="" Address="Canal_TCPIP_E" Parameters="" Arguments="" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
      <In Interface="IE_LACBUS" Parameters="-TCP 502" ResultatDecouverte="0"/>
    </Channel>
  </IC>
  <Device Mnemonic="S500_LACBUS_IP" Address="??" Modele="S500_LACBUS_IP" Interface="DEVIOSRVIE_LACBUS" NumeroTelephone="??:502" ResultatDecouverte="0">
    <DeviceParameters Description="" Parameters="-UPDTIME -FULLHISTO -ACQALARM -EQPT S500" Timeout="5000" Retries="3" Event="6" OPC="1" Archive="0" LastValue="0" SNMP="0"/>
    <Parameters>
      <Connection Channel="Canal_TCPIP_S" Parameters="Param_TCPIP" DeviceCall="-TCP S ?? 502" ResultatDecouverte="0"/>
    </Parameters>
    <NoBlocks/>
  </Device>
  <Device Mnemonic="S4_LACBUS_IP" Address="??" Modele="S4_LACBUS_IP" Interface="DEVIOSRVIE_LACBUS" NumeroTelephone="??:502" ResultatDecouverte="0">
    <DeviceParameters Description="" Parameters="-UPDTIME -FULLHISTO -ACQALARM -EQPT S4" Timeout="5000" Retries="3" Event="6" OPC="1" Archive="0" LastValue="0" SNMP="0"/>
    <Parameters>
      <Connection Channel="Canal_TCPIP_S" Parameters="Param_TCPIP" DeviceCall="-TCP S ?? 502" ResultatDecouverte="0"/>
    </Parameters>
    <NoBlocks/>
  </Device>
</DevioDbUpdate>
```