# Donnée IOT - MClimate

## MClimate

### MCLIMATE-TVALVE

| Mnémotechnique DEVIO | Adresse DEVIO         | Format   | Description                        |
|----------------------|-----------------------|----------|------------------------------------|
| XXXX_VALVE_STATE     | XXXX_VALVE_STATE      | BOOL     | État de la vanne (ouverte/fermée)  |
| XXXX_TEMPERATURE     | XXXX_TEMPERATURE      | DOUBLE   | Température mesurée (°C)           |
| XXXX_ALARM           | XXXX_ALARM            | BOOL     | Alarme (présence d'alarme)         |
| XXXX_BATTERIE_FAIBLE | XXXX_BATTERY          | BOOL     | Batterie faible                    |
| XXXX_SNR             | XXXX_SNR              | DOUBLE   | Signal to Noise Ratio              |
| XXXX_RSSI            | XXXX_RSSI             | DOUBLE   | Puissance du signal reçu           |
| XXXX_SIGNAL_LEVEL    | XXXX_SIGNAL_LEVEL     | BYTE     | Niveau du signal                   |
| XXXX_CNT_TRAME       | XXXX_FRAME_COUNT      | USHORT   | Compteur de trames                 |

### MCLIMATE-FLOOD

| Mnémotechnique DEVIO | Adresse DEVIO         | Format   | Description                        |
|----------------------|-----------------------|----------|------------------------------------|
| XXXX_FLOOD_ALARM     | XXXX_FLOOD_ALARM      | BOOL     | Détection d'inondation             |
| XXXX_TEMPERATURE     | XXXX_TEMPERATURE      | DOUBLE   | Température mesurée (°C)           |
| XXXX_BATTERIE_FAIBLE | XXXX_BATTERY          | BOOL     | Batterie faible                    |
| XXXX_SNR             | XXXX_SNR              | DOUBLE   | Signal to Noise Ratio              |
| XXXX_RSSI            | XXXX_RSSI             | DOUBLE   | Puissance du signal reçu           |
| XXXX_SIGNAL_LEVEL    | XXXX_SIGNAL_LEVEL     | BYTE     | Niveau du signal                   |
| XXXX_CNT_TRAME       | XXXX_FRAME_COUNT      | USHORT   | Compteur de trames                 |
