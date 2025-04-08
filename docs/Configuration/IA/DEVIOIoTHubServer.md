# DevIOIoTHubServer

 TO DO

??? abstract "Propriétés pour l'authentification par clé symétrique"

    | Attribut            | Description                                                                             | 
    |---------------------|-----------------------------------------------------------------------------------------|
    | ``sharedAccessKeyName`` | Le nom de la clé d'accès partagée utilisée pour connecter l'appareil au service IoT Hub |
    | ``sharedAccessKey``     | La clé d'accès partagée                                                                 |


    ```xml

    <DevIOIoTHubServer server="DevioIoTHubServer" hostName="[iotHubName].azure-devices.net" protocol="amqp" deviceId="$EquipmentName"sharedAccessKeyName="[KeyName]" sharedAccessKey ="[key]" logFlush="true" autoReset="true" registerDevices="true" >

    ```

??? abstract "Propriétés pour l'authentification par certificat"

    | Attribut     | Description                                      | Valeur par défaut |
    |--------------|--------------------------------------------------|-------------------|
    | ``storeLocation``| L’emplacement du certificat. Valeur possible : ``CurrentUser``, ``LocalMachine`` | ``CurrentUser``       |

    ```xml

    <DevIOIoTHubServer server="DevioIoTHubServer" hostName="[iotHubName].azure-devices.net" protocol="amqp" deviceId="$EquipmentName"sharedAccessKeyName="[KeyName]" sharedAccessKey ="[key]" logFlush="true" autoReset="true" registerDevices="true" >

    ```


??? abstract "Propriétés génériques"

| Attribut              | Description                                                                 | Valeur par défaut           |
|-----------------------|-----------------------------------------------------------------------------|-----------------------------|
| ``protocol``              | Les valeurs possibles pour l’attribut protocol sont : ``Amqp``, ``Amqp_ws``, ``Amqp_tcp``, ``Mqtt``, ``Mqtt_ws``, ``Mqtt_tcp``, ``Http1`` | Http1                       |
| ``deviceId``              | Le nom de l’équipement. Si plusieurs équipements sont attachés au module la valeur du deviceId est $EquipmentName | $EquipmentName              |
| ``registerDevices``       | Permet l’activation ou non de l’enregistrement des équipements.             | ``false``                       |
| ``server``                | Le nom du module IoTHubServer.                                              | ``DevIOIoTHubServer``           |
| ``logFlush``              | Permet d’écrire dans le fichier de log les traces au fur et à mesure des échanges effectués. | ``false``                       |
| ``reconnectPeriod``       | Représente la période de reconnexion des devices.                           | ``60s``                         |
| ``autoReset``             | True : Réinitilise la reconnexion des devices chaque fois que l'intervalle reconnectPeriod s'écoule.
| ``maxValuesPerMessage``   | Limite la taille des messages générés en nombre de valeurs incluses. La taille en octet dépend du modèle utilisé | 2000                        |
| ``bTrueFalse``            | Transmettre les valeurs booléennes au format nuémrique (0 ou 1)                       | false                       |
| ``subscribeToReceive``    | True : Callback Permet d’activer l’abonnement aux messages cloud-à-appareil (N'est pas pris en charge via http). False : Polling recherche des nouveaux messages cloud-à-appareil en continu. | false                       |
| ``noRetry``               | Activer la stratégie de nouvelle tentative par défaut « Exponential Backoff with Jitter ». Il s’agit d’une stratégie standard qui comporte | true                        |
| ``retryTimeout``          | Le mécanisme de nouvelle tentative par défaut s'arrête après retryTimeout.  | 10s                         |
