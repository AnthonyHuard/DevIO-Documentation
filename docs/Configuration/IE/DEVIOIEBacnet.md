

# Documentation DevIO – Interface d’Échanges BACnet

## Introduction
Le protocole BACnet (Building Automation and Control networks) est un standard international (ISO 16484-5) dédié à l’automatisation des bâtiments. Il permet l’interopérabilité entre équipements de différents fabricants pour la gestion technique (CVC, éclairage, sécurité, etc.).

DevIO prend en charge l’interface BACnet pour faciliter l’intégration, la supervision et le pilotage des équipements compatibles.

---

## Compatibilité et prérequis
- **Versions BACnet supportées** : BACnet/IP (ISO 16484-5)
- **Environnements compatibles** : Windows (versions supportées par DevIO)
- **Limites** : Certaines fonctions avancées (alarme, trending, scheduling) peuvent ne pas être supportées selon la version du module.
- **Licence** : Module BACnet optionnel, nécessite une activation spécifique.

---

## Fonctionnalités supportées
- Découverte automatique des équipements BACnet sur le réseau
- Lecture/écriture des objets standards (Analog Input/Output, Binary Input/Output, etc.)
- Supervision en temps réel des points BACnet
- Gestion des priorités d’écriture
- Prise en charge des services :
  - Who-Is / I-Am (découverte)
  - ReadProperty / WriteProperty
  - COV (Change of Value)

---

## Configuration de l’interface BACnet

### Création de l’interface
1. Ouvrir votre projet dans DevIO Studio
2. Clic-droit sur **Interfaces d’échanges** > **Nouvelle Interface d’échange**
3. Renseigner les champs principaux :
   - **Mnémonique** : Nom logique de l’interface (ex : BACNET1)
   - **Description** : (ex : Interface BACnet pour GTB)
   - **Exécutable** : DEVIOIEBACnet.exe
   - **Services empilés** : 3 (par défaut)
   - **Temps attente réponse** : 5000 ms (modifiable)
   - **Réessai** : 3 (par défaut)
   - **Famille d’évènement** : 6
   - **Arguments** : Voir tableau ci-dessous

#### Arguments principaux
| Argument      | Description                                 | Exemple         |
|--------------|---------------------------------------------|-----------------|
| IP           | Adresse IP locale de l’interface            | 192.168.1.10    |
| PORT         | Port UDP BACnet (par défaut 47808)          | 47808           |
| DEVICE_ID    | Identifiant unique du device BACnet         | 12345           |
| NETWORK      | Numéro de réseau BACnet (optionnel)         | 1               |
| BROADCAST    | Adresse de broadcast BACnet (optionnel)     | 192.168.1.255   |

---

## Déclaration et configuration des équipements

### Ajout d’un équipement BACnet
1. Clic-droit sur l’interface BACnet créée > **Nouvel équipement**
2. Renseigner les champs principaux :
   - **Mnémonique** : Nom logique de l’équipement (ex : CTA1_BAC)
   - **Description** : (ex : Centrale de traitement d’air)
   - **Adresse** : Device ID BACnet de l’équipement (ex : 20001)
   - **Temps attente réponse** : 5000 ms
   - **Réessais** : 3
   - **Famille d’évènement** : 6
   - **Paramètres** : Voir documentation spécifique de l’équipement

![Exemple d’ajout d’un équipement BACnet](../DEVIOIELacbus_eqpt_new.png)
*Exemple d’écran de déclaration d’un équipement BACnet dans DevIO Studio*

---

## Utilisation et supervision

### Lecture/écriture de points BACnet
- Les points BACnet (objets) sont accessibles via leur type et instance (ex : AI:1 pour Analog Input 1).
- Utiliser les fonctions de lecture/écriture de DevIO pour piloter ou superviser les valeurs.

### Surveillance et diagnostic
- Utiliser la console de logs pour diagnostiquer les problèmes de communication (timeout, device non trouvé, etc.).
- Vérifier la configuration réseau (IP, port, device ID).

### Astuces et bonnes pratiques
- Privilégier des noms explicites pour les interfaces et équipements.
- Documenter les correspondances entre objets BACnet et variables DevIO.
- Tester la découverte automatique pour valider la connectivité.

---

## FAQ et dépannage

**Q : Je ne vois pas mon équipement BACnet dans la liste ?**
- Vérifier le câblage réseau et la configuration IP
- S’assurer que l’équipement répond aux requêtes Who-Is

**Q : Impossible de lire/écrire certains objets ?**
- Vérifier les droits d’accès et la configuration des priorités d’écriture
- Consulter la documentation de l’équipement

**Q : Problèmes de timeout ou de communication ?**
- Adapter les paramètres de timeout et de réessai
- Vérifier l’absence de conflit de ports sur le réseau

---

## Annexes

### Tableaux récapitulatifs des objets BACnet supportés
| Type d’objet      | Description                  |
|------------------|-----------------------------|
| Analog Input     | Entrée analogique            |
| Analog Output    | Sortie analogique            |
| Binary Input     | Entrée binaire               |
| Binary Output    | Sortie binaire               |
| Multi-State Input| Entrée multi-état            |
| Multi-State Output| Sortie multi-état           |

### Références utiles
- [BACnet International](https://www.bacnet.org/)
- [Norme ISO 16484-5](https://www.iso.org/standard/60691.html)

---

*Pour toute question ou demande d’assistance, contacter le support DevIO.*



