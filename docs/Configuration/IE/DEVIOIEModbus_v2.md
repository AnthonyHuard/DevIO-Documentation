# Documentation DevIO – Interface d'Échanges Modbus

## Introduction
Le protocole Modbus est un standard de communication industriel largement utilisé pour l'automatisation et la supervision d'équipements. Il permet l'échange de données entre un maître (DevIO) et des esclaves (automates, capteurs, variateurs, etc.).

DevIO prend en charge Modbus TCP/IP pour faciliter l'intégration d'équipements industriels dans vos projets de supervision et d'automatisation.

---

## Compatibilité et prérequis
- **Protocole supporté** : Modbus TCP/IP
- **Équipements compatibles** : Automates, capteurs intelligents, modules I/O, variateurs, IHM, passerelles industrielles
- **Prérequis** : Interface Ethernet sur l'équipement et support Modbus TCP/IP
- **Environnement** : Windows (versions supportées par DevIO)

!!! note
    Pour vérifier la compatibilité d'un équipement, il suffit qu'il soit équipé d'une interface Ethernet et qu'il supporte le protocole Modbus TCP/IP.

---

## Fonctionnalités supportées
- **Lecture/écriture de bits** : Coils (sorties) et Discrete Inputs (entrées)
- **Lecture/écriture de registres** : Input Registers (lecture seule) et Holding Registers (lecture/écriture)
- **Gestion de blocs** : Lecture/écriture de groupes de données en une seule transaction
- **Types de données** : Booléens, entiers, flottants, caractères
- **Gestion des ordres** : Big-endian (Motorola) et Little-endian (Intel)
- **Connexions multiples** : Gestion de plusieurs équipements simultanément

---

## Configuration de l'interface Modbus

### Création de l'interface
1. Ouvrir votre projet dans DevIO Studio
2. Clic-droit sur **Interfaces d'échanges** > **Nouvelle Interface d'échange**
3. Renseigner les champs principaux :
   - **Mnémonique** : Nom logique de l'interface (ex : MODBUS1)
   - **Description** : (ex : Interface Modbus pour automates)
   - **Exécutable** : DEVIOIEModbus.exe
   - **Services empilés** : 3 (par défaut)
   - **Temps attente réponse** : 5000 ms
   - **Réessai** : 3
   - **Famille d'évènement** : 6

![Configuration de l'interface Modbus](../EI_Modbus.PNG)
*Écran de configuration de l'interface Modbus dans DevIO Studio*

#### Arguments principaux
| Argument | Description | Exemple |
|----------|-------------|---------|
| `-LOG` | Activer les traces pour l'interface équipement | -LOG |
| `-NOP` | Désactiver le polling des données | -NOP |
| `-DLL TCPIP` | DLL de codage/décodage Modbus | -DLL TCPIP |
| `-TFLOW` | Délai maximum entre caractères d'une trame | -TFLOW 1000 |
| `-ONE` | Adressage démarrant à 1 pour tous les équipements | -ONE |

---

## Configuration des équipements

### Ajout d'un équipement Modbus
1. Clic-droit sur l'interface Modbus créée > **Nouvel équipement**
2. Renseigner les champs principaux :
   - **Mnémonique** : Nom logique de l'équipement (ex : AUTOMATE1)
   - **Description** : (ex : Automate principal)
   - **Adresse** : Device ID Modbus de l'équipement
   - **Temps attente réponse** : 5000 ms
   - **Réessais** : 3
   - **Famille d'évènement** : 6

![Configuration d'un équipement Modbus](../Equipement_Modbus.PNG)
*Écran de configuration d'un équipement Modbus*

#### Paramètres de l'équipement
| Paramètre | Description | Exemple |
|-----------|-------------|---------|
| `-MOD n` | Adresse Modbus de l'équipement | -MOD 1 |
| `-AUTOCNX` | Connexion automatique de l'équipement | -AUTOCNX |
| `-ONE` | Adressage des données démarrant à 1 | -ONE |
| `-PWD` | Ajouter un mot de passe pour sécuriser | -PWD |

!!! warning
    **Équipements directement connectés** en réseau TCP/IP ont pour **adresse Modbus 255**. C'est l'**adresse IP** qui différencie les équipements. Les valeurs de 1 à 253 sont utilisées si la station Modbus est sur un bus série derrière une passerelle connectée en TCP/IP.

---

## Configuration des blocs de données

### Qu'est-ce qu'un bloc ?
Un bloc représente un ensemble de données Modbus échangées en une seule transaction avec l'équipement. Quand on lit ou écrit une variable d'un bloc, c'est tout le bloc qui est lu ou écrit.

### Types de blocs Modbus
| Type | Mnémonique | Description | Accès |
|------|------------|-------------|-------|
| Coils | C | Bits de sortie | Lecture/Écriture |
| Discrete Inputs | D | Bits d'entrée | Lecture seule |
| Input Registers | I | Registres d'entrée (16 bits) | Lecture seule |
| Holding Registers | H | Registres de maintien (16 bits) | Lecture/Écriture |

### Création d'un bloc
1. Clic-droit sur l'équipement > **Nouveau bloc**
2. Choisir le type de bloc approprié
3. Configurer les paramètres :
   - **Mnémonique** : Nom logique du bloc
   - **Description** : Description du bloc
   - **Propriétés** : Entrée, Sortie ou Entrée/Sortie
   - **Périodicité** : Temps entre chaque lecture
   - **Adresse** : Format `[Type][Adresse]/[Quantité]`

#### Exemples d'adressage de blocs
- `[C50/100]` : 100 bits de sortie à partir de l'adresse 50
- `[D10/10]` : 10 bits d'entrée à partir de l'adresse 10
- `[I100/70]` : 70 registres d'entrée à partir de l'adresse 100
- `[H0/16]` : 16 registres de maintien à partir de l'adresse 0

![Configuration d'un bloc Coils](../Modbus_bloc_C.PNG)
*Configuration d'un bloc Coils (bits de sortie)*

![Configuration d'un bloc Holding Registers](../Modbus_bloc_H.PNG)
*Configuration d'un bloc Holding Registers*

---

## Configuration des données dans un bloc

### Adressage interne au bloc
Chaque variable d'un bloc est positionnée grâce à une adresse interne. L'adressage interne commence toujours à 0, indépendamment de l'adresse Modbus du bloc.

#### Adressage des mots (registres)
- `[W2]` : Mot 2 du bloc
- `[W1/3]` : 4e bit du mot 1
- `[W4/0/8]` : 8 bits à partir du bit 0 du mot 4

#### Adressage des bits
- `[0]` : Octet 0 du bloc
- `[1/5]` : Bit 5 de l'octet 1
- `[2/3/4]` : 4 bits à partir du bit 3 de l'octet 2

### Types de données supportés
| Format | Nom complet | Taille | Plage de valeurs |
|--------|-------------|--------|------------------|
| `byte` | Octet | 1 octet | 0 à 255 |
| `char` | Caractère signé | 1 octet | -128 à 127 |
| `unsigned char` | Caractère non signé | 1 octet | 0 à 255 |
| `short` | Entier court signé | 2 octets | -32 768 à 32 767 |
| `unsigned short` | Entier court non signé | 2 octets | 0 à 65 535 |
| `int` | Entier standard signé | 4 octets | ±2,1 milliards |
| `unsigned int` | Entier standard non signé | 4 octets | 0 à 4,3 milliards |
| `float` | Flottant simple précision | 4 octets | ±3,4×10^38 |
| `double` | Flottant double précision | 8 octets | ±1,7×10^308 |

### Création d'une donnée
1. Double-clic sur le bloc concerné
2. Clic-droit > **Nouvelle donnée**
3. Choisir le type (Booléen ou Numérique)
4. Configurer les paramètres :
   - **Mnémonique** : Nom de la variable
   - **Description** : Description de la variable
   - **Adresse** : Adresse interne au bloc
   - **Format** : Type de données (pour les numériques)
   - **Paramètres** : Options spécifiques

![Configuration d'une donnée booléenne](../Modbus_Booléen.PNG)
*Configuration d'une donnée booléenne*

![Configuration d'une donnée numérique](../Modbus_Register.PNG)
*Configuration d'une donnée numérique*

---

## Accès unitaire aux données

### Déclaration d'entrée/sortie unitaire
Les données peuvent être lues ou écrites individuellement, sans passer par un bloc. Seules les variables de type BOOL ou USHORT peuvent être déclarées unitairement.

### Format d'adressage unitaire
- `C1000` : Bit de sortie (Coil) à l'adresse 1000
- `D200` : Bit d'entrée (Discrete Input) à l'adresse 200
- `I100` : Registre d'entrée (Input Register) à l'adresse 100
- `H0` : Registre de maintien (Holding Register) à l'adresse 0

---

## Utilisation et supervision

### Lecture/écriture de données
- Utiliser les fonctions de lecture/écriture de DevIO pour accéder aux variables Modbus
- Les blocs sont lus automatiquement selon la périodicité configurée
- Les accès unitaires sont déclenchés à la demande

### Surveillance et diagnostic
- Utiliser la console de logs pour diagnostiquer les problèmes de communication
- Vérifier la connectivité réseau et les paramètres d'adressage
- Surveiller les timeouts et les erreurs de communication

### Astuces et bonnes pratiques
- **Nommage** : Utiliser des noms explicites pour les interfaces, équipements et variables
- **Adressage** : Documenter les correspondances entre adresses Modbus et variables DevIO
- **Performance** : Optimiser la taille des blocs selon les besoins (pas trop grand, pas trop petit)
- **Sécurité** : Utiliser des mots de passe pour sécuriser les connexions si nécessaire
- **Test** : Tester la communication avant la mise en production

---

## FAQ et dépannage

**Q : Mon équipement Modbus ne répond pas ?**
- Vérifier le câblage réseau et la configuration IP
- S'assurer que l'adresse Modbus est correcte (255 pour équipements directs)
- Vérifier que l'équipement supporte Modbus TCP/IP

**Q : Impossible de lire/écrire certaines adresses ?**
- Vérifier que l'adresse est dans la plage supportée par l'équipement
- S'assurer que le type d'accès est correct (lecture seule vs lecture/écriture)
- Vérifier les droits d'accès de l'équipement

**Q : Problèmes de timeout ou de communication lente ?**
- Augmenter le temps d'attente réponse
- Réduire la taille des blocs
- Vérifier la charge réseau

**Q : Données incorrectes ou inversées ?**
- Vérifier l'ordre des octets (Little-endian vs Big-endian)
- Utiliser l'option MOTO si nécessaire
- Vérifier le format des données configuré

**Q : Comment calculer l'adresse interne d'un bit dans un bloc ?**
- Soustraire l'adresse de début du bloc : `Bit_voulu - Adresse_début_bloc`
- Diviser par 8 pour obtenir l'octet : `Résultat / 8 = Numéro_octet`
- Le reste donne la position du bit dans l'octet : `Résultat % 8 = Position_bit`

---

## Annexes

### Tableau récapitulatif des types Modbus
| Type Modbus | Mnémonique | Accès | Description |
|-------------|------------|-------|-------------|
| Coils | C | R/W | Bits de sortie |
| Discrete Inputs | D | R | Bits d'entrée |
| Input Registers | I | R | Registres d'entrée (16 bits) |
| Holding Registers | H | R/W | Registres de maintien (16 bits) |

### Exemples d'adressage
| Adresse Modbus | Type | Description |
|----------------|------|-------------|
| `C50/100` | Bloc | 100 bits de sortie à partir de l'adresse 50 |
| `H0/16` | Bloc | 16 registres de maintien à partir de l'adresse 0 |
| `C1000` | Unitaire | Bit de sortie à l'adresse 1000 |
| `H100` | Unitaire | Registre de maintien à l'adresse 100 |

### Références utiles
- [Modbus Organization](https://modbus.org/)
- [Spécification Modbus TCP/IP](https://modbus.org/specs.php)

---

*Pour toute question ou demande d'assistance, contacter le support DevIO.* 