---
module: Programmes horaires
version: '17.5'
revisions:
  - date: 2026-12
    auteur: TECHNILOG
    modification: Création ; mécanisme commun, format XML et particularités des interfaces d'échanges Lacbus, TRSII, Trend IQ et BACnet vérifiés sur DevI/O 17.5
    version: '17.5'
---

# Programmes horaires

## Introduction

Un programme horaire (ou planning) décrit, pour chaque jour de la semaine, les plages pendant lesquelles un équipement applique un état ou une consigne, ainsi que les périodes d'exception (congés, jours fériés). DevI/O sait **lire** les programmes horaires d'un équipement dans un fichier XML, et **écrire** dans l'équipement les programmes horaires d'un fichier XML.

Cette page décrit le mécanisme commun, le format XML et les particularités des quatre interfaces d'échanges qui le mettent en œuvre :

| Interface d'échanges | Exécutable | Équipements |
|---|---|---|
| [Lacbus](../Configuration/IE/DEVIOIELacbus.md) | `DevIOIELacbus.exe` | Postes LACBUS / SOFBUS (S50, S500…) |
| [TRSII](../Configuration/IE/DEVIOTRSII.md) | `DevIOIETRSII.exe` | Familles DOMINNO, CLIP et EASY |
| [Trend IQ](../Configuration/IE/DevIOIETrendIQNet.md) | `DevIOIETrendIQNet.exe` | Contrôleurs Trend IQ3 et IQ2 (IQ1, IQL) |
| [BACnet](../Configuration/IE/DEVIOIEBacnet.md) | `DevIOIEBACnet.exe` | Objets BACnet Schedule et Calendar |

Le principe est le même pour les quatre interfaces, mais **le contenu du fichier XML ne l'est pas** : chaque interface remplit et interprète différemment les éléments du format commun, et deux d'entre elles ont en plus un format propre. Un fichier lu sur un type d'équipement ne peut donc pas être écrit sur un autre type.

### Prérequis

-   L'équipement possède une donnée de type **Fichier** d'adresse `PLANNING` (voir [Configuration](#1-donnee-fichier-planning)). L'autodécouverte la crée pour les quatre interfaces (avec des conditions pour TRSII).
-   Pour passer par des fichiers de demande : le module de configuration XML est installé avec DevI/O et le serveur est démarré (voir [Configuration XML](../Exploitation/Autoconfiguration.md)).
-   Pour une lecture, **le fichier XML désigné doit déjà exister**, avec au moins la racine `DevIOFileOrder` et un élément `File` : l'interface relit cet en-tête avant d'écrire le résultat dans le même fichier.

### Principe de fonctionnement

```mermaid
flowchart LR
    A["Demande<br/>(fichier XML, client, lecture périodique)"] --> S["Serveur DevI/O"]
    S -->|"donnée PLANNING<br/>sens + chemin du fichier"| IE["Interface d'échanges"]
    IE <-->|"protocole de l'équipement"| EQ["Équipement"]
    IE <-->|"lecture : écrit<br/>écriture : lit"| F[("Fichier XML<br/>DevIOFileOrder")]
```

1.  Une demande désigne la donnée fichier `PLANNING` d'un équipement, un **sens** et le **chemin d'un fichier XML**.
2.  Le serveur transmet la demande à l'interface d'échanges de l'équipement.
3.  **Lecture** : l'interface relit l'en-tête du fichier, interroge l'équipement, convertit ses programmes horaires et réécrit le fichier complet.
4.  **Écriture** : l'interface lit le fichier complet, le convertit au format de l'équipement et l'envoie.
5.  Le résultat est l'état de la donnée fichier ; pour une demande par fichier XML, il est aussi reporté dans l'attribut `Status`.

Le sens est codé par la valeur **IOControl** :

| IOControl | Sens |
|---|---|
| `3` | Lecture : de l'équipement vers le fichier XML. |
| `2` | Écriture : du fichier XML vers l'équipement. |
| Autre | Refusé par le module de configuration XML (code 7) et par les interfaces Lacbus, TRSII et BACnet. Trend IQ la traite comme une lecture. |

### Ce qui diffère d'une interface à l'autre

| | Lacbus | TRSII | Trend IQ | BACnet |
|---|---|---|---|---|
| Adresse `PLANNING` contrôlée | Oui, casse indifférente | Oui, casse indifférente | Non | Oui, en majuscules |
| Format propre | Oui, si `Version` ≥ 2 | Non | Oui, IQ3 et `Version` ≥ 3 (≥ 2 avec `-PH2ENGIE`) | Non |
| Un `Planning` correspond à | une plage hebdomadaire du poste | une ressource (DOMINNO), une boucle (CLIP), une ressource (EASY) | une zone horaire `Zn` | un objet Schedule |
| Plages par jour | 4 | 3 (DOMINNO), 1 (CLIP), quarts d'heure (EASY) | 10 (IQ3), 3 (IQ2) | autant que de changements de valeur |
| Valeurs des plages | Aucune (horaires seuls) | Selon la famille | Marche/arrêt | Valeur typée BACnet |
| Exceptions | Périodes universelles et dérogations | PGMA (DOMINNO), listes d'exceptions (CLIP) | Calendrier `Cx` (IQ3), semaine courante (IQ2) | Exception_Schedule et Calendar |
| `EveryDay` dans `Days` | Refusé à l'écriture | Selon la famille | Non traité à part (format standard) | Refusé à l'écriture |
| Échec d'échange à l'écriture | État d'erreur | **État OK** | État d'erreur | État d'erreur |

Le détail figure dans les [Détails techniques](#details-techniques).

## Configuration

### 1. Donnée fichier PLANNING

Les programmes horaires passent par une donnée de type **Fichier** de l'équipement :

| Champ DevI/O Studio | Valeur |
|---|---|
| Mnémonique | `Planning` (nom créé par l'autodécouverte). C'est ce nom qu'une demande par fichier XML indique dans `File/@Name`. |
| Adresse | `PLANNING`. Lacbus et TRSII acceptent toute casse, BACnet exige les majuscules, Trend ne contrôle pas l'adresse. Une autre adresse est refusée (état « mauvaise configuration »). |
| Type E/S | **Entrée/Sortie** : la lecture exige Entrée ou Entrée/Sortie, l'écriture Sortie ou Entrée/Sortie. |
| Rep. Stock. Source | Chemin du fichier XML, pour une demande faite par un client. Une demande par fichier XML ou une lecture périodique le remplace par son propre fichier. |
| Paramètres | Vide, sauf TRSII DOMINNO (voir [TRSII](#trsii)). |
| Période | Non nulle : lecture périodique (voir ci-dessous). |

L'autodécouverte crée cette donnée en **Entrée/Sortie**, avec le mnémonique `Planning` :

| Interface | Création |
|---|---|
| Lacbus | Toujours (protocoles LACBUS et SOFBUS). |
| TRSII | CLIP et EASY : toujours. DOMINNO : seulement si l'équipement a des ressources de programmes horaires ; les paramètres `H`, `A`, `O` sont alors renseignés. FORCE : jamais. |
| Trend IQ | Toujours (adresse `Planning`). |
| BACnet | Toujours, une seule donnée pour tous les objets Schedule de l'équipement. |

### 2. Lancer une lecture ou une écriture

| Moyen | Lecture | Écriture | Fichier XML utilisé |
|---|---|---|---|
| Fichier de demande `TimeZone\Request` (module de configuration XML, ou boutons **Lecture PH** / **Ecriture PH** de l'application DevI/O Configuration XML) | Oui | Oui | La demande elle-même ; la réponse est copiée dans `TimeZone\Response` et dans le dossier `TimeZone` de la base. |
| Lecture automatique après une autoconfiguration (sauf avec `-NO_TZ`) | Oui | Non | Dossier `Discovery\TimeZone` des échanges XML. |
| Période non nulle sur la donnée `PLANNING` | Oui | Non | `<base>\TimeZone\<équipement>.xml`, qui doit déjà exister (voir [Prérequis](#prerequis)). |
| Client de l'API DevI/O (service fichier) | Oui | Oui | **Rep. Stock. Source** de la donnée. |

Les fichiers de demande sont décrits dans [Configuration XML](../Exploitation/Autoconfiguration.md#programmes-horaires). Rappel :

```xml
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<DevIOFileOrder>
    <File Name="Planning" Equipment="EQ1" IOControl="3" Status="0" Version="1"/>
</DevIOFileOrder>
```

Si l'équipement n'est pas connecté, la demande le connecte, puis le déconnecte à la fin. Une seule demande de programmes horaires peut être en cours par équipement : une seconde est refusée (code 65).

### 3. Modifier un programme horaire

1.  Lancez une **lecture** (`IOControl="3"`) dans la version voulue.
2.  Récupérez le fichier produit (réponse de `TimeZone\Response`, ou copie `<base>\TimeZone\<équipement>.xml`).
3.  Modifiez les plages en respectant les règles de l'interface (voir [Détails techniques](#details-techniques)) : les noms et adresses produits par la lecture servent souvent de clés à l'écriture.
4.  Passez `IOControl` à `2`, laissez `Name`, `Equipment` et `Version` inchangés, et déposez le fichier dans `TimeZone\Request`.
5.  Contrôlez `Status` dans la réponse, puis relisez l'équipement pour vérifier.

**Attention** : par fichier de demande, au format standard (`Version` 1, sauf Trend IQ3), seul le **premier** `Planning` du fichier est pris en compte : il remplace le planning de même `IDPlanning` dans la dernière lecture enregistrée de l'équipement, ainsi que l'élément `Exceptions` de la racine, et c'est l'ensemble qui est envoyé. Pour modifier plusieurs plannings, déposez une demande par planning, ou utilisez `Version` 2 ou plus. Sans lecture préalable enregistrée pour l'équipement, l'écriture échoue (code 28).

## Détails techniques

### Format XML standard

C'est le format écrit et lu par défaut (`Version` absent ou égal à 1), et le seul utilisé par TRSII et BACnet.

```
DevIOFileOrder
├── File                         (obligatoire)
├── Plannings  [Type]
│   └── Planning                 (un par programme)
│       ├── Days
│       │   └── Day  IDDay
│       │       └── TimePeriod   (une par plage)
│       └── Exceptions
│           └── ExceptionPeriod
│               └── Day  IDDay
│                   └── TimePeriod
└── Exceptions
    └── ExceptionDay  Month, Day
        └── TimePeriod
```

**File**

| Attribut | Description |
|---|---|
| `Name` | Mnémonique de la donnée fichier (`Planning`). |
| `Equipment` | Mnémonique de l'équipement. |
| `Path` | Libre, recopié tel quel. |
| `IOControl` | `3` lecture, `2` écriture. |
| `Status` | Code de résultat (0 = succès), renseigné pour une demande par fichier XML. |
| `Version` | Format : `1` (défaut) standard ; `2` et plus : format propre à Lacbus et Trend IQ3 (voir plus bas). Sans effet pour TRSII et BACnet. |

L'élément `File` est réécrit tel qu'il a été lu : les interfaces ne modifient ni `IOControl` ni `Status`.

**Plannings, Planning**

| Attribut | Description |
|---|---|
| `Plannings/@Type` | Famille, écrite à la lecture : `S50` ou `S500` (Lacbus), `DOMINNO`, `CLIP` ou `EASY` (TRSII), `IQ3` ou `IQ2` (Trend). BACnet ne l'écrit pas. |
| `IDPlanning` | Identifiant du programme. |
| `Name` | Nom. Pour Lacbus et BACnet, il code des informations relues à l'écriture. |
| `Address` | Clé technique, utilisée par TRSII et Trend. |
| `OffPeriodValue` | Valeur hors plage. |
| `InPeriodValue`, `Unit` | Prévus par le format ; aucune des quatre interfaces ne les renseigne. |

Un `Planning` doit contenir au moins un jour ou une exception.

**Day, TimePeriod**

| Élément / attribut | Description |
|---|---|
| `Day/@IDDay` | Obligatoire : `Lundi`, `Mardi`, `Mercredi`, `Jeudi`, `Vendredi`, `Samedi`, `Dimanche` ou `EveryDay` (tous les jours). Toute autre valeur rend le fichier illisible. |
| `IDTimePeriod`, `Name`, `Address` | Identifiants de la plage ; leur rôle dépend de l'interface. |
| `StartHour`, `StartMinute`, `StopHour`, `StopMinute` | Obligatoires. Aucune borne n'est contrôlée par le format lui-même. |
| `InPeriodValue` | Valeur pendant la plage. |

**ExceptionPeriod** (exception d'un programme)

| Attribut | Description |
|---|---|
| `IDExceptionPeriod`, `Name`, `Address` | Identifiants ; rôle selon l'interface. |
| `StartMonth`, `StartDay`, `StopMonth`, `StopDay` | Obligatoires. |
| `StartHour`, `StartMinute`, `StopHour`, `StopMinute` | Facultatifs ; écrits seulement s'ils sont renseignés (Lacbus). |
| `Active` | `False` : exception inactive ; toute autre valeur ou absence : active. Toujours réécrit `True` ou `False`. |

Une exception contient des `Day` comme un programme.

**Remarque** : à la lecture, Lacbus, TRSII et BACnet n'indiquent pas l'état de l'exception : le fichier produit porte alors `Active="False"`, que ces interfaces ignorent à l'écriture. Seul Trend IQ3 utilise `Active` : `False` efface l'exception dans le contrôleur.

**ExceptionDay** (exception globale, sous la racine) : `Month`, `Day` obligatoires, et des `TimePeriod`. Aucune des quatre interfaces ne l'utilise.

**Règles d'écriture du fichier** : un attribut texte vide n'est pas écrit ; le fichier est écrit en UTF-8, sans espace de noms.

**Remarque** : le schéma `DevIOKitXmlTimeZone.xsd` du kit de développement ne correspond pas aux fichiers réels : il donne des jours en anglais (`Monday`…) et ne prévoit ni `Address`, ni `Version`, ni `Type`, ni `Active`, ni les heures des exceptions. Fiez-vous à cette page.

### Lacbus

**Format standard** (`Version` 1) — lecture :

-   Le paramètre équipement `-EQPT` (obligatoire) donne `Plannings/@Type` : `S500` pour `S500`, `S50` sinon.
-   Un `Planning` par plage hebdomadaire valide du poste (hors plages servant uniquement de remplacement) : `IDPlanning` = numéro de plage ; `Name` = `<nom>/<numéro>`, le nom venant de la configuration du poste s'il est connu, sinon `<numéro>` seul.
-   7 `Day` (Lundi à Dimanche), toujours **4** `TimePeriod` chacun, `IDTimePeriod` et `Name` de `1` à `4`. Aucune valeur (`InPeriodValue`, `OffPeriodValue`) : les plages ne portent que des horaires.
-   Exceptions : une `ExceptionPeriod` par dérogation, rangée sous la plage normale qu'elle remplace, avec dates et heures. `Name` = `N<n>U<u>D<r>` (dérogation `n`, période universelle `u`, plage de remplacement `r`) ou `N<n>D<r>`, éventuellement précédé des noms de la configuration. Ses `Day` sont ceux de la plage de remplacement ; si le remplacement vaut 0, 7 jours avec la plage 1 de 00:00 à 23:59, ou un seul `EveryDay` avec le paramètre `-EVERYDAY`.

Écriture :

-   Utilisés : le numéro après le dernier `/` de `Planning/@Name`, `IDDay`, le numéro de plage dans `TimePeriod/@Name` (1 à 4), les heures, et `ExceptionPeriod/@Name` (`N<n>D<r>` ou `N<n>U<u>D<r>`) avec ses `Day` pour la plage de remplacement.
-   Ignorés : `IDPlanning`, `IDTimePeriod`, `InPeriodValue`, `OffPeriodValue`, `Unit`, `Address`, `Active`, `ExceptionDay`.
-   Refusés : `EveryDay` dans un programme ; `Name` sans numéro lisible.
-   Aucun contrôle d'heure, de chevauchement ou de passage de minuit.

**Format propre Lacbus** (`Version` 2 ou plus) : la structure sous `Plannings` est remplacée par celle du poste.

| Élément | Attributs (tous obligatoires) |
|---|---|
| `PeriodeHebdomadaire` | `n` : numéro de plage hebdomadaire (≠ 0). Contient 7 `Jour`. |
| `Jour` | `nom` : `Lundi` … `Dimanche`. Contient 4 `Plage`. |
| `Plage` | `n` (1 à 4), `debut` et `fin` au format `HH:MM`. |
| `PeriodeUniverselle` | `n`, `debut` et `fin` au format `JJ/MM HH:MM`. |
| `Derogation` | `n`, `normal` (plage remplacée), `universelle` (période), `remplacement` : numéro de plage, `toujours` (0) ou `jamais`. |

`-EVERYDAY` et les noms de configuration ne s'appliquent pas à ce format.

### TRSII

Le traitement dépend de la famille déclarée par le paramètre équipement `-TEQUI` (`DOMINNO`, `CLIP`, `EASY`). La famille `FORCE` n'a pas de programme horaire : lecture et écriture échouent. Seul le format standard existe ; `Plannings/@Type` vaut la famille.

**DOMINNO** : les **paramètres** de la donnée fichier listent les ressources à lire, séparées par des espaces : `H<n>` (programme hebdomadaire), `A<n>` (programme annuel), `O<n>` (optimiseur). Ils sont obligatoires en lecture.

| | H (hebdomadaire) | A (annuel) | O (optimiseur) |
|---|---|---|---|
| `Address` du `Planning` | `H_<n>` | `A_<n>` | `O_<n>` |
| `Name` | Libellé de la ressource | Libellé | Libellé |
| `OffPeriodValue` | `0` direct, `1` inverse | `0` direct, `1` inverse | Verrou `1` ou `0` |
| Jours | 7 jours, 3 plages | Un `EveryDay` 00:00-00:00 | 3 plages nommées `Relance_Coupure`, `Intermittance`, `Occupation` |
| Exceptions | — | Une par suite de jours inversés d'un même mois | — |

À l'écriture, c'est `Address` (`H_n`, `A_n`, `O_n`) qui désigne la ressource. H : 3 premières plages de chaque jour, `EveryDay` ignoré, heure ≥ 24 ou minute ≥ 60 envoyée comme « non utilisée ». A : chaque exception inverse les jours `StartDay` à `StopDay` de **chaque** mois de `StartMonth` à `StopMonth`. O : les 6 horaires de chaque jour sont obligatoires.

**CLIP** : 4 boucles (`IDPlanning` = boucle, `Name` = `Address` = ressource), une seule plage par jour, et deux listes d'exceptions communes nommées `List1_Except<nn>` et `List2_Except<nn>`, recopiées dans chaque `Planning`. À l'écriture :

-   seule la **dernière** plage de chaque jour est envoyée ;
-   une plage `EveryDay` remplace les horaires de l'exception 1 ;
-   les dates d'exception ne sont prises que dans le **premier** `Planning`.

**EASY** : une ressource par `Planning` (`Name` = `Boucle Wit Net <n>`, `OffPeriodValue` = `Inactif`). Les plages sont au **quart d'heure** ; `InPeriodValue` porte l'index de la plage sous la forme `Index.P<k>=<libellé>`. À l'écriture, l'index est le nombre entre `P` et `=`, les horaires sont arrondis au quart d'heure inférieur et une fin à 00:00 vaut 24:00.

**Attention** : en TRSII, un refus de l'équipement à l'écriture arrête l'envoi mais **l'état de la donnée reste OK**. Seules les erreurs de lecture ou d'écriture du fichier XML donnent un état d'erreur. Vérifiez une écriture par une relecture.

### Trend IQ

L'interface ne contrôle pas l'adresse de la donnée fichier. Le traitement dépend du contrôleur (IQ3, ou IQ2 pour IQ1, IQ2 et IQL) et de `File/@Version`.

**IQ3, format standard** (`Version` 1 ou 2, sans `-PH2ENGIE`) :

-   Lecture : un `Planning` par zone horaire, `IDPlanning` = `Zn`, `Name` = `Address` = `<description>(Zn)`. Les changements d'état du contrôleur sont regroupés par paires en plages (début → `InPeriodValue`, fin → `OffPeriodValue`). Les exceptions du calendrier deviennent des `ExceptionPeriod` actives avec un `Day` `EveryDay`.
-   Écriture : chaque jour est effacé puis réécrit ; seules les plages dont `InPeriodValue` contient `1` ou `true` (minuscules) sont envoyées, **10 au plus** par jour. Exceptions : numéro pris entre parenthèses dans `Address` ou `Name`, sinon `IDExceptionPeriod` (1 à 50) ; `Active="False"` efface l'exception ; seul un `Day` `EveryDay` est envoyé.

**IQ3, format propre Trend** (`Version` 3 ou plus, ou 2 et plus avec l'argument `-PH2ENGIE` de l'interface) : la structure travaille en instants de changement plutôt qu'en plages.

| Élément | Attributs |
|---|---|
| `Planning` | `id` (`Zn`), `nom`, `valeur_actuelle` |
| `Journees/Journee` | `id` : `Lundi` … `Dimanche` ou `EveryDay` (obligatoire) |
| `Instant` | `id`, `heure` (`HH:MM`), `valeur` (obligatoires), `action` |
| `Exceptions/PeriodeExceptionnelle` | `id`, `debut` et `fin` (`JJ/MM`, obligatoires), `nom`, `use` (`une_fois`, `chaque_annee`, `libre`), `priorite` (1 par défaut), `action` ; contient un `Journee` |

`action` pilote l'écriture : contenant `ajout`, l'élément est ajouté ; contenant `supprime`, il est supprimé ; sinon (`modif`, valeur écrite par la lecture), il est modifié.

**IQ2** (format standard) : 5 zones `Z1` à `Z5`, `OffPeriodValue="FALSE"`, `InPeriodValue="TRUE"`, 3 plages par jour identifiées par `IDTimePeriod` `1`, `2`, `3` (les autres sont ignorées). La semaine courante apparaît comme une exception `CurrentWeek(Zn)` du 1/1 au 31/12. Les calendriers IQ2 ne sont pas lus.

### BACnet

Une seule donnée `PLANNING` couvre **tous** les objets Schedule et Calendar de l'équipement. Seul le format standard existe.

Lecture : pour chaque objet Schedule, l'interface lit Object_Name, Weekly_Schedule, Exception_Schedule et Schedule_Default.

| Champ XML | Valeur |
|---|---|
| `IDPlanning` | Numéro d'instance du Schedule. |
| `Name` | `<instance> scheduleDefault <type> <Object_Name>`, où `<type>` est le type BACnet de la valeur : 0 NULL, 1 BOOLEAN, 2 Unsigned, 3 Signed, 4 REAL, 5 Double, 7 CharacterString, 9 ENUMERATED. |
| `OffPeriodValue` | Schedule_Default. |
| `TimePeriod` | Une plage s'ouvre à chaque changement de valeur différente de Schedule_Default (ou à chaque changement, avec `-RSDP`) et se termine au changement suivant ou à 24:00. `Name` = type de la valeur, `InPeriodValue` = valeur. |
| `ExceptionPeriod` | Une par date ou plage de dates de Exception_Schedule, ou par date du Calendar référencé. `Name` = `<n° d'événement> <priorité>`, suivi de `calendar <instance>` pour une référence à un Calendar. Un seul `Day` `EveryDay`. |

Un Schedule est ignoré (avec un message) si ses horaires contiennent des jokers, si une exception utilise un jour de semaine (WeekNDay), une année ou un joker sur le mois ou le jour, ou si une valeur est d'un type non pris en charge.

Écriture :

-   `Name` du `Planning` est relu : instance, mot `scheduleDefault`, type ; la suite est ignorée. Ne le modifiez pas.
-   Chaque plage donne un changement de valeur à son début ; un trou entre deux plages, ou une fin avant 24:00, donne un retour à Schedule_Default. Le type de chaque valeur est lu dans `TimePeriod/@Name`.
-   Propriétés écrites, dans l'ordre : Date_List des Calendar référencés, puis pour chaque Schedule Weekly_Schedule, Exception_Schedule et Schedule_Default (sauf avec `-NOWSD`).
-   `EveryDay` est refusé dans `Days`. Un jour absent est envoyé vide.
-   Une exception `calendar` **remplace toute la Date_List** du Calendar.

**Attention** : en BACnet, chaque propriété est écrite séparément. Si l'une échoue, l'envoi s'arrête et les propriétés déjà écrites ne sont pas annulées.

### États et codes de retour

| Situation | Résultat |
|---|---|
| Succès | État OK ; `Status="0"` pour une demande par fichier XML. |
| Adresse différente de `PLANNING` | Mauvaise configuration (sauf Trend). |
| Type E/S incompatible avec le sens | Interdit (code 7). |
| `IOControl` autre que 2 ou 3 | Code 7. |
| Fichier XML illisible, racine ou `File` absent, `IDDay` inconnu, `Planning` vide | Erreur (code 1). |
| Équipement déconnecté pendant l'opération | Code 41. |
| Opération déjà en cours sur l'équipement | Code 65. |
| Fusion impossible avec la dernière lecture (écriture standard par fichier de demande) | Code 28, ou 10 si le planning n'existe pas dans la dernière lecture. |
| Refus de l'équipement | État d'erreur de communication (sauf TRSII : état OK). |

Voir aussi [Statuts](statuts.md) et les [codes de résultat de la configuration XML](../Exploitation/Autoconfiguration.md#codes-de-resultat).

## FAQ et dépannage

### Problèmes courants

**La lecture échoue immédiatement.** Le fichier XML désigné n'existe pas ou n'a pas de racine `DevIOFileOrder` avec un élément `File`. Créez-le avec l'en-tête minimal avant de lancer la lecture.

**L'écriture par fichier de demande n'a modifié qu'un programme.** Au format standard, seul le premier `Planning` du fichier est pris en compte (voir [Modifier un programme horaire](#3-modifier-un-programme-horaire)).

**Écriture « réussie » mais l'équipement n'a pas changé (TRSII).** Un refus de l'équipement laisse l'état OK. Relisez l'équipement et consultez la fenêtre de l'interface.

**Les jours ne sont pas reconnus.** `IDDay` doit être en français (`Lundi`…`Dimanche`) ou `EveryDay`, pas en anglais.

**Une écriture BACnet ou Lacbus est refusée avec `EveryDay`.** Ces interfaces n'acceptent pas `EveryDay` dans les jours d'un programme : détaillez les 7 jours.

**Après une lecture BACnet, un Schedule manque.** Il a été ignoré : jokers, exception par jour de semaine, année renseignée ou type de valeur non pris en charge. Le message est affiché dans la fenêtre de l'interface.

**La demande de programmes horaires reste en `.busy`.** `Name` ou `Equipment` manque dans `File`, ou le fichier est mal formé : la demande n'est pas traitée et aucune réponse n'est produite.

### Diagnostic

-   Messages de l'interface d'échanges : `Bad file address`, `Bad IO Type`, `Can't read file`, `Can't write file`, et pour Lacbus `Bad planning name`, `Bad TimePeriod name`, `No planning to write`.
-   Dernière lecture enregistrée : `<base>\TimeZone\<équipement>.xml`.

## Annexes et références utiles

### Exemples de fichiers produits par une lecture

Valeurs illustratives ; la structure est celle écrite par chaque interface.

=== "Lacbus (standard)"

    ```xml
    <DevIOFileOrder>
        <File Name="Planning" Equipment="POSTE1" IOControl="3" Status="0" Version="1"/>
        <Plannings Type="S500">
            <Planning IDPlanning="1" Name="Chauffage/1">
                <Days>
                    <Day IDDay="Lundi">
                        <TimePeriod IDTimePeriod="1" Name="1" StartHour="8" StartMinute="0" StopHour="12" StopMinute="0"/>
                        <TimePeriod IDTimePeriod="2" Name="2" StartHour="14" StartMinute="0" StopHour="18" StopMinute="0"/>
                        <TimePeriod IDTimePeriod="3" Name="3" StartHour="0" StartMinute="0" StopHour="0" StopMinute="0"/>
                        <TimePeriod IDTimePeriod="4" Name="4" StartHour="0" StartMinute="0" StopHour="0" StopMinute="0"/>
                    </Day>
                    <!-- Mardi ... Dimanche -->
                </Days>
                <Exceptions>
                    <ExceptionPeriod IDExceptionPeriod="1" Name="N1U1D2" StartMonth="12" StartDay="24" StartHour="0" StartMinute="0" StopMonth="12" StopDay="26" StopHour="0" StopMinute="0" Active="False">
                        <!-- 7 Day de la plage de remplacement 2 -->
                    </ExceptionPeriod>
                </Exceptions>
            </Planning>
        </Plannings>
    </DevIOFileOrder>
    ```

=== "Lacbus (Version 2)"

    ```xml
    <DevIOFileOrder>
        <File Name="Planning" Equipment="POSTE1" IOControl="3" Status="0" Version="2"/>
        <Plannings>
            <PeriodeHebdomadaire n="1">
                <Jour nom="Lundi">
                    <Plage n="1" debut="08:00" fin="12:00"/>
                    <Plage n="2" debut="14:00" fin="18:00"/>
                    <Plage n="3" debut="00:00" fin="00:00"/>
                    <Plage n="4" debut="00:00" fin="00:00"/>
                </Jour>
                <!-- Mardi ... Dimanche -->
            </PeriodeHebdomadaire>
            <PeriodeUniverselle n="1" debut="24/12 00:00" fin="26/12 00:00"/>
            <Derogation n="1" normal="1" universelle="1" remplacement="2"/>
        </Plannings>
    </DevIOFileOrder>
    ```

=== "TRSII (CLIP)"

    ```xml
    <DevIOFileOrder>
        <File Name="Planning" Equipment="CLIP1" IOControl="3" Status="0"/>
        <Plannings Type="CLIP">
            <Planning IDPlanning="1" Name="12" Address="12" OffPeriodValue="0">
                <Days>
                    <Day IDDay="Lundi">
                        <TimePeriod IDTimePeriod="1" Name="1" Address="1" StartHour="8" StartMinute="0" StopHour="18" StopMinute="0" InPeriodValue="0"/>
                    </Day>
                    <!-- un Day par jour, une plage chacun -->
                </Days>
                <Exceptions>
                    <ExceptionPeriod IDExceptionPeriod="List1_Except01" Name="List1_Except01" Address="List1_Except01" StartMonth="12" StartDay="24" StopMonth="12" StopDay="26" Active="False">
                        <Day IDDay="EveryDay">
                            <TimePeriod IDTimePeriod="1" Name="1" Address="1" StartHour="0" StartMinute="0" StopHour="0" StopMinute="0" InPeriodValue="1"/>
                        </Day>
                    </ExceptionPeriod>
                </Exceptions>
            </Planning>
        </Plannings>
    </DevIOFileOrder>
    ```

=== "Trend IQ3 (Version 3)"

    ```xml
    <DevIOFileOrder>
        <File Name="Planning" Equipment="IQ3_1" IOControl="3" Status="0" Version="3"/>
        <Plannings>
            <Planning id="Z1" nom="Z1 - Chauffage" valeur_actuelle="1">
                <Journees>
                    <Journee id="Lundi">
                        <Instant id="1" heure="08:00" valeur="1" action="modif"/>
                        <Instant id="2" heure="18:00" valeur="0" action="modif"/>
                    </Journee>
                </Journees>
                <Exceptions>
                    <PeriodeExceptionnelle id="C1" nom="Noel" debut="24/12" fin="26/12" use="chaque_annee" priorite="1" action="modif">
                        <Journee id="EveryDay">
                            <Instant id="1" heure="00:00" valeur="0" action="modif"/>
                        </Journee>
                    </PeriodeExceptionnelle>
                </Exceptions>
            </Planning>
        </Plannings>
    </DevIOFileOrder>
    ```

=== "BACnet"

    ```xml
    <DevIOFileOrder>
        <File Name="Planning" Equipment="AHU1" IOControl="3" Status="0"/>
        <Plannings>
            <Planning IDPlanning="1" Name="1 scheduleDefault 4 Chauffage" OffPeriodValue="16">
                <Days>
                    <Day IDDay="Lundi">
                        <TimePeriod IDTimePeriod="1" Name="4" StartHour="8" StartMinute="0" StopHour="18" StopMinute="0" InPeriodValue="21"/>
                    </Day>
                    <!-- Mardi ... Dimanche, jours vides compris -->
                </Days>
                <Exceptions>
                    <ExceptionPeriod IDExceptionPeriod="1" Name="1 16" StartMonth="12" StartDay="25" StopMonth="12" StopDay="25" Active="False">
                        <Day IDDay="EveryDay">
                            <TimePeriod IDTimePeriod="1" Name="4" StartHour="0" StartMinute="0" StopHour="24" StopMinute="0" InPeriodValue="18"/>
                        </Day>
                    </ExceptionPeriod>
                </Exceptions>
            </Planning>
        </Plannings>
    </DevIOFileOrder>
    ```

### Voir aussi

-   [Configuration XML](../Exploitation/Autoconfiguration.md) : dépôt des demandes, répertoires, codes de résultat.
-   Fiches des interfaces : [Lacbus](../Configuration/IE/DEVIOIELacbus.md), [TRSII](../Configuration/IE/DEVIOTRSII.md), [Trend IQ](../Configuration/IE/DevIOIETrendIQNet.md), [BACnet](../Configuration/IE/DEVIOIEBacnet.md).
