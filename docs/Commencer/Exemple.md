Ci-dessous, une liste d'interface et d'équipement modèle "préconfiguré". Il s'agit d'une configuration minimal et doit-être utilisé en tant qu'exemple.
Pour importer la configuration, créer un fichier xml et importer le dans le repertoire d'échange XML de votre projet **``..\Data\Base\<projet>_DB_BIN_XML\Update\Request``**

!!! warning
    **Ne pas executer ces QuickStart sur un environnement de production.**
    Le choix des mnemoniques et de la configuration peuvent avoir un impact sur un projet existante.

???- example "DevIOIETRSII"

    <a href="downloads/DevIOIETRSII.xml" download="DevIOIETRSII.xml" style="display: inline-block; padding: 8px 16px; background-color: #17a2b8; color: white; border-radius: 4px; text-decoration: none; font-weight: bold; margin-bottom: 15px;">Télécharger</a>

      ```xml

        <?xml version="1.0" encoding="UTF-8"?>
        <DevioDbUpdate DevIO="17.5" DLL="1.0">
          <IE Mnemonic="IE_WIT" Program="DevIOIETRSII.exe" Arguments="-LOG -IHDC" Services="3" Timeout="5000" Retries="3" />
          <IC Mnemonic="IC_Socket" Program="DevIOICSocket.exe" Arguments="-LOG" LinkType="1">
            <Channel Mnemonic="Canal_TCP" Address="Canal_TCP" ChannelParameters="Param_TCPIP">
              <In Interface="IE_WIT" Parameters="-TCP 50001" />
            </Channel>
          </IC>
          <Device Mnemonic="Modele_easy" Address="REDY_TECH" NumeroTelephone="??:50001">
            <DeviceParameters Parameters="-TEQUI EASY -CHECKSUM" Timeout="5000" Retries="3" />
            <Parameters>
              <Connection Channel="Canal_TCP" Parameters="Param_TCPIP" DeviceCall="-TCP S ?? 50001" />
            </Parameters>
          </Device>
        </DevioDbUpdate>
      ```
      

???- example "Lacbus TCP/IP"

    <a href="downloads/Lacbus_TCPIP.xml" download="Lacbus_TCPIP.xml" style="display: inline-block; padding: 8px 16px; background-color: #17a2b8; color: white; border-radius: 4px; text-decoration: none; font-weight: bold; margin-bottom: 15px;">Télécharger</a>

    ```xml

    <?xml version="1.0" encoding="UTF-8" standalone="yes"?>
    <DevioDbUpdate DevIO="17.5.16008" DLL="1.0" DateTime="2026/04/16 10:49:07" ResultatDecouverte="0">
      <IE Mnemonic="IE_LACBUS" Description="" Program="DevIOIELacbus.exe" Arguments="-LOG -IHDC -IAA 17 -DLL TCPIP -PC 1" Services="3" Trace="1" Timeout="5000" Retries="3" Event="5" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0"/>
      <IC Mnemonic="IC_TCPIP" Description="" Program="DevIOICSocket.exe" Arguments="-LOG" LinkType="1" Event="1" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
        <Channel Mnemonic="Canal_TCP" Description="" Address="Canal_TCP" Parameters="" Arguments="" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
          <In Interface="IE_LACBUS" Parameters="-TCP 502" ResultatDecouverte="0"/>
        </Channel>
      </IC>
    <Device Mnemonic="S500_LACBUS_IP" Address="??" Modele="S500_LACBUS_IP" NumeroTelephone="??:502" ResultatDecouverte="0">
        <DeviceParameters Description="" Parameters="-UPDTIME -FULLHISTO -ACQALARM -EQPT S500 -TFLOW 1000 -PC 1" Timeout="5000" Retries="3" Event="6" OPC="0" Archive="0" LastValue="0" SNMP="0"/>
        <Parameters>
          <Connection Channel="Canal_TCP" Parameters="_CParam_NULL" DeviceCall="-TCP S ?? 502"/>
        </Parameters>
        <NoBlocks/>
      </Device>
    </DevioDbUpdate>
    ```

???- example "Lacbus TLS"

    <a href="downloads/Lacbus_TLS.xml" download="Lacbus_TLS.xml" style="display: inline-block; padding: 8px 16px; background-color: #17a2b8; color: white; border-radius: 4px; text-decoration: none; font-weight: bold; margin-bottom: 15px;">Télécharger</a>

    ```xml

    <?xml version="1.0" encoding="UTF-8" standalone="yes"?>
    <DevioDbUpdate DevIO="17.5.15287" DLL="1.0" DateTime="2026/04/13 15:00:00" ResultatDecouverte="0">
      <IE Mnemonic="IE_LACBUS_TLS" Description="" Program="DevIOIELacbus.exe" Arguments="-LOG -IHDC -IAA 17 -DLL Canal_TCP_Secure*:TCPIP,Canal_TCP_Secure_2*:TCPIP -PC 1" Services="3" Trace="1" Timeout="5000" Retries="3" Event="5" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0"/>
      <IC Mnemonic="IC_TCPIP" Description="" Program="DevIOICSocket.exe" Arguments="-LOG" LinkType="1" Event="1" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
        <Channel Mnemonic="Canal_TCP_Secure" Description="" Address="Canal_TCP_Secure" Parameters="" Arguments="-LOG -CERT scada.devIO -MODE sofrel -LM -NOCRL" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
          <In Interface="IE_LACBUS_TLS" Parameters="-TLS 802" ResultatDecouverte="0"/>
        </Channel>
        <Channel Mnemonic="Canal_TCP_Secure_2" Description="" Address="Canal_TCP_Secure_2" Parameters="" Arguments="-LOG -CERT scada.devIO2 -MODE sofrel -LM -NOCRL" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
          <In Interface="IE_LACBUS_TLS" Parameters="-TLS 802" ResultatDecouverte="0"/>
        </Channel>
      </IC>
      <Device Mnemonic="S500_LACBUS_Model_Secure_1" Address="??" Modele="S500_LACBUS_Model_Secure_1" Interface="DEVIOSRVIE_LACBUS" NumeroTelephone="" ResultatDecouverte="0">
        <DeviceParameters Description="" Parameters="-OSEC 17 -UPDTIME -FULLHISTO -ACQALARM -EQPT S500" Timeout="5000" Retries="3" Event="6" OPC="1" Archive="0" LastValue="0" SNMP="0"/>
        <Parameters>
          <Connection Channel="Canal_TCP_Secure" Parameters="Param_TCPIP" DeviceCall="-TLS S ?? 802" ResultatDecouverte="0"/>
        </Parameters>
        <NoBlocks/>
      </Device>
    </DevioDbUpdate>
    ```

???- example "DevIOIEModbus"

    <a href="downloads/DevIOIEModbus.xml" download="DevIOIEModbus.xml" style="display: inline-block; padding: 8px 16px; background-color: #17a2b8; color: white; border-radius: 4px; text-decoration: none; font-weight: bold; margin-bottom: 15px;">Télécharger</a>

    ```xml
    <?xml version="1.0" encoding="UTF-8" standalone="yes"?>
    <DevioDbUpdate DevIO="17.5.16008" DLL="1.0" DateTime="2026/04/13 14:16:11" ResultatDecouverte="11">
      <IE Mnemonic="IE_Modbus" Description="" Program="DevIOIEModbus.exe" Arguments="-LOG -DLL TCPIP -ONE" Services="3" Trace="1" Timeout="5000" Retries="3" Event="5" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0"/>
      <IC Mnemonic="IC_Socket" Description="" Program="DevIOICSocket.exe" Arguments="" LinkType="1" Event="1" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
        <Channel Mnemonic="Canal_TCP" Description="" Address="Canal_TCP" Parameters="" Arguments="-LOG" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
          <In Interface="IE_Modbus" Parameters="" ResultatDecouverte="0"/>
        </Channel>
      </IC>
      <Device Mnemonic="Test" Address="Test" Modele="Test" NumeroTelephone="localhost:502" ResultatDecouverte="11">
        <DeviceParameters Description="" Parameters="-AUTOCNX -MOD 255" Timeout="5000" Retries="3" Event="6" OPC="1" Archive="0" LastValue="0" SNMP="0"/>
        <Parameters>
          <Connection Channel="Canal_TCP" Parameters="_CParam_NULL" DeviceCall="-TCP S localhost 502" ResultatDecouverte="0"/>
        </Parameters>
        <NoBlocks/>
        <AllBlocks>
          <Blocks Mnemonic="REGISTRES" Description="" Event="7" OPC="1" Archive="0" LastValue="0" Address="H1/50" Parameters="-SINGLEWRITE" Periodicity="2000" IOType="2" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0">
            <IO Mnemonic="REGISTRE4" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W3]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE5" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W4]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE6" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W5]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE7" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W6]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE8" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W7]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGSITER9" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W8]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE1" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W0]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE2" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W1]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE3" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W2]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="REGISTRE10" Description="" Event="12" OPC="1" Archive="1" LastValue="1" Address="[W9]" Periodicity="0" IOType="2" Type="12" Parameters="" Start="0" Delta="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
          </Blocks>
          <Blocks Mnemonic="BOOLEEN" Description="" Event="7" OPC="1" Archive="0" LastValue="0" Address="C1/50" Parameters="-SINGLEWRITE" Periodicity="2000" IOType="2" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0">
            <IO Mnemonic="BOOLEEN4" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/3]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN5" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/4]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN6" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/5]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN7" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/6]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN8" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/7]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN9" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[1/0]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN10" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[1/1]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN1" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/0]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN2" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/1]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
            <IO Mnemonic="BOOLEEN3" Description="" Event="8" OPC="1" Archive="1" LastValue="1" Address="[0/2]" Periodicity="0" IOType="2" Type="8" Parameters="" Start="0" Flags="0" DDE="0" SNMP="0" ResultatDecouverte="0"/>
          </Blocks>
        </AllBlocks>
      </Device>
    </DevioDbUpdate>
    ```

???- example "DevIOIEModbus"

    <a href="downloads/DevIOIEModbus.xml" download="DevIOIEModbus.xml" style="display: inline-block; padding: 8px 16px; background-color: #17a2b8; color: white; border-radius: 4px; text-decoration: none; font-weight: bold; margin-bottom: 15px;">Télécharger</a>

    ```xml
    <?xml version="1.0" encoding="UTF-8" standalone="yes"?>
    <DevioDbUpdate DevIO="17.5.16008.3" DLL="1.0" DateTime="2026/04/14 16:53:57" ResultatDecouverte="0">
      <IE Mnemonic="IE_BACnet" Description="" Program="DevIOIEBACnet.exe" Arguments="-LOG -RBT 30000 -HCS 1000 -DOI 1060 -LOGLEVEL 1 -IT 0 -PWSZ 1 -DDP 1000 -DHP 1000 -DSS 128 -DESC -DB" Services="3" Trace="1" Timeout="5000" Retries="3" Event="5" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0" />
      <IC Mnemonic="IC_Socket" Description="" Program="DevIOICSocket.exe" Arguments="-LOG" LinkType="1" Event="1" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
       <Channel Mnemonic="Canal_TCP" Description="" Address="Canal_TCP" Parameters="" Arguments="" ChannelParameters="_CParam_NULL" Trace="1" Event="4" OPC="0" Archive="0" LastValue="0" ResultatDecouverte="0">
           <In Interface="IE_BACnet" Parameters="" ResultatDecouverte="0" />
        </Channel>
      </IC>
       <Device Mnemonic="Modele_Bacnet" Address="??" Modele="Modele_Bacnet" Interface="DEVIOSRVIE_BACnet" NumeroTelephone="??:47808" ResultatDecouverte="0">
           <DeviceParameters Description="" Parameters="-AUTOCNX -OSET 17 -IT 0 -PWSZ 1 -DDP 1000 -DHP 1000 -DSS 128 -DESC" Timeout="0" Retries="0" Event="6" OPC="1" Archive="0" LastValue="0" SNMP="0" />
            <Parameters>
               <Connection Channel="Canal_TCP" Parameters="_CParam_NULL" DeviceCall="-TCP S ?? 47808" />
            </Parameters>
          <NoBlocks />
      </Device>
    </DevioDbUpdate>
    ```