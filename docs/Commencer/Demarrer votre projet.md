# Démarrage de DevIO

## Mode service
Ce mode permet d’exécuter DevIO en tâche de fond, comme un service Windows.  
Il est recommandé en environnement de production ⚙️.

### Démarrer le service DevIO
1. Faites clic‑droit sur l’icône **Dev I/O Tray** dans la zone de notification.
2. Sélectionnez **Démarrer le service Dev I/O**.

!!! warning
    Ce mode n’est **pas fonctionnel** si votre licence n’est pas activée.  
    L’activation doit être effectuée au préalable.

---

## Mode console
Le mode console lance DevIO directement sur le bureau.  
Il est particulièrement utile pour le **débogage**, les **tests unitaires** ou l’analyse de communication 🧪.

### Lancer DevIO en mode console
1. Faites clic‑droit sur l’icône **Dev I/O Tray**.
2. Sélectionnez **Lancer Dev I/O sur le bureau**.

!!! note
    Le mode console est idéal pour les tests et la mise au point.  
    En environnement de production, il est recommandé de revenir au **mode service**.  
    Si la licence n’est pas activée, le fonctionnement est **limité dans le temps** et un redémarrage régulier sera nécessaire.