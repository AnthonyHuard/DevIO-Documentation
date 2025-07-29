/******************************************************************************/
//
// NOM DU FICHIER: VarPhysLogTot.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de calcul des variables physisques, logiques et 
//   Totalisateurs : compteurs et chronomètres.
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			18/01/2002
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	       // déclarations OS2
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"

#include "DevIOlangage.h"

BOOL   bItpSimulVal ; // pour simulation
DOUBLE dItpSimulVal;

USHORT ItpGetVal(_DEVIO_ID sDevIOId, _PDEVIO_VALUE psValue, PVALEUR pValeur)
{
USHORT usErreur = DEVIO_OK;
_PDEVIO_CHRONOMETERS_DATA psChronometer; // pointeur sur les structures mémoires d'E/S
_PDEVIO_COUNTERS_DATA psCounter; // pointeur sur les structures mémoires d'E/S
_PDEVIO_LOGICAL_DATA psLogical; // pointeur sur les structures mémoires d'E/S
_PDEVIO_ALARM_DATA psAlarm; // pointeur sur les structures mémoires d'E/S
_PDEVIO_PHYSICAL_DATA psPhysical; // pointeur sur les structures mémoires d'E/S
_PDEVIO_DATA psData; // pointeur sur les structures mémoires d'E/S
_PDEVIO_CHANNEL_INTERFACE psChannelInterface;
_PDEVIO_BOARD psBoard;
_PDEVIO_CHANNEL psChannel;
_PDEVIO_EQUIPMENT_INTERFACE psEquipmentInterface;
_PDEVIO_EQUIPMENT	psEquipment ;
_PDEVIO_BLOC		psBloc;
_PDEVIO_TASK psTask;

	switch(sDevIOId.usObjectType)
	{
	case DEVIO_CHANNEL_INTERFACE:
		psChannelInterface = &(sDevIODb[sDevIOId.usObjectType].sMem.psChannelInterface[sDevIOId.ulObjectNumber]);
		pValeur->d = (DOUBLE)psChannelInterface->sHeader.usStatus ;
		break;		
	case DEVIO_BOARD:			
		psBoard = &(sDevIODb[sDevIOId.usObjectType].sMem.psBoard[sDevIOId.ulObjectNumber]);
		pValeur->d = (DOUBLE)psBoard->sHeader.usStatus ;
		break;
	case DEVIO_CHANNEL:
		psChannel = &(sDevIODb[sDevIOId.usObjectType].sMem.psChannel[sDevIOId.ulObjectNumber]);
		psChannel->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d = (DOUBLE)psChannel->sHeader.usStatus ;
		break;
	case DEVIO_EQUIPMENT_INTERFACE	:
		psEquipmentInterface = &(sDevIODb[sDevIOId.usObjectType].sMem.psEquipmentInterface[sDevIOId.ulObjectNumber]);
		psEquipmentInterface->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d = (DOUBLE)psEquipmentInterface->sHeader.usStatus ;
		break;
	case DEVIO_EQUIPMENT:
		psEquipment = &(sDevIODb[sDevIOId.usObjectType].sMem.psEquipment[sDevIOId.ulObjectNumber]);
		psEquipment->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d = (DOUBLE)psEquipment->sHeader.usStatus ;
		break;
	case DEVIO_BLOC	:			
		psBloc = &sDevIODb[sDevIOId.usObjectType].sMem.psBloc[sDevIOId.ulObjectNumber];
		psBloc->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d = (DOUBLE)psBloc->sHeader.usStatus ;
		break;
	case DEVIO_DATA_BOOL :
		psData = &(sDevIODb[sDevIOId.usObjectType].sMem.psData[sDevIOId.ulObjectNumber]);
		psData->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d = (DOUBLE)psValue->b ;
		break;
	case DEVIO_DATA_LOGICAL:	
		psLogical = &(sDevIODb[sDevIOId.usObjectType].sMem.psLogical[sDevIOId.ulObjectNumber]);
		psLogical->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d = (DOUBLE)psValue->b ;
		break;
	case DEVIO_DATA_ALARM:	
		psAlarm = &(sDevIODb[sDevIOId.usObjectType].sMem.psAlarm[sDevIOId.ulObjectNumber]);
		psAlarm->sLogical.sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d = (DOUBLE)psValue->b ;
		break;
	case DEVIO_DATA_BYTE :
		psData = &(sDevIODb[sDevIOId.usObjectType].sMem.psData[sDevIOId.ulObjectNumber]);
		psData->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d =(DOUBLE)psValue->by   ;
		break;
	case DEVIO_DATA_UCHAR :
		psData = &(sDevIODb[sDevIOId.usObjectType].sMem.psData[sDevIOId.ulObjectNumber]);
		psData->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d =(DOUBLE)psValue->uc ;
		break;
	case DEVIO_DATA_CHAR :
		psData = &(sDevIODb[sDevIOId.usObjectType].sMem.psData[sDevIOId.ulObjectNumber]);
		psData->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d =(DOUBLE)psValue->c ;
		break;
	case DEVIO_DATA_USHORT : 
		psData = &(sDevIODb[sDevIOId.usObjectType].sMem.psData[sDevIOId.ulObjectNumber]);
		psData->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d =(DOUBLE)psValue->us ;
		break;
	case DEVIO_DATA_SHORT : 
		psData = &(sDevIODb[sDevIOId.usObjectType].sMem.psData[sDevIOId.ulObjectNumber]);
		psData->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d =(DOUBLE)psValue->s ;
		break;
	case DEVIO_DATA_UINT :
		psData = &(sDevIODb[sDevIOId.usObjectType].sMem.psData[sDevIOId.ulObjectNumber]);
		psData->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d =(DOUBLE)psValue->ui ;
		break;
	case DEVIO_DATA_INT :
		psData = &(sDevIODb[sDevIOId.usObjectType].sMem.psData[sDevIOId.ulObjectNumber]);
		psData->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d =(DOUBLE)psValue->i ;
		break;
	case DEVIO_DATA_ULONG :
		psData = &(sDevIODb[sDevIOId.usObjectType].sMem.psData[sDevIOId.ulObjectNumber]);
		psData->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d =(DOUBLE)psValue->ul ;
		break;
	case DEVIO_DATA_LONG :
		psData = &(sDevIODb[sDevIOId.usObjectType].sMem.psData[sDevIOId.ulObjectNumber]);
		psData->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d =(DOUBLE)psValue->l ;
		break;
	case DEVIO_DATA_FLOAT :
		psData = &(sDevIODb[sDevIOId.usObjectType].sMem.psData[sDevIOId.ulObjectNumber]);
		psData->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d =(DOUBLE)psValue->f ;
		break;
	case DEVIO_DATA_DOUBLE :
		psData = &(sDevIODb[sDevIOId.usObjectType].sMem.psData[sDevIOId.ulObjectNumber]);
		psData->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d =(DOUBLE)psValue->d;
		break;
	case DEVIO_DATA_ARRAY :
		psData = &(sDevIODb[sDevIOId.usObjectType].sMem.psData[sDevIOId.ulObjectNumber]);
		psData->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->pvDataArray = psValue->sBuffer.pvData;
		pValeur->usLen = psValue->sBuffer.usLength;
		pValeur->usTypeData = psValue->sBuffer.usObjectType;
		break;
	case DEVIO_DATA_PHYSICAL:
		psPhysical = &(sDevIODb[sDevIOId.usObjectType].sMem.psPhysical[sDevIOId.ulObjectNumber]);
		psPhysical->sHeader.ulClients |= DEVIO_LANGUAGE ;
		pValeur->d =psValue->d ;
		break;
	case DEVIO_DATA_COUNTER:
		psCounter = &(sDevIODb[sDevIOId.usObjectType].sMem.psCounter[sDevIOId.ulObjectNumber]);
		psCounter->sHeader.ulClients |= DEVIO_LANGUAGE ;
		// @@ED le 26/11/2002 pValeur->d =psValue->d ;
		memcpy(pValeur->adTotalisation,psValue->sBuffer.pvData,DEVIO_MAX_HOURS*sizeof(DOUBLE));
		break;
	case DEVIO_DATA_CHRONOMETER:
		psChronometer = &(sDevIODb[sDevIOId.usObjectType].sMem.psChronometer[sDevIOId.ulObjectNumber]);
		psChronometer->sHeader.ulClients |= DEVIO_LANGUAGE ;
		// @@ED le 26/11/2002 pValeur->d =psValue->d ;
		memcpy(pValeur->adTotalisation,psValue->sBuffer.pvData,DEVIO_MAX_HOURS*sizeof(DOUBLE));
		break;
	case DEVIO_TASK:
		psTask = &(sDevIODb[sDevIOId.usObjectType].sMem.psTask[sDevIOId.ulObjectNumber]);
		psTask->sHeader.ulClients |= DEVIO_LANGUAGE;
		pValeur->d = (DOUBLE)psTask->sHeader.usStatus ;
		break;
	}

return(usErreur);
}

USHORT ItpSetVal(_DEVIO_ID sDevIOId, _PDEVIO_VALUE psValue, VALEUR Valeur)
{
USHORT usErreur = DEVIO_OK;

	// on flag la donneé comme étant un opérande de formule de variable

	switch(sDevIOId.usObjectType)
	{
	case DEVIO_DATA_BOOL :
		psValue->b = (BOOL)Valeur.d;
		break;
	case DEVIO_DATA_BYTE :
		psValue->by = (BYTE)Valeur.d;
		break;
	case DEVIO_DATA_UCHAR :
		psValue->uc = (UCHAR)Valeur.d;
		break;
	case DEVIO_DATA_CHAR :
		psValue->c  = (CHAR)Valeur.d;
		break;
	case DEVIO_DATA_USHORT : 
		psValue->us = (USHORT)Valeur.d;
		break;
	case DEVIO_DATA_SHORT :       
		psValue->s = (SHORT)Valeur.d;;
		break;
	case DEVIO_DATA_UINT :
		psValue->c = (UINT)Valeur.d;;
		break;
	case DEVIO_DATA_INT :
		psValue->i = (INT)Valeur.d;;
		break;
	case DEVIO_DATA_ULONG :
		psValue->ul = (ULONG)Valeur.d;;
		break;
	case DEVIO_DATA_LONG :
		psValue->l = (LONG)Valeur.d;;
		break;
	case DEVIO_DATA_FLOAT :
		psValue->f = (FLOAT)Valeur.d;;
		break;
	case DEVIO_DATA_DOUBLE :	
		psValue->d = Valeur.d;;
		break;
	case DEVIO_DATA_LOGICAL:
	case DEVIO_DATA_ALARM:
		psValue->b = (BOOL)Valeur.d;
		break;
	case DEVIO_DATA_PHYSICAL:
		psValue->d = Valeur.d;
		break;
	case DEVIO_DATA_COUNTER:
	case DEVIO_DATA_CHRONOMETER:
		if ( psValue->sBuffer.pvData )
			MemFree( psValue->sBuffer.pvData );
		psValue->sBuffer.pvData = MemAlloc( DEVIO_MAX_HOURS*sizeof(DOUBLE) );
		psValue->sBuffer.usLength = DEVIO_MAX_HOURS*sizeof(DOUBLE);
		psValue->sBuffer.usLengthMax = DEVIO_MAX_HOURS*sizeof(DOUBLE);
		memcpy(psValue->sBuffer.pvData,Valeur.adTotalisation,DEVIO_MAX_HOURS*sizeof(DOUBLE));
		break;
	}

return(usErreur);
}

USHORT   ItpGetValHandle(_DEVIO_OBJECT_HANDLE hDevioHandle, PVALEUR pValeur, PBOOL pbArray)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_STATUS sDevIOStatus;
_DEVIO_TIME sDevIOTime;
_DEVIO_VALUE sDevIOValue;
USHORT usDevIOState;
_DEVIO_ID sDevIOId;
_PDEVIO_CHRONOMETERS_DATA psChronometer; // pointeur sur les structures mémoires d'E/S
_PDEVIO_COUNTERS_DATA psCounter; // pointeur sur les structures mémoires d'E/S

	// obtenir le type de la données
	usErreur = DevIOGetIdentity(NULL,	hDevioHandle,&sDevIOId);
	*pbArray = FALSE;

	if(!usErreur)
	{
		memset(&sDevIOValue, 0, sizeof sDevIOValue);
		switch(sDevIOId.usObjectType)
		{
		case DEVIO_DATA_COUNTER:
			psCounter = &(sDevIODb[sDevIOId.usObjectType].sMem.psCounter[sDevIOId.ulObjectNumber]);
			// on fait pointer le beuffer de réception des données sur la mémoire elle même
			sDevIOValue = psCounter->sValue ;
			break;
		case DEVIO_DATA_CHRONOMETER:
			psChronometer = &(sDevIODb[sDevIOId.usObjectType].sMem.psChronometer[sDevIOId.ulObjectNumber]);
			// on fait pointer le beuffer de réception des données sur la mémoire elle même
			sDevIOValue = psChronometer->sValue ;
			break;
		case DEVIO_DATA_ARRAY:
			*pbArray = TRUE;
			sDevIOValue.sBuffer.usObjectType = sDevIOId.usBufferObjectType;
			sDevIOValue.sBuffer.usLengthMax = sDevIOId.usBufferLengthMax;
			sDevIOValue.sBuffer.pvData = MemAlloc(sDevIOId.usBufferLengthMax);
			break;
		default :
			// rien à faire, la structure sDevIOvalue peut recevoir la valeur.
			break ;
		}

		// lecture mémoire de la valeur.	
		usErreur = DevIORead2(NULL,hDevioHandle,
									DEVIO_MEMORY,&sDevIOValue,
									&sDevIOStatus,&usDevIOState,&sDevIOTime,
									&sDevIOId);

		//@@@@@@@@@@@@@@@@@@@ FD le 23/06/2004
		// Pour un équipement, il faut mettre l'état à OK 
		// (l'état de la variable équipement n'est pas le statut)
		if(sDevIOId.usObjectType==DEVIO_EQUIPMENT_INTERFACE || sDevIOId.usObjectType==DEVIO_CHANNEL_INTERFACE || sDevIOId.usObjectType==DEVIO_CHANNEL || 
			sDevIOId.usObjectType==DEVIO_EQUIPMENT || sDevIOId.usObjectType==DEVIO_TASK)
		{
			usDevIOState = DEVIO_OK;
		}

		if(!usErreur)
		{
			pValeur->usEtat = usDevIOState;
			pValeur->ulHoro.Horo = sDevIOTime.ulTimeT;
			pValeur->ulHoro.usMs = sDevIOTime.usMs;
			// extraire la donnée en fonction du type
			ItpGetVal(sDevIOId, &sDevIOValue, pValeur);
		}
	}
		
return(usErreur);
}

USHORT   ItpGetValSymbole(PSZ pszSymbole, PVALEUR pValeur)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_STATUS sDevIOStatus;
_DEVIO_TIME sDevIOTime;
_DEVIO_VALUE sDevIOValue;
USHORT usDevIOState;
_DEVIO_ID sDevIOId;
_PDEVIO_CHRONOMETERS_DATA psChronometer; // pointeur sur les structures mémoires d'E/S
_PDEVIO_COUNTERS_DATA psCounter; // pointeur sur les structures mémoires d'E/S

	// obtenir le type de la données
	usErreur = DevIOGetIdentity(pszSymbole,	DEVIO_NO_HANDLE,&sDevIOId);
	
	if(!usErreur)
	{
		switch(sDevIOId.usObjectType)
		{
		case DEVIO_DATA_COUNTER:
			psCounter = &(sDevIODb[sDevIOId.usObjectType].sMem.psCounter[sDevIOId.ulObjectNumber]);
			// on fait pointer le beuffer de réception des données sur la mémoire elle même
			sDevIOValue = psCounter->sValue ;
			break;
		case DEVIO_DATA_CHRONOMETER:
			psChronometer = &(sDevIODb[sDevIOId.usObjectType].sMem.psChronometer[sDevIOId.ulObjectNumber]);
			// on fait pointer le beuffer de réception des données sur la mémoire elle même
			sDevIOValue = psChronometer->sValue ;
			break;
		default :
			// rien à faire, la structure sDevIOvalue peut recevoir la valeur.
			break ;
		}

		// lecture mémoire de la valeur.	
		usErreur = DevIORead2(pszSymbole,DEVIO_NO_HANDLE,
									DEVIO_MEMORY,&sDevIOValue,
									&sDevIOStatus,&usDevIOState,&sDevIOTime,
									&sDevIOId);

		if(!usErreur)
		{
			// extraire la donnée en fonction du type
			ItpGetVal(sDevIOId, &sDevIOValue,pValeur) ;
		}
	}

return(usErreur);
}

USHORT   ItpSetValHandle(_DEVIO_OBJECT_HANDLE hDevioHandle, VALEUR Valeur)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_TIME sDevIOTime;
_DEVIO_VALUE sDevIOValue;
_DEVIO_ID sDevIOId;

	memset( &sDevIOValue, 0, sizeof sDevIOValue );

	// obtenir le type de la données
	usErreur = DevIOGetIdentity(NULL,hDevioHandle,&sDevIOId);

	if(!usErreur)
	{
		 // extraire la donnée en fonction du type
		ItpSetVal(sDevIOId, &sDevIOValue, Valeur) ;

		if (Valeur.ulHoro.Horo == 0 && Valeur.ulHoro.usMs == 0)
		{
			// L'horodatage est initialisée à l'heure courante
			DevIOGetTime(&sDevIOTime);
		}
		else
		{
			sDevIOTime.ulTimeT = Valeur.ulHoro.Horo;
			sDevIOTime.usMs = Valeur.ulHoro.usMs;
		}

		// écriture de la valeur.	
		usErreur = DevIOWrite2(NULL,hDevioHandle,
									DEVIO_MEMORY,&sDevIOValue,
									NULL,NULL,&sDevIOTime,
									&sDevIOId);
	}

return(usErreur);
}

USHORT   ItpSetValSymbole(PSZ pszSymbole, VALEUR Valeur)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_TIME sDevIOTime;
_DEVIO_VALUE sDevIOValue;
_DEVIO_ID sDevIOId;

	// obtenir le type de la données
	usErreur = DevIOGetIdentity(pszSymbole,	DEVIO_NO_HANDLE,&sDevIOId);

	if(!usErreur)
	{
		 // extraire la donnée en fonction du type
		ItpSetVal(sDevIOId, &sDevIOValue, Valeur) ;

		if (Valeur.ulHoro.Horo == 0 && Valeur.ulHoro.usMs == 0)
		{
			// L'horodatage est initialisée à l'heure courante
			DevIOGetTime(&sDevIOTime);
		}
		else
		{
			sDevIOTime.ulTimeT = Valeur.ulHoro.Horo;
			sDevIOTime.usMs = Valeur.ulHoro.usMs;
		}

		// écriture de la valeur.	
		usErreur = DevIOWrite2(pszSymbole,DEVIO_NO_HANDLE,
									DEVIO_MEMORY,&sDevIOValue,
									NULL,NULL,&sDevIOTime,
									&sDevIOId);
	}

return(usErreur);
}


VOID DevIOItpStateHoro2Ope(ITPELTSTACK Op1,ITPELTSTACK Op2,PITPELTSTACK pOp3)
{
USHORT	usEtatOp1;
USHORT	usEtatOp2;

	// Init de chacun des états
	usEtatOp1 = (USHORT)Op1.Valeur.usEtat;
	usEtatOp2 = (USHORT)Op2.Valeur.usEtat;

	// Si l'état de l'opérande est un état d'inhibition
	// l'état devient DEVIO_OPERAND_INHIBITION
	if(  usEtatOp1 == DEVIO_INHIBITION
	   ||usEtatOp1 == DEVIO_INHIBITION_ON
	   ||usEtatOp1 == DEVIO_TASK_INHIBITION_ON
	   ||usEtatOp1 == DEVIO_TRIGGER_INHIBITION_ON
	   ||usEtatOp1 == DEVIO_OPERAND_INHIBITION
	   ||usEtatOp1 == DEVIO_OPERAND_INHIBITION_ON
	   )
	{
		usEtatOp1 = DEVIO_OPERAND_INHIBITION_ON;
	}
	// Si l'état de l'opérande est une fin d'inhibition
	// l'état devient DEVIO_OPERAND_INHIBITION_OFF
	else if(  usEtatOp1 == DEVIO_INHIBITION_OFF
		    ||usEtatOp1 == DEVIO_TASK_INHIBITION_OFF
		    ||usEtatOp1 == DEVIO_TRIGGER_INHIBITION_OFF 
			||usEtatOp1 == DEVIO_OPERAND_INHIBITION_OFF
		   )
	{
		usEtatOp1 = DEVIO_OPERAND_INHIBITION_OFF;
	}

	// Si l'état de l'opérande est un état d'inhibition
	// l'état devient DEVIO_OPERAND_INHIBITION
	if(  usEtatOp2 == DEVIO_INHIBITION
	   ||usEtatOp2 == DEVIO_INHIBITION_ON
	   ||usEtatOp2 == DEVIO_TASK_INHIBITION_ON
	   ||usEtatOp2 == DEVIO_TRIGGER_INHIBITION_ON
	   ||usEtatOp2 == DEVIO_OPERAND_INHIBITION
	   ||usEtatOp2 == DEVIO_OPERAND_INHIBITION_ON
	   )
	{
		usEtatOp2 = DEVIO_OPERAND_INHIBITION_ON;
	}
	// Si l'état de l'opérande est une fin d'inhibition
	// l'état devient DEVIO_OPERAND_INHIBITION_OFF
	else if(  usEtatOp2 == DEVIO_INHIBITION_OFF
		    ||usEtatOp2 == DEVIO_TASK_INHIBITION_OFF
		    ||usEtatOp2 == DEVIO_TRIGGER_INHIBITION_OFF
			||usEtatOp1 == DEVIO_OPERAND_INHIBITION_OFF
		   )
	{
		usEtatOp2 = DEVIO_OPERAND_INHIBITION_OFF;
	}
	   

	// Si les deux statuts sont OK
	if(usEtatOp1 == DEVIO_OK && usEtatOp2 == DEVIO_OK)
	{
		// L'état retourné est OK
		pOp3->Valeur.usEtat = DEVIO_OK;
	}
	else // Il y a au moins un statut NON OK
	{
		// Si l'un des deux états est OK, on remonte l'autre (état inhibé possible)
		if(usEtatOp1 == DEVIO_OK)
		{
			pOp3->Valeur.usEtat = usEtatOp2;
		}
		else if(usEtatOp2 == DEVIO_OK)
		{
			pOp3->Valeur.usEtat = usEtatOp1;
		}
		// Si un des états est à DEVIO_OPERAND_INHIBITION_ON et l'autre
		// à  DEVIO_OPERAND_INHIBITION_OFF, c'est DEVIO_OPERAND_INHIBITION_ON
		// qui l'emporte
		else if(  (usEtatOp1 == DEVIO_OPERAND_INHIBITION_ON 
			       && usEtatOp2 == DEVIO_OPERAND_INHIBITION_OFF) 
				||(usEtatOp2 == DEVIO_OPERAND_INHIBITION_ON 
				   && usEtatOp1 == DEVIO_OPERAND_INHIBITION_OFF) )
		{
			pOp3->Valeur.usEtat = DEVIO_OPERAND_INHIBITION_ON;
		}
		// Si un des états est à DEVIO_OPERAND_INHIBITION_ON ,
		// c'est l'autre état qui l'emporte (forcément différent de DEVIO_OK,
		// de DEVIO_OPERAND_INHIBITION_OFF : cas traités haut dessus)
		else if(usEtatOp1 == DEVIO_OPERAND_INHIBITION_ON)
		{
			pOp3->Valeur.usEtat = usEtatOp2;
		}
		else if(usEtatOp2 == DEVIO_OPERAND_INHIBITION_ON)
		{
			pOp3->Valeur.usEtat = usEtatOp1;
		}
		// Si un des états est à DEVIO_OPERAND_INHIBITION_OFF ,
		// c'est l'autre état qui l'emporte (forcément différent de DEVIO_OK,
		// de DEVIO_OPERAND_INHIBITION_ON : cas traités haut dessus)
		else if(usEtatOp1 == DEVIO_OPERAND_INHIBITION_OFF)
		{
			pOp3->Valeur.usEtat = usEtatOp2;
		}
		else if(usEtatOp2 == DEVIO_OPERAND_INHIBITION_OFF)
		{
			pOp3->Valeur.usEtat = usEtatOp1;
		}
		// Le cas restant : les deux états sont différents de :
		// DEVIO_OK, DEVIO_OPERAND_INHIBITION_ON et DEVIO_OPERAND_INHIBITION_OFF
		// On prend le premier état
		else
		{
			pOp3->Valeur.usEtat = usEtatOp1;
		}
	}

	// horodatage le plus récent des opérandes
	pOp3->Valeur.ulHoro = Op1.Valeur.ulHoro.Horo > Op2.Valeur.ulHoro.Horo ? Op1.Valeur.ulHoro : Op1.Valeur.ulHoro.Horo == Op2.Valeur.ulHoro.Horo && Op1.Valeur.ulHoro.usMs > Op2.Valeur.ulHoro.usMs ? Op1.Valeur.ulHoro : Op2.Valeur.ulHoro;
}

USHORT DevIOItpInterpreteEquation(_PDEVIO_PASSPORT psPassport,
									DOUBLE *pdValue,PUSHORT pusState,
												_PDEVIO_TIME psTime,PCHAR pchEquation)
{
USHORT	usErreur = DEVIO_OK;
VALEUR	ItpValeur;
DOUBLE	dOldValue;

	*pusState = DEVIO_OK;

	dOldValue = *pdValue;
	
	if(pchEquation == NULL)
	{
		usErreur = DEVIO_BAD_CONFIG;
		*pusState = DEVIO_BAD_CONFIG ;
		*pdValue = 0.0 ;
		DevIOGetTime(psTime);
	}
	else
	{
		BOOL bArray = FALSE;
		// on indique la valeur qui sera empilée par l'interpréteur et restituée dans le
		// cas ou l'équation ne retourne pas de valeur => non modification de la variable
		// exemple cas d'un IF .. THEN .. ENDIF (pour le ELSE) non mentionné.
		usErreur = ItpGetValHandle(psPassport->sId.hObjectHandle, &ItpValeur, &bArray);

		if(!usErreur)
		{
			// appel de l'interpréteur
			usErreur = ItpExpression(&ItpValeur,pchEquation);

			if(!usErreur)
			{
				// dans tous le cas de figure les résultats sont rééls ou booléens
				*pdValue = ItpValeur.d ;
				// ED le 26/05/2004 : mise à jour de l'état en fonction des états des opérandes.
				if( ItpValeur.usEtat == DEVIO_TASK_INHIBITION_ON
					|| ItpValeur.usEtat == DEVIO_TRIGGER_INHIBITION_ON
					|| ItpValeur.usEtat == DEVIO_INHIBITION_ON
					|| ItpValeur.usEtat == DEVIO_INHIBITION 
					|| ItpValeur.usEtat == DEVIO_OPERAND_INHIBITION_ON 
					|| ItpValeur.usEtat == DEVIO_OPERAND_INHIBITION)
				{
					// SM le 03/06/2004
					// Dans le cas où au moins un opérande est inhibé
					// par une tache, automatiquement, manuellement,
					// ou qu'une variable élaborée de son équation est aussi "semi-inhibée"
					// Le statut de la variable élaboré devient
					// DEVIO_OPERAND_INHIBITION

					// Si la valeur n'a pas changée, c'est juste un changement d'état
					// (l'apparition d'un état "opérande inhibition")
					if(dOldValue == *pdValue)
					{
						*pusState = DEVIO_OPERAND_INHIBITION_ON;
					}
					else 
					{
						*pusState = DEVIO_OPERAND_INHIBITION;
					}
				}
				else if(ItpValeur.usEtat == DEVIO_TASK_INHIBITION_OFF
						|| ItpValeur.usEtat == DEVIO_TRIGGER_INHIBITION_OFF
						|| ItpValeur.usEtat == DEVIO_INHIBITION_OFF
						|| ItpValeur.usEtat == DEVIO_OPERAND_INHIBITION_OFF )
				{
					// Si la valeur n'a pas changée, c'est juste un changement d'état
					// (la disparition d'un état "opérande inhibition")
					if(dOldValue == *pdValue)
					{
						*pusState = DEVIO_OPERAND_INHIBITION_OFF;
					}
					else 
					{
						*pusState = DEVIO_OK;
					}
				}
				else
				{
					*pusState = (USHORT)ItpValeur.usEtat;
				}
				if (ItpValeur.ulHoro.Horo == 0 && ItpValeur.ulHoro.usMs == 0)
				{
					// L'horodatage est initialisée à l'heure courante
					DevIOGetTime(psTime);
				}
				else
				{
					psTime->ulTimeT = ItpValeur.ulHoro.Horo;
					psTime->usMs = ItpValeur.ulHoro.usMs;
				}
			}
			else
			{
				*pusState = DEVIO_BAD_PARAMETERS ;
				*pdValue = 0.0 ;
				DevIOGetTime(psTime);
			}
		}
	}

return(usErreur);
}


/*********************************************************************/
//
//   FONCTION: DevIOInterpreteAllEquations	
//
//   COMMENTAIRES: 
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/

BOOL bInterpreteAllEquations ;   // pour gestion de la réentrance..
								//	temporaire solution meilleure à cogiter

USHORT	DevIOInterpreteAllEquations(_PDEVIO_PASSPORT psPassportOperande,
									_DEVIO_STATE usStateIO,
									_DEVIO_TIME sTimeIO,
									_DEVIO_VALUE sValueIO)
{
USHORT usErreur  = DEVIO_OK ;
_DEVIO_VALUE sValue ; // pour calcul de la valeur (start pour un chronometre..)
_DEVIO_VALUE sValue2 ; // pour calcul de la valeur stop d'un chrnometre 
_DEVIO_STATE usState, usState2;
_DEVIO_TIME	 sHoro,sHoro2;	 // au sens de l'interpréteur.
_DEVIO_PASSPORT sPassport;
DEVIO_OBJECT_NUMBER usCmp ;

	if(!bInterpreteAllEquations)
	{
		// pour la réentrance : on mémorise que l'on est dans la fonction..car elle
		// peut se rappeler elle même à l'infini....
		bInterpreteAllEquations = TRUE ;

		if(!sDevIOInitialisation.bInterpreteInhibe)
		{
			// l'interprétation n'est pas inhibée

			// on calcule toutes les équations des variables physiques.
			for (usCmp = 0; usCmp < sDevIODb[DEVIO_DATA_PHYSICAL].ulNumber ; usCmp++)
			{
				if(sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[usCmp].sHeader.aucName[0] == 0)
					continue;

				// obtenir les infos d'accès à la variable
				DevIOGetPassport(NULL,
							sDevIODb[DEVIO_DATA_PHYSICAL].sMem.psPhysical[usCmp].sHeader.hHandle,
							&sPassport) ;

				if(DevIOStatePassportInibit(sPassport) == DEVIO_INHIBITION)
					continue;

				if (psPassportOperande != 0 && ItpHasHandle(psPassportOperande->sId.hObjectHandle, sPassport.sMem.psPhysical->pcEquationBin) != DEVIO_OK)
					continue;

				// valeur initiale de la variable.
				sValue.d = sPassport.sMem.psPhysical->dValue ;
				// calculer l'équation
				DevIOItpInterpreteEquation(&sPassport,
										&sValue.d,&usState,&sHoro,
										sPassport.sMem.psPhysical->pcEquationBin);
			
				if (sHoro.ulTimeT == sPassport.sMem.psPhysical->sHeader.sTime.ulTimeT &&
					sHoro.usMs == sPassport.sMem.psPhysical->sHeader.sTime.usMs)
					continue;

				// mettre à jour la variable.. attention ces fonctions peuvent être
				// REENTRANTE !!!! cas de blocage à voir..
				// Ex : VAR1 = E1 + VAR2
				//		VAR2 = VAR1 + E3
				DevIODbSetInterpretedIo(&sPassport,sValue,sValue,usState,sHoro);
			}

			// on calcule toutes les équations des variables logiques.
			for( usCmp = 0; usCmp < sDevIODb[DEVIO_DATA_LOGICAL].ulNumber; usCmp++ )
			{
				if( sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usCmp].sHeader.aucName[0] == 0 )
					continue;

				// obtenir les infos d'accès à la variable
				DevIOGetPassport( NULL,
								sDevIODb[DEVIO_DATA_LOGICAL].sMem.psLogical[usCmp].sHeader.hHandle,
								&sPassport );
				
				if( DevIOStatePassportInibit(sPassport) == DEVIO_INHIBITION )
					continue;

				if (psPassportOperande != 0 && ItpHasHandle(psPassportOperande->sId.hObjectHandle, sPassport.sMem.psPhysical->pcEquationBin) != DEVIO_OK)
					continue;

				// valeur initiale de la variable.Attention les var logiques sont des booléens.
				sValue.d = (DOUBLE)sPassport.sMem.psLogical->bValue;

				// calculer l'équation
				DevIOItpInterpreteEquation( &sPassport, &sValue.d, &usState, &sHoro,
											sPassport.sMem.psLogical->pcEquationBin );

				// Attention les var logiques sont des booléens.
				sValue.b = (BOOL)sValue.d;

				if (sHoro.ulTimeT == sPassport.sMem.psPhysical->sHeader.sTime.ulTimeT &&
					sHoro.usMs == sPassport.sMem.psPhysical->sHeader.sTime.usMs)
					continue;

				// mettre à jour la variable.. attention ces fonctions peuvent être
				// REENTRANTE !!!! cas de blocage à voir..
				// Ex : VAR1 = E1 + VAR2
				//		VAR2 = VAR1 + E3
				DevIODbSetInterpretedIo( &sPassport, sValue, sValue, usState, sHoro );
			}

			// on calcule toutes les équations des variables alarmes.
			for( usCmp = 0; usCmp < sDevIODb[DEVIO_DATA_ALARM].ulNumber; usCmp++ )
			{
				if( sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usCmp].sLogical.sHeader.aucName[0] == 0 )
					continue;

				if( sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usCmp].sLogical.sHeader.usStatus == DEVIO_NO_DATA )
					continue;

				// obtenir les infos d'accès à la variable
				DevIOGetPassport( NULL,
								sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usCmp].sLogical.sHeader.hHandle,
								&sPassport );
				
				if( DevIOStatePassportInibit(sPassport) == DEVIO_INHIBITION )
					continue;

				if (psPassportOperande != 0 && ItpHasHandle(psPassportOperande->sId.hObjectHandle, sPassport.sMem.psPhysical->pcEquationBin) != DEVIO_OK)
					continue;

				// valeur initiale de la variable.Attention les var logiques sont des booléens.
				sValue.d = (DOUBLE)sPassport.sMem.psAlarm->sLogical.bValue;

				// calculer l'équation
				DevIOItpInterpreteEquation( &sPassport, &sValue.d, &usState, &sHoro,
											sPassport.sMem.psAlarm->sLogical.pcEquationBin );

				// Attention les var logiques sont des booléens.
				sValue.b = (BOOL)sValue.d;

				if (sHoro.ulTimeT == sPassport.sMem.psPhysical->sHeader.sTime.ulTimeT &&
					sHoro.usMs == sPassport.sMem.psPhysical->sHeader.sTime.usMs)
					continue;

				// mettre à jour la variable.. attention ces fonctions peuvent être
				// REENTRANTE !!!! cas de blocage à voir..
				// Ex : VAR1 = E1 + VAR2
				//		VAR2 = VAR1 + E3
				DevIODbSetInterpretedIo( &sPassport, sValue, sValue, usState, sHoro );
			}

			// on calcule toutes les équations des variables compteurs.
			for (usCmp = 0; usCmp < sDevIODb[DEVIO_DATA_COUNTER].ulNumber ; usCmp++)
			{
				if(sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmp].sHeader.aucName[0] == 0)
					continue;

				// obtenir les infos d'accès à la variable
				DevIOGetPassport(NULL,
						sDevIODb[DEVIO_DATA_COUNTER].sMem.psCounter[usCmp].sHeader.hHandle,
						&sPassport) ;

				if(DevIOStatePassportInibit(sPassport) == DEVIO_INHIBITION)
					continue;

				if (psPassportOperande != 0 && ItpHasHandle(psPassportOperande->sId.hObjectHandle, sPassport.sMem.psPhysical->pcEquationBin) != DEVIO_OK)
					continue;

				// valeur initiale de la variable.Attention les compteurs sont des variables
				// avec des équations  booléennes.
				sValue.d = (DOUBLE) sPassport.sMem.psCounter->bEquationResult ;
				// calculer l'équation
				DevIOItpInterpreteEquation(&sPassport,&sValue.d,&usState,&sHoro,
										sPassport.sMem.psCounter->pcEquationBin);

				// Attention les var alarmes sont des booléens.
				sValue.b = (BOOL) sValue.d ;

				if (sHoro.ulTimeT == sPassport.sMem.psPhysical->sHeader.sTime.ulTimeT &&
					sHoro.usMs == sPassport.sMem.psPhysical->sHeader.sTime.usMs)
					continue;

				// mettre à jour la variable.. attention ces fonctions peuvent être
				// REENTRANTE !!!! cas de blocage à voir..
				// Ex : VAR1 = E1 + VAR2
				//		VAR2 = VAR1 + E3
				DevIODbSetInterpretedIo(&sPassport,sValue,sValue,usState,sHoro);
			}

			// on calcule toutes les équations des variables logiques.
			for (usCmp = 0; usCmp < sDevIODb[DEVIO_DATA_CHRONOMETER].ulNumber ; usCmp++)
			{
				if(sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmp].sHeader.aucName[0] == 0)
					continue;

				// obtenir les infos d'accès à la variable
				DevIOGetPassport(NULL,
					sDevIODb[DEVIO_DATA_CHRONOMETER].sMem.psChronometer[usCmp].sHeader.hHandle,
								&sPassport) ;

				if(DevIOStatePassportInibit(sPassport) == DEVIO_INHIBITION)
					continue;

				// valeur initiale de la variable.Attention les chonometre sont des variables
				// avec 2 équations  booléennes.
				// formule start
				sValue.d = (DOUBLE) sPassport.sMem.psChronometer->bEquationStartResult ;
				// calculer l'équation
				DevIOItpInterpreteEquation(&sPassport,&sValue.d,&usState,&sHoro,
										sPassport.sMem.psChronometer->pcEquationStartBin);

				// Attention les var logiques sont des booléens.
				sValue.b = (BOOL) sValue.d;

				// formule stopt
				sValue2.d = (DOUBLE) sPassport.sMem.psChronometer->bEquationStopResult ;
				// calculer l'équation
				DevIOItpInterpreteEquation(&sPassport,&sValue2.d,&usState2,&sHoro2,
										sPassport.sMem.psChronometer->pcEquationStopBin);

				// Attention les var logiques sont des booléens.
				sValue2.b = (BOOL) sValue2.d ;

				// L'état final est en priorité l'état de start puis l'état de stop si pas
				// d'erreur au start..
				if(usState2 && !usState)
					usState = usState2 ;

				// l'horodatage est l'horodatage le plus récent des deux équataions (calculé en
				// fonction de l'horodatage du plus récent opérande

				// mettre à jour la variable.. attention ces fonctions peuvent être
				// REENTRANTE !!!! cas de blocage à voir..
				// Ex : VAR1 = E1 + VAR2
				//		VAR2 = VAR1 + E3
				DevIODbSetInterpretedIo(&sPassport,sValue,sValue2,usState,sHoro);
			}
		}
	
	// on sort de la fonction ... la réentrance peut avoir lieu.

	bInterpreteAllEquations = FALSE ;
	}	
return(usErreur);
}


/*********************************************************************/
//
//   FONCTION: DevIOInterpreteEquation
//
//   COMMENTAIRES: 
//
//   PARAMETRES:
//
//   CODE DE RETOUR:
//
//*********************************************************************/

USHORT	DevIOInterpreteEquation(_DEVIO_OBJECT_HANDLE	hVarObjectHandle,	
								USHORT					usVarObjectType,
								DEVIO_OBJECT_NUMBER		usVarObjectNumber)
{
USHORT				usErreur  = DEVIO_OK ;
_DEVIO_VALUE		sVarValue, sVarValue2;
_DEVIO_STATE		usVarState, usVarState2;
_DEVIO_TIME			sVarHoro,sVarHoro2;	 // au sens de l'interpréteur.
_DEVIO_PASSPORT		sVarPassport;

	if(hVarObjectHandle != DEVIO_NO_HANDLE)
	{
		// obtenir les infos d'accès à la variable
		usErreur = DevIOGetPassport( NULL, hVarObjectHandle, &sVarPassport) ;

		if( !usErreur )
		{
			// Si la variable n'est pas inhibée
			if(DevIOStatePassportInibit(sVarPassport) != DEVIO_INHIBITION)
			{
				// Suivant le type de la variable destination
				switch(usVarObjectType)
				{
					case DEVIO_DATA_PHYSICAL :
						// valeur initiale de la variable.
						sVarValue.d = sVarPassport.sMem.psPhysical->dValue ;
						// calculer l'équation
						DevIOItpInterpreteEquation(&sVarPassport,&sVarValue.d,&usVarState,&sVarHoro,
												sVarPassport.sMem.psPhysical->pcEquationBin);

						// mettre à jour la variable.. attention ces fonctions peuvent être
						// REENTRANTE !!!! cas de blocage à voir..
						// Ex : VAR1 = E1 + VAR2
						//		VAR2 = VAR1 + E3
						DevIODbSetInterpretedIo(&sVarPassport,sVarValue,sVarValue,usVarState,sVarHoro);
						break;

					case DEVIO_DATA_LOGICAL :
						// valeur initiale de la variable.Attention les var logiques sont des booléens.
						sVarValue.d = (DOUBLE) sVarPassport.sMem.psLogical->bValue ;
						// calculer l'équation
						DevIOItpInterpreteEquation(&sVarPassport,&sVarValue.d,&usVarState,&sVarHoro,
												sVarPassport.sMem.psLogical->pcEquationBin);

						// Attention les var logiques sont des booléens.
						sVarValue.b = (BOOL) sVarValue.d ;


						// mettre à jour la variable.. attention ces fonctions peuvent être
						// REENTRANTE !!!! cas de blocage à voir..
						// Ex : VAR1 = E1 + VAR2
						//		VAR2 = VAR1 + E3
						DevIODbSetInterpretedIo(&sVarPassport,sVarValue,sVarValue,usVarState,sVarHoro);
						break;

					case DEVIO_DATA_ALARM:
						// valeur initiale de la variable.Attention les var logiques sont des booléens.
						sVarValue.d = (DOUBLE)sVarPassport.sMem.psAlarm->sLogical.bValue ;
						// calculer l'équation
						DevIOItpInterpreteEquation( &sVarPassport, &sVarValue.d, &usVarState, &sVarHoro,
													sVarPassport.sMem.psAlarm->sLogical.pcEquationBin);

						// Attention les var logiques sont des booléens.
						sVarValue.b = (BOOL)sVarValue.d;

						// mettre à jour la variable.. attention ces fonctions peuvent être
						// REENTRANTE !!!! cas de blocage à voir..
						// Ex : VAR1 = E1 + VAR2
						//		VAR2 = VAR1 + E3
						DevIODbSetInterpretedIo( &sVarPassport, sVarValue, sVarValue, usVarState, sVarHoro );
						break;

					case DEVIO_DATA_COUNTER :
						// valeur initiale de la variable.Attention les compteurs sont des variables
						// avec des équations  booléennes.
						sVarValue.d = (DOUBLE) sVarPassport.sMem.psCounter->bEquationResult ;
						// calculer l'équation
						DevIOItpInterpreteEquation(&sVarPassport,&sVarValue.d,&usVarState,&sVarHoro,
												sVarPassport.sMem.psCounter->pcEquationBin);

						// Attention les var logiques sont des booléens.
						sVarValue.b = (BOOL) sVarValue.d ;


						// mettre à jour la variable.. attention ces fonctions peuvent être
						// REENTRANTE !!!! cas de blocage à voir..
						// Ex : VAR1 = E1 + VAR2
						//		VAR2 = VAR1 + E3
						DevIODbSetInterpretedIo(&sVarPassport,sVarValue,sVarValue,usVarState,sVarHoro);
						break;

					case DEVIO_DATA_CHRONOMETER :
						// valeur initiale de la variable.Attention les chonometre sont des variables
						// avec 2 équations  booléennes.
						// formule start
						sVarValue.d = (DOUBLE) sVarPassport.sMem.psChronometer->bEquationStartResult ;

						// calculer l'équation
						DevIOItpInterpreteEquation(&sVarPassport,&sVarValue.d,&usVarState,&sVarHoro,
												sVarPassport.sMem.psChronometer->pcEquationStartBin);

						// Attention les var logiques sont des booléens.
						sVarValue.b = (BOOL) sVarValue.d ;

						// formule stop
						sVarValue2.d = (DOUBLE) sVarPassport.sMem.psChronometer->bEquationStopResult ;
						
						DevIOItpInterpreteEquation(&sVarPassport,&sVarValue2.d,&usVarState2,&sVarHoro2,
												sVarPassport.sMem.psChronometer->pcEquationStopBin);

						// Attention les var logiques sont des booléens.
						sVarValue2.b = (BOOL) sVarValue2.d ;

						// L'état final est en priorité l'état de start puis l'état de stop si pas
						// d'erreur au start..
						if(usVarState2 && !usVarState)
							usVarState = usVarState2 ;


						// mettre à jour la variable.. attention ces fonctions peuvent être
						// REENTRANTE !!!! cas de blocage à voir..
						// Ex : VAR1 = E1 + VAR2
						//		VAR2 = VAR1 + E3
						DevIODbSetInterpretedIo(&sVarPassport,sVarValue,sVarValue2,usVarState,sVarHoro);
						break;

					default:
						usErreur = DEVIO_BAD_OBJECT;
						break;
				}
			}
		}
	}
	else
	{
		usErreur = DEVIO_BAD_CONFIG;
	}
	return usErreur;
}


