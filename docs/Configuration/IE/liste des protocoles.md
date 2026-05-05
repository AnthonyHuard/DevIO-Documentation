# Liste des protocoles

Cette page présente les protocoles et interfaces d'échanges DevIO disponibles dans la documentation, avec un lien vers la fiche détaillée et les équipements typiques associés.

| Protocole / interface | Fiche | Équipements typiques |
|-----------------------|-------|----------------------|
| LACBUS / SOFBUS | [DEVIOIELacbus](DEVIOIELacbus.md) | Sofrel S500, S4 W/TH, S10, S50, LS |
| LACBUS PC | [DevIOIELacbusPC](DevIOIELacbusPC.md) | SOFREL FR4000, FR1000, passerelles/supervision compatibles |
| Modbus TCP/IP | [DEVIOIEModbus](DEVIOIEModbus.md) | Automates (Schneider Modicon M221/M241/M340/M580, Siemens S7-1200/1500, WAGO PFC100/200, Beckhoff CX), E/S déportées, variateurs (Danfoss), compteurs d’énergie (Schneider PM/iEM), passerelles (HMS Anybus) |
| TRSII | [DEVIOTRSII](DEVIOTRSII.md) | WIT CLIP/EASY/REDY/FORCE |
| BACnet/IP / BACnet/SC | [DEVIOIEBacnet](DEVIOIEBacnet.md) | GTB/GTC (Schneider SmartX AS-P/AS-B, Siemens Desigo PXC, Trend IQ4/IQ5, Distech Eclypse, Johnson Controls Metasys, Honeywell), contrôleurs HVAC |
| DNP3 | [DEVIOIEDNP3](DEVIOIEDNP3.md) | IED et postes HTA/HTB (SEL), RTU (Schneider SCADAPack), équipements de téléconduite, SCADA élec |
| JSON MQTT v2 | [DEVIOIEJSONMQTTv2](DEVIOIEJSONMQTTv2.md) | Brokers (Mosquitto, EMQX, HiveMQ), passerelles IIoT (Ignition/MQTT, Kepware), équipements publish/subscribe |
| HTTP / REST | [DEVIOIEHttpRest](DEVIOIEHttpRest.md) | API d’équipements (GTB/IoT), API d’énergie/compteurs, services web industriels |
| OPC UA client | [DevIOIEOPCUAClient](DevIOIEOPCUAClient.md) | Serveurs OPC UA (Siemens, Kepware, Unified Automation), automates, SCADA/MES |
| OPC client | [DevIOIEOPCClient](DevIOIEOPCClient.md) | Serveurs OPC DA (Kepware, Matrikon), systèmes SCADA legacy |
| Open Protocol | [DevIOIEOpenProtocol](DevIOIEOpenProtocol.md) | Terminaux de pesage, machines outils compatibles |
| LoRaWAN | [DevIOIELoRaWan](DevIOIELoRaWan.md) | Capteurs (Adeunis, Netvox, Milesight), passerelles (Kerlink), réseaux opérés/privés |
| Sigfox | [DEVIOIESigfox](DEVIOIESigfox.md) | Capteurs/trackers Sigfox (Adeunis, Sens’it), objets connectés bas débit |
| Perax | [DevIOIEPerax](DevIOIEPerax.md) | Équipements Perax |
| SeVBus | [DevIOIESevbus](DevIOIESevbus.md) | Bus série SeVBus |
| OZWx72 | [DevIOIEOZWx72](DevIOIEOZWx72.md) | Concentrateurs OZWx72 |
| DynaSAM | [DevIOIEDynaSAM](DevIOIEDynaSAM.md) | Systèmes de surveillance DynaSAM |
| EventHub | [DevIOIEEventHub](DevIOIEEventHub.md) | Azure Event Hubs, ingestion IoT/IIoT, pipelines temps réel |
| ThingWorx | [DEVIOIEDLLThingworx](DevIOIEDLLThingworx.md) | Plateforme PTC ThingWorx, applications IIoT, dashboards/analytics |
| TorqBee | [DevIOIETorqBee](DevIOIETorqBee.md) | Contrôleurs TorqBee |
| SQL | [DevIOIESQL](DevIOIESQL.md) | Bases SQL (SQL Server, PostgreSQL, MySQL/MariaDB), historiques, passerelles ETL/BI |

> Cette page est un index rapide : reportez-vous à chaque fiche pour la configuration détaillée et les paramètres d’interface.
