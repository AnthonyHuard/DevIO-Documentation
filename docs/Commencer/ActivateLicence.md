# Activation de licence

## Lancer l’outil d’activation
Deux manières d’ouvrir l’application d’activation de licence :

1. **Depuis le setup DevIO** : lancer le programme d’installation DevIO → l’assistant ouvre l’outil d’activation automatiquement 🔐.
2. **Depuis Windows** : ouvrir le menu Démarrer et rechercher **Activation de licence** (ou le raccourci fourni avec DevIO) 🔎.

> Astuce : exécuter en **administrateur** pour éviter tout blocage d’écriture.

---

## Interface de l’outil
L’écran d’activation se présente de la façon suivante (aperçu textuel) :

```
Installation d'une clef / New Key's installation
──────────────────────────────────────────────────────────────────────────────
Sélectionner le produit / Choose the product :  [ DEVIO ▾ ]

Licence installée / Installed license :   ????????-???????
Clef installée / Installed Key         :   -----
Etat / Status                          :   Demo  |  OK

Saisir la nouvelle clef logicielle / Enter the new key :
[ _________________________________________________ ]

                         [ Valider / Apply ]  [ Quitter / Close ]
──────────────────────────────────────────────────────────────────────────────
```

---

## Activer la licence DevIO

### Etape 1 : Sélectionner le produit
- Dans **Sélectionner le produit**, choisir **DEVIO** dans la liste déroulante.

### Etape 2 : Relever la licence installée
- Noter la **Licence installée** (ex. `690B1631-36AECF5`).  
  C’est l’**identifiant machine** nécessaire pour générer la clé.

### Etape 3 : Demander la clé à Technilog
- Envoyer un e‑mail à **support@technilog.com** ✉️
- Objet recommandé : `Demande de clé DEVIO`
- Informations à fournir :
  - **Produit** : DEVIO
  - **Licence installée** (copier/coller la valeur affichée)
  - **Société / Site**
  - **Contact** (nom, téléphone)
  - **Contexte** (nouvelle installation / migration / remplacement)

> Bonnes pratiques : joindre une **capture d’écran** de l’outil pour éviter toute erreur de saisie.

### Etape 4 : Saisir la clé reçue
- Après réception de la **clé logicielle** générée par Technilog :
  1. Coller la clé dans **Saisir la nouvelle clef logicielle**.
  2. Cliquer **Valider / Apply** ✅.

### Etape 5 : Vérifier le statut
- Le champ **État / Status** doit passer de **Demo** à **OK**.
- La **Clef installée** est mise à jour.

---

## Vérifications et conseils

- **Droits** : lancer l’outil en **Administrateur** si la validation échoue.
- **Saisie** : vérifier qu’il n’y a **ni espace ni caractère manquant** dans la clé.
- **Produit** : confirmer que le produit **DEVIO** est bien sélectionné avant de valider.
- **Réversibilité** : conserver l’e‑mail de clé et une **capture** des champs une fois l’état à **OK**.
- **Hors‑ligne** : si le poste n’a pas d’accès Internet, la procédure reste identique (échange par e‑mail).
- **Changement matériel** : un changement majeur (CM, disque, VM) peut **invalider** la licence — prévoir une **nouvelle demande**.

!!! warning
    Ne pas partager publiquement les informations de licence.  
    En cas d’échec répété, contacter **support@technilog.com**.