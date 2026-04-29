# Création de votre projet 

## Dev I/O Studio

Exécutez **Dev I/O Studio** en **mode Administrateur** afin de garantir l’accès complet aux composants et répertoires nécessaires.

---

## Nouveau projet

1. Dans l’onglet **Général**, cliquez sur **Nouveau projet**.
2. Sélectionnez un emplacement et définissez le **nom du projet**.

!!! note
    Il est d'usage de créer votre projet dans :  
    `<repertoire d'installation>/Data/Bases` 

---

## Paramétrage du serveur

1. Effectuez un clic droit sur **Serveur**, puis sélectionnez **Propriétés...**.
2. Dans **Arguments additionnels**, renseignez :
   ```
   -LOG -NO_POLLING -CNXINEQ -CNXOUTEQ -OPCSH -UASM -WD 0 5 -NO_TZ
   ```  
   ou se référer aux autres arguments disponible dans **Référence → Argument serveur**.
3. Cliquez sur **Remplacer** pour définir la base comme **courante**.
4. Cliquez sur **Appliquer**. 