# Interface d'Échange (IE)

## TL;DR

- Une *Interface d'Échange* est un module qui permet au serveur DevIO de communiquer avec un **équipement spécifique ou un protocole de terrain**.
- Les IE se connectent à un *canal* (IC) via `@nom_canal` pour échanger les données.
- Chaque IE possède ses propres paramètres et comportements (lecture, écriture, historique, alarmes, …).
- Sélectionnez l'IE correspondant à votre matériel ou protocole (Modbus, OPC UA, MQTT, BACnet, …) et configurez-la.

---

## Qu'est-ce qu'une interface d'échange ?

L'IE est la « brique » logicielle qui sait parler un protocole de communication particulier.  
Elle convertit les requêtes internes de DevIO en requêtes vers un équipement (ou vice‑versa) et gère la logique de lecture/écriture, de parsing, de mise à jour d'états et d'alarmes.  
Les IE sont lancées par le serveur DevIO lors du démarrage et se déclarent en ligne de commande ou via DevIO Studio.

Elles sont définies typiquement avec des paramètres comme `-CONNECTION`, `-TIMEOUT`, `-SPEED`, etc., spécifiques au protocole.

---

## Répertoire des interfaces disponibles

Choisissez celle qui correspond à votre réseau/protocole : cliquez pour consulter la documentation détaillée.

- 🚪 [DEVIOIEBacnet](DEVIOIEBacnet.md)
- 🔌 [DEVIOIEDNP3](DEVIOIEDNP3.md)
- ☁️ [DEVIOIEEventHub](DevIOIEEventHub.md)
- 🔄 [DEVIOIEDynaSAM](DevIOIEDynaSAM.md)
- 💾 [DevIOIEDLLThingworx](DevIOIEDLLThingworx.md)
- 🌍 [DEVIOIEHttpRest](DEVIOIEHttpRest.md)
- 📨 [DEVIOIEJSONMQTTv2](DEVIOIEJSONMQTTv2.md)
- 🔌 [DEVIOIEModbus](DEVIOIEModbus.md)
- 🔋 [DevIOIEOZWx72](DevIOIEOZWx72.md)
- 🔗 [DevIOIEOpenProtocol](DevIOIEOpenProtocol.md)
- 🕸️ [DevIOIEOPCUAClient](DevIOIEOPCUAClient.md)
- 🧠 [DevIOIEOPCClient](DevIOIEOPCClient.md)
- 🌐 [DevIOIEOneToo](DevIOIEOneToo.md)
- 🚦 [DEVIOIELacbus](DEVIOIELacbus.md)
- 🔊 [DevIOIELacbusPC](DevIOIELacbusPC.md)
- 🌾 [DevIOIELoRaWan](DevIOIELoRaWan.md)
- ✔️ [DevIOIEPerax](DevIOIEPerax.md)
- 💾 [DevIOIESQL](DevIOIESQL.md)
- ⚙️ [DevIOIESevbus](DevIOIESevbus.md)
- 📡 [DEVIOIESigfox](DEVIOIESigfox.md)
- 🐝 [DevIOIETorqBee](DevIOIETorqBee.md)
- 🛡️ [DEVIOTRSII](DEVIOTRSII.md)

_Note : cette liste reflète les fichiers présents dans le dossier `docs/Configuration/IE`. D'autres IE peuvent être ajoutées avec de nouvelles versions._

---

## Utilisation de base

1. Créez une IE SUR DevIO Studio
2. Dans l'une de vos interfaces canal, référencez l'IE :
   ```xml
   <IE type="Modbus" channel="@MonCanal" />
   ```
3. Redémarrez DevIO et observez les logs de l'IE pour confirmer la communication.

Chaque IE possède sa propre page de documentation listant les paramètres détaillés et les exemples d'utilisation.

---

## Conseils rapides

- Les erreurs de protocole sont généralement loggées par l'IE ; activez `-LOG` ou `-TRACE` pour du debug.
- Associez toujours une IC appropriée (Socket, MQTT, etc.) pour transporter les données.
- Consultez la documentation du protocole pour connaître les notions spécifiques (coils Modbus, Topics MQTT, Points OPC …).
