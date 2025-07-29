#ifndef _Lerne_h_
#define _Lerne_h_


/* Codes de retour d'erreur */
#define   ERR_MACHINE_INEXISTANTE	1     /* 01 */
#define   ERR_SERVICE_INEXISTANT	2     /* 02 */
#define   ERR_CREATION_SOCKET       	3     /* 03 */
#define   ERR_INIT_CONNEXION       	4     /* 04 */
#define   ERR_INIT_RECEPTION      	5     /* 05 */
#define   ERR_INIT_EMISSION        	6     /* 06 */
#define   ERR_ENVOI_AR                 	7     /* 07 */
#define   ERR_RECEPTION_AR	        8     /* 08 */	
#define   ERR_LECTURE                  	9     /* 09 */
#define   ERR_ECRITURE                 	10    /* 10 */
#define   ERR_ALLOC_NBMESSAGE          	11    /* 11 */
#define   ERR_BIND			12    /* 12 */
#define   ERR_LISTEN			13    /* 13 */
#define   ERR_CTRL_MSG			14    /* 14 */

#define MAXMESSAGE 999
/* Longueur des elements de la strucuture AR */
#define LG_CHIEN 4   /* longueur du champ ChienGarde */
#define LG_NUMSOCKET 10 /* longueur des champs socket */
#define LG_MAXMESSAGE 3 /* longueur du champ MaxMessage */

/* Longueur des elements de la structure MESSAGE */
#define LG_DATE 6
#define LG_HEURE 6
#define LG_SAT 5
#define LG_VOIE 5
#define LG_VALEUR 16
#define LG_TYPEINFO 2



/* Structure Message */
typedef struct _Message {
   char Date[LG_DATE + 1];
   char Heure[LG_HEURE + 1];
   char Satellite[LG_SAT + 1];
   char Voie[LG_VOIE + 1];
   char Valeur[LG_VALEUR + 1];
   char FlagTR;
   char TypeInfo[LG_TYPEINFO + 1];
} MESSAGE,*P_MESSAGE;

/* Structure Message */
typedef struct _AckRecep{
   char Date[LG_DATE + 1];
   char Heure[LG_HEURE + 1];
   char ChienGarde[LG_CHIEN + 1];
   char MaxMessage[LG_MAXMESSAGE + 1];
} AR;
typedef enum {
	ERREUR_DONNEE_NON_TROUVEE,	//donnée non trouvée
	ERREUR_CNX,					//erreur dans la phase de connexion			
	ERREUR_RAFRAICHIS,			//erreur dans le traitement de rafraichissement
	ERREUR_HISTORIQUE,			//erreur dans le traitemen de rafraichissement des historiques
	ERREUR_EMISSION,			//erreur dans l'émission de donnée
	} TERREURCODEF;
//Types d'information 
typedef enum {
   EMISSION_TC,        // 00 émission d'une télécommande 
   INTERRO_TOR,        // 01 interrogation de l'etat d'un TOR 
   INTERRO_TC,         // 02 interrogation de l'etat d'une telecommande 
   INTERRO_CPT_IMP,    // 03 interrogation d'un comptage impulsionnel 
   INTERRO_CPT_HOR,    // 04 interrogation d'un comptage horaire 
   INTERRO_MES_ANA,    // 05 interrogation d'une mesure analogique 
   INTERRO_INDEX,      // 06 interrogation d'un téléréglage index 
   INTERRO_ANA,        // 07 interrogation d'un téléréglage analogique 
   RAFRAICHIS,         // 08 interrogation de toutes les E/S d'un satellite 
   HISTORIQUE,         // 09 rapatriement des historiques d'un satellite 
   EMISSION_TC_INDEX,  // 10 emission telereglage index 
   EMISSION_TC_ANA,    // 11 emission telereglage analogique 
   DDE_ARRET_LERNE,    // 12 demande d'abandon de la connexion par Lerne 
   ETAT_TOR,           // 13 etat d'un TOR 
   ETAT_TC,            // 14 etat d'une telecommande 
   VAL_CPT_IMP,        // 15 valeur d'un comptage impulsionnel 
   VAL_CPT_HOR,        // 16 valeur d'un comptage horaire 
   VAL_MES_ANA,        // 17 valeur d'une mesure analogique 
   VAL_INDEX,          // 18 valeur téléréglage index 
   VAL_ANA,            // 19 valeur téléréglage analogique 
   DEF_TRANS,          // 20 erreur de transmission avec un satellite 
   DDE_ARRET_FRONTAL,  // 21 demande d'abondon de connexion par frontal 
   CHIEN_GARDE,        // 22 message chien de garde 
   ERREUR,			   // 23 Erreur	Devio
   CNX_CMD,	
   CNX_STATE,
   IOCTRL_CMD,
   IOCTRL_STATE,
   STATE,
   RAFRAICHIS_RADIO,
   } TCODEF;


#define NAME_TS "_TS"
#define NAME_TC "_TC"
#define NAME_TM "_TM"
#define NAME_TR "_TR"
#define NAME_TL "_TL"
#define NAME_TI	"_TI"
#define NAME_TH "_TH"
#define NAME_CNX	 "_CNX"
#define NAME_CNX_CMD "_CNX_CMD"
#define NAME_IOCTRL_STATE "_IOCTRL_STATE"
#define NAME_IOCTRL	  "_IOCTRL"
#define NAME_STATE	  "_State"	
#define LEN_NAME	20 



#endif // _Lerne_h