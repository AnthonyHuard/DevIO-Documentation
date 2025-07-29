/***E0***********************************************************************
 *																			*
 *		Affaire : DEVIO														*
 *																			*
 ****E1**********************************************************************
 *																			*
 *	 Nom du Module				   : Protocole Wit-Net						*
 *	 Nom du Sous Module 		   :										*
 *	 Nom du fichier 			   : DevioIEWitNetAuto.C       				*
 *	 Numero de version			   : 0.00									*
 *	 Date de derniere modification : 21/11/2006								*
 *																			*
 ****E2**********************************************************************
 *																			*
 *	 Description : Ce fichier contient le squelette d'interface entre le	*
 *				   proto Wit-Net et le serveur DEVIO.						*
 *																			*
 ****E3**********************************************************************
 * | Date		  | Ver.Rev | Auteur | Origine								*
 * |--------------|---------|--------|------------------------------------| *
 * | 09/02/2005	  |   0.00	|	JR	 | Creation 						  | *
 * |			  | 		|		 |									  | *
 ****E4**********************************************************************
 * | Date		  | Ver.Rev | Verificateur du pseudo-code				  | *
 * |--------------|---------|---------------------------------------------| *
 * | AA/MM/JJ	  |  V.00	|  NNN										  | *
 * |			  | 		|											  | *
 ****E5**********************************************************************
 *																			*
 * Liste des fonctions du fichier : 										*
 *																			*
 *																			*
 ****E6**********************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOKitXmlTimeZone.h"

#include "DevioIEWitNet.h"

extern DEVIO_WIT_GLOBAL_INFOS sDevioIEWit;		  // context global de fonctionnement
extern PDEVIO_EQUIP_WIT       pCtxEquip;          //contexte par equipements



extern VOID DevIOWITDepileAllSimpleRequest(PDEVIO_EQUIP_WIT       pCtxEquip);
extern USHORT DevioWITGetRequestInQueue(PDEVIO_EQUIP_WIT pCtxEquip,PVOID * ppRequest,PUSHORT pusRid,PULONG pulLength,PUSHORT pusPriority);
extern USHORT DevioWITGetRequestPrioInQueue(PDEVIO_EQUIP_WIT pCtxEquip,PVOID *ppRequest,PUSHORT pusRid,PULONG pulLength,PUSHORT pusPriority);
extern INT  DevioWITReturnTypeOfNextRequestIn2Queue(PDEVIO_EQUIP_WIT pCtxEquip);
extern USHORT DevioWitChannelSend(	PSZ pszChannelInterface,
							PSZ pszChannelAddress,
							PSZ pszEquipmentCallAddress,
							PSZ pszEquipmentAddress,
							ULONG  ulTimeOut,
							USHORT usLenLPDUSend,
							PBYTE  pbyLPDUSend,
							BOOL   bSequence,
							BOOL   bIncoming);
extern USHORT DevioWITSetRequestInQueue(PDEVIO_EQUIP_WIT pCtxEquip,PVOID pRequest,USHORT usRid,ULONG ulLength,USHORT usPriority);
extern USHORT WITReturnHistoJAcquittement(PDEVIO_SRV_HISTORICAL pReqHisto);
//FOR CHRISTIAN
// fonction qui affecte les status pour le retour de la requete au serveur
// exemple 1: erreur au formatage de commande de lecture,  on initialise toute les donnée
// avec BAD_PARAMETER ou BAD_OBJECT
// exemple 2: erreur sur la demande IDENTIFIANT,
// on positionne le status de l'équipement à EQUIPEMENT_DISCONNEXION
// et le status correspondant dans freecodification 
extern VOID AckRequestWithState(PVOID pRequest,USHORT usRid,USHORT usError);





// formate la trame de demande d'identifiant
extern USHORT DevioWITEncodeDemIDENT(PVOID pRequest,PSZ pszPDUSend,PUSHORT usLenPDUSend,PDEVIO_EQUIP_WIT pCtxEq);
// decode la reponse  à IDENT initialise le pszAcces
extern USHORT DevioWITDecodeRepIDENT(PVOID pRequest,PSZ pszPDUReceive,USHORT usLenPDUReceive,PDEVIO_EQUIP_WIT pCtxEq); //,PSZ pszAcces); // CF 29/08/07 paramètre inutile, non repris dans la fonction
// formate la demande de logon avec l'acces
extern USHORT DevioWITEncodeDemACCES(PVOID pRequest,PSZ pszPDUSend,PUSHORT usLenPDUSend,PDEVIO_EQUIP_WIT pCtxEq); //,PSZ pszAcces); // CF 29/08/07 paramètre inutile, non repris dans la fonction
// decode la reponse  à IDENT
extern USHORT DevioWITDecodeRepACCES(PVOID pRequest,PSZ pszPDUReceive,USHORT usLenPDUReceive, PDEVIO_EQUIP_WIT pCtxEq);
// formate la commade (Générale)
extern USHORT DevioWITEncodeRequest(PVOID pRequest,USHORT usRid ,PSZ pszPDUSend,PUSHORT usLenPDUSend,PDEVIO_EQUIP_WIT pCtxEq);
// decode la reponse (Générale)
extern USHORT DevioWITDecodeRequest(PVOID pRequest,USHORT usRid,PSZ pszPDUReceive,USHORT usLenPDUReceive,PDEVIO_EQUIP_WIT pCtxEq);

// decode la reponse à la mise à l'heure
extern USHORT DevioWITDecodeRepDate(PVOID pRequest,PSZ pszPDUReceive,USHORT usLenPDUReceive,PDEVIO_EQUIP_WIT pCtxEq);

// formate la demande de mise à l'heure
extern USHORT DevioWITEncodeWriteDate(PVOID pRequest,PSZ pszPDUSend,PUSHORT usLenPDUSend,PDEVIO_EQUIP_WIT pCtxEq);


extern USHORT DevioWITEncodeRequestHisto(PVOID pRequest,USHORT usRid ,PSZ pszPDUSend,PUSHORT usLenPDUSend,PDEVIO_EQUIP_WIT pCtxEq);

// Action Automates
extern INT	ActIllegal(PVOID);
extern INT  ActEmpileRequest(PVOID);
extern INT  ActEmpileRequestPrio(PVOID);
extern INT	ActEmetIDENT(PVOID);
extern INT	ActNackRequest(PVOID);
extern INT	ActNackIDENTCNX(PVOID);
extern INT  ActEmetACCES(PVOID);
extern INT  ActRepACCES(PVOID);
extern INT  ActNackACCESCNX(PVOID);
extern INT  ActEmetCmdRequest(PVOID);
extern INT  Acttransition(PVOID);
extern INT  ActtransitionSimple(PVOID);
extern INT	ActDCNX(PVOID);
extern INT	ActNackRequestEq(PVOID);
extern INT	ActRetry(PVOID);
extern INT	ActRepCMD(PVOID);
extern INT	ActNackRepCMD(PVOID);
extern INT	ActRepDate(PVOID);
extern INT	ActNackDate(PVOID);

extern INT	ActEmetDiscoveryRef(PVOID);
extern INT	ActEmetDiscoveryRess(PVOID);
extern INT	ActEmetDiscoveryEtat(PVOID);
extern INT	ActEmetDiscoveryTrace(PVOID);
extern INT	ActRepDiscoveryRef(PVOID);
extern INT	ActRepDiscoveryRess(PVOID);
extern INT	ActRepDiscoveryEtat(PVOID);
extern INT	ActRepDiscoveryTrace(PVOID);
extern INT	ActAckDiscovery(PVOID);

extern INT	ActEmetProgHorPE(PVOID);
extern INT	ActEmetProgHorPB(PVOID);
extern INT	ActRepProgHorPE(PVOID);
extern INT	ActRepProgHorPB(PVOID);
extern INT	ActAckProgHor(PVOID);


extern INT  ActDepileRequest(PVOID);
extern INT  ActEmetFirstHisto(PVOID);
extern INT  ActEmetNextHisto(PVOID);
extern INT  ActRepHisto(PVOID);
extern INT  ActEmetAckHisto(PVOID);
extern INT  ActRepAckHisto(PVOID);
extern INT  ActNotRepAckHisto(PVOID);
extern INT  ActNackCNX(PVOID);

extern INT ActEmetQueryTypeT(PVOID);


extern BOOL bScreenMSG;


// automate d'état de la lecture
DEVIO_STATEMACHINE_TRANSITIONS Transitions[MAX_ETATS * MAX_EVTS] =
{
	//Etat de départ : ATT_NEUTRE							
	{ATT_REP_IDENT	,	 ActEmetIDENT		 },		//EVT_CMD_CNX,									
	{ATT_NEUTRE		,	 ActNackRequest		 },		//EVT_CMD_REQUEST,				
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_REPONSE,						
	{ATT_NEUTRE		,	 Acttransition		 },		//EVT_CNX_NOT_OK,
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_TRAME_ERROR	
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_TIMEOUT,				
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_MAX_RETRY, 
	{ATT_NEUTRE		,	 ActNackRequestEq	 },		//EVT_CMD_DCNX,
	{ATT_NEUTRE		,	 ActNackRequest		 },		//EVT_DIS_START,				
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_DIS_RESS,				
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_DIS_ETAT,				
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_DIS_TRACE,				
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_DIS_END,				
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_DIS_NOT_OK,				
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_FILE_START,				
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_FILE_PE,				
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_FILE_PB,				
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_FILE_END,				
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_FILE_NOT_OK,
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_FIRST_HISTO,
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_NEXT_HISTO,
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_ENCODE_ERROR
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_SEND_ACK_HISTO
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_QUERY_TYPE_T

	//Etat de départ : ATT_REP_IDENT							
	{ATT_REP_IDENT	,	 ActEmpileRequestPrio },		//EVT_CMD_CNX,								
	{ATT_REP_IDENT	,	 ActEmpileRequest	  },		//EVT_CMD_REQUEST,				
	{ATT_REP_ACCES	,	 ActEmetACCES		  }, 		//EVT_REPONSE,						
	{ATT_NEUTRE		,	 Acttransition		  },		//EVT_CNX_NOT_OK,
	{ATT_REP_IDENT	,	 ActRetry			  },		//EVT_TRAME_ERROR			
	{ATT_REP_IDENT	,	 ActRetry			  },		//EVT_TIMEOUT,				
	{ATT_NEUTRE		,	 ActNackIDENTCNX	  },		//EVT_MAX_RETRY, 
	{ATT_REP_IDENT	,	 ActEmpileRequestPrio },		//EVT_CMD_DCNX,
	{ATT_REP_IDENT	,	 ActEmpileRequest	  },		//EVT_DIS_START,				
	{ATT_REP_IDENT	,	 ActIllegal			  },		//EVT_DIS_RESS,				
	{ATT_REP_IDENT	,	 ActIllegal			  },		//EVT_DIS_ETAT,				
	{ATT_REP_IDENT	,	 ActIllegal			  },		//EVT_DIS_TRACE,				
	{ATT_REP_IDENT	,	 ActIllegal			  },		//EVT_DIS_END,				
	{ATT_REP_IDENT	,	 ActIllegal			  },		//EVT_DIS_NOT_OK,				
	{ATT_REP_IDENT	,	 ActIllegal			  },		//EVT_FILE_START,				
	{ATT_REP_IDENT	,	 ActIllegal			  },		//EVT_FILE_PE,				
	{ATT_REP_IDENT	,	 ActIllegal			  },		//EVT_FILE_PB,				
	{ATT_REP_IDENT	,	 ActIllegal			  },		//EVT_FILE_END,				
	{ATT_REP_IDENT	,	 ActIllegal			  },		//EVT_FILE_NOT_OK,
	{ATT_REP_IDENT	,	 ActEmpileRequest	  },			//EVT_FIRST_HISTO,
	{ATT_REP_IDENT	,	 ActIllegal			  },			//EVT_NEXT_HISTO,
	{ATT_REP_IDENT	,	 ActIllegal			 },		//EVT_ENCODE_ERROR
	{ATT_REP_IDENT	,	 ActIllegal			 },		//EVT_SEND_ACK_HISTO
	{ATT_REP_IDENT		,	 ActEmpileRequest			 },		//EVT_QUERY_TYPE_T

	//Etat de départ : ATT_REP_ACCES							
	{ATT_REP_ACCES	,	 ActEmpileRequestPrio },		//EVT_CMD_CNX,								
	{ATT_REP_ACCES	,	 ActEmpileRequest	  },		//EVT_CMD_REQUEST,				
	{ATT_REP_DATE	,	 ActRepACCES		  }, 		//EVT_REPONSE,		// 	Modif CF 10/12/07	ATT_REP_DATE remplace ATT_CONNECTE	
	{ATT_NEUTRE		,	 Acttransition		  },		//EVT_CNX_NOT_OK,
	{ATT_REP_ACCES	,	 ActRetry			  },		//EVT_TRAME_ERROR			
	{ATT_REP_ACCES	,	 ActRetry			  },		//EVT_TIMEOUT,				
	{ATT_NEUTRE		,	 ActNackACCESCNX	  },		//EVT_MAX_RETRY, 
	{ATT_REP_ACCES	,	 ActEmpileRequestPrio },		//EVT_CMD_DCNX,
	{ATT_REP_ACCES	,	 ActEmpileRequest	  },		//EVT_DIS_START,				
	{ATT_REP_ACCES	,	 ActIllegal			  },		//EVT_DIS_RESS,				
	{ATT_REP_ACCES	,	 ActIllegal			  },		//EVT_DIS_ETAT,				
	{ATT_REP_ACCES	,	 ActIllegal			  },		//EVT_DIS_TRACE,				
	{ATT_REP_ACCES	,	 ActIllegal			  },		//EVT_DIS_END,				
	{ATT_REP_ACCES	,	 ActIllegal			  },		//EVT_DIS_NOT_OK,				
	{ATT_REP_ACCES	,	 ActIllegal			  },		//EVT_FILE_START,				
	{ATT_REP_ACCES	,	 ActIllegal			  },		//EVT_FILE_PE,				
	{ATT_REP_ACCES	,	 ActIllegal			  },		//EVT_FILE_PB,				
	{ATT_REP_ACCES	,	 ActIllegal			  },		//EVT_FILE_END,				
	{ATT_REP_ACCES	,	 ActIllegal			  },		//EVT_FILE_NOT_OK,
	{ATT_REP_ACCES	,	 ActEmpileRequest	  },			//EVT_FIRST_HISTO,
	{ATT_REP_ACCES	,	 ActIllegal			  },			//EVT_NEXT_HISTO,
	{ATT_REP_ACCES		,	 ActIllegal			 },		//EVT_ENCODE_ERROR
	{ATT_REP_ACCES		,	 ActIllegal			 },		//EVT_SEND_ACK_HISTO
	{ATT_REP_ACCES		,	 ActEmpileRequest			 },		//EVT_QUERY_TYPE_T

	//Etat de départ : ATT_REP_DATE					// Ajout CF 10/12/07							
	{ATT_REP_DATE	,	 ActEmpileRequestPrio },		//EVT_CMD_CNX,								
	{ATT_REP_DATE	,	 ActEmpileRequest	  },		//EVT_CMD_REQUEST,	 			
	{ATT_CONNECTE	,	 ActRepDate			  }, 		//EVT_REPONSE,						
	{ATT_NEUTRE		,	 Acttransition		  },		//EVT_CNX_NOT_OK,
	{ATT_REP_DATE	,	 ActRetry			  },		//EVT_TRAME_ERROR			
	{ATT_REP_DATE	,	 ActRetry			  },		//EVT_TIMEOUT,				
	{ATT_CONNECTE	,	 ActNackDate		  },		//EVT_MAX_RETRY, 
	{ATT_REP_DATE	,	 ActEmpileRequestPrio },		//EVT_CMD_DCNX,
	{ATT_REP_DATE	,	 ActEmpileRequest	  },		//EVT_DIS_START,				
	{ATT_REP_DATE	,	 ActIllegal			  },		//EVT_DIS_RESS,				
	{ATT_REP_DATE	,	 ActIllegal			  },		//EVT_DIS_ETAT,				
	{ATT_REP_DATE	,	 ActIllegal			  },		//EVT_DIS_TRACE,				
	{ATT_REP_DATE	,	 ActIllegal			  },		//EVT_DIS_END,				
	{ATT_REP_DATE	,	 ActIllegal			  },		//EVT_DIS_NOT_OK,				
	{ATT_REP_DATE	,	 ActIllegal			  },		//EVT_FILE_START,				
	{ATT_REP_DATE	,	 ActIllegal			  },		//EVT_FILE_PE,				
	{ATT_REP_DATE	,	 ActIllegal			  },		//EVT_FILE_PB,				
	{ATT_REP_DATE	,	 ActIllegal			  },		//EVT_FILE_END,				
	{ATT_REP_DATE	,	 ActIllegal			  },		//EVT_FILE_NOT_OK,
	{ATT_REP_DATE	,	 ActEmpileRequest	  },			//EVT_FIRST_HISTO,
	{ATT_REP_DATE	,	 ActIllegal			  },			//EVT_NEXT_HISTO,
	{ATT_REP_DATE		,	 ActIllegal			 },		//EVT_ENCODE_ERROR
	{ATT_REP_DATE		,	 ActIllegal			 },		//EVT_SEND_ACK_HISTO
	{ATT_REP_DATE		,	 ActEmpileRequest			 },		//EVT_QUERY_TYPE_T

	//Etat de départ : ATT_CONNECTE						
	{ATT_REP_IDENT	,	 ActEmetIDENT		  },		//EVT_CMD_CNX,									
	{ATT_REP_REQUEST,	 ActEmetCmdRequest	  },		//EVT_CMD_REQUEST,				
	{ATT_CONNECTE	,	 ActIllegal			  }, 		//EVT_REPONSE,						
	{ATT_NEUTRE		,	 Acttransition		  },		//EVT_CNX_NOT_OK,
	{ATT_CONNECTE	,	 ActIllegal			  },		//EVT_TRAME_ERROR			
	{ATT_CONNECTE	,	 ActIllegal			  },		//EVT_TIMEOUT,				
	{ATT_CONNECTE	,	 ActIllegal			  },		//EVT_MAX_RETRY, 
	{ATT_NEUTRE		,	 ActDCNX			  },		//EVT_CMD_DCNX,
	{ATT_REP_DIS_REF,	 ActEmetDiscoveryRef  },		//EVT_DIS_START,				
	{ATT_CONNECTE	,	 ActIllegal			  },		//EVT_DIS_RESS,				
	{ATT_CONNECTE	,	 ActIllegal			  },		//EVT_DIS_ETAT,				
	{ATT_CONNECTE	,	 ActIllegal			  },		//EVT_DIS_TRACE,				
	{ATT_CONNECTE	,	 ActIllegal			  },		//EVT_DIS_END,				
	{ATT_CONNECTE	,	 ActIllegal			  },		//EVT_DIS_NOT_OK,				
	{ATT_REP_DIS_REF,	 ActEmetDiscoveryRef  },		//EVT_FILE_START,				
	{ATT_CONNECTE	,	 ActIllegal			  },		//EVT_FILE_PE,				
	{ATT_CONNECTE	,	 ActIllegal			  },		//EVT_FILE_PB,				
	{ATT_CONNECTE	,	 ActIllegal			  },		//EVT_FILE_END,				
	{ATT_CONNECTE	,	 ActIllegal			  },		//EVT_FILE_NOT_OK,
	{ATT_FIN_HISTO	,	 ActEmetFirstHisto	  },			//EVT_FIRST_HISTO,
	{ATT_FIN_HISTO	,	 ActEmetNextHisto	  },			//EVT_NEXT_HISTO,
	{ATT_CONNECTE		,	 ActIllegal			 },		//EVT_ENCODE_ERROR
	{ATT_ACK_HISTO		,	ActEmetAckHisto		 },		//EVT_SEND_ACK_HISTO
	{ATT_REP_TYPE_T		, ActEmetQueryTypeT			 },		//EVT_QUERY_TYPE_T

	//Etat de départ :ATT_REP_REQUEST
	{ATT_REP_REQUEST,	 ActEmpileRequestPrio },		//EVT_CMD_CNX,									
	{ATT_REP_REQUEST,	 ActEmpileRequest	  },		//EVT_CMD_REQUEST,				
	{ATT_CONNECTE	,	 ActRepCMD			  }, 		//EVT_REPONSE,						
	{ATT_NEUTRE		,	 Acttransition		  },		//EVT_CNX_NOT_OK,
	{ATT_REP_REQUEST,	 ActRetry			  },		//EVT_TRAME_ERROR			
	{ATT_REP_REQUEST,	 ActRetry			  },		//EVT_TIMEOUT,				
	{ATT_CONNECTE  ,	 ActNackRepCMD		  },		//EVT_MAX_RETRY, 
	{ATT_REP_REQUEST,	 ActEmpileRequestPrio },		//EVT_CMD_DCNX,	      
	{ATT_REP_REQUEST,	 ActEmpileRequest	  },		//EVT_DIS_START,				
	{ATT_REP_REQUEST,	 ActIllegal			  },		//EVT_DIS_RESS,				
	{ATT_REP_REQUEST,	 ActIllegal			  },		//EVT_DIS_ETAT,				
	{ATT_REP_REQUEST,	 ActIllegal			  },		//EVT_DIS_TRACE,				
	{ATT_REP_REQUEST,	 ActIllegal			  },		//EVT_DIS_END,				
	{ATT_REP_REQUEST,	 ActIllegal			  },		//EVT_DIS_NOT_OK,
//JR on empile les requetes file			
	{ATT_REP_REQUEST,	 ActEmpileRequest			  },		//EVT_FILE_START				
	{ATT_REP_REQUEST,	 ActIllegal			  },		//EVT_FILE_PE,				
	{ATT_REP_REQUEST,	 ActIllegal			  },		//EVT_FILE_PB,				
	{ATT_REP_REQUEST,	 ActIllegal			  },		//EVT_FILE_END,				
	{ATT_REP_REQUEST,	 ActIllegal			  },		//EVT_FILE_NOT_OK,
	{ATT_REP_REQUEST	,	 ActEmpileRequest	  },			//EVT_FIRST_HISTO,
	{ATT_REP_REQUEST	,	 ActIllegal			  },			//EVT_NEXT_HISTO,
	{ATT_CONNECTE		,	 ActDepileRequest			 },		//EVT_ENCODE_ERROR
	{ATT_REP_REQUEST	,	ActIllegal		 },		//EVT_SEND_ACK_HISTO
	{ATT_REP_REQUEST		,	 ActEmpileRequest			 },		//EVT_QUERY_TYPE_T

	


	//Etat de départ :ATT_REP_DIS_REF
	{ATT_REP_DIS_REF,	 ActEmpileRequestPrio },		//EVT_CMD_CNX,									
	{ATT_REP_DIS_REF,	 ActEmpileRequest	  },		//EVT_CMD_REQUEST,				
	{ATT_REP_DIS_REF,	 ActRepDiscoveryRef	  }, 		//EVT_REPONSE,						
	{ATT_NEUTRE		,	 Acttransition		  },		//EVT_CNX_NOT_OK,
	{ATT_REP_DIS_REF,	 ActRetry			  },		//EVT_TRAME_ERROR			
	{ATT_REP_DIS_REF,	 ActRetry			  },		//EVT_TIMEOUT,				
	{ATT_CONNECTE  ,	 ActNackRepCMD		  },		//EVT_MAX_RETRY,
	{ATT_REP_DIS_REF,	 ActEmpileRequestPrio },		//EVT_CMD_DCNX,	      
	{ATT_REP_DIS_REF,	 ActEmpileRequest	  },		//EVT_DIS_START,				
	{ATT_REP_DIS_RESS,	 ActEmetDiscoveryRess },		//EVT_DIS_RESS,				
	{ATT_REP_DIS_REF,	 ActIllegal			  },		//EVT_DIS_ETAT,				
	{ATT_REP_DIS_REF,	 ActIllegal			  },		//EVT_DIS_TRACE,				
	{ATT_REP_DIS_REF,	 ActIllegal			  },		//EVT_DIS_END,				
	{ATT_CONNECTE,		 ActtransitionSimple		  },		//EVT_DIS_NOT_OK,				
	{ATT_REP_DIS_REF,	 ActEmpileRequest	  },		//EVT_FILE_START,				
	{ATT_REP_FILE_PE,	 ActEmetProgHorPE	  },		//EVT_FILE_PE,				
	{ATT_REP_DIS_REF,	 ActIllegal			  },		//EVT_FILE_PB,				
	{ATT_REP_DIS_REF,	 ActIllegal			  },		//EVT_FILE_END,				
	{ATT_CONNECTE	,	 ActtransitionSimple  },		//EVT_FILE_NOT_OK,		//AFAIRE	ActNackRepProgHor	
	{ATT_REP_DIS_REF	,	 ActEmpileRequest	  },			//EVT_FIRST_HISTO,
	{ATT_REP_DIS_REF	,	 ActIllegal			  },			//EVT_NEXT_HISTO,
	{ATT_CONNECTE		,	 ActDepileRequest			 },		//EVT_ENCODE_ERROR
	{ATT_REP_DIS_REF	,	ActIllegal		 },		//EVT_SEND_ACK_HISTO
	{ATT_REP_DIS_REF		,	 ActEmpileRequest			 },		//EVT_QUERY_TYPE_T

	
	//Etat de départ :ATT_REP_DIS_RESS
	{ATT_REP_DIS_RESS,	 ActEmpileRequestPrio },		//EVT_CMD_CNX,									
	{ATT_REP_DIS_RESS,	 ActEmpileRequest	  },		//EVT_CMD_REQUEST,				
	{ATT_REP_DIS_REF,	 ActRepDiscoveryRess  }, 		//EVT_REPONSE,						
	{ATT_NEUTRE		,	 Acttransition		  },		//EVT_CNX_NOT_OK,
	{ATT_REP_DIS_RESS,	 ActRetry			  },		//EVT_TRAME_ERROR			
	{ATT_REP_DIS_RESS,	 ActRetry			  },		//EVT_TIMEOUT,				
	{ATT_CONNECTE  ,	 ActNackRepCMD		  },		//EVT_MAX_RETRY,
	{ATT_REP_DIS_RESS,	 ActEmpileRequestPrio },		//EVT_CMD_DCNX,	      
	{ATT_REP_DIS_RESS,	 ActEmpileRequest	  },		//EVT_DIS_START,				
	{ATT_REP_DIS_RESS,	 ActIllegal			  },		//EVT_DIS_RESS,				
	{ATT_REP_DIS_ETAT,	 ActEmetDiscoveryEtat },		//EVT_DIS_ETAT,			
	{ATT_REP_DIS_RESS,	 ActIllegal			  },		//EVT_DIS_TRACE,				
	{ATT_REP_DIS_RESS,	 ActIllegal			  },		//EVT_DIS_END,				
	{ATT_CONNECTE,		 ActtransitionSimple		  },		//EVT_DIS_NOT_OK,				
	{ATT_REP_DIS_RESS,	 ActEmpileRequest			  },		//EVT_FILE_START,				
	{ATT_REP_DIS_RESS,	 ActIllegal			  },		//EVT_FILE_PE,				
	{ATT_REP_DIS_RESS,	 ActIllegal			  },		//EVT_FILE_PB,				
	{ATT_REP_DIS_RESS,	 ActIllegal			  },		//EVT_FILE_END,				
	{ATT_REP_DIS_RESS,	 ActIllegal			  },		//EVT_FILE_NOT_OK,
	{ATT_REP_DIS_RESS	,	 ActEmpileRequest	  },			//EVT_FIRST_HISTO,
	{ATT_REP_DIS_RESS	,	 ActIllegal			  },			//EVT_NEXT_HISTO,
	{ATT_CONNECTE		,	 ActDepileRequest			 },		//EVT_ENCODE_ERROR
	{ATT_REP_DIS_RESS	,	ActIllegal		 },		//EVT_SEND_ACK_HISTO
	{ATT_REP_DIS_RESS		,	 ActEmpileRequest			 },		//EVT_QUERY_TYPE_T


	//Etat de départ :ATT_REP_DIS_ETAT
	{ATT_REP_DIS_ETAT,	 ActEmpileRequestPrio },		//EVT_CMD_CNX,									
	{ATT_REP_DIS_ETAT,	 ActEmpileRequest	  },		//EVT_CMD_REQUEST,				
	{ATT_REP_DIS_RESS,	 ActRepDiscoveryEtat  }, 		//EVT_REPONSE,						
	{ATT_NEUTRE		,	 Acttransition		  },		//EVT_CNX_NOT_OK,
	{ATT_REP_DIS_ETAT,	 ActRetry			  },		//EVT_TRAME_ERROR			
	{ATT_REP_DIS_ETAT,	 ActRetry			  },		//EVT_TIMEOUT,				
	{ATT_CONNECTE  ,	 ActNackRepCMD		  },		//EVT_MAX_RETRY,
	{ATT_REP_DIS_ETAT,	 ActEmpileRequestPrio },		//EVT_CMD_DCNX,	      
	{ATT_REP_DIS_ETAT,	 ActEmpileRequest	  },		//EVT_DIS_START,				
	{ATT_REP_DIS_ETAT,	 ActIllegal			  },		//EVT_DIS_RESS,				
	{ATT_REP_DIS_ETAT,	 ActIllegal			  },		//EVT_DIS_ETAT,					
	{ATT_REP_DIS_TRACE,	 ActEmetDiscoveryTrace},		//EVT_DIS_TRACE,				
	{ATT_REP_DIS_ETAT,	 ActIllegal			  },		//EVT_DIS_END,				
	{ATT_CONNECTE,		 ActtransitionSimple		  },		//EVT_DIS_NOT_OK,				
	{ATT_REP_DIS_ETAT,	 ActEmpileRequest			  },		//EVT_FILE_START,				
	{ATT_REP_DIS_ETAT,	 ActIllegal			  },		//EVT_FILE_PE,				
	{ATT_REP_DIS_ETAT,	 ActIllegal			  },		//EVT_FILE_PB,				
	{ATT_REP_DIS_ETAT,	 ActIllegal			  },		//EVT_FILE_END,				
	{ATT_REP_DIS_ETAT,	 ActIllegal			  },		//EVT_FILE_NOT_OK,
	{ATT_REP_DIS_ETAT	,	 ActEmpileRequest	  },			//EVT_FIRST_HISTO,
	{ATT_REP_DIS_ETAT	,	 ActIllegal			  },			//EVT_NEXT_HISTO,
	{ATT_CONNECTE		,	 ActDepileRequest			 },		//EVT_ENCODE_ERROR	
	{ATT_REP_DIS_ETAT	,	ActIllegal		 },		//EVT_SEND_ACK_HISTO
	{ATT_REP_DIS_ETAT		,	 ActEmpileRequest			 },		//EVT_QUERY_TYPE_T


	//Etat de départ :ATT_REP_DIS_TRACE
	{ATT_REP_DIS_TRACE,	 ActEmpileRequestPrio },		//EVT_CMD_CNX,									
	{ATT_REP_DIS_TRACE,	 ActEmpileRequest	  },		//EVT_CMD_REQUEST,				
	{ATT_REP_DIS_ETAT,	 ActRepDiscoveryTrace }, 		//EVT_REPONSE,						
	{ATT_NEUTRE		,	 Acttransition		  },		//EVT_CNX_NOT_OK,
	{ATT_REP_DIS_TRACE,	 ActRetry			  },		//EVT_TRAME_ERROR			
	{ATT_REP_DIS_TRACE,	 ActRetry			  },		//EVT_TIMEOUT,				
	{ATT_CONNECTE  ,	 ActNackRepCMD		  },		//EVT_MAX_RETRY,
	{ATT_REP_DIS_TRACE,	 ActEmpileRequestPrio },		//EVT_CMD_DCNX,	      
	{ATT_REP_DIS_TRACE,	 ActEmpileRequest	  },		//EVT_DIS_START,				
	{ATT_REP_DIS_TRACE,	 ActIllegal			  },		//EVT_DIS_RESS,				
	{ATT_REP_DIS_TRACE,	 ActIllegal			  },		//EVT_DIS_ETAT,				
	{ATT_REP_DIS_TRACE,	 ActIllegal			  },		//EVT_DIS_TRACE,				
	{ATT_CONNECTE,		 ActAckDiscovery	  },		//EVT_DIS_END,				
	{ATT_CONNECTE,		 ActtransitionSimple		  },		//EVT_DIS_NOT_OK,				
	{ATT_REP_DIS_TRACE,	 ActEmpileRequest			  },		//EVT_FILE_START,				
	{ATT_REP_DIS_TRACE,	 ActIllegal			  },		//EVT_FILE_PE,				
	{ATT_REP_DIS_TRACE,	 ActIllegal			  },		//EVT_FILE_PB,				
	{ATT_REP_DIS_TRACE,	 ActIllegal			  },		//EVT_FILE_END,				
	{ATT_REP_DIS_TRACE,	 ActIllegal			  },		//EVT_FILE_NOT_OK,
	{ATT_REP_DIS_TRACE	,	 ActEmpileRequest	  },			//EVT_FIRST_HISTO,
	{ATT_REP_DIS_TRACE	,	 ActIllegal			  },			//EVT_NEXT_HISTO,
	{ATT_CONNECTE		,	 ActDepileRequest			 },		//EVT_ENCODE_ERROR
	{ATT_REP_DIS_TRACE	,	ActIllegal		 },		//EVT_SEND_ACK_HISTO
	{ATT_REP_DIS_TRACE		,	 ActEmpileRequest			 },		//EVT_QUERY_TYPE_T

	//Etat de départ :ATT_REP_FILE_PE
	{ATT_REP_FILE_PE,	 ActEmpileRequestPrio },		//EVT_CMD_CNX,									
	{ATT_REP_FILE_PE,	 ActEmpileRequest	  },		//EVT_CMD_REQUEST,				
	{ATT_REP_DIS_REF,	 ActRepProgHorPE	  }, 		//EVT_REPONSE,						
	{ATT_NEUTRE		,	 Acttransition		  },		//EVT_CNX_NOT_OK,
	{ATT_REP_FILE_PE,	 ActRetry			  },		//EVT_TRAME_ERROR			
	{ATT_REP_FILE_PE,	 ActRetry			  },		//EVT_TIMEOUT,				
	{ATT_CONNECTE  ,	 ActNackRepCMD		  },		//EVT_MAX_RETRY,
	{ATT_REP_FILE_PE,	 ActEmpileRequestPrio },		//EVT_CMD_DCNX,	      
	{ATT_REP_FILE_PE,	 ActEmpileRequest	  },		//EVT_DIS_START,				
	{ATT_REP_FILE_PE,	 ActIllegal			  },		//EVT_DIS_RESS,				
	{ATT_REP_FILE_PE,	 ActIllegal			  },		//EVT_DIS_ETAT,			
	{ATT_REP_FILE_PE,	 ActIllegal			  },		//EVT_DIS_TRACE,				
	{ATT_REP_FILE_PE,	 ActIllegal			  },		//EVT_DIS_END,				
	{ATT_CONNECTE,		 ActtransitionSimple		  },		//EVT_DIS_NOT_OK,				
	{ATT_REP_FILE_PE,	 ActEmpileRequest			  },		//EVT_FILE_START,				
	{ATT_REP_FILE_PE,	 ActIllegal			  },		//EVT_FILE_PE,				
	{ATT_REP_FILE_PB,	 ActEmetProgHorPB	  },		//EVT_FILE_PB,				
	{ATT_REP_FILE_PE,	 ActIllegal			  },		//EVT_FILE_END,
	//JR si ecriture planning receive NACK			
	{ATT_CONNECTE,	 ActtransitionSimple		  },		//EVT_FILE_NOT_OK,
	{ATT_REP_FILE_PE	,	 ActEmpileRequest	  },			//EVT_FIRST_HISTO,
	{ATT_REP_FILE_PE	,	 ActIllegal			  },			//EVT_NEXT_HISTO,
	{ATT_CONNECTE		,	 ActDepileRequest			 },		//EVT_ENCODE_ERROR
	{ATT_REP_FILE_PE	,	ActIllegal		 },		//EVT_SEND_ACK_HISTO
	{ATT_REP_FILE_PE		,	 ActEmpileRequest			 },		//EVT_QUERY_TYPE_T


	//Etat de départ :ATT_REP_FILE_PB
	{ATT_REP_FILE_PB,	 ActEmpileRequestPrio },		//EVT_CMD_CNX,									
	{ATT_REP_FILE_PB,	 ActEmpileRequest	  },		//EVT_CMD_REQUEST,				
	{ATT_REP_FILE_PE,	 ActRepProgHorPB	  }, 		//EVT_REPONSE,						
	{ATT_NEUTRE		,	 Acttransition		  },		//EVT_CNX_NOT_OK,
	{ATT_REP_FILE_PB,	 ActRetry			  },		//EVT_TRAME_ERROR			
	{ATT_REP_FILE_PB,	 ActRetry			  },		//EVT_TIMEOUT,				
	{ATT_CONNECTE  ,	 ActNackRepCMD		  },		//EVT_MAX_RETRY,
	{ATT_REP_FILE_PB,	 ActEmpileRequestPrio },		//EVT_CMD_DCNX,	      
	{ATT_REP_FILE_PB,	 ActEmpileRequest	  },		//EVT_DIS_START,				
	{ATT_REP_FILE_PB,	 ActIllegal			  },		//EVT_DIS_RESS,				
	{ATT_REP_FILE_PB,	 ActIllegal			  },		//EVT_DIS_ETAT,			
	{ATT_REP_FILE_PB,	 ActIllegal			  },		//EVT_DIS_TRACE,				
	{ATT_REP_FILE_PB,	 ActIllegal			  },		//EVT_DIS_END,				
	{ATT_CONNECTE,		 ActIllegal			  },		//EVT_DIS_NOT_OK,				
	{ATT_REP_FILE_PB,	 ActEmpileRequest	  },		//EVT_FILE_START,				
	{ATT_REP_FILE_PB,	 ActIllegal			  },		//EVT_FILE_PE,				
	{ATT_REP_FILE_PB,	 ActIllegal			  },		//EVT_FILE_PB,				
	{ATT_CONNECTE,		 ActAckProgHor		  },		//EVT_FILE_END,				
	{ATT_CONNECTE,		 ActtransitionSimple		  },		//EVT_FILE_NOT_OK,
	{ATT_REP_FILE_PB	,	 ActEmpileRequest	  },			//EVT_FIRST_HISTO,
	{ATT_REP_FILE_PB	,	 ActIllegal			  },			//EVT_NEXT_HISTO,
	{ATT_CONNECTE		,	 ActDepileRequest			 },		//EVT_ENCODE_ERROR
	{ATT_REP_FILE_PB	,	ActIllegal		 },		//EVT_SEND_ACK_HISTO
	{ATT_REP_FILE_PB		,	 ActEmpileRequest			 },		//EVT_QUERY_TYPE_T

	//Etat de départ :ATT_FIN_HISTO
	{ATT_FIN_HISTO,	 ActEmpileRequestPrio },		//EVT_CMD_CNX,									
	{ATT_FIN_HISTO,	 ActEmpileRequest	  },		//EVT_CMD_REQUEST,				
	{ATT_CONNECTE,	 ActRepHisto	  }, 		//EVT_REPONSE,						
	{ATT_NEUTRE		,	 Acttransition		  },		//EVT_CNX_NOT_OK,
	{ATT_FIN_HISTO,	 ActRetry			  },		//EVT_TRAME_ERROR			
	{ATT_FIN_HISTO,	 ActRetry			  },		//EVT_TIMEOUT,				
	{ATT_CONNECTE  ,	 ActNackRepCMD		  },		//EVT_MAX_RETRY,
	{ATT_FIN_HISTO ,	 ActEmpileRequestPrio },		//EVT_CMD_DCNX,	      
	{ATT_FIN_HISTO,	 ActEmpileRequest	  },		//EVT_DIS_START,				
	{ATT_FIN_HISTO,	 ActIllegal			  },		//EVT_DIS_RESS,				
	{ATT_FIN_HISTO,	 ActIllegal			  },		//EVT_DIS_ETAT,			
	{ATT_FIN_HISTO,	 ActIllegal			  },		//EVT_DIS_TRACE,				
	{ATT_FIN_HISTO,	 ActIllegal			  },		//EVT_DIS_END,				
	{ATT_FIN_HISTO,		 ActIllegal			  },		//EVT_DIS_NOT_OK,				
	{ATT_FIN_HISTO,	 ActEmpileRequest	  },		//EVT_FILE_START,				
	{ATT_FIN_HISTO,	 ActIllegal			  },		//EVT_FILE_PE,				
	{ATT_FIN_HISTO,	 ActIllegal			  },		//EVT_FILE_PB,				
	{ATT_FIN_HISTO,		 ActIllegal		  },		//EVT_FILE_END,				
	{ATT_FIN_HISTO,		 ActIllegal		  },		//EVT_FILE_NOT_OK,
	{ATT_FIN_HISTO	,	 ActEmpileRequest	  },			//EVT_FIRST_HISTO,
	{ATT_FIN_HISTO	,	 ActIllegal			  },			//EVT_NEXT_HISTO,
	{ATT_CONNECTE		,	 ActDepileRequest			 },		//EVT_ENCODE_ERROR
	{ATT_FIN_HISTO	,	ActIllegal		 },		//EVT_SEND_ACK_HISTO
	{ATT_FIN_HISTO		,	 ActEmpileRequest			 },		//EVT_QUERY_TYPE_T

	//Etat de départ :ATT_ACK_HISTO
	{ATT_ACK_HISTO,	 ActEmpileRequestPrio },		//EVT_CMD_CNX,									
	{ATT_ACK_HISTO,	 ActEmpileRequest	  },		//EVT_CMD_REQUEST,				
	{ATT_CONNECTE,	 ActRepAckHisto	  }, 		//EVT_REPONSE,						
	{ATT_NEUTRE		,	 Acttransition		  },		//EVT_CNX_NOT_OK,
	{ATT_ACK_HISTO,	 ActRetry			  },		//EVT_TRAME_ERROR			
	{ATT_ACK_HISTO,	 ActRetry			  },		//EVT_TIMEOUT,				
	{ATT_CONNECTE  ,	 ActNotRepAckHisto		  },		//EVT_MAX_RETRY,
	{ATT_ACK_HISTO ,	 ActEmpileRequestPrio },		//EVT_CMD_DCNX,	      
	{ATT_ACK_HISTO,	 ActEmpileRequest	  },		//EVT_DIS_START,				
	{ATT_ACK_HISTO,	 ActIllegal			  },		//EVT_DIS_RESS,				
	{ATT_ACK_HISTO,	 ActIllegal			  },		//EVT_DIS_ETAT,			
	{ATT_ACK_HISTO,	 ActIllegal			  },		//EVT_DIS_TRACE,				
	{ATT_ACK_HISTO,	 ActIllegal			  },		//EVT_DIS_END,				
	{ATT_ACK_HISTO,		 ActIllegal			  },		//EVT_DIS_NOT_OK,				
	{ATT_ACK_HISTO,	 ActEmpileRequest	  },		//EVT_FILE_START,				
	{ATT_ACK_HISTO,	 ActIllegal			  },		//EVT_FILE_PE,				
	{ATT_ACK_HISTO,	 ActIllegal			  },		//EVT_FILE_PB,				
	{ATT_ACK_HISTO,		 ActIllegal		  },		//EVT_FILE_END,				
	{ATT_ACK_HISTO,		 ActIllegal		  },		//EVT_FILE_NOT_OK,
	{ATT_ACK_HISTO	,	 ActEmpileRequest	  },			//EVT_FIRST_HISTO,
	{ATT_ACK_HISTO	,	 ActIllegal			  },			//EVT_NEXT_HISTO,
	{ATT_CONNECTE		,	 ActDepileRequest			 },		//EVT_ENCODE_ERROR
	{ATT_ACK_HISTO	,	ActIllegal		 },		//EVT_SEND_ACK_HISTO
	{ATT_ACK_HISTO		,	 ActEmpileRequest			 },		//EVT_QUERY_TYPE_T
	//Etat de départ :ATT_REP_TYPE_T
	{ATT_REP_TYPE_T,	 ActEmpileRequestPrio },		//EVT_CMD_CNX,									
	{ATT_REP_TYPE_T,	 ActEmpileRequest	  },		//EVT_CMD_REQUEST,				
	{ATT_CONNECTE,	 ActRepHisto	  }, 		//EVT_REPONSE,						
	{ATT_NEUTRE		,	 Acttransition		  },		//EVT_CNX_NOT_OK,
	{ATT_REP_TYPE_T,	 ActRetry			  },		//EVT_TRAME_ERROR			
	{ATT_REP_TYPE_T,	 ActRetry			  },		//EVT_TIMEOUT,				
	{ATT_CONNECTE  ,	 ActNackRepCMD		  },		//EVT_MAX_RETRY,
	{ATT_REP_TYPE_T ,	 ActEmpileRequestPrio },		//EVT_CMD_DCNX,	      
	{ATT_REP_TYPE_T,	 ActEmpileRequest	  },		//EVT_DIS_START,				
	{ATT_REP_TYPE_T,	 ActIllegal			  },		//EVT_DIS_RESS,				
	{ATT_REP_TYPE_T,	 ActIllegal			  },		//EVT_DIS_ETAT,			
	{ATT_REP_TYPE_T,	 ActIllegal			  },		//EVT_DIS_TRACE,				
	{ATT_REP_TYPE_T,	 ActIllegal			  },		//EVT_DIS_END,				
	{ATT_REP_TYPE_T,		 ActIllegal			  },		//EVT_DIS_NOT_OK,				
	{ATT_REP_TYPE_T,	 ActEmpileRequest	  },		//EVT_FILE_START,				
	{ATT_REP_TYPE_T,	 ActIllegal			  },		//EVT_FILE_PE,				
	{ATT_REP_TYPE_T,	 ActIllegal			  },		//EVT_FILE_PB,				
	{ATT_REP_TYPE_T,		 ActIllegal		  },		//EVT_FILE_END,				
	{ATT_REP_TYPE_T,		 ActIllegal		  },		//EVT_FILE_NOT_OK,
	{ATT_REP_TYPE_T	,	 ActEmpileRequest	  },			//EVT_FIRST_HISTO,
	{ATT_REP_TYPE_T	,	 ActIllegal			  },			//EVT_NEXT_HISTO,
	{ATT_CONNECTE		,	 ActDepileRequest			 },		//EVT_ENCODE_ERROR
	{ATT_REP_TYPE_T	,	ActIllegal		 },		//EVT_SEND_ACK_HISTO
	{ATT_REP_TYPE_T		,	 ActEmpileRequest			 },		//EVT_QUERY_TYPE_T
	
														
};


PCHAR pszStateString[]={
	"ATT_NEUTRE",		
	"ATT_REP_IDENT",	
	"ATT_REP_ACCES",	
	"ATT_REP_DATE",	
	"ATT_CONNECTE",			
	"ATT_REP_REQUEST",	
	"ATT_REP_DIS_REF",	
	"ATT_REP_DIS_RESS",	
	"ATT_REP_DIS_ETAT",	
	"ATT_REP_DIS_TRACE",
	"ATT_REP_FILE_PE",
	"ATT_REP_FILE_PB",
	"ATT_FIN_HISTO",
	"ATT_ACK_HISTO",
	"ATT_REP_TYPE_T",
};

PCHAR pszEventString[]={
// événements associés à la communication
	"EVT_CMD_CNX",		
	"EVT_CMD_REQUEST",		
	"EVT_REPONSE",
	"EVT_CNX_NOT_OK",			
	"EVT_TRAME_ERROR",		
	"EVT_TIMEOUT",		
	"EVT_MAX_RETRY",		
	"EVT_CMD_DCNX",		
	"EVT_DIS_START",		
	"EVT_DIS_RESS",		
	"EVT_DIS_ETAT",		
	"EVT_DIS_TRACE",		
	"EVT_DIS_END",		
	"EVT_DIS_NOT_OK",		
	"EVT_FILE_START",		
	"EVT_FILE_PE",		
	"EVT_FILE_PB",		
	"EVT_FILE_END",		
	"EVT_FILE_NOT_OK",
	"EVT_FIRST_HISTO",
	"EVT_NEXT_HISTO",
	"EVT_ENCODE_ERROR",
	"EVT_SEND_ACK_HISTO",
	"EVT_QUERY_TYPE_T",
};


INT ActRetry(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment;	
PDEVIO_SRV_READ pReadWriteData;
PDEVIO_SRV_HISTORICAL pHistoData;
PDEVIO_SRV_TIME			psSrvTime;
PDEVIO_SRV_EQUIPMENT_DISCOVERY		pReqEquipmentDiscovery;
PDEVIO_SRV_FILE				pReqEquipmentFile;
USHORT usError;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;
	//ON place dans la file D'ENVOI

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_RED,"\nActRetry(%s) current EQ (%s)retry=%d",
						pCtxEq->achNameStateMachine,
						pCtxEq->aucEquipmentAddress,
						pCtxEq->usCurrentRetry);

//	pCtxEq->usCurrentRetry++;


	switch(pCtxEq->usRid)
	{
	
			case DEVIO_RID_READ_DAYTIME:
			case DEVIO_RID_WRITE_DAYTIME:
				psSrvTime = (PDEVIO_SRV_TIME)pCtxEq->pRequest;
				usError = DevioWitChannelSend(psSrvTime->sHeader.aucChannelInterface,
								psSrvTime->sHeader.aucChannelAddress,
								psSrvTime->aucEquipmentCallAddress,
								pCtxEq->aucEquipmentAddress,
								pCtxEq->ulTimeOut,
								pCtxEq->usLenLPDUSend,
								pCtxEq->abyLPDUSend,
								FALSE,
								pCtxEq->bIncoming);
							
			break;
			case DEVIO_RID_HISTORICAL:
			case DEVIO_RID_UNSOLLICITED_HISTORICAL:
				pHistoData = (PDEVIO_SRV_HISTORICAL) pCtxEq->pRequest;
				usError = DevioWitChannelSend(pHistoData->sHeader.aucChannelInterface,
								pHistoData->sHeader.aucChannelAddress,
								pHistoData->aucEquipmentCallAddress,
								pCtxEq->aucEquipmentAddress,
								pCtxEq->ulTimeOut,
								pCtxEq->usLenLPDUSend,
								pCtxEq->abyLPDUSend,
								FALSE,
								pCtxEq->bIncoming);
			break;
			case DEVIO_RID_EQUIPMENT:
				psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT)pCtxEq->pRequest;
				usError = DevioWitChannelSend(psReqEquipment->sHeader.aucChannelInterface,
								psReqEquipment->sHeader.aucChannelAddress,
								psReqEquipment->sEquipment[0].aucEquipmentCallAddress,
								pCtxEq->aucEquipmentAddress,
								pCtxEq->ulTimeOut,
								pCtxEq->usLenLPDUSend,
								pCtxEq->abyLPDUSend,
								TRUE,
								pCtxEq->bIncoming); // CF 28/08/07 true remplace FALSE pour forcer la séquence W06
			break;
			case DEVIO_RID_DISCOVERY:
				pReqEquipmentDiscovery = (PDEVIO_SRV_EQUIPMENT_DISCOVERY) pCtxEq->pRequest;
				usError = DevioWitChannelSend(pReqEquipmentDiscovery->sHeader.aucChannelInterface,
							pReqEquipmentDiscovery->sHeader.aucChannelAddress,
							pReqEquipmentDiscovery->aucEquipmentCallAddress,
							pCtxEq->aucEquipmentAddress,
							pCtxEq->ulTimeOut,
							pCtxEq->usLenLPDUSend,
							pCtxEq->abyLPDUSend,
							FALSE,
							pCtxEq->bIncoming);
				break;

			case DEVIO_RID_FILE:
				pReqEquipmentFile = (PDEVIO_SRV_FILE) pCtxEq->pRequest;
				usError = DevioWitChannelSend(pReqEquipmentFile->sHeader.aucChannelInterface,
							pReqEquipmentFile->sHeader.aucChannelAddress,
							pReqEquipmentFile->aucEquipmentCallAddress,
							pCtxEq->aucEquipmentAddress,
							pCtxEq->ulTimeOut,
							pCtxEq->usLenLPDUSend,
							pCtxEq->abyLPDUSend,
							FALSE,
							pCtxEq->bIncoming);
				break;

			default: 
				pReadWriteData = (PDEVIO_SRV_READ) pCtxEq->pRequest;
				usError = DevioWitChannelSend(pReadWriteData->sHeader.aucChannelInterface,
								pReadWriteData->sHeader.aucChannelAddress,
								pReadWriteData->aucEquipmentCallAddress,
								pCtxEq->aucEquipmentAddress,
								pCtxEq->ulTimeOut,
								pCtxEq->usLenLPDUSend,
								pCtxEq->abyLPDUSend,
								FALSE,
								pCtxEq->bIncoming);
			break;								
	}
	if(usError)
	{
		iEvt = EVT_MAX_RETRY;
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWitChannelSend return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));
	}
	else
	{
		pCtxEq->usNbRetryInCurrentCnx++;
	}

return(iEvt);
}


INT ActNackRepCMD(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
PDEVIO_SRV_READ pReadWriteData;
PDEVIO_SRV_HISTORICAL pHistoData;
PDEVIO_SRV_TIME			psSrvTime;
PDEVIO_SRV_EQUIPMENT_DISCOVERY psDiscoveryEquipment;
PDEVIO_SRV_FILE		psFileEquipment;
USHORT usCmp;
USHORT usErreur;
_DEVIO_PSTRUCT						psDevIODBStruct;
_DEVIO_EQUIPMENT					sDevIOEquipment;


	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_RED,"\nActNackRepCMD(%s) ",pCtxEq->achNameStateMachine);

	switch(pCtxEq->usRid)
	{
			case DEVIO_RID_READ :
			case DEVIO_RID_WRITE : 
				pReadWriteData = pCtxEq->pRequest;

				for(usCmp = 0; usCmp < pReadWriteData->usNumberOfData;usCmp++ )
				{
						pReadWriteData->sObject[usCmp].usState = DEVIO_MAX_ECHANGES;
				}
			break;
			case DEVIO_RID_HISTORICAL:
			case DEVIO_RID_UNSOLLICITED_HISTORICAL:
				pHistoData = pCtxEq->pRequest;
				
				pHistoData->usState = DEVIO_MAX_ECHANGES;
				// on force
				pCtxEq->usRid = DEVIO_RID_HISTORICAL;
						
			break;
			case DEVIO_RID_READ_DAYTIME:
			case DEVIO_RID_WRITE_DAYTIME:
				psSrvTime = pCtxEq->pRequest;
				
				psSrvTime->usState = DEVIO_MAX_ECHANGES;
						
			break;
			case DEVIO_RID_DISCOVERY:
				psDiscoveryEquipment = pCtxEq->pRequest;
				if(pCtxEq->HandleEquipementDiscovery)
				{
					DevIOStopDiscovery(pCtxEq->HandleEquipementDiscovery,DEVIO_MAX_ECHANGES,0);
				}
				else
				{
					//DDM1966 Quand on n'a pas fait le startdiscovery, on fait pas le stopdiscovery donc impossible de notifier le DEVIO_MAX_ECHANGE à l'AD!
					memset( &sDevIOEquipment, 0, sizeof(sDevIOEquipment) );
					memcpy( sDevIOEquipment.aucAddress, psDiscoveryEquipment->aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT + 1 );
					memcpy( sDevIOEquipment.aucParameters, psDiscoveryEquipment->aucEquipmentParameters, DEVIO_LEN_PARAMETERS + 1 );
					psDevIODBStruct.psEquipment = &sDevIOEquipment;

					usErreur = DevIOStartDiscovery(	  psDiscoveryEquipment, // adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  										
													  DEVIO_EQUIPMENT,		//	
													  psDevIODBStruct, // 
													  0,			// autres paramètres découverts Version
													  NULL, // tableaux des paramètres découverts
													  &pCtxEq->HandleEquipementDiscovery,
													  DEVIO_NO_FLAG);	
					if(!usErreur)
					{
						DevIOStopDiscovery(pCtxEq->HandleEquipementDiscovery,DEVIO_MAX_ECHANGES,0);
					}
				}
				psDiscoveryEquipment->sHeader.sStatus.usEquipment = DEVIO_MAX_ECHANGES;

			break;

			case DEVIO_RID_FILE:
				psFileEquipment = pCtxEq->pRequest;
				psFileEquipment->usState = DEVIO_MAX_ECHANGES;

			break;
	}
//JR	on incrémebnte le compteur d'erreur
	pCtxEq->usCmpMaxRetry++;
	DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
	if(sDevioIEWit.bScreen)
		DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
		// on libère le service puisqu'il est acquitté
	DevIOMemFree(pCtxEq->pRequest);

	iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);
	
	return(iEvt);
}


INT ActNackRequest(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
PDEVIO_SRV_READ pReadWriteData;
PDEVIO_SRV_HISTORICAL pHistoData;
PDEVIO_SRV_TIME			psSrvTime;
PDEVIO_SRV_EQUIPMENT_DISCOVERY		pReqEquipmentDiscovery;
PDEVIO_SRV_FILE				pReqEquipmentFile;
USHORT usCmp;
USHORT usError;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_RED,"\nActNackRequest(%s) ",pCtxEq->achNameStateMachine);
	// on depile la requete
	usError = DevioWITGetRequestInQueue(	pCtxEq,
										   &(pCtxEq->pRequest),
										   &pCtxEq->usRid,
										   &pCtxEq->ulLength,
										   &pCtxEq->usPriority);
	if(!usError)
	{
		switch(pCtxEq->usRid)
		{
				case DEVIO_RID_READ :
				case DEVIO_RID_WRITE : 
					pReadWriteData = pCtxEq->pRequest;

					for(usCmp = 0; usCmp < pReadWriteData->usNumberOfData;usCmp++ )
					{
						if(pReadWriteData->sHeader.usAcces == DEVIO_PERIODIC)
							pReadWriteData->sObject[usCmp].usState = DEVIO_NO_BD_REFRESH;
						else
							pReadWriteData->sObject[usCmp].usState = DEVIO_EQUIPMENT_DISCONNECTION;
					}
				break;
				case DEVIO_RID_HISTORICAL:
				case DEVIO_RID_UNSOLLICITED_HISTORICAL:
					pHistoData = pCtxEq->pRequest;
					if(pHistoData->sHeader.usAcces == DEVIO_PERIODIC)
						pHistoData->usState = DEVIO_NO_BD_REFRESH;
					else
						pHistoData->usState  = DEVIO_EQUIPMENT_DISCONNECTION;
					// on force
					pCtxEq->usRid = DEVIO_RID_HISTORICAL;

				break;
				case DEVIO_RID_READ_DAYTIME:
				case DEVIO_RID_WRITE_DAYTIME:
					psSrvTime = pCtxEq->pRequest;
					if(psSrvTime->sHeader.usAcces == DEVIO_PERIODIC)
						psSrvTime->usState = DEVIO_NO_BD_REFRESH;
					else
						psSrvTime->usState  = DEVIO_EQUIPMENT_DISCONNECTION;
				break;
				case DEVIO_RID_DISCOVERY:
					pReqEquipmentDiscovery = pCtxEq->pRequest;
					// ??
				break;

				case DEVIO_RID_FILE:
					pReqEquipmentFile = pCtxEq->pRequest;
					if(pReqEquipmentFile->sHeader.usAcces == DEVIO_PERIODIC)
						pReqEquipmentFile->usState = DEVIO_NO_BD_REFRESH;
					else
						pReqEquipmentFile->usState  = DEVIO_EQUIPMENT_DISCONNECTION;

				break;
		}

		DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
		if(sDevioIEWit.bScreen)
			DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
		// on libère le service puisqu'il est acquitté
		DevIOMemFree(pCtxEq->pRequest);
	}
	else
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITGetRequestInQueue return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));

	}
	// recherche si on a des requetes empilée
	iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);

	return(iEvt);
}


INT ActtransitionSimple(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_RED,"\nActtransitionSimple(%s) ",pCtxEq->achNameStateMachine);
	//on purge toutes les requetes non prioritiare (différentes de CNX/DCNX)
	// on ressort de cette action en etat att neutre
	

	//juste pour les requetes prioritaire
	// si on trouve une requete prioritaire
	// exemple on peut cascader avec 
	iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);

	return(iEvt);
}



INT Acttransition(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_RED,"\nActtransition(%s) ",pCtxEq->achNameStateMachine);
	//on purge toutes les requetes non prioritiare (différentes de CNX/DCNX)
	// on ressort de cette action en etat att neutre
	DevIOWITDepileAllSimpleRequest(pCtxEq);

	//juste pour les requetes prioritaire
	// si on trouve une requete prioritaire
	// exemple on peut cascader avec 
	iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);

	return(iEvt);
}

INT ActDepileRequest(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_RED,"\nActDepileRequest(%s) ",pCtxEq->achNameStateMachine);

	// on peut cascader avec 
	iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);

	return(iEvt);
}

INT ActNackRequestEq(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment;	
USHORT usError;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_RED,"\nActNackRequestEq(%s) ",pCtxEq->achNameStateMachine);

	usError =	DevioWITGetRequestPrioInQueue( pCtxEq,
											   &(pCtxEq->pRequest),
											   &pCtxEq->usRid,
											   &pCtxEq->ulLength,
											   &pCtxEq->usPriority);
	if(!usError)
	{
		psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) pCtxEq->pRequest;
		//on acquitte toute les requetes
		DevIOWITDepileAllSimpleRequest(pCtxEq);

		psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		//psReqEquipment->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

		DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
		if(sDevioIEWit.bScreen)
			DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
		// on libère le service puisqu'il est acquitté
		DevIOMemFree(pCtxEq->pRequest);
	}	
	else
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITGetRequestPrioInQueue return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));
	}
	//juste pour les requetes prioritaire
	iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);

	return(iEvt);
}

INT ActNackACCESCNX(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment;	

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_RED,"\nActNackACCESCNX(%s) ",pCtxEq->achNameStateMachine);

	psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) pCtxEq->pRequest;
	//on acquitte toute les requetes
	DevIOWITDepileAllSimpleRequest(pCtxEq);

	psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	//psReqEquipment->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

	DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
	
	if(sDevioIEWit.bScreen)
		DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
	// on libère le service puisqu'il est acquitté
	DevIOMemFree(pCtxEq->pRequest);
	
	//juste pour les requetes prioritaire
	iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);

	return(iEvt);
}

INT ActNackIDENTCNX(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment;	

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_RED,"\nActNackIDENTCNX(%s) ",pCtxEq->achNameStateMachine);

	psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) pCtxEq->pRequest;
	//on acquitte toute les requetes
	DevIOWITDepileAllSimpleRequest(pCtxEq);

	psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	//psReqEquipment->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

	DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
	if(sDevioIEWit.bScreen)
		DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
	// on libère le service puisqu'il est acquitté
	DevIOMemFree(pCtxEq->pRequest);
	
	//juste pour les requetes prioritaire
	iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);

	return(iEvt);
}


INT ActDCNX(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment;	
USHORT usError;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActDCNX(%s) ",pCtxEq->achNameStateMachine);

	usError = DevioWITGetRequestPrioInQueue(pCtxEq,
				   &(pCtxEq->pRequest),
				   &pCtxEq->usRid,
				   &pCtxEq->ulLength,
				   &pCtxEq->usPriority);

	if(!usError)
	{

		psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) pCtxEq->pRequest;

		//on acquitte toute les requetes
		DevIOWITDepileAllSimpleRequest(pCtxEq);

		psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		//psReqEquipment->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

		DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
		if(sDevioIEWit.bScreen)
			DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
		// on libère le service puisqu'il est acquitté
		DevIOMemFree(pCtxEq->pRequest);
		
		//juste pour les requetes prioritaire
	}
	else
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITGetRequestPrioInQueue return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));
	
	}
	iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);

	return(iEvt);
}




INT ActNotRepAckHisto(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActNotRepAckHisto(%s) ",pCtxEq->achNameStateMachine);

	AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,DEVIO_MAX_ECHANGES);


	DevIOReqSendL(sDevioIEWit.aucServerName,DEVIO_RID_HISTORICAL,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
	DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_HISTORICAL,pCtxEq->pRequest);


	DevIOMemFree(pCtxEq->pRequest);


	iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);

	return(iEvt);
}



INT ActRepAckHisto(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;


	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActRepAckHisto(%s) ",pCtxEq->achNameStateMachine);

	AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,DEVIO_OK);


	DevIOReqSendL(sDevioIEWit.aucServerName,DEVIO_RID_HISTORICAL,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
	DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_HISTORICAL,pCtxEq->pRequest);


	DevIOMemFree(pCtxEq->pRequest);


	iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);

	return(iEvt);
}



INT ActRepHisto(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usError;
PDEVIO_SRV_HISTORICAL pHisto;
BOOL			bJSupported = TRUE;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActRepHisto(%s) ",pCtxEq->achNameStateMachine);


	pCtxEq->iNumberSamplingT = 0;
	// ON recupère l'identifiant
	usError = DevioWITDecodeRequest(	pCtxEq->pRequest,
										pCtxEq->usRid,
										pCtxEq->pszLPDUReceive,
										pCtxEq->usLenLPDUReceive,
										pCtxEq);
	if((usError!=DEVIO_OK )&&(usError!= DEVIO_NO_DATA ))
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITDecodeRequest return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));

	}
		
	// les FORCE ( de 20 à 28 ) ne supportent pas J 
	if ( pCtxEq->ucEquipType >= 0x20 && pCtxEq->ucEquipType <= 0x28 )
		bJSupported = FALSE;

	// les CLIP NANO ( 29 ) ne supportent pas J en version 40
	if ( pCtxEq->ucEquipType == 0x29 && pCtxEq->usVersion <= 40 )
		bJSupported = FALSE;

	// les CLIP ( 2A ) supportent J à partir de la version 23
	if ( pCtxEq->ucEquipType == 0x2A && pCtxEq->usVersion < 23 )
		bJSupported = FALSE;

	// Ajout CF 21/11/07 pour lecture complète des histo en automatique 
	switch(pCtxEq->usRid)
	{
	case DEVIO_RID_HISTORICAL:
	case DEVIO_RID_UNSOLLICITED_HISTORICAL:
		pHisto = (PDEVIO_SRV_HISTORICAL) pCtxEq->pRequest;
		
		if((strncmp(pHisto->sHistorical.aucDirFileEquipment,WIT_ADR_J,strlen(WIT_ADR_J))!=0)&&
		   (strncmp(pHisto->sHistorical.aucDirFileEquipment,WIT_ADR_EVEN,strlen(WIT_ADR_EVEN))!=0	)	)
		{	
			//TRACE 
			if( pCtxEq->ucEquipType == 0x2C)
			{
				//pour le EASY la trace peut être incomplete! 
				// il faut refaire la demande avec la dernière date si on a reçu plus de 1 histo

				if(usError )
				{
					//VIDE ou ERREUR =>on a fini
					// c'est fini, on acquitte
					AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);


					DevIOReqSendL(sDevioIEWit.aucServerName,DEVIO_RID_HISTORICAL,pCtxEq->pRequest,
													pCtxEq->ulLength,pCtxEq->usPriority);
					DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_HISTORICAL,pCtxEq->pRequest);
					
					DevIOMemFree(pCtxEq->pRequest);
					
				}
				else
				{
					if((pCtxEq->iNumberSamplingT > 1)||(pCtxEq->bQueryTypeT))
					{
						//on a reçu d'autre historique en plus que le dernier reçu précédement 
						// on demande la suite, on continu jusqu'a que l'on n'est plus de nouvelles trace! 
						iEvt = EVT_NEXT_HISTO;
					}
					else
					{
						AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);


						DevIOReqSendL(sDevioIEWit.aucServerName,DEVIO_RID_HISTORICAL,pCtxEq->pRequest,
														pCtxEq->ulLength,pCtxEq->usPriority);
						DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_HISTORICAL,pCtxEq->pRequest);
						
						DevIOMemFree(pCtxEq->pRequest);

						
					}
					
				}

			}
			else
			{
				if(usError )
				{
					// c'est fini, on acquitte
					AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

					DevIOReqSendL(sDevioIEWit.aucServerName,DEVIO_RID_HISTORICAL,pCtxEq->pRequest,
													pCtxEq->ulLength,pCtxEq->usPriority);
					DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_HISTORICAL,pCtxEq->pRequest);
					// on libère le service puisqu'il est acquitté
					DevIOMemFree(pCtxEq->pRequest);
				}
				else
				{
					if(pCtxEq->bQueryTypeT)
					{
						iEvt = EVT_NEXT_HISTO;	
					}
					else
					{
						// c'est fini, on acquitte
						AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

						DevIOReqSendL(sDevioIEWit.aucServerName,DEVIO_RID_HISTORICAL,pCtxEq->pRequest,
														pCtxEq->ulLength,pCtxEq->usPriority);
						DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_HISTORICAL,pCtxEq->pRequest);
						// on libère le service puisqu'il est acquitté
						DevIOMemFree(pCtxEq->pRequest);
					}
				}
			}
		}
		else if((strncmp(pHisto->sHistorical.aucDirFileEquipment,WIT_ADR_J,strlen(WIT_ADR_J))==0)&&(bJSupported))
		{
			//Histo J!
			
			if(usError == DEVIO_NO_DATA)
			{
				// c'est fini, on acquitte
				if(strlen(pCtxEq->aucIndexJ) == 0)
				{
					AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);


					DevIOReqSendL(sDevioIEWit.aucServerName,DEVIO_RID_HISTORICAL,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
					DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_HISTORICAL,pCtxEq->pRequest);		
					// c'est fini table vide, il faut envoyé l'ack
				
					//on a pas reçu d'index donc pas d'histo donc rien à acquitter
					iEvt = DEVIO_STATEMACHINE_OK;
					// on libère le service puisqu'il est acquitté
					DevIOMemFree(pCtxEq->pRequest);
				}
				else
				{
					// on ne libere pas la requete elle sert pour l'envoi du ack
					iEvt = EVT_SEND_ACK_HISTO;
				}
			}
			else if( usError && !pCtxEq->bAcquitAlarmeEnCours )
			{
				// c'est fini, on acquitte
				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);


				DevIOReqSendL(sDevioIEWit.aucServerName,DEVIO_RID_HISTORICAL,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
				DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_HISTORICAL,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);
			}
			else
			{
				//on a encore reçu des donnée on continu jusqu'a DEVIO_NO_DATA 
				iEvt = EVT_NEXT_HISTO;
			}

		}
		else
		{
			if( usError && !pCtxEq->bAcquitAlarmeEnCours )
			{
				// c'est fini, on acquitte
				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);


				DevIOReqSendL(sDevioIEWit.aucServerName,DEVIO_RID_HISTORICAL,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
				DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_HISTORICAL,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);
			}
			else
			{
				//on a encore reçu des donnée on continu jusqu'a DEVIO_NO_DATA 
				iEvt = EVT_NEXT_HISTO;
			}
		}
		break;

	default :
		AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

		DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
		if(sDevioIEWit.bScreen)
			DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
			// on libère le service puisqu'il est acquitté
		DevIOMemFree(pCtxEq->pRequest);
		break;
	}


	if((iEvt != EVT_NEXT_HISTO)&&
		(iEvt != EVT_SEND_ACK_HISTO))
		iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);

	return(iEvt);
}

INT ActRepCMD(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usError;
PDEVIO_SRV_HISTORICAL pHisto;
BOOL bStop;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActRepCMD(%s) ",pCtxEq->achNameStateMachine);


	// ON recupère l'identifiant
	usError = DevioWITDecodeRequest(	pCtxEq->pRequest,
										pCtxEq->usRid,
										pCtxEq->pszLPDUReceive,
										pCtxEq->usLenLPDUReceive,
										pCtxEq);
	if(usError)
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITDecodeRequest return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));

	}

	// Ajout CF 21/11/07 pour lecture complète des histo en automatique 
	switch(pCtxEq->usRid)
	{

	case DEVIO_RID_HISTORICAL:
	case DEVIO_RID_UNSOLLICITED_HISTORICAL:
		pHisto = (PDEVIO_SRV_HISTORICAL) pCtxEq->pRequest;
		
		if(pHisto->usState!=DEVIO_PROCEEDING) // ou == DEVIO_NO_DATA
		{
			if(strstr(pHisto->aucEquipmentParameters,WIT_ARG_ACQUIT_AUTO))
			{
				if (WITReturnHistoJAcquittement(pHisto)== DEVIO_TASK_START)
				{
					// acquittement des alarmes à faire
					// on relance un cycle de lecture journal
					DevioWITSetRequestInQueue(pCtxEq,pCtxEq->pRequest,pCtxEq->usRid,pCtxEq->ulLength,pCtxEq->usPriority);
					bStop = FALSE;
				}
				else
				{
					bStop = TRUE;
				}
			}
			else
			{
				bStop = TRUE;
			}

			if(bStop)
			{

				// c'est fini, on acquitte
				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

				DevIOReqSendL(sDevioIEWit.aucServerName,DEVIO_RID_HISTORICAL,pCtxEq->pRequest,
													pCtxEq->ulLength,pCtxEq->usPriority);
				DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_HISTORICAL,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);

			}
		}
		else // ou == DEVIO_PROCEEDING
		{
			DevioWITSetRequestInQueue(pCtxEq,pCtxEq->pRequest,pCtxEq->usRid,pCtxEq->ulLength,pCtxEq->usPriority);

		}

		break;

	default :
		AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

	DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
	if(sDevioIEWit.bScreen)
		DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
		// on libère le service puisqu'il est acquitté
	DevIOMemFree(pCtxEq->pRequest);
		break;
	}


	iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);

	return(iEvt);
}

INT ActNackDate(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usError = DEVIO_OK;
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment;	

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	pCtxEq->usCmpMaxRetry = 0;// !important remise à zero du compteur d'erreur sinon pas d'acquitement des historique!

	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActNackDate(%s) ",pCtxEq->achNameStateMachine);

	psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) pCtxEq->pRequest;

	psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;

	//Acquittement de la demande de connexion
	DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
	DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
	
	// on libère le service puisqu'il est acquitté
	DevIOMemFree(pCtxEq->pRequest);

	iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);

	return(iEvt);
}


INT ActRepDate(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usError = DEVIO_OK;
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment;	

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActRepDate(%s) ",pCtxEq->achNameStateMachine);

	psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) pCtxEq->pRequest;

	if(strstr(psReqEquipment->sEquipment[0].aucParameters,WIT_ARG_MAJ_HEURE))
	{
		// ON recupère l'identifiant
		usError = DevioWITDecodeRepDate(	pCtxEq->pRequest,
											pCtxEq->pszLPDUReceive,
											pCtxEq->usLenLPDUReceive,pCtxEq);

		if(usError)
		{	
			DevIOScreenMsg(DEVIO_SCR_RED,
							   "\nERROR [%s] fct DevioWITDecodeRepDate return(%d,%s)",
								pCtxEq->achNameStateMachine,
								usError,
								DevIOStatus2Text(usError));
		}
	}
	psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	psReqEquipment->sHeader.sStatus.iFreeCodification = usError;

//JR compteur d'erreur à 0
	pCtxEq->usCmpMaxRetry = 0;
	//Acquittement de la demande de connexion
	DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
	DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
	
	// on libère le service puisqu'il est acquitté
	DevIOMemFree(pCtxEq->pRequest);

	iEvt = DevioWITReturnTypeOfNextRequestIn2Queue(pCtxEq);

	return(iEvt);
}


INT ActRepACCES(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usError;
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment;	

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActRepACCES(%s) ",pCtxEq->achNameStateMachine);

	psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) pCtxEq->pRequest;
	// ON recupère l'identifiant
	usError = DevioWITDecodeRepACCES(	pCtxEq->pRequest,
										pCtxEq->pszLPDUReceive,
										pCtxEq->usLenLPDUReceive,pCtxEq);

	if(!usError)
	{	
		psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;

		// Ajout CF 10/12/07
		if(strstr(psReqEquipment->sEquipment[0].aucParameters,WIT_ARG_MAJ_HEURE))
		{
			// on envoie une requête de mise à l'heure
			// encode trame
			usError = DevioWITEncodeWriteDate(pCtxEq->pRequest,
											  pCtxEq->abyLPDUSend,
											  &(pCtxEq->usLenLPDUSend),pCtxEq);


			if(!usError)
			{
				pCtxEq->usCurrentRetry = 0;
				//ON place dans la file D'ENVOI
				usError = DevioWitChannelSend(psReqEquipment->sHeader.aucChannelInterface,
										psReqEquipment->sHeader.aucChannelAddress,
										psReqEquipment->sEquipment[0].aucEquipmentCallAddress,
										pCtxEq->aucEquipmentAddress,
										pCtxEq->ulTimeOut,
										pCtxEq->usLenLPDUSend,
										pCtxEq->abyLPDUSend,
										FALSE,
										pCtxEq->bIncoming);
				if(usError)
				{
					DevIOScreenMsg(DEVIO_SCR_RED,
								   "\nERROR [%s] fct DevioWitChannelSend return(%d,%s)",
									pCtxEq->achNameStateMachine,
									usError,
									DevIOStatus2Text(usError));
					AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

					psReqEquipment->sHeader.sStatus.iFreeCodification = usError;

					iEvt = EVT_MAX_RETRY;
				}
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED,
								   "\nERROR [%s] fct DevioWITEncodeWriteDate return(%d,%s)",
									pCtxEq->achNameStateMachine,
									usError,
									DevIOStatus2Text(usError));
				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);
				
				psReqEquipment->sHeader.sStatus.iFreeCodification = usError;

				//cascade pour revenir en etat CONNECTE
				iEvt = EVT_MAX_RETRY;
			}

		}
		else
		{
			// on cascade
			iEvt = EVT_MAX_RETRY;

		}
	}
	else
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITDecodeRepACCES return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));

		psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		//psReqEquipment->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		//cascade 
		// on retourne un EVT_CNX_NOT_OK afin de rentrer dans l'action "transition"
		// pour revenir en etat DCNX
		iEvt = EVT_CNX_NOT_OK;

	psReqEquipment->sHeader.sStatus.iFreeCodification = usError;

	DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
	if(sDevioIEWit.bScreen)
		DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
		// on libère le service puisqu'il est acquitté
	DevIOMemFree(pCtxEq->pRequest);

	}

	return(iEvt);
}

INT	ActEmetACCES(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usError;
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment;	

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmetACCES(%s) ",pCtxEq->achNameStateMachine);
	// ON recupère l'identifiant
	usError = DevioWITDecodeRepIDENT(	pCtxEq->pRequest,
										pCtxEq->pszLPDUReceive,
										pCtxEq->usLenLPDUReceive,pCtxEq);
							// 			pCtxEq->achCodeAcces); CF 29/08/07 paramètre inutile, non repris dans la fonction

	if(!usError)
	{	//si pa d'erreur on continu
		
		// encode trame d'accés
		usError = DevioWITEncodeDemACCES(pCtxEq->pRequest,
										  pCtxEq->abyLPDUSend,
										  &(pCtxEq->usLenLPDUSend),pCtxEq);
								//		  pCtxEq->achCodeAcces); CF 29/08/07 paramètre inutile, non repris dans la fonction
	}
	if(!usError)
	{
		psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) pCtxEq->pRequest;
		pCtxEq->usCurrentRetry = 0;
		//ON place dans la file D'ENVOI
		usError = DevioWitChannelSend(psReqEquipment->sHeader.aucChannelInterface,
								psReqEquipment->sHeader.aucChannelAddress,
								psReqEquipment->sEquipment[0].aucEquipmentCallAddress,
								pCtxEq->aucEquipmentAddress,
								pCtxEq->ulTimeOut,
								pCtxEq->usLenLPDUSend,
								pCtxEq->abyLPDUSend,
								FALSE,
								pCtxEq->bIncoming);
		if(usError)
		{
			if(sDevioIEWit.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWitChannelSend return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));
			AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

			psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

			DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
			if(sDevioIEWit.bScreen)
				DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
			// on libère le service puisqu'il est acquitté
			DevIOMemFree(pCtxEq->pRequest);
			iEvt = EVT_CNX_NOT_OK;
		}
	}
	else
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITDecodeRepIDENT or DevioWITEncodeDemACCES return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));

		AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

		psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) pCtxEq->pRequest;
		psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

		DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
		if(sDevioIEWit.bScreen)
			DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
		// on libère le service puisqu'il est acquitté
		DevIOMemFree(pCtxEq->pRequest);
		//cascade 
		// on retourne un EVT_CNX_NOT_OK afin de rentrer dans l'action "transition"
		// pour revenir en etat DCNX
		iEvt = EVT_CNX_NOT_OK;
	}

	return(iEvt);
}




INT	ActEmetIDENT(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usError;
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment;	

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmetIDENT(%s) ",pCtxEq->achNameStateMachine);

	usError = DevioWITGetRequestPrioInQueue(pCtxEq,
				   &(pCtxEq->pRequest),
				   &pCtxEq->usRid,
				   &pCtxEq->ulLength,
				   &pCtxEq->usPriority);

	if(!usError)
	{
		psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) pCtxEq->pRequest;

		strcpy(pCtxEq->aucEquipmentParameters,	psReqEquipment->sEquipment[0].aucParameters);

		if(psReqEquipment->sIoCtrl.usFunction == DEVIO_CNX_UNSOLLICITED)
			pCtxEq->bIncoming = TRUE;
		else
			pCtxEq->bIncoming = FALSE;
		// timeout
		pCtxEq->ulTimeOut = psReqEquipment->sEquipment[0].ulTimeOut;
		pCtxEq->usMaxRetry = psReqEquipment->sEquipment[0].usMaxRetry;
		pCtxEq->usNbRetryInCurrentCnx = 0;
	
		usError = DevioWITEncodeDemIDENT(pCtxEq->pRequest,
									pCtxEq->abyLPDUSend,
									&(pCtxEq->usLenLPDUSend),pCtxEq);
		if(!usError)
		{
			//ON place dans la file D'ENVOI
			pCtxEq->usCurrentRetry = 0;

			usError = DevioWitChannelSend(psReqEquipment->sHeader.aucChannelInterface,
								psReqEquipment->sHeader.aucChannelAddress,
								psReqEquipment->sEquipment[0].aucEquipmentCallAddress,
								pCtxEq->aucEquipmentAddress,
								pCtxEq->ulTimeOut,
								pCtxEq->usLenLPDUSend,
								pCtxEq->abyLPDUSend,
								TRUE,
								pCtxEq->bIncoming);
			if(usError)
			{
				if(sDevioIEWit.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWitChannelSend return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));
				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

				DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
				if(sDevioIEWit.bScreen)
					DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);
				iEvt = DEVIO_STATEMACHINE_INHIBIT;
			}
		}
		else
		{
			if(sDevioIEWit.bScreen)
				DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITEncodeDemIDENT return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));
			AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

			DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
			if(sDevioIEWit.bScreen)
				DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
			// on libère le service puisqu'il est acquitté
			DevIOMemFree(pCtxEq->pRequest);
			iEvt = DEVIO_STATEMACHINE_INHIBIT;
		}
	}
	else
	{
		iEvt = DEVIO_STATEMACHINE_INHIBIT;
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITGetRequestPrioInQueue return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));
	}

	return(iEvt);
}
INT	ActEmetAckHisto(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usError; 
PDEVIO_SRV_HISTORICAL pHistoData;
PDEVIO_SRV_READ pReadWriteData;


	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;
	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmetAckHisto(%s) ",pCtxEq->achNameStateMachine);


	pCtxEq->bUseIndexJ = TRUE;
	pCtxEq->bUseAckJ = TRUE; 
	pCtxEq->bQueryTypeT = FALSE;
	usError = DevioWITEncodeRequest(pCtxEq->pRequest,
									pCtxEq->usRid,
									pCtxEq->abyLPDUSend,
									&(pCtxEq->usLenLPDUSend),
									pCtxEq);


	if(!usError)
	{
		pCtxEq->usCurrentRetry = 0;
		switch(pCtxEq->usRid)
		{
			
			case DEVIO_RID_HISTORICAL:
			case DEVIO_RID_UNSOLLICITED_HISTORICAL:
				pHistoData = (PDEVIO_SRV_HISTORICAL) pCtxEq->pRequest;
				usError = DevioWitChannelSend(pHistoData->sHeader.aucChannelInterface,
							pHistoData->sHeader.aucChannelAddress,
							pHistoData->aucEquipmentCallAddress,
							pCtxEq->aucEquipmentAddress,
							pCtxEq->ulTimeOut,
							pCtxEq->usLenLPDUSend,
							pCtxEq->abyLPDUSend,
							FALSE,
							pCtxEq->bIncoming);
			break;
			default:
				pReadWriteData = (PDEVIO_SRV_READ ) pCtxEq->pRequest; 
				usError = DevioWitChannelSend(pReadWriteData->sHeader.aucChannelInterface,
							pReadWriteData->sHeader.aucChannelAddress,
							pReadWriteData->aucEquipmentCallAddress,
							pCtxEq->aucEquipmentAddress,
							pCtxEq->ulTimeOut,
							pCtxEq->usLenLPDUSend,
							pCtxEq->abyLPDUSend,
							FALSE,
							pCtxEq->bIncoming);
			break;

		}
	}
	if(usError)
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
				   "\nERROR [%s] fct DevioWitChannelSend return(%d,%s)",
					pCtxEq->achNameStateMachine,
					usError,
					DevIOStatus2Text(usError));
		
		DevIOMemFree(pCtxEq->pRequest);
		iEvt = EVT_ENCODE_ERROR;
	}
	
	return(iEvt);
	
}






INT	ActEmetNextHisto(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usError; 
PDEVIO_SRV_HISTORICAL pHistoData;
PDEVIO_SRV_READ pReadWriteData;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmetNextHisto(%s) ",pCtxEq->achNameStateMachine);


	
	//fonction 
	
	pCtxEq->bUseIndexJ = TRUE; 
	pCtxEq->bUseAckJ = FALSE; 
	pCtxEq->bQueryTypeT = FALSE;
	usError = DevioWITEncodeRequest(pCtxEq->pRequest,
									pCtxEq->usRid,
									pCtxEq->abyLPDUSend,
									&(pCtxEq->usLenLPDUSend),
									pCtxEq);


	if(!usError)
	{
		pCtxEq->usCurrentRetry = 0;
		switch(pCtxEq->usRid)
		{
			
			case DEVIO_RID_HISTORICAL:
			case DEVIO_RID_UNSOLLICITED_HISTORICAL:
				pHistoData = (PDEVIO_SRV_HISTORICAL) pCtxEq->pRequest;
				usError = DevioWitChannelSend(pHistoData->sHeader.aucChannelInterface,
							pHistoData->sHeader.aucChannelAddress,
							pHistoData->aucEquipmentCallAddress,
							pCtxEq->aucEquipmentAddress,
							pCtxEq->ulTimeOut,
							pCtxEq->usLenLPDUSend,
							pCtxEq->abyLPDUSend,
							FALSE,
							pCtxEq->bIncoming);
			break;
			default:
				pReadWriteData = (PDEVIO_SRV_READ ) pCtxEq->pRequest; 
				usError = DevioWitChannelSend(pReadWriteData->sHeader.aucChannelInterface,
							pReadWriteData->sHeader.aucChannelAddress,
							pReadWriteData->aucEquipmentCallAddress,
							pCtxEq->aucEquipmentAddress,
							pCtxEq->ulTimeOut,
							pCtxEq->usLenLPDUSend,
							pCtxEq->abyLPDUSend,
							FALSE,
							pCtxEq->bIncoming);
			break;

		}
	}
	if(usError)
	{
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
				   "\nERROR [%s] fct DevioWitChannelSend return(%d,%s)",
					pCtxEq->achNameStateMachine,
					usError,
					DevIOStatus2Text(usError));
		AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

		DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
										pCtxEq->ulLength,pCtxEq->usPriority);
		if(sDevioIEWit.bScreen)
			DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
		// on libère le service puisqu'il est acquitté
		DevIOMemFree(pCtxEq->pRequest);
		iEvt = EVT_ENCODE_ERROR;
	}
	
	return(iEvt);

	
}

INT	ActEmetQueryTypeT(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usError; 
PDEVIO_SRV_HISTORICAL pHistoData;
PDEVIO_SRV_READ pReadWriteData;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmetQueryTypeT(%s) ",pCtxEq->achNameStateMachine);

	usError = DevioWITGetRequestInQueue(pCtxEq,
				   &(pCtxEq->pRequest),
				   &pCtxEq->usRid,
				   &pCtxEq->ulLength,
				   &pCtxEq->usPriority);
	if(!usError)
	{
		//fonction
		pCtxEq->bUseIndexJ = FALSE;
		pCtxEq->bUseAckJ = FALSE; 
		pCtxEq->bAcquitAlarmeAFaire = FALSE; //DDM3036
		pCtxEq->bQueryTypeT = TRUE;
		usError = DevioWITEncodeRequest(pCtxEq->pRequest,
										pCtxEq->usRid,
										pCtxEq->abyLPDUSend,
										&(pCtxEq->usLenLPDUSend),
										pCtxEq);


		if(!usError)
		{
			pCtxEq->usCurrentRetry = 0;
			switch(pCtxEq->usRid)
			{
				
				
				case DEVIO_RID_HISTORICAL:
				case DEVIO_RID_UNSOLLICITED_HISTORICAL:
					pHistoData = (PDEVIO_SRV_HISTORICAL) pCtxEq->pRequest;
					usError = DevioWitChannelSend(pHistoData->sHeader.aucChannelInterface,
								pHistoData->sHeader.aucChannelAddress,
								pHistoData->aucEquipmentCallAddress,
								pCtxEq->aucEquipmentAddress,
								pCtxEq->ulTimeOut,
								pCtxEq->usLenLPDUSend,
								pCtxEq->abyLPDUSend,
								FALSE,
								pCtxEq->bIncoming);
				break;
				default:
					pReadWriteData = (PDEVIO_SRV_READ ) pCtxEq->pRequest; 
					usError = DevioWitChannelSend(pReadWriteData->sHeader.aucChannelInterface,
								pReadWriteData->sHeader.aucChannelAddress,
								pReadWriteData->aucEquipmentCallAddress,
								pCtxEq->aucEquipmentAddress,
								pCtxEq->ulTimeOut,
								pCtxEq->usLenLPDUSend,
								pCtxEq->abyLPDUSend,
								FALSE,
								pCtxEq->bIncoming);
				break;

			}
		}
		if(usError)
		{
			if(sDevioIEWit.bScreen)
				DevIOScreenMsg(DEVIO_SCR_RED,
					   "\nERROR [%s] fct DevioWitChannelSend return(%d,%s)",
						pCtxEq->achNameStateMachine,
						usError,
						DevIOStatus2Text(usError));
			AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

			DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
			if(sDevioIEWit.bScreen)
				DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
			// on libère le service puisqu'il est acquitté
			DevIOMemFree(pCtxEq->pRequest);
			iEvt = EVT_ENCODE_ERROR;
		}
	}
	else
	{
		iEvt = EVT_ENCODE_ERROR;
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITGetRequestInQueue return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));
	}

	return(iEvt);

	
}




INT	ActEmetFirstHisto(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usError; 
PDEVIO_SRV_HISTORICAL pHistoData;
PDEVIO_SRV_READ pReadWriteData;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmetFirstHisto(%s) ",pCtxEq->achNameStateMachine);

	usError = DevioWITGetRequestInQueue(pCtxEq,
				   &(pCtxEq->pRequest),
				   &pCtxEq->usRid,
				   &pCtxEq->ulLength,
				   &pCtxEq->usPriority);
	if(!usError)
	{
		//fonction
		pCtxEq->bUseIndexJ = FALSE;
		pCtxEq->bUseAckJ = FALSE; 
		pCtxEq->bAcquitAlarmeAFaire = FALSE; //DDM3036
		memset(pCtxEq->aucIndexJ,0,20); 
		pCtxEq->bQueryTypeT = FALSE;
		usError = DevioWITEncodeRequest(pCtxEq->pRequest,
										pCtxEq->usRid,
										pCtxEq->abyLPDUSend,
										&(pCtxEq->usLenLPDUSend),
										pCtxEq);


		if(!usError)
		{
			pCtxEq->usCurrentRetry = 0;
			switch(pCtxEq->usRid)
			{
				
				
				case DEVIO_RID_HISTORICAL:
				case DEVIO_RID_UNSOLLICITED_HISTORICAL:
					pHistoData = (PDEVIO_SRV_HISTORICAL) pCtxEq->pRequest;
					usError = DevioWitChannelSend(pHistoData->sHeader.aucChannelInterface,
								pHistoData->sHeader.aucChannelAddress,
								pHistoData->aucEquipmentCallAddress,
								pCtxEq->aucEquipmentAddress,
								pCtxEq->ulTimeOut,
								pCtxEq->usLenLPDUSend,
								pCtxEq->abyLPDUSend,
								FALSE,
								pCtxEq->bIncoming);
				break;
				default:
					pReadWriteData = (PDEVIO_SRV_READ ) pCtxEq->pRequest; 
					usError = DevioWitChannelSend(pReadWriteData->sHeader.aucChannelInterface,
								pReadWriteData->sHeader.aucChannelAddress,
								pReadWriteData->aucEquipmentCallAddress,
								pCtxEq->aucEquipmentAddress,
								pCtxEq->ulTimeOut,
								pCtxEq->usLenLPDUSend,
								pCtxEq->abyLPDUSend,
								FALSE,
								pCtxEq->bIncoming);
				break;

			}
		}
		if(usError)
		{
			if(sDevioIEWit.bScreen)
				DevIOScreenMsg(DEVIO_SCR_RED,
					   "\nERROR [%s] fct DevioWitChannelSend return(%d,%s)",
						pCtxEq->achNameStateMachine,
						usError,
						DevIOStatus2Text(usError));
			AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

			DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
											pCtxEq->ulLength,pCtxEq->usPriority);
			if(sDevioIEWit.bScreen)
				DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
			// on libère le service puisqu'il est acquitté
			DevIOMemFree(pCtxEq->pRequest);
			iEvt = EVT_ENCODE_ERROR;
		}
	}
	else
	{
		iEvt = EVT_ENCODE_ERROR;
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITGetRequestInQueue return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));
	}

	return(iEvt);

	
}




INT	ActEmetCmdRequest(PVOID pvData)
{
INT iEvt = DEVIO_STATEMACHINE_OK;
PDEVIO_EQUIP_WIT pCtxEq;
USHORT usError; 
PDEVIO_SRV_READ pReadWriteData;
PDEVIO_SRV_HISTORICAL pHistoData;
PDEVIO_SRV_TIME			psSrvTime;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmetCmdRequest(%s) ",pCtxEq->achNameStateMachine);

	usError = DevioWITGetRequestInQueue(pCtxEq,
				   &(pCtxEq->pRequest),
				   &pCtxEq->usRid,
				   &pCtxEq->ulLength,
				   &pCtxEq->usPriority);
	if(!usError)
	{

		usError = DevioWITEncodeRequest(pCtxEq->pRequest,
										pCtxEq->usRid,
										pCtxEq->abyLPDUSend,
										&(pCtxEq->usLenLPDUSend),
										pCtxEq);

		if(!usError)
		{
			//ON place dans la file D'ENVOI

			pCtxEq->usCurrentRetry = 0;

			switch(pCtxEq->usRid)
			{
				case DEVIO_RID_READ_DAYTIME:
				case DEVIO_RID_WRITE_DAYTIME:
					psSrvTime = (PDEVIO_SRV_TIME) pCtxEq->pRequest;
					usError = DevioWitChannelSend(psSrvTime->sHeader.aucChannelInterface,
								psSrvTime->sHeader.aucChannelAddress,
								psSrvTime->aucEquipmentCallAddress,
								pCtxEq->aucEquipmentAddress,
								pCtxEq->ulTimeOut,
								pCtxEq->usLenLPDUSend,
								pCtxEq->abyLPDUSend,
								FALSE,
								pCtxEq->bIncoming);
				break;
				case DEVIO_RID_HISTORICAL:
				case DEVIO_RID_UNSOLLICITED_HISTORICAL:
					pHistoData = (PDEVIO_SRV_HISTORICAL) pCtxEq->pRequest;
					usError = DevioWitChannelSend(pHistoData->sHeader.aucChannelInterface,
								pHistoData->sHeader.aucChannelAddress,
								pHistoData->aucEquipmentCallAddress,
								pCtxEq->aucEquipmentAddress,
								pCtxEq->ulTimeOut,
								pCtxEq->usLenLPDUSend,
								pCtxEq->abyLPDUSend,
								FALSE,
								pCtxEq->bIncoming);
				break;
				default:
					pReadWriteData = (PDEVIO_SRV_READ ) pCtxEq->pRequest; 
					usError = DevioWitChannelSend(pReadWriteData->sHeader.aucChannelInterface,
								pReadWriteData->sHeader.aucChannelAddress,
								pReadWriteData->aucEquipmentCallAddress,
								pCtxEq->aucEquipmentAddress,
								pCtxEq->ulTimeOut,
								pCtxEq->usLenLPDUSend,
								pCtxEq->abyLPDUSend,
								FALSE,
								pCtxEq->bIncoming);
				break;

			}
			if(usError)
			{
				if(sDevioIEWit.bScreen)
					DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWitChannelSend return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));
				AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

				DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
				if(sDevioIEWit.bScreen)
					DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
				// on libère le service puisqu'il est acquitté
				DevIOMemFree(pCtxEq->pRequest);
				iEvt = EVT_ENCODE_ERROR;
			}
		}
		else
		{
			if(sDevioIEWit.bScreen)
				DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITEncodeRequest return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));
			AckRequestWithState(pCtxEq->pRequest,pCtxEq->usRid,usError);

			DevIOReqSendL(sDevioIEWit.aucServerName,pCtxEq->usRid,pCtxEq->pRequest,
												pCtxEq->ulLength,pCtxEq->usPriority);
			if(sDevioIEWit.bScreen)
				DevIOScreenReq(DEVIO_RESPONSE, pCtxEq->usRid,pCtxEq->pRequest);
			// on libère le service puisqu'il est acquitté
			DevIOMemFree(pCtxEq->pRequest);
			iEvt = EVT_ENCODE_ERROR;
		}
	}
	else
	{
		iEvt = EVT_ENCODE_ERROR;
		if(sDevioIEWit.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,
						   "\nERROR [%s] fct DevioWITGetRequestInQueue return(%d,%s)",
							pCtxEq->achNameStateMachine,
							usError,
							DevIOStatus2Text(usError));
	}

	return(iEvt);
}

INT	ActEmpileRequestPrio(PVOID pvData)
{	
	INT iEvt = DEVIO_STATEMACHINE_OK;
	PDEVIO_EQUIP_WIT       pCtxEq;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmpileRequestPrio(%s)",pCtxEq->achNameStateMachine);

	return(iEvt);
}

INT	ActEmpileRequest(PVOID pvData)
{	
	INT iEvt = DEVIO_STATEMACHINE_OK;
	PDEVIO_EQUIP_WIT       pCtxEq;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nActEmpileRequest(%s)",pCtxEq->achNameStateMachine);

	return(iEvt);
}

//action la plus compliquer
INT	ActIllegal(PVOID pvData)
{	
	INT iEvt = DEVIO_STATEMACHINE_OK;
	PDEVIO_EQUIP_WIT       pCtxEq;

	pCtxEq = (PDEVIO_EQUIP_WIT)	pvData;

	if(sDevioIEWit.bScreen)
		DevIOScreenMsg(DEVIO_SCR_RED,"\nActIllegal(%s)  ",pCtxEq->achNameStateMachine);

	return(iEvt);
}


/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : Protocole WIT									*
 *	 Nom Fonction			: CALL back pour tracer 'automate logiciel   	*
 *																			*
 ****************************************************************************/
VOID pfnDbgStartTransition(PSZ pszStateMachineName,
												  PSZ  pszCurrentStateString,
												  PSZ  pszEventString,
												  PVOID pvApplicationCtx)
{
	DevIOScreenMsg(DEVIO_SCR_STATE_MACHINE,"\n## WIT <%s> Current State <%s> Event <%s>",
													pszStateMachineName,
													pszCurrentStateString,
													pszEventString);
}

VOID pfnDbgFinalState(PSZ pszStateMachineName,
												PSZ  pszFinalStateString,
												PSZ  pszCascadeEventString,
												PVOID pvApplicationCtx)
{
	DevIOScreenMsg(DEVIO_SCR_STATE_MACHINE,"\n## WIT <%s> Final State <%s> Cascade <%s>",
													pszStateMachineName,
													pszFinalStateString,
													pszCascadeEventString);
}
/***F0***********************************************************************
 *																			*
 *	 Nom Module/Sous Module : Protocole WIT									*
 *	 Nom Fonction			: InitAutomates									*
 *																			*
 ****************************************************************************
 *																			*
 *	 Description	:  Initialisation des automates lecture et ecriture     *
 *																			*
 *																			*
 *	 Valeurs de retour :													*
 *		-INT	AUTOM_OK													*
 *																			*
 *	 Parametres d'appel :                                                   *
 *																			*
 *																			*
 ****F1**********************************************************************
 *																			*
 *	 Pseudo code de la fonction :											*
 *																			*
 ****F2**********************************************************************/
VOID	InitAutomates(USHORT	usCmp )
{
	// initialisation de l'automate

	DevIOStateMachineSetup(	&(pCtxEquip[usCmp].hStateMachine),
                			Transitions,
							MAX_ETATS,
                			MAX_EVTS,
							pCtxEquip[usCmp].achNameStateMachine,
                			ATT_NEUTRE,
                			&pCtxEquip[usCmp]);
	if(sDevioIEWit.bScreen)
	{
		// automate en debug
		sprintf(pCtxEquip[usCmp].achNameStateMachine,"STATE_MACHINE_EQ_<%s>",
			pCtxEquip[usCmp].aucEquipmentAddress);
		
		DevIOScreenMsg(DEVIO_SCR_STATE_MACHINE,"\n## WIT <%s> INIT", pCtxEquip[usCmp].achNameStateMachine);

		DevIOStateMachineDebugOn(
						   &pCtxEquip[usCmp].hStateMachine,
                           pszStateString,  
                           pszEventString,  
                           pfnDbgStartTransition,
                           pfnDbgFinalState);
	}


}
