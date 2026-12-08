---
module: Disponibilité des modules
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Liste établie à partir des programmes d'installation livrés en DevI/O 17.5
    version: '17.5'
---

# Disponibilité des modules

Cette page liste les programmes d'installation livrés avec DevI/O 17.5, avec les programmes, bibliothèques et documents PDF que chacun installe. Le programme `setup_all` installe DevI/O, puis tous les programmes du dossier `Interfaces` du kit : voir [Installation](Installation/Installation.md).

**Remarque** : le contenu de votre kit dépend des options commandées ; il ne contient pas forcément tous les modules de cette liste.

## 1. Serveur DevI/O

| Programme d'installation | Module | Exécutables | Bibliothèques | Documentation PDF |
|---|---|---|---|---|
| `setup_DevIO` | `DevIO` | `changedb.exe`, `ClefClient.exe`, `decodedb.exe`, `DevIOICModem.exe`, `DevioICNull.exe`, `DEVIOICRS232EX.exe`, `DevIOICSocket.exe`, `DevIOIENull2.exe`, `DevioSvc.exe`, `DevioTestDump.exe`, `licenseutil.exe` | `Devioapi.dll`, `DevioArchivesADO.dll`, `DevioArchivesODBC.dll`, `DevioDDEServer.dll`, `DevioInterpreteur.dll`, `DevioKit.dll`, `DevioManagerSNMP.dll` | — |

## 2. DevI/O Studio et outils de configuration

| Programme d'installation | Module | Exécutables | Bibliothèques | Documentation PDF |
|---|---|---|---|---|
| `setup_DevIO-PasswordEncryption` | `DevI/O Password Encryption` | `PasswordEncryption.exe` | — | — |
| `setup_DevIO-Studio-Tools` | `DevI/O Studio Tools` | — | — | `Format du fichier d'options de DevIO Studio.pdf` |
| `setup_DevIO-Studio` | `DevI/O Studio` | `DevIOTray.exe` | — | — |
| `setup_DevIO_ConfigurationXML` | `DevIO - Configuration XML` | `DevioAutoXML.exe` | — | `19 - Module Configuration XML.pdf` |

## 3. Interfaces d'échanges

| Programme d'installation | Module | Exécutables | Bibliothèques | Documentation PDF |
|---|---|---|---|---|
| `setup_DevIOIEAK255` | `DevIOIEAK255` | `DevIOIEAK255.exe` | — | — |
| `setup_DevIOIEAMDP` | `DevIOIEAMDP` | `DevIOIEAMDP.exe` | — | `Documentation DevIO - Interface d'Echanges AMDP.pdf` |
| `setup_DevIOIEBACnet` | `DevIOIEBACnet` | `DevIOIEBACnet.exe` | — | `Documentation DevIO - Interface d'Echanges BACnet.pdf` |
| `setup_DevIOIEBanner` | `DevIOIEBanner` | `DevIOIEBanner.exe` | — | `Documentation DevIO - Interface d'Echanges Banner.pdf` |
| `setup_DevIOIECarel` | `DevIOIECarel` | `DevIOIECarel.exe` | — | — |
| `setup_DevIOIECognexRX` | `DevIOIECognexRX` | `DevIOIECognexRX.exe` | — | — |
| `setup_DevIOIEDLLThingworx` | `DevIOIEDLLThingworx` | — | `DevIOIEDLLThingworx.dll` | `Archive Module Thingworx.pdf`, `Module d'archive Thingworx.pdf` |
| `setup_DevIOIEDNP3` | `DevIOIEDNP3` | `DevIOIEDNP3.exe` | — | `Documentation DevIO - Interface d'Echanges DNP3.pdf` |
| `setup_DevIOIEDynaSAM` | `DevIOIEDynaSAM` | `DevIOIEDynaSAM.exe` | — | `Documentation DevIO - Interface d'Echanges DynaSAM.pdf` |
| `setup_DevIOIEFocas` | `DevIOIEFocas` | `DevIOIEFocas.exe` | — | `Documentation DevIO - Interface d'Echanges FOCAS.pdf` |
| `setup_DevIOIEHttpRest` | `DevIOIEHttpRest` | `DevIOIEHttpRest.exe` | `RestHttpServer.dll` | `Documentation DevIO - Interface d'Echanges HTTP REST.pdf` |
| `setup_DevIOIEJSONMQTT` | `DevIOIEJSONMQTT` | `DevIOIEJSONMQTT.exe` | — | `Documentation DevIO - Interface d'Echanges JSONMQTT.pdf` |
| `setup_DevIOIEJSONMQTTV2` | `DevIOIEJSONMQTTV2` | `DevIOIEJSONMQTTV2.exe` | — | `Documentation DevIO - Interface d'Echanges JSON-MQTT V2.pdf` |
| `setup_DevIOIELacbus` | `DevIOIELacbus` | `DevIOIELacbus.exe` | `DevIOIEDLLModbusRTUMaster.dll`, `DevIOIEDLLModbusTCPIP.dll` | `Documentation DevIO - Interface d'Echanges LACBUS.pdf` |
| `setup_DevIOIELacbusPC` | `DevIOIELacbusPC` | `DevIOIELacbusPC.exe` | — | — |
| `setup_DevIOIELoRaWan` | `DevIOIELoRaWan` | `DevIOIELoRaWan.exe` | `IoTDecoderDLL.dll` | — |
| `setup_DevIOIEMCX` | `DevIOIEMCX` | `DevIOIEMCX.exe` | — | — |
| `setup_DevIOIEModbus` | `DevIOIEModbus` | `DevIOIEModbus.exe` | `DevIOIEDLLModbusRTUMaster.dll`, `DevIOIEDLLModbusTCPIP.dll` | `Documentation DevIO - Interface d'Echanges Modbus.pdf` |
| `setup_DevIOIENapbus` | `DevIOIENapbus` | `DevIOIENapbus.exe` | `DevIOIEDLLModbusRTUMaster.dll` | `Documentation DevIO - Interface d'Echanges NapBus.pdf` |
| `setup_DevIOIEObjenious` | `DevIOIEObjenious` | `DevIOIEObjenious.exe` | `IoTDecoderDLL.dll`, `ObjeniousHttpServer.dll` | `Document interface d'échanges  DEVIO Objenious.pdf` |
| `setup_DevIOIEOneToo` | `DevIOIEOneToo` | `DevIOIEOneToo.exe` | — | `Document interface d'échanges DEVIO OneToo.pdf` |
| `setup_DevIOIEOPCUAClient` | `DevIOIEOPCUAClient` | `DevIOIEOPCUAClient.exe` | `BouncyCastle.Crypto.dll`, `Microsoft.Extensions.Logging.Abstractions.dll`, `Opc.Ua.Client.dll`, `Opc.Ua.ClientControls.dll`, `Opc.Ua.Configuration.dll`, `Opc.Ua.Core.dll`, `Opc.Ua.Security.Certificates.dll`, `System.Buffers.dll`, `System.Formats.Asn1.dll`, `System.Memory.dll`, `System.Numerics.Vectors.dll`, `System.Runtime.CompilerServices.Unsafe.dll` | `Documentation DevIO - Interface d'échanges OPC Client UA.pdf` |
| `setup_DevIOIEOpenProtocol` | `DevIOIEOpenProtocol` | `DevIOIEOpenProtocol.exe` | — | — |
| `setup_DevIOIEOrange` | `DevIOIEOrange` | `DevIOIEOrange.exe` | `IoTDecoderDLL.dll` | `Documentation DevIO - Données d’auto découverte des sondes.pdf`, `Documentation DevIO - Interface d'Echanges Orange.pdf`, `Format d'import générique.pdf` |
| `setup_DevIOIEOZWx72` | `DevIOIEOZWx72` | `DevIOIEOZWx72.exe` | — | `Documentation DevIO - Interface d'Echanges OZWx72.pdf` |
| `setup_DevIOIEParisHabitat` | `DevIOIEParisHabitat` | `DevIOIEParisHabitat.exe` | — | `Documentation DevIO - Interface d'Echanges ParisHabitat.pdf`, `Format d'import générique.pdf` |
| `setup_DevIOIEPcText` | `DevIOIEPcText` | `DevIOIEPcText.exe` | — | — |
| `setup_DevIOIEPerax` | `DevIOIEPerax` | `DevIOIEPerax.exe` | `DevIOIEDLLModbusRTUMaster.dll`, `DevIOIEDLLModbusTCPIP.dll` | `Documentation DevIO - Interface d'Echanges Perax - A.pdf` |
| `setup_DevIOIEQowisio` | `DevIOIEQowisio` | `DevIOIEQowisio.exe` | — | `Document interface d'échanges DEVIO Qowisio.pdf` |
| `setup_DevIOIES7` | `DevIOIES7` | `DevIOIES7.exe` | — | `Document DEVIO exchange interface S7.pdf`, `Documentation DevIO - Interface d'Echanges S7.pdf`, `Format d'import générique.pdf`, `Format d'import Kepware.pdf` |
| `setup_DevIOIESevbus` | `DevIOIESevbus` | `DevIOIESevbus.exe` | `DevIOIEDLLModbusRTUMaster.dll`, `DevIOIEDLLModbusTCPIP.dll` | — |
| `setup_DevIOIESigFoxV2` | `DevIOIESigFoxV2` | `DevIOIESigFoxV2.exe` | `IoTDecoderDLL.dll`, `TechnilogHttpServer.dll` | `Documentation DevIO - Données d’auto découverte des sondes.pdf`, `Documentation DevIO - Interface d'Echanges Sigfox V2.pdf` |
| `setup_DevIOIESincom` | `DevIOIESincom` | `DevIOIESincom.exe` | `DevIOIEDLLSincomMach10.dll`, `DevIOIEDLLSincomMach11.dll` | `Document DEVIO exchange interface Sincom.pdf`, `Documentation DevIO - Interface d'Echanges Sincom.pdf`, `Module Interface XML DNC.pdf` |
| `setup_DevIOIESMS` | `DevIOIESMS` | `DevIOIESMS.exe` | — | `Documentation DevIO - Interface d'Echanges Ijinus SMS.pdf`, `Documentation DevIO - Interface d'Echanges SMS.pdf` |
| `setup_DevIOIESMSXilog` | `DevIOIESMSXilog` | `DevIOIESMSXilog.exe` | — | `Documentation DevIO - Interface d'Echanges Xilog SMS.pdf` |
| `setup_DevIOIESQL` | `DevIOIESQL` | `DevIOIESQL.exe` | — | `Document DEVIO exchange interface SQL.pdf`, `Documentation DevIO - Interface d'Echanges SQL.pdf` |
| `setup_DevIOIETBOXCPP` | `DevIOIETBOX` | `DevIOIETbox.exe` | — | `Documentation DevIO - Interface d'Echanges T-Box -C.pdf` |
| `setup_DevIOIETorqBee` | `DevIOIETorqBee` | `DevIOIETorqBee.exe` | — | `Documentation DevIO - Interface d'Echanges TorqBee.pdf` |
| `setup_DevIOIETrendIQNet` | `DevIOIETrendIQNet` | `DevioICVirtual.exe`, `DevioIETrendIQNet.exe` | `LevelTCCTracer.dll`, `TccExePrivNet.dll`, `TccServer.dll`, `TccServices.dll`, `TcSupportBNET.dll`, `TcTuaCNET.dll`, `TpoLogA.dll`, `TpoTxtComms.dll` | — |
| `setup_DevIOIETRSII` | `DevIOIETRSII` | `DevIOIETRSII.exe` | — | `Documentation DevIO - Interface d'Echanges TRSII.pdf` |
| `setup_DEVIOIEUNI_TE` | `DEVIOIEUNI_TE` | `DEVIOIEUNI_TE.exe` | `DevIOIEDLLUtwXIP.dll` | `Documentation DevIO - Interface d'Echanges UNI-TELWAY.pdf` |
| `setup_DevIOIEVirtualTransmitter` | `DevIOIEVirtualTransmitter` | `DevIOIEVirtualTransmitter.exe` | — | `Document unité d'échanges  DEVIO Lerne FTP.pdf`, `Documentation DevIO - Interface d'Echanges HYDREKA Winfluid.pdf`, `Documentation DevIO - Interface d'Echanges Ijinus GPRS.pdf`, `Documentation DevIO - Interface d'Echanges Transmetteurs Virtuels.pdf`, `Documentation DevIO - Interface d'Echanges Xilog GPRS.pdf` |
| `setup_DevIOIEWebDav` | `DevIOIEWebDav` | `DevIOIEWebDav.exe` | — | `Interface Webdav-Thingworx_FR.pdf`, `Webdav-Thingworx interface_EN.pdf` |

## 4. Interfaces canal

| Programme d'installation | Module | Exécutables | Bibliothèques | Documentation PDF |
|---|---|---|---|---|
| `setup_DevIOICMqtt` | `DevIOICMqtt` | `DevIOICMqtt.exe` | — | — |
| `setup_DevIOICWebdav` | `DevIOICWebdav` | `DevIOICWebdav.exe` | — | — |

## 5. Interfaces applicatives

| Programme d'installation | Module | Exécutables | Bibliothèques | Documentation PDF |
|---|---|---|---|---|
| `setup_DevIO_IoTHubServer` | `DevIO - Interface IoTHubServer` | — | `Azure.Core.dll`, `DevIOIoTHubServer.dll`, `DevioLua.dll`, `DotNetty.Buffers.dll`, `DotNetty.Codecs.dll`, `DotNetty.Codecs.Mqtt.dll`, `DotNetty.Common.dll`, `DotNetty.Handlers.dll`, `DotNetty.Transport.dll`, `Microsoft.Azure.Amqp.dll`, `Microsoft.Azure.Devices.Client.dll`, `Microsoft.Azure.Devices.dll`, `Microsoft.Azure.Devices.Provisioning.Client.dll`, `Microsoft.Azure.Devices.Provisioning.Transport.Amqp.dll`, `Microsoft.Azure.Devices.Provisioning.Transport.Http.dll`, `Microsoft.Azure.Devices.Provisioning.Transport.Mqtt.dll`, `Microsoft.Azure.Devices.Shared.dll`, `Microsoft.Azure.KeyVault.Core.dll`, `Microsoft.Data.Edm.dll`, `Microsoft.Data.OData.dll`, `Microsoft.Data.Services.Client.dll`, `Microsoft.Extensions.DependencyInjection.Abstractions.dll`, `Microsoft.Extensions.DependencyInjection.dll`, `Microsoft.Extensions.Logging.Abstractions.dll`, `Microsoft.Extensions.Logging.dll`, `Microsoft.Extensions.Options.dll`, `Microsoft.Owin.dll`, `Microsoft.Rest.ClientRuntime.dll`, `Microsoft.Win32.Registry.dll`, `Microsoft.WindowsAzure.Storage.dll`, `Newtonsoft.Json.dll`, `Owin.dll`, `PCLCrypto.dll`, `PInvoke.BCrypt.dll`, `PInvoke.Kernel32.dll`, `PInvoke.NCrypt.dll`, `PInvoke.Windows.Core.dll`, `System.Net.Http.Formatting.dll`, `System.Runtime.CompilerServices.Unsafe.dll`, `System.Security.AccessControl.dll`, `System.Security.Principal.Windows.dll`, `System.Threading.Tasks.Extensions.dll`, `Validation.dll` | `Documentation DevIO - Module Interface IoTHubServer.pdf` |
| `setup_DevIO_MqttServer` | `DevIO - Interface MqttServer` | — | `DevioLua.dll`, `DevioMqttServer.dll` | `Module Interface MqttServer.pdf` |
| `setup_DevIO_OpcUAServer` | `DevIO - Serveur OPC UA` | `DevIOOpcUAServer.exe` | `BouncyCastle.Crypto.dll`, `DevIOOpcUACommonLibrary.dll`, `DevioOPCUAServer.dll`, `EntityFramework.dll`, `EntityFramework.SqlServer.dll`, `Microsoft.Extensions.Logging.Abstractions.dll`, `Opc.Ua.Client.ComplexTypes.dll`, `Opc.Ua.Client.dll`, `Opc.Ua.ClientControls.dll`, `Opc.Ua.Configuration.dll`, `Opc.Ua.Core.dll`, `Opc.Ua.Security.Certificates.dll`, `Opc.Ua.Server.dll`, `Opc.Ua.ServerControls.dll`, `System.Buffers.dll`, `System.Formats.Asn1.dll`, `System.Memory.dll`, `System.Numerics.Vectors.dll`, `System.Runtime.CompilerServices.Unsafe.dll` | — |
| `setup_DevIO_SiaServer` | `DevIO - Interface SiaServer` | — | `DevioLua.dll`, `DevioSiaServer.dll` | `Module Interface SiaServer.pdf` |
| `setup_DevIO_Thingworx` | `DevIO - Interface Thingworx` | — | `DevioThingworxServer.dll` | `Module Interface Thingworx.pdf` |

## 6. Modules d'archives

| Programme d'installation | Module | Exécutables | Bibliothèques | Documentation PDF |
|---|---|---|---|---|
| `setup_DevIOArchivesHDFS` | `DevIOArchivesHDFS` | — | `DevIOArchivesHDFS.dll` | `Archive Module HDFS.pdf`, `Module d'archive HDFS.pdf` |
| `setup_DevIOArchivesKafka` | `DevIOArchivesKafka` | — | `DevIOArchivesKafka.dll` | `Archive Module Kafka.pdf`, `Module d'archive Kafka.pdf` |
| `setup_DevIOArchivesWebIO` | `DevIOArchivesWebIO` | — | `DevioArchivesWebIO.dll` | — |

## 7. Autres modules

| Programme d'installation | Module | Exécutables | Bibliothèques | Documentation PDF |
|---|---|---|---|---|
| `setup_DevIO_SvcMqtt` | `DevIOSvcMqtt` | — | `DevioSvcMqtt.dll` | — |
| `setup_DevIOBACnetPortForward` | `DevIOBACnetPortForward` | `DevIOBACnetPortForward.exe` | `Devioapi.dll`, `DevioDDEServer.dll`, `DevioInterpreteur.dll`, `DevioKit.dll` | — |
| `setup_DevIORedundancy` | `DevIORedundancy` | `DevIORedundancy.exe` | — | — |
