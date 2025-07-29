/***E0***********************************************************************
*																			*
*	TECHNILOG	(c) Technilog - Gif Sur Yvette								*
*																			*
****E1***********************************************************************
*																			*
*	Nom du Module					: API									*
*	Nom du fichier					: Alarms.c								*
*	Numero de version				: 1.00									*
*	Date de derniere modification	: 20/05/2011							*
*																			*
****E2***********************************************************************
*																			*
*	DESCRIPTION : interface DevIO Alarmes									*
*																			*
*																			*
*																			*
*	COMPILATION :															*
*																			*
*																			*
*																			*
****E3***********************************************************************
* | Date         | Ver.Rev | Auteur | Origine                             |	*
* |--------------|---------|--------|-------------------------------------|	*
* | 20/05/2011   |   1.00  |  CT    | Creation                            |	*
* |              |         |        |                                     |	*
****E4***********************************************************************
*																			*
*	Liste des fonctions du fichier :										*
*		DevIOGetAlarmsList													*
*		DevIOFreeAlarmsList													*
*		DevIOSetAlarm														*
*		DevIODeleteAlarmInstance											*
*																			*
*																			*
*****E5*********************************************************************/

#define _DEVIO_API_


#include <windows.h>
//#include <stdlib.H>
#include <stdio.h>
//#include <string.H>
//#include <io.h>
#include <math.h>

//#include <sys\types.h>
//#include <sys\stat.h>

#include "servren.h"
#include "serv.h"

#include "DevIoKit.h"
#include "DevIO_srv.h"

#include "DevioAlarms.h"


extern USHORT DevioRedundancyRouteAlarmInstance(  USHORT usRid, ULONG Id );


_DEVIO_ALARM_INSTANCE sDevioAlarmInstance;


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : API											*
*	Nom Fonction           : DevIOGetAlarmsList								*
*																			*
*****************************************************************************
*																			*
*	Description : 															*
*																			*
*		Récupération de la liste complète des alarmes						*
*		y compris le nombre d'instance de chaque alarme (fronts)			*
*																			*
*																			*
*	Valeurs de retour :														*
*		Nombre d'alarme (y compris les instances							*
*		Pointeur sur la liste des alarmes									*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
DEVIO_API USHORT DevIOGetAlarmsList( PUSHORT pusNbAlarms, PDEVIO_ALARM *ppsList )
{
USHORT usError = DEVIO_OK;
DEVIO_OBJECT_NUMBER usIndex;
ULONG ulIndex;
_PDEVIO_ALARM_DATA pStruct;
PDEVIO_ALARM pAlarm = NULL;

	*pusNbAlarms = 0;

	if( sDevIODb[DEVIO_DATA_ALARM].ulNumber )
	{
		for( usIndex = 0; usIndex < sDevIODb[DEVIO_DATA_ALARM].ulNumber; usIndex++)
		{
			pStruct = &sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usIndex];

			// si entite existe
			if( pStruct->sLogical.sHeader.aucName[0] )
			{
				if( *pusNbAlarms )
					// ajout de memoire
					pAlarm = MemRealloc( pAlarm, ( *pusNbAlarms + 1 ) * sizeof( DEVIO_ALARM ));
				else
					// allocation memoire
					pAlarm = MemAlloc( sizeof( DEVIO_ALARM ));

				if( pAlarm )
				{
					memset( &pAlarm[*pusNbAlarms], 0, sizeof( DEVIO_ALARM ));

					pAlarm[*pusNbAlarms].number = (USHORT) usIndex;
					strcpy( pAlarm[*pusNbAlarms].name, pStruct->sLogical.sHeader.aucName );
					DevIOGetDescription( "", pStruct->sLogical.sHeader.hHandle, pAlarm[*pusNbAlarms].description );
					pAlarm[*pusNbAlarms].sourceHandle = pStruct->ulSourceHandle;
					pAlarm[*pusNbAlarms].maskHandle = pStruct->ulMaskHandle;

					// equipement ? (si DEVIO_UNSIGNIFIANT => pas d'equipement)
					if( pStruct->sLogical.ulEquipmentNumber < sDevIODb[DEVIO_EQUIPMENT].ulNumber )
						strcpy( pAlarm[*pusNbAlarms].equipment, sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[pStruct->sLogical.ulEquipmentNumber].sHeader.aucName );

					// cycle
					if(( !pStruct->bPulseFront ) && ( !pStruct->bPulseBack ))
					{
						if( !pStruct->shAcknowledgement )
							pAlarm[*pusNbAlarms].cycleType = STATE_WITHOUT_ACK;
						else
						{
							if( !pStruct->shEndIntervention )
								pAlarm[*pusNbAlarms].cycleType = STATE_WITH_ACK_WITHOUT_END;
							else
								pAlarm[*pusNbAlarms].cycleType = STATE_WITH_ACK_WITH_END;
						}
					}
					else
					{
						if( !pStruct->shEndIntervention )
							pAlarm[*pusNbAlarms].cycleType = PULSE_WITHOUT_END;
						else
							pAlarm[*pusNbAlarms].cycleType = PULSE_WITH_END;

						// type de front
						if(( pStruct->bPulseFront ) && ( pStruct->bPulseBack ))
							pAlarm[*pusNbAlarms].pulseType = PulseType_UP_DOWN;
						else if( pStruct->bPulseFront )
							pAlarm[*pusNbAlarms].pulseType = PulseType_UP;
						else if( pStruct->bPulseBack )
							pAlarm[*pusNbAlarms].pulseType = PulseType_DOWN;
						else
							pAlarm[*pusNbAlarms].pulseType = PulseType_NONE;
					}

					pAlarm[*pusNbAlarms].threshold1 = pStruct->sBoundInferior.dValue;
					pAlarm[*pusNbAlarms].threshold2 = pStruct->sBoundSuperior.dValue;

					// transformation des operateurs de comparaison
					// le fichier binaire ne contient que: rien,==,<>,< ou >, <= ou >=
					// la borne 1 est toujours la borne ou il y a < ou <=
					// la borne 2 est toujours la borne ou il y a > ou >=
					pAlarm[*pusNbAlarms].operator2 = pStruct->sBoundSuperior.shSignCompare;

					if( pStruct->sBoundInferior.shSignCompare == GREATER_THAN_OR_EQUAL_TO )
						pAlarm[*pusNbAlarms].operator1 = LESS_THAN_OR_EQUAL_TO;
					else if( pStruct->sBoundInferior.shSignCompare == GREATER_THAN )
						pAlarm[*pusNbAlarms].operator1 = LESS_THAN;
					else
						pAlarm[*pusNbAlarms].operator1 = pStruct->sBoundInferior.shSignCompare;

					// operateur logique ET/OU ou rien, c'est selon
					pAlarm[*pusNbAlarms].linkOperator = pStruct->usLogicalOperator;

					pAlarm[*pusNbAlarms].activationDelay = pStruct->ulDelayAlarmActivation;
					pAlarm[*pusNbAlarms].deactivationDelay = pStruct->ulDelayAlarmDeactivation;
					strcpy( pAlarm[*pusNbAlarms].activeStateText, pStruct->achAlarmMessageActive );
					strcpy( pAlarm[*pusNbAlarms].inactiveStateText, pStruct->achAlarmMessageUnactive );

					// valeur
					pAlarm[*pusNbAlarms].value = sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usIndex].sLogical.bValue;

					// il y a au moins 1 instance au meme indice dans le fichier des instances
					pAlarm[*pusNbAlarms].numberOfInstances = 1;
					pAlarm[*pusNbAlarms].instances = MemAlloc( sizeof( DEVIO_ALARM_INSTANCE ));

					pAlarm[*pusNbAlarms].instances->num = sDevioAlarmInstance.psInstance[usIndex].usNumInstance;
					pAlarm[*pusNbAlarms].instances->state = sDevioAlarmInstance.psInstance[usIndex].usState;
					pAlarm[*pusNbAlarms].instances->activationTime = sDevioAlarmInstance.psInstance[usIndex].timeActivation;
					pAlarm[*pusNbAlarms].instances->lastStateChangeTime = sDevioAlarmInstance.psInstance[usIndex].timeChangeLastState;
					pAlarm[*pusNbAlarms].instances->sourceValue = sDevioAlarmInstance.psInstance[usIndex].dValueSource;
					pAlarm[*pusNbAlarms].instances->sourceTime = sDevioAlarmInstance.psInstance[usIndex].timeSource;
					
					// recherche d'instances supplementaires
					for( ulIndex = sDevIODb[DEVIO_DATA_ALARM].ulNumber; ulIndex < sDevioAlarmInstance.ulNumber; ulIndex++ )
					{
						// attention l'alarme d'indice 0 existe donc un trou correspond au n° d'instance 0 !!
						if(( sDevioAlarmInstance.psInstance[ulIndex].usNumAlarm == usIndex )
						&& ( sDevioAlarmInstance.psInstance[ulIndex].usNumInstance > 0 ))
						{
							// ajout de memoire
							pAlarm[*pusNbAlarms].instances = MemRealloc( pAlarm[*pusNbAlarms].instances, ( pAlarm[*pusNbAlarms].numberOfInstances + 1 ) * sizeof( DEVIO_ALARM_INSTANCE ));

							pAlarm[*pusNbAlarms].instances[pAlarm[*pusNbAlarms].numberOfInstances].num = sDevioAlarmInstance.psInstance[ulIndex].usNumInstance;
							pAlarm[*pusNbAlarms].instances[pAlarm[*pusNbAlarms].numberOfInstances].state = sDevioAlarmInstance.psInstance[ulIndex].usState;
							pAlarm[*pusNbAlarms].instances[pAlarm[*pusNbAlarms].numberOfInstances].activationTime = sDevioAlarmInstance.psInstance[ulIndex].timeActivation;
							pAlarm[*pusNbAlarms].instances[pAlarm[*pusNbAlarms].numberOfInstances].lastStateChangeTime = sDevioAlarmInstance.psInstance[ulIndex].timeChangeLastState;
							pAlarm[*pusNbAlarms].instances[pAlarm[*pusNbAlarms].numberOfInstances].sourceValue = sDevioAlarmInstance.psInstance[ulIndex].dValueSource;
							pAlarm[*pusNbAlarms].instances[pAlarm[*pusNbAlarms].numberOfInstances].sourceTime = sDevioAlarmInstance.psInstance[ulIndex].timeSource;

							pAlarm[*pusNbAlarms].numberOfInstances++;
						}
					}
				}
				else
				{
					usError = DEVIO_SYSTEM_ERROR;
					*pusNbAlarms = 0;
					break;
				}

				(*pusNbAlarms)++;

			}
		}
	}
	else
		usError = DEVIO_NO_DATA;

	*ppsList = pAlarm;

return( usError );
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : API											*
*	Nom Fonction           : DevIOFreeAlarmsList							*
*																			*
*****************************************************************************
*																			*
*	Description : 															*
*																			*
*		Libération de la liste des alarmes									*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
DEVIO_API USHORT DevIOFreeAlarmsList( USHORT usNbAlarms, PDEVIO_ALARM psList )
{
USHORT usError = DEVIO_OK;
USHORT usIndex;

	if( psList )
	{
		// liberation de tous les pointeurs d'instances
		for( usIndex = 0; usIndex < usNbAlarms; usIndex++ )
		{
			if( psList[usIndex].instances )
				MemFree( psList[usIndex].instances );
		}

		// libération de la structure
		MemFree( psList );
	}
	else
		usError = DEVIO_SYSTEM_ERROR;

return( usError );
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : API											*
*	Nom Fonction           : DevIOSetAlarm									*
*																			*
*****************************************************************************
*																			*
*	Description : 															*
*																			*
*		Positionnement d'une alarme											*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
DEVIO_API USHORT DevIOSetAlarm( USHORT usNumAlarm, DEVIO_ALARM_INSTANCE alarmInstance )
{
USHORT usError = DEVIO_OK;
ULONG ulIndex;

	// si n° instance = 0, l'indice de l'instance = indice de l'alarme
	// si n° instance > 0, on est au dela du nombre total d'alarme
	if( sDevioAlarmInstance.psInstance )
	{
		if( usNumAlarm < sDevIODb[DEVIO_DATA_ALARM].ulNumber )
		{
			if( sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usNumAlarm].sLogical.sHeader.aucName[0] )
			{
				if( alarmInstance.num > 0 )
				{
					// recherche de l'instance si elle existe déjà
					if( sDevioAlarmInstance.ulNumber > sDevIODb[DEVIO_DATA_ALARM].ulNumber )
					{
						for( ulIndex = sDevIODb[DEVIO_DATA_ALARM].ulNumber; ulIndex < sDevioAlarmInstance.ulNumber; ulIndex++ )
						{
							if(( sDevioAlarmInstance.psInstance[ulIndex].usNumAlarm == usNumAlarm )
							&& ( sDevioAlarmInstance.psInstance[ulIndex].usNumInstance == alarmInstance.num ))
								// instance trouvee: mise a jour à l'indice en cours
								break;
						}

						// instance non trouvee
						if( ulIndex >= sDevioAlarmInstance.ulNumber )
						{
							// recherche d'1 eventuel trou
							for( ulIndex = sDevIODb[DEVIO_DATA_ALARM].ulNumber; ulIndex < sDevioAlarmInstance.ulNumber; ulIndex++ )
							{
								if( sDevioAlarmInstance.psInstance[ulIndex].usNumInstance == 0 )
									// trou trouve: mise à jour à l'indice en cours
									break;
							}
						}

						// si instance non trouvee ou pas de trou
						// ajout a l'indice max apres avoir augmenter la memoire
					}
					else
					{
						// il n'existe pas encore d'instance multiple d'alarme
						// ajout a l'indice max apres avoir augmenter la memoire

						// positionnement de l'indice max
						ulIndex = sDevioAlarmInstance.ulNumber;
					}

					// ajout de memoire si indice max
					if( ulIndex == sDevioAlarmInstance.ulNumber )
					{
						// 1 structure en +
						sDevioAlarmInstance.ulNumber++;
						sDevioAlarmInstance.psInstance = MemRealloc( sDevioAlarmInstance.psInstance, sDevioAlarmInstance.ulNumber * sizeof( _DEVIO_ALARM_DATA_INSTANCE ));
					}
				}
				else
				{
					// indice de mise a jour
					ulIndex = usNumAlarm;
				}
			}
			else
				usError = DEVIO_NO_DATA;
		}
		else
			usError = DEVIO_BAD_PARAMETERS;
	}
	else
		usError = DEVIO_SYSTEM_ERROR;

	// mise a jour
	if( !usError )
	{
		sDevioAlarmInstance.psInstance[ulIndex].usNumAlarm = usNumAlarm;
		sDevioAlarmInstance.psInstance[ulIndex].usNumInstance = alarmInstance.num;
		sDevioAlarmInstance.psInstance[ulIndex].usState = alarmInstance.state;
		sDevioAlarmInstance.psInstance[ulIndex].timeActivation = alarmInstance.activationTime;
		sDevioAlarmInstance.psInstance[ulIndex].timeChangeLastState = alarmInstance.lastStateChangeTime;
		sDevioAlarmInstance.psInstance[ulIndex].timeSource = alarmInstance.sourceTime;
		sDevioAlarmInstance.psInstance[ulIndex].dValueSource = alarmInstance.sourceValue;

		// routage RD
		DevioRedundancyRouteAlarmInstance( DEVIO_RID_RD_REALTIME, ulIndex );
	}

return( usError );
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : API											*
*	Nom Fonction           : DevIODeleteAlarmInstance						*
*																			*
*****************************************************************************
*																			*
*	Description : 															*
*																			*
*		Suppression d'une instance d'une alarme								*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
DEVIO_API USHORT DevIODeleteAlarmInstance( USHORT usNumAlarm, USHORT usNumInstance )
{
USHORT usError = DEVIO_OK;
ULONG ulIndex;

	// si n° instance = 0, l'indice de l'instance = indice de l'alarme
	// si n° instance > 0, on est au dela du nombre total d'alarme
	if( sDevioAlarmInstance.psInstance )
	{
		if( usNumAlarm < sDevIODb[DEVIO_DATA_ALARM].ulNumber )
		{
			if( sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[usNumAlarm].sLogical.sHeader.aucName[0] )
			{
				if( usNumInstance > 0 )
				{
					if( sDevioAlarmInstance.ulNumber > sDevIODb[DEVIO_DATA_ALARM].ulNumber )
					{
						// recherche de l'instance
						for( ulIndex = sDevIODb[DEVIO_DATA_ALARM].ulNumber; ulIndex < sDevioAlarmInstance.ulNumber; ulIndex++ )
						{
							if(( sDevioAlarmInstance.psInstance[ulIndex].usNumAlarm == usNumAlarm )
							&& ( sDevioAlarmInstance.psInstance[ulIndex].usNumInstance == usNumInstance ))
							{
								// instance trouvee
								memset( &sDevioAlarmInstance.psInstance[ulIndex], 0, sizeof( _DEVIO_ALARM_DATA_INSTANCE ));
								break;
							}
						}

						if( ulIndex >= sDevioAlarmInstance.ulNumber )
							// instance non trouvee
							usError = DEVIO_NOT_FOUND;
					}
					else
						usError = DEVIO_BAD_PARAMETERS;
				}
				else
				{
					memset( &sDevioAlarmInstance.psInstance[usNumAlarm], 0, sizeof( _DEVIO_ALARM_DATA_INSTANCE ));
					sDevioAlarmInstance.psInstance[usNumAlarm].usNumAlarm = usNumAlarm;
				}
			}
			else
				usError = DEVIO_NO_DATA;
		}
		else
			usError = DEVIO_BAD_PARAMETERS;

	}
	else
		usError = DEVIO_SYSTEM_ERROR;

return( usError );
}

USHORT DevIOComparisonCodeConversion (BOOL bBorneInf, SHORT shCodeConfig, SHORT *pshCodeCompil)
{
	// shCodeConfig : code d'opérateur de comparaison dans la base de données DevIO
	// pshCodeCompil : code d'opérateur de comparaison dans une équation binaire (pseudo code) DevIO
	// bBorneInf : traitement d'une borne inférieure ou supérieure

	switch (shCodeConfig)
	{
		case 1: // =
			*pshCodeCompil = 70;
			break;
		case 2: // <>
			*pshCodeCompil = 75;
			break;
		case 3: // < ou >
			if (bBorneInf)
				*pshCodeCompil = 74; // <
			else
				*pshCodeCompil = 72; // >
			break;
		case 4: // <= ou >=
			if (bBorneInf)
				*pshCodeCompil = 73; // <=
			else
				*pshCodeCompil = 71; // >=
			break;
		default:
			return DEVIO_BAD_PARAMETERS;
	}

	return DEVIO_OK;
}

USHORT DevIOLLogicalOperatorCodeConversion (USHORT usCodeConfig, USHORT *pusCodeCompil)
{
	// usCodeConfig : code de l'opérateur logique (ET/OU) dans la base de données DevIO
	// pusCodeCompil : code de l'opérateur logique (ET/OU) dans une équation binaire (pseudo code) DevIO

	switch (usCodeConfig)
	{
		case 1: // ET
			*pusCodeCompil = 50;
			break;
		case 2: // OU
			*pusCodeCompil = 51;
			break;
		default:
			return DEVIO_BAD_PARAMETERS;
	}

	return DEVIO_OK;
}

USHORT DevIOAlarmEquation(_PDEVIO_ALARM_DATA psDevioAlarm)
{
	USHORT usErreur = DEVIO_OK;

	//	SI l'info source est logique
	//		SI Etat 1 ou sur front (montant, descendant ou les deux) :
	//			= <Source>
	//			--> 1|<Hdl source>|3|150
	//		SI Etat 0
	//			= Not <Source>
	//			--> 1|<Hdl source>|3|10|150
	//
	//	SI l'info source est analogique
	//		SI une seule borne (inférieure ou supérieure)
	//			IF (<Source> <opérateur de comparaison> <val borne>) THEN = TRUE ELSE = FALSE FINSI
	//			Borne constante positive ou nulle
	//				90|11|14|17|1|<Hdl source>|3|0|2,<val borne>|<code opérateur de comparaison>|91|0|2,1|91|0|2,0|91|150
	//			Borne constante négative
	//				90|12|15|18|1|<Hdl source>|3|0|2,<val borne>|11|<code opérateur de comparaison>|91|0|2,1|91|0|2,0|91|150
	//			Borne variable
	//				90|12|15|18|1|<Hdl source>|3|1|<handle variable borne>|3|<code opérateur de comparaison>|91|0|2,1|91|0|2,0|91|150
	//		SI deux bornes (inférieure et supérieure)
	//			IF (<Source> <opérateur de comparaison inf> <val borne inf> AND/OR 
	//				<Source> <opérateur de comparaison sup> <val borne sup>) THEN = TRUE ELSE = FALSE FINSI
	//			2 Bornes constantes positives ou nulles
	//				90|18|21|24|1|<Hdl source>|3|0|2,<val borne inf>|<code opérateur de comparaison inf>|
	//							1|<Hdl source>|3|0|2,<val borne sup>|<code opérateur de comparaison sup>|<50 = AND, 51 = OR>|91|0|2,1|91|0|2,0|91|150
	//			1 Borne constante positive ou nulle et une borne constante négative
	//				90|19|22|25|1|<Hdl source>|3|0|2,<val borne inf>|<code opérateur de comparaison inf>|
	//							1|<Hdl source>|3|0|2,<val borne sup>|<code opérateur de comparaison sup>|<50 = AND, 51 = OR>|91|0|2,1|91|0|2,0|91|150
	//			2 Bornes constantes négatives
	//				90|20|23|26|1|<Hdl source>|3|0|2,<val borne inf>|<code opérateur de comparaison inf>|
	//							1|<Hdl source>|3|0|2,<val borne sup>|<code opérateur de comparaison sup>|<50 = AND, 51 = OR>|91|0|2,1|91|0|2,0|91|150
	//          2 Bornes variables
	//				90|20|23|26|1|<Hdl source>|3|1|<handle variable borne>|3|<code opérateur de comparaison inf>|
	//							1|<Hdl source>|3|1|<handle variable borne>|3|<code opérateur de comparaison sup>|<50 = AND, 51 = OR>|91|0|2,1|91|0|2,0|91|150
	//          1 Borne variable et 1 Borne constante positive (l'ordre n'a pas d'importance)
	//				90|19|22|25|1|<Hdl source>|3|1|<handle variable borne>|3|<code opérateur de comparaison inf>|
	//							1|<Hdl source>|3|0|2,<val borne sup>|<code opérateur de comparaison sup>|<50 = AND, 51 = OR>|91|0|2,1|91|0|2,0|91|150
	//          1 Borne variable et 1 Borne constante négative (l'ordre n'a pas d'importance)
	//				90|20|23|26|1|<Hdl source>|3|1|<handle variable borne>|3|<code opérateur de comparaison inf>|
	//							1|<Hdl source>|3|0|2,<val borne sup>|<code opérateur de comparaison sup>|<50 = AND, 51 = OR>|91|0|2,1|91|0|2,0|91|150
	//
	//	<val borne> 
	//		si >= 0 : valeur avec 10 digits et exposant. exemple : 5 --> 5.0000000000e+000
	//		si < 0 : valeur positive avec 10 digits et exposant suivi du code "11".  exemple : -5 --> 5.0000000000e+000|11
	//
	//	<code opérateur de comparaison> : 70 =
	//									  71 >=
	//									  72 >
	//									  73 <=
	//									  74 <
	//									  75 <>
	//
	//	Dans la structure _PDEVIO_ALARM_DATA, les code pour les opérateurs de comparaison sont :
	//									  1 =
	//									  2 <>
	//									  3 > pour borne inf, < pour borne sup
	//									  4 >= pour borne inf, <= pour borne sup


	if (psDevioAlarm->sBoundInferior.shSignCompare == 0 && psDevioAlarm->sBoundSuperior.shSignCompare == 0)
	{
		// Pas de borne : la source est logique
		sprintf(psDevioAlarm->sLogical.pcEquationBin, "1|%ld|3|", psDevioAlarm->ulSourceHandle);
		if (psDevioAlarm->shOnStateAlarm == 0)
			strcat(psDevioAlarm->sLogical.pcEquationBin, "10|");
		strcat(psDevioAlarm->sLogical.pcEquationBin, "150");
	}
	else if (psDevioAlarm->sBoundInferior.shSignCompare == 0 || psDevioAlarm->sBoundSuperior.shSignCompare == 0)
	{
		// Une seule borne pour une source analogique

		BOOL bBorneInf = (psDevioAlarm->sBoundInferior.shSignCompare == 0) ? FALSE : TRUE;
		DOUBLE dBorne = (bBorneInf == TRUE) ? psDevioAlarm->sBoundInferior.dValue : psDevioAlarm->sBoundSuperior.dValue;
		_DEVIO_OBJECT_HANDLE hBorne = (bBorneInf == TRUE) ? psDevioAlarm->sBoundInferior.hHandle : psDevioAlarm->sBoundSuperior.hHandle;
		SHORT shSignCompare = (bBorneInf == TRUE) ? psDevioAlarm->sBoundInferior.shSignCompare : psDevioAlarm->sBoundSuperior.shSignCompare;
		SHORT shCodeComparisonOperator;

		usErreur = DevIOComparisonCodeConversion(bBorneInf, shSignCompare, &shCodeComparisonOperator);

		if (usErreur == DEVIO_OK)
		{
			sprintf(psDevioAlarm->sLogical.pcEquationBin, "90|");
			if (dBorne >= 0 && hBorne == DEVIO_NO_HANDLE)
				// Borne constante positive
				strcat(psDevioAlarm->sLogical.pcEquationBin, "11|14|17|");
			else
				// Borne constante négative ou Borne variable
				strcat(psDevioAlarm->sLogical.pcEquationBin, "12|15|18|");

			sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
					 "1|%ld|3|", psDevioAlarm->ulSourceHandle);

			if(hBorne == DEVIO_NO_HANDLE)
				// Borne constante (positive ou négative)
				sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
						 "0|2,%.10e|", fabs(dBorne));
			else
				// Borne variable
				sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
						 "1|%ld|3|", hBorne);

			if (dBorne < 0 && hBorne == DEVIO_NO_HANDLE)
				// Borne constante négative
				strcat(psDevioAlarm->sLogical.pcEquationBin, "11|");

			sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
					 "%d|91|0|2,1|91|0|2,0|91|150", shCodeComparisonOperator);
		}
		
	}
	else
	{
		// Deux bornes pour une source analogique

		SHORT shCodeComparisonOperatorInf;
		SHORT shCodeComparisonOperatorSup;
		USHORT usCodeLogicalOperator;

		usErreur = DevIOComparisonCodeConversion(TRUE, psDevioAlarm->sBoundInferior.shSignCompare, &shCodeComparisonOperatorInf);

		if(usErreur == DEVIO_OK)
		{
			usErreur = DevIOComparisonCodeConversion(FALSE, psDevioAlarm->sBoundSuperior.shSignCompare, &shCodeComparisonOperatorSup);

			if(usErreur == DEVIO_OK)
			{
				usErreur = DevIOLLogicalOperatorCodeConversion (psDevioAlarm->usLogicalOperator, &usCodeLogicalOperator);

				if(usErreur == DEVIO_OK)
				{
					sprintf(psDevioAlarm->sLogical.pcEquationBin, "90|");
					if (psDevioAlarm->sBoundInferior.hHandle == DEVIO_NO_HANDLE && psDevioAlarm->sBoundSuperior.hHandle == DEVIO_NO_HANDLE)
					{
						//
						// 2 Bornes constantes
						//
						if (psDevioAlarm->sBoundInferior.dValue >= 0 && psDevioAlarm->sBoundSuperior.dValue >= 0)
							// Deux bornes constantes positives
							strcat(psDevioAlarm->sLogical.pcEquationBin, "18|21|24|");
						else if ((psDevioAlarm->sBoundInferior.dValue >= 0) || (psDevioAlarm->sBoundSuperior.dValue >= 0))
							// une borne constante négative
							strcat(psDevioAlarm->sLogical.pcEquationBin, "19|22|25|");
						else
							// deux bornes constante négatives
							strcat(psDevioAlarm->sLogical.pcEquationBin, "20|23|26|");
					}
					else if (psDevioAlarm->sBoundInferior.hHandle == DEVIO_NO_HANDLE || psDevioAlarm->sBoundSuperior.hHandle == DEVIO_NO_HANDLE)
					{
						//
						// 1 Borne variable et 1 Borne constante (positive ou négative)
						//
						if (psDevioAlarm->sBoundInferior.hHandle == DEVIO_NO_HANDLE && psDevioAlarm->sBoundInferior.dValue >= 0 ||
							psDevioAlarm->sBoundSuperior.hHandle == DEVIO_NO_HANDLE && psDevioAlarm->sBoundSuperior.dValue >= 0)
						{
							// La Borne constante est positive
							strcat(psDevioAlarm->sLogical.pcEquationBin, "19|22|25|");
						}
						else
						{
							// La Borne constante est négative
							strcat(psDevioAlarm->sLogical.pcEquationBin, "20|23|26|");
						}
					}
					else
					{
						//
						// 2 Bornes variables
						//
						strcat(psDevioAlarm->sLogical.pcEquationBin, "20|23|26|");
					}

					sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
							 "1|%ld|3|", psDevioAlarm->ulSourceHandle);

					if (psDevioAlarm->sBoundInferior.hHandle == DEVIO_NO_HANDLE)
					{
						// La borne inférieure est constante
						sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
								 "0|2,%.10e|", fabs(psDevioAlarm->sBoundInferior.dValue));

						if (psDevioAlarm->sBoundInferior.dValue < 0)
							// La borne inférieure est constante et négative
							strcat(psDevioAlarm->sLogical.pcEquationBin, "11|");
					}
					else
						// La borne inférieure est variable
						sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
								 "1|%ld|3|", psDevioAlarm->sBoundInferior.hHandle);



					sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
							 "%d|1|%ld|3|", shCodeComparisonOperatorInf, psDevioAlarm->ulSourceHandle);

					if (psDevioAlarm->sBoundSuperior.hHandle == DEVIO_NO_HANDLE)
					{
						// La Borne supérieure est constante
						sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
								 "0|2,%.10e|", fabs(psDevioAlarm->sBoundSuperior.dValue));

						if (psDevioAlarm->sBoundSuperior.dValue < 0)
							// La borne supérieure est constante et négative
							strcat(psDevioAlarm->sLogical.pcEquationBin, "11|");
					}
					else
						// La borne supérieure est variable
						sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
								 "1|%ld|3|", psDevioAlarm->sBoundSuperior.hHandle);


					sprintf(&psDevioAlarm->sLogical.pcEquationBin[strlen(psDevioAlarm->sLogical.pcEquationBin)], 
							 "%d|%d|91|0|2,1|91|0|2,0|91|150", shCodeComparisonOperatorSup, usCodeLogicalOperator);
				}
			}
		}
	}

	return usErreur;
}

USHORT DevIOSetConstantBound2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
								   BOOL bLowerBound,
									double value, _PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dans cette version
_DEVIO_PASSPORT sPassport ;

	if(!sDevIOClient.bStop)
	{
		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			if(psDevIOId)
			{
				// retourner les informations
				*psDevIOId = sPassport.sId ;
			}

			if(sPassport.sId.usObjectType == DEVIO_DATA_ALARM)
			{
				USHORT usErreur;
				_PDEVIO_ALARM_DATA psAlarm = &sDevIODb[DEVIO_DATA_ALARM].sMem.psAlarm[sPassport.sId.ulObjectNumber];

				if (bLowerBound && psAlarm->sBoundInferior.hHandle == DEVIO_NO_HANDLE && psAlarm->sBoundInferior.shSignCompare != 0)
					psAlarm->sBoundInferior.dValue = value;
				else if (!bLowerBound && psAlarm->sBoundSuperior.hHandle == DEVIO_NO_HANDLE && psAlarm->sBoundSuperior.shSignCompare != 0)
					psAlarm->sBoundSuperior.dValue = value;
				else
					return DEVIO_ILLEGAL;

				if (psAlarm->sLogical.pcEquationBin != 0)
					psAlarm->sLogical.pcEquationBin = MemRealloc(psAlarm->sLogical.pcEquationBin, 1024);
				if (psAlarm->sLogical.pcEquationBin == 0)
					return DEVIO_SYSTEM_ERROR;
				usErreur = DevIOAlarmEquation( psAlarm );
				psAlarm->sLogical.pcEquationBin = MemRealloc(psAlarm->sLogical.pcEquationBin, strlen(psAlarm->sLogical.pcEquationBin) + 1);
				return usErreur;
			}
			else
			{
				usErreur = DEVIO_NOT_SUPPORTED;
			}
		}
		else
		{
			DevIOIdUnsignifiant(psDevIOId);
		}
	}
	else
	{
		usErreur = DEVIO_WAIT_INIT ;
	}

return(usErreur);
}

DEVIO_API USHORT DevIOSetConstantBound(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
								   BOOL bLowerBound,
									double value, _PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ; // par défaut : non supporté dans cette version

	usErreur = DevIoDBLock("DevIOSetConstantBound");

	if(!usErreur)
	{
		usErreur = DevIOSetConstantBound2(pszName, hDevIOHandle, bLowerBound, value, psDevIOId);

		DevIoDBUnLock("DevIOSetConstantBound");
	}

return(usErreur);
}
