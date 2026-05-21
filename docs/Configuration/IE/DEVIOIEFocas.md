## Introduction

**FOCAS** (Fanuc Open CNC API Specifications) est une bibliothèque dédiée à l'interaction avec les machines-outils FANUC. `DevIOIEFocas` utilise la communication TCP/IP (Ethernet).

FOCAS est fourni par FANUC et doit être installé pour que l'interface puisse fonctionner.

---

## Configuration dans DevI/O Studio
 
### Interface d'échanges (`DEVIOIEFocas`)
 
| Paramètre | Valeur |
|-----------|--------|
| Mnémonique | Chaîne alphanumérique |
| Carte | `CARTE_UC` |
| Exécutable | `DevioIEFocas.exe` |
| Argument | `-LOG` *(facultatif)* — active la génération de fichiers de traces |
| Nb max de services empilés | 3 |
| Attente réponse / Nb reprises | 0 |
 
L'argument `-LOG`, associé à l'option **Traces (Écran)**, permet d'enregistrer les échanges dans des fichiers texte `.TXT`.
 
---
 
### Interface canaux
 
`DEVIOIEFocas` n'utilise pas de canal dédié : l'interface canal **"nul"**, présente dans toute configuration, sert à spécifier l'adresse IP, comme pour les autres protocoles. Ce canal nul doit être de type **ETHERNET**.
 
---
 
### Équipement
 
| Paramètre | Description |
|-----------|-------------|
| Mnémonique | Chaîne alphanumérique libre |
| Description | Texte libre (optionnel) |
| Adresse | Texte libre |
| `-AUTOCNX` | Connexion automatique à l'équipement |
| `-USER` / `-PWD` | Non utilisés |
| Canaux | Interface canal nul avec liaison TCPIP (adresse IP + port) |
 
**Boutons disponibles :**
- **Sélection** — ouvre la configuration des canaux de communication
- **Abonnés…** — configure les paramètres communs (abonnements OPC, DDE, SNMP, archives, événements, démarrage)
- **Valider** — vérifie et enregistre le paramétrage dans la base DevI/O
- **Fermer** — ferme sans enregistrer
---
 
### Bloc de données
 
| Paramètre | Description |
|-----------|-------------|
| Mnémonique | Chaîne alphanumérique |
| Description | Texte libre (facultatif) |
| Adresse | Adresse du bloc de données |
| Périodicité | À définir selon les besoins |
 
---
 
## Services FOCAS disponibles

Les données sont acquises en appelant des services de la bibliothèque FOCAS. L'adresse du bloc détermine le service à activer, l'adresse de la donnée associe celle-ci à un champ retourné par ce service.

---

??? note "pmc_rdpmcrng — Lecture des données PMC"

    #### `pmc_rdpmcrng` — Lecture des données PMC
    
    **Format d'adresse :** `([GFYXARTKCDMNE])([0-9]{4})(…)`
    
    | Type | Exemple | Description |
    |------|---------|-------------|
    | `BOOL` | `X1234.5` | Lecture d'un bit |
    | `BYTE` | `G0021` | Lecture d'un octet |
    | `SHORT` | `R2500` | Lecture d'un mot (2 octets) |
    | `LONG` | `C0123` | Lecture d'un double mot (4 octets) |
    | `FLOAT` | `K0001` | Lecture d'un réel (4 octets) |
    | `BYTE[]` | `A0016..0031` | Tableau de 16 octets |
    | `STRING` | `Y3600..3663` | Chaîne dans un tableau de 64 octets |
    
    > Les données du même segment sont regroupées automatiquement pour minimiser le nombre d'appels de service.

??? note "cnc_rdmacro — Variable de macro personnalisée"

    Lit la variable macro personnalisée identifiée par son numéro.
    
    | Adresse | Type |
    |---------|------|
    | `#([0-9]{1,5})` | `FLOAT` |

??? note "cnc_exeprgname — Programme en cours d'exécution"

    Lit le nom complet et le numéro du programme en cours dans la CNC.
    
    | Adresse bloc | Adresse donnée | Type |
    |---|---|---|
    | `PRG` | `PRGN` | `STRING[32]` — nom du programme |
    | `PRG` | `PRG#` | `LONG` — numéro du programme |
    | *(sans bloc)* | `PRG` | `STRING[32]` — chemin complet |

??? note "cnc_rdprgnum — Numéro de programme sélectionné"

    Lit le numéro O modal du programme actuellement sélectionné.
    
    | Adresse | Type |
    |---------|------|
    | `PRG#` | `SHORT` (4 chiffres) / `LONG` (8 chiffres) |

??? note "cnc_rdseqnum — Numéro de séquence"

    | Adresse | Type |
    |---------|------|
    | `SEQ#` | `ULONG` |

??? note "cnc_statinfo — Statut de la CNC"

    Adresse de bloc : `STATINFO`
    
    | Champ (hors FS15) | Champ (FS15) |
    |---|---|
    | `HDCK`, `TMMODE`, `AUT`, `RUN` | `AUT`, `MANUAL`, `RUN`, `EDIT` |
    | `MOTION`, `MSTB`, `EMERGENCY` | `MOTION`, `MSTB`, `EMERGENCY` |
    | `ALARM`, `EDIT` | `WRITE`, `LABELSKIP`, `ALARM`, `WARNING`, `BATTERY` |
    
    Type : `SHORT`

??? note "cnc_rdtofs — Correction d'outil"

    | Adresse | Type | Exemple |
    |---------|------|---------|
    | `TOFS([0-9]+)/([0-9]+)` | `LONG` | `TOFS12/2` |

??? note "cnc_rdspload — Charge de la broche série"

    | Adresse donnée | Type | Exemple |
    |---|---|---|
    | `SPL` | `SHORT[]` | Toutes les broches |
    | `SPL(1…8)` | `SHORT` | `SPL2` |

??? note "Positions des axes"

    | Service | Adresse | Description | Type |
    |---------|---------|-------------|------|
    | `cnc_absolute` | `ABS([0-9]+)?` | Position absolue | `LONG[]` / `LONG` |
    | `cnc_relative` | `REL([0-9]+)?` | Position relative | `LONG[]` / `LONG` |
    | `cnc_machine` | `MAC([0-9]+)?` | Position machine | `LONG[]` / `LONG` |
    | `cnc_accdecdly` | `ADLY([0-9]+)?` | Retard accel./décel. | `LONG[]` / `LONG` |
    | `cnc_rd3dtooltip` | `TTPOS[12]` | Position pointe d'outil (coordonnées absolues) | `LONG[]` |
    
    > Pour tous les axes : `ABS`, `REL`, `MAC`, `ADLY` — Pour un axe : `ABS11`, `REL11`, etc.

??? note "Vitesses et charges"

    | Service | Adresse | Type | Description |
    |---------|---------|------|-------------|
    | `cnc_acts` | `ARS` | `LONG` | Vitesse de rotation réelle de la broche (tr/min) |
    | `cnc_actf` | `ARF` | `LONG` | Vitesse d'avance réelle des axes |
    | `cnc_rdnspdl` | `NBSPL` | `SHORT` | Nombre de broches contrôlables |

??? note "cnc_alarm — Statut alarme"

    | Adresse | Type |
    |---------|------|
    | `ALRM` | `SHORT` |

??? note "cnc_rdopmsg — Message opérateur"

    | Adresse | Type | Exemple |
    |---------|------|---------|
    | `OPMSG([0-4])` | `STRING` | `OPMSG0` — texte du 1er message |
    | `OPMSG#([0-4])` | `SHORT` | `OPMSG#4` — numéro du message macro |

??? note "Asservissement des axes"

    | Service | Adresse | Type | Description |
    |---------|---------|------|-------------|
    | `cnc_rdloopgain` | `SALG([0-9]+)?` | `LONG[]` / `LONG` | Gain de la boucle d'asservissement |
    | `cnc_rdcurrent` | `SARC([0-9]+)?` | `SHORT[]` / `SHORT` | Courant réel |
    | `cnc_rdsrvspeed` | `SARS([0-9]+)?` | `LONG[]` / `LONG` | Vitesse réelle de l'asservissement |

??? note "cnc_rdopmode — Mode de fonctionnement broche"

    Adresse : `SPLOM([0-9]+)?` — Type : `SHORT[]` / `SHORT`
    
    | Valeur | Signification |
    |--------|---------------|
    | 0 | Others |
    | 1 | Normal operation |
    | 2 | Orientation |
    | 3 | Synchronous control |
    | 4 | Rigid tapping |
    | 5 | Cs contouring control |
    | 6 | Spindle positioning control |

??? note "Déviations de position broche"

    | Service | Adresse | Type | Description |
    |---------|---------|------|-------------|
    | `cnc_rdposerrs` | `SPLPE([0-9]+)?` | `SHORT[]` / `SHORT` | Déviation S |
    | `cnc_rdposerrs2` | `SPLPES1S2` | `LONG` | Déviations S1 & S2 (mode synchrone) |
    | `cnc_rdposerrz` | `SPLPEZ` | `LONG` | Déviation Z (taraudage rigide) |
    | `cnc_rdsynerrsy` | `SPLSESY` | `LONG` | Erreur synchrone (contrôle synchrone) |
    | `cnc_rdsynerrrg` | `SPLSETP` | `LONG` | Erreur synchrone (taraudage rigide) |

??? note "cnc_rdspdlalm — Alarmes broche"

    Adresse : `SPLALM([0-9]+)?` — Type : `BYTE[]` / `BYTE`
    
    | Code | Alarme | Code | Alarme |
    |------|--------|------|--------|
    | 01 | MOTOR OVERHEAT | 24 | SERIAL DATA ERROR |
    | 02 | SPEED ERR.EXCESS | 25 | SERIAL TRANS.STOP |
    | 03 | FUSE IN DC LINK | 26 | CS-VEL.DISCONNECT |
    | 04 | FUSE IN AC INPUT | 27 | POSITION CODER DISCONNECT |
    | 05 | FUSE ON P.C.B. | 28 | CS-POSITION DISCONNECT |
    | 07 | OVER SPEED | 29 | OVERLOAD |
    | 09 | HEATSINK OVERHEAT | 30 | INPUT OVER CURRENT |
    | 10 | LOW VOLTAGE | 31 | PG DISCONNECT |
    | 11 | DC LINK OVER VOLTAGE | 32 | SERIAL RAM ERROR |
    | 12 | DC LINK OVER CURRENT | 33 | DC LINK LOW VOLTAGE |
    | 13 | MEMORY ERROR | 34 | PARAMETER SETTING ERROR |
    | 18 | SUM CHECK ERROR | 35 | GEAR RATIO SETTING ERROR |
    | 19 | U PHASE OFFSET | 36 | ERR.COUNT.OVERFLOW |
    | 20 | V PHASE OFFSET | 37 | SPEED DETECTION |
    | — | — | 38 | MG SENSOR SIGNAL |

??? note "cnc_rdctrldi — Signaux d'entrée broche"

    Adresse : `SPLI_([*A-Z125]+)(_([0-9]+))?` — Type : `BOOL[]` / `BOOL`
    
    | Option | Description |
    |--------|-------------|
    | `TLML` / `TLMH` | Torque limit low / high |
    | `CTH1` / `CTH2` | Clutch/Gear ratio |
    | `SRV` / `SFR` | Reverse / Obverse rotation |
    | `ORCM` | Orientation |
    | `MRDY` | Machine ready |
    | `ARST` | Alarm reset |
    | `*ESP` | Emergency stop |
    | `SPSL` | Spindle select |
    | `MCFN` | Power line switch signal |
    | `SOCN` | Soft start stop cancel |
    | `INTG` | Speed integration control |
    | `RSL` | Output switch demand |
    | `RCH` | Power line stat signal |
    | `INDX` | Orientation stop position change |
    | `ROTA` | Orientation — rotation direction |
    | `NRRO` | Orientation — near rotate |
    | `DEFM` | Difference velocity mode |
    
    Exemples : `SPLI_*ESP` (toutes broches) · `SPLI_MCFN_1` (broche 1)

??? note "cnc_rdctrldo — Signaux de sortie broche"

    Adresse : `SPLO_([*A-Z125]+)(_([0-9]+))?` — Type : `BOOL[]` / `BOOL`
    
    | Option | Description |
    |--------|-------------|
    | `ALM` | Alarm signal |
    | `SST` | Speed zero signal |
    | `SDT` | Speed detect signal |
    | `SAR` | Speed arrive signal |
    | `LDT1` / `LDT2` | Load detect signal 1 / 2 |
    | `TLM5` | Torque limiting signal |
    | `ORAR` | Orientation finish signal |
    | `CHP` | Power line switch signal |
    | `CFIN` | Spindle change finish signal |
    | `RCHP` | Output change signal |
    | `RCFN` | Output change finish signal |
    
    Exemples : `SPLO_LDT1` (toutes broches) · `SPLI_TLM5_1` (broche 1)

??? note "cnc_rdpm_mcnitem — Nom d'élément machine"

    | Adresse donnée | Type |
    |---|---|
    | `PMMI([0-9]+)` | `STRING[62]` |

??? note "cnc_rdservoid2 — Identification servo"

    Adresse de bloc : `SRVID([0-9]+)`
    
    | Champ | Type | Description |
    |-------|------|-------------|
    | `MT_SPC` / `MT_SRN` | `STRING[20]` / `STRING[10]` | Spécification / N° série moteur servo |
    | `PLC_SPC` / `PLC_SRN` | `STRING[22]` / `STRING[9]` | Spécification / N° série pulse coder |
    | `SVM_SPC` / `SVM_SRN` | `STRING[22]` / `STRING[12]` | Spécification / N° série SV |
    | `PSM_SPC` / `PSM_SRN` | `STRING[22]` / `STRING[12]` | Spécification / N° série PS |
    | `SVS_SEE` / `PSS_SEE` | `STRING[9]` | Édition logicielle SV / PS |
    | `PM1_SPC` / `PM1_SRN` | `STRING[22]` / `STRING[9]` | Séparateur 1 |
    | `PM2_SPC` / `PM2_SRN` | `STRING[22]` / `STRING[9]` | Séparateur 2 |

??? note "cnc_rdspindleid2 — Identification broche"

    Adresse de bloc : `SPLID([0-9]+)`
    
    | Champ | Type | Description |
    |-------|------|-------------|
    | `MT_SPC` / `MT_SRN` | `STRING[20]` / `STRING[10]` | Spécification / N° série moteur principal |
    | `SBMT_SPC` / `SBMT_SRN` | `STRING[20]` / `STRING[10]` | Spécification / N° série moteur secondaire |
    | `SPM_SPC` / `SPM_SRN` | `STRING[22]` / `STRING[12]` | Spécification / N° série SP |
    | `PSM_SPC` / `PSM_SRN` | `STRING[22]` / `STRING[12]` | Spécification / N° série PS |
    | `PSS_SEE` | `STRING[9]` | Édition logicielle PS |

??? note "cnc_rdspmeter — Compteur de charge broche"

    | Adresse bloc | Adresse donnée | Type | Description |
    |---|---|---|---|
    | `SMS` / `SPL` | `DATA` | `FLOAT` | Charge / vitesse moteur |
    | | `UNIT` | `SHORT` | Unité |
    | | `NAME` | `CHAR` | Nom de la broche |
    | | `SUFF1` / `SUFF2` | `CHAR` | Indices du nom |
    | | `NBSPINDLES` | — | Nombre de broches |

??? note "cnc_rdaxisdata — Données axe étendues"

    | Adresse bloc | Champs disponibles |
    |---|---|
    | `AXISPOS` | `ABSPOS`, `MACPOS`, `RELPOS`, `DISTGO`, `HNDINTI`, `HNDINTO`, `STPRST`, `DTGPRST`, `SPBRST`, `DTGBRST` |
    | `AXISSRV` | `LDMET`, `LDCURPCT`, `LDCURAMP` |
    | `AXISSPL` / `AXISSELSPL` | `LDMET`, `MTSPD`, `SPD1`, `SPD2`, `LDMETAVG`, `LDMETMAX`, `LDMETMAXA`, `TIME` |
    | `AXISSPD` | `FR`, `SPLSP`, `JOGSP`, `TTSPD`, `ROTSPD`, `FR2` |
    
    Type : `SHORT`

??? note "cnc_toolnum — Numéro d'outil"

    | Adresse | Type | Description |
    |---------|------|-------------|
    | `T#([0-9]+)/([0-9]+)` | `LONG` | Numéro d'outil et ordre d'utilisation dans le groupe |

??? note "cnc_rdgrpid — Groupe d'outils"

    | Adresse | Type |
    |---------|------|
    | `TG#([0-9]+)` | `LONG` |
 
## Model Equipment
 
Cette entité est nécessaire pour l'import CSV.
 
| Paramètre | Valeur |
|-----------|--------|
| Mnémonique | Chaîne alphanumérique ≤ 40 caractères |
| Description | Texte libre (optionnel) |
| Adresse | `??` *(obligatoire)* |
 
---
 
## Import CSV
 
Les équipements FANUC ne permettant pas l'autodécouverte, l'autoconfiguration se fait via un **fichier d'import `.csv`** de 10 colonnes séparées par des `;`.
 
### Structure du fichier
 
| # | Colonne | Description |
|---|---------|-------------|
| 1 | `BlocName` | Mnémonique du bloc |
| 2 | `BlocAddress` | Adresse du bloc |
| 3 | `BlocAccess` | `R` / `W` / `RW` |
| 4 | `Name` | Mnémonique de la donnée |
| 5 | `Address` | Adresse de la donnée |
| 6 | `Format` | `bool`, `int`, `uint`, `short`, `ushort`, `double`, `string`, `array` |
| 7 | `Element` | Pour `string` → `ushort` ; pour `array` → format des éléments |
| 8 | `Size` | Taille de la donnée |
| 9 | `Access` | `R` / `W` / `RW` |
| 10 | `Paramètres` | Selon besoin |
 
### Exemple de fichier d'import
 
```csv
BlocName;BlocAddress;BlocAccess;Name;Address;Format;Element;Size;Access;Parameters
PMCData;PMCData;R;FEED_OVERLAID;R2596;long;;;R;
PMCData;PMCData;R;SPINDLE_OVERLAID;R2600;long;;;R;
PMCData;PMCData;R;SPINDLE_SPEED;R2604;long;;;R;
PROGName;PRG;R;PRG_NAME;PRGN;string;ushort;64;;
PROGName;PRG;R;PRG_NUM;PRG#;long;;;R;
SEQNum;SEQNUM;R;SEQ_NUM;SEQ#;long;;;R;
StatInfo;STATINFO;R;StatInfo_HDCK;HDCK;short;;;R;
StatInfo;STATINFO;R;StatInfo_TMMODE;TMMODE;short;;;R;
StatInfo;STATINFO;R;StatInfo_AUT;AUT;short;;;R;
StatInfo;STATINFO;R;StatInfo_RUN;RUN;short;;;R;
```