# Création de votre projet

## Dev I/O Studio

Executez **Dev I/O Studio** en mode **Administrateur**

### Nouveau projet

1. Dans l'onglet **Général**, cliquez sur **Nouveau projet**
2. Choisir un emplacement et un nom à votre projet

!!! note 

    Il est d'usage de créer votre projet, dans `<repertoire d'installation>/Data/Bases`

### Paramètre serveur

1. Cliquez-droit sur **Serveur**, puis **Propriétés...**.
2. Dans **Arguments additionnels**, renseignez `-LOG -NO_POLLING -CNXINEQ -CNXOUTEQ -OPCSH -UASM -WD 0 5 -NO_TZ`
![Alt text](param_server.png)
3. Cliquez sur **Remplacer** pour déclarer le projet en tant que base courante.
4. Cliquez sur **Appliquer** 

!!! note 

    Il s'agit de paramètre de base, que vous pourrez par la suite modifier en fonction de vos usages.
    Pour plus de détails, se réferer au chapitre [paramètres serveur](todo.md).


## Exemples

Ci-dessous, une liste d'interface et d'équipement modèle "préconfiguré". Il s'agit d'une configuration minimal et doit-être utilisé en tant qu'exemple.
Pour importer la configuration, créer un fichier xml et importer le dans le repertoire d'échange XML de votre projet **``..\Data\Base\<projet>_DB_BIN_XML\Update\Request``**

!!! warning
    **Ne pas executer ces QuickStart sur un environnement de production.**
    Le choix des mnemoniques et de la configuration peuvent avoir un impact sur un projet existante.

???- example "DevIOIELacbus"

    Configuration minimale pour le dialogue avec les équipements S500, S4W et S4TH de LACROIX SOFREL

    ``` xml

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






  
