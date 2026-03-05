# Interface Canal (IC)

## TL;DR

- Un *interface canal* (IC) est un module de communication géré par le serveur DevIO.
- Il expose un **canal** que les Interfaces d'Échange (IE) utilisent pour échanger des données avec des équipements externes.
- Chaque IC se configure avec des paramètres classiques (`-SERVER`, `-NAME`, `-HANDLE`, etc.) et peut supporter différents protocoles.
- Choisissez l'IC adaptée (Socket, MQTT, ...) en fonction de vos besoins.

---

## Qu'est-ce qu'une interface canal ?

Une *interface canal* agit comme un **pont** entre le serveur DevIO et le monde extérieur.  
Elle prend en charge le transport des données (TCP, UDP, TLS, MQTT, etc.) et s'occupe de la gestion des connexions, de la sécurité et de la supervision.  
Les interfaces d'échange (IE) se connectent à une IC via une notation de chemin `@<nom_canal>`.  
Le serveur DevIO peut charger plusieurs IC simultanément, chacune avec son propre *Handle*.

Elles sont déclarées au niveau de la commande de démarrage ou via DevIO Studio comme des « Canaux ».

---

## Répertoire des interfaces disponibles

Cliquez pour accéder à la documentation détaillée :

- 📡 [DevIOICSocket](DEVIOICSocket.md) — Communication réseau via sockets (TCP/UDP/TLS).
- ☁️ [DevIOICMqtt](DEVIOICMqtt.md) — Pont MQTT pour publication/abonnement vers un broker.

De nouvelles IC peuvent être ajoutées au fil des versions ; vérifiez le fichier de configuration ou la documentation de la release pour en connaître la liste complète.

---

## Utilisation de base

1. Créez un canal dans DevIO Studio.
2. Référencez le canal depuis une interface d'échange :
   ```
   <IE type="..." channel="@MonCanal" ... />
   ```
3. Démarrez DevIO et vérifiez les logs/états de connexion.

Les paramètres spécifiques dépendent de l'IC choisie (voir pages liées).

---

## Conseils rapides

- Chaque IC possède sa propre liste de paramètres (voir pages détaillées).
- Les IC loguent leurs connexions ; utilisez `-LOG` et `-Q` pour débogage.
- Pour les liaisons SSL/TLS, installez les certificats et utilisez les options `-CERT`, `-PEM`, etc.
