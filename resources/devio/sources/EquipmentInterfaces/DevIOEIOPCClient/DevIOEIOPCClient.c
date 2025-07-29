/******************************************************************************/
//
// NOM DU FICHIER: DevIOOPCClient.c			
//								
//   COMMENTAIRES:				
//
//   
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_


#define INCL_BASE//g:\devio\include


#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIOCreateThread.h"
#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOOPCClient.h"

#include<conio.h>


// Version de l'IE OPC Client
PSZ pszOPCClientVersion = "V2.01";

P_OPC_EQUIP_CONTEXT pstrEquipOPCContext=NULL;
USHORT	G_usOPCServerNumber = 0;

USHORT DevIOOPCClientUnsollicitedDataCallBack(OPCINFOVAR sOPCInfoVar);

USHORT DevIOOPCCLientAdress2Item(CHAR acParamEquip[], CHAR acBlocAddress[], CHAR acAddress[], PCHAR pacItem);							

USHORT DevIOOPCTypeOfValue2Write(PDEVIO_SRV_OBJECT psObject, POPCITEM psOpcVar, POPCINFOVAR psOPCInfoVar);

VOID DevIoOPCClientCallBack(OPCINFOVAR sOPCInfoVar);

USHORT DevIOOPCClientState2DevIOState(USHORT usOPCState);

USHORT DevIOOPCClientReturn2DevIOReturn(USHORT usOPCReturn);

USHORT DevIOOPCClientType2DevIOType(OPCINFOVAR sOPCInfoVar);

VOID DevIOOPCClientValue2DevIOValue(OPCINFOVAR sOPCInfoVar, PDEVIO_SRV_OBJECT psObject);

VOID DevIOOPCClientTimeOPCToTimeDevIO(FILETIME fOpcTime,_PDEVIO_TIME pstrDevioTime);

USHORT DevIOType2OPCClientType(USHORT usDevIOType);


//Str Global pour le traitement dans la CallBAck
DEVIO_SRV_READWRITE ReadWriteDataCb;


typedef struct _sDevIoContext{
	BOOL  bScreen;
	UCHAR aucInternalName[DEVIO_NAME_LAYER+1];	// nom symbolique de l'exécutable
	UCHAR aucServerName[DEVIO_NAME_LAYER+1];	// nom symbolique du serveur.
	_DEVIO_OBJECT_HANDLE	hHandle;			// handle du canal dans la base.
	USHORT usInterfaceNumber;					// indexe dans la base
	USHORT usCmpSend;							// nombre d'émission
	BOOL bLog;
}DEVIO_CONTEXT,PDEVIO_CONTEXT;

DEVIO_CONTEXT sDevIOContext;						// context de la OPCClientation.


typedef struct _DevIoUnsollicitedDat{
	USHORT          usLength;
	PDEVIO_SRV_READ pReadData; // OPCClientation de données non sollicitées.
}DEVIO_UNSOLLICITED_DATA, *PDEVIO_UNSOLLICITED_DATA ;

DEVIO_UNSOLLICITED_DATA DevioUnsollicitedData;


USHORT DevIOOPCClientState2DevIOState(USHORT usOPCState)
{
USHORT usDevIOState = DEVIO_BAD_PARAMETERS;

	switch(usOPCState)
	{
	case OPC_QUALITY_OK: 
		usDevIOState = DEVIO_OK;
		break;
	case OPC_QUALITY_ERR_OCCURRED:
		usDevIOState = DEVIO_BAD_PARAMETERS;
		break;
	case OPC_QUALITY_PARAM_INVALID:
		usDevIOState = DEVIO_BAD_PARAMETERS;
		break;
	case OPC_QUALITY_MEMORY:
		usDevIOState = DEVIO_BAD_PARAMETERS;
		break;
	case OPC_QUALITY_ITEM_NOTCONNECT:
		usDevIOState = DEVIO_NO_DATA;
		break;
	case OPC_QUALITY_BAD_CONNECTION:
		usDevIOState = DEVIO_DISCONNECTION;
		break;
	};

	if( usOPCState != OPC_QUALITY_OK )
		DevIOScreenMsg( DEVIO_SCR_RED, "\nDevIOOPCClientState2DevIOState OPC:%u, %s", usOPCState, DevIOStatus2Text( usDevIOState ));

return usDevIOState;
}


USHORT DevIOOPCClientReturn2DevIOReturn(USHORT usOPCReturn)
{

USHORT usDevIOReturn = DEVIO_BAD_CONFIG;

	switch(usOPCReturn)
	{
	case OPC_OK:
		usDevIOReturn = DEVIO_OK;
		break;
	case OPC_ERR_READ:
		usDevIOReturn = DEVIO_NOT_FOUND;
		break;
	case OPC_ERR_WRITE:
		usDevIOReturn = DEVIO_NOT_FOUND;
		break;
	case OPC_ERR_GROUP:
		usDevIOReturn = DEVIO_BAD_CONFIG;
		break;
	case OPC_ERR_SERVER:
		usDevIOReturn = DEVIO_BAD_CONFIG;
		break;
	case OPC_ERR_CONNECT:
		usDevIOReturn = DEVIO_DISCONNECTION;
		break;
	case OPC_ERR_BROWSE_SERVER:
		usDevIOReturn = DEVIO_BAD_CONFIG;
		break;
	case OPC_ERR_BROWSE_ITEM:
		usDevIOReturn = DEVIO_BAD_CONFIG;
		break;
	case OPC_ERR_FCTINIT:
		usDevIOReturn = DEVIO_BAD_CONFIG;
		break;
	case OPC_ERR_START:
		usDevIOReturn = DEVIO_BAD_CONFIG;
		break;
	case OPC_ERR_TYPEIO:
		usDevIOReturn = DEVIO_BAD_CONFIG;
		break;
	case OPC_ERR_STARTDATA:
		usDevIOReturn = DEVIO_WAIT_INIT;
		break;
	};

	if( usDevIOReturn != DEVIO_OK )
		DevIOScreenMsg( DEVIO_SCR_RED, "\nDevIOOPCClientReturn2DevIOReturn OPC:%u, %s", usOPCReturn, DevIOStatus2Text( usDevIOReturn ));

return usDevIOReturn;
}


USHORT DevIOOPCClientType2DevIOType(OPCINFOVAR sOPCInfoVar)
{
USHORT usDevIOType = DEVIO_OK;


	switch(sOPCInfoVar.usFormat)
	{
	case OPCDEVIO_DATA_BOOL:
		usDevIOType = DEVIO_DATA_BOOL;//Type Var 
		break;

	case OPCDEVIO_DATA_BYTE:
		usDevIOType = DEVIO_DATA_BYTE;
		break;

	case OPCDEVIO_DATA_CHAR:
		usDevIOType = DEVIO_DATA_CHAR;
		break;

	case OPCDEVIO_DATA_USHORT:
		usDevIOType = DEVIO_DATA_USHORT;
		break;

	case OPCDEVIO_DATA_SHORT:
		usDevIOType = DEVIO_DATA_SHORT;
		break;

	case OPCDEVIO_DATA_INT:
		usDevIOType = DEVIO_DATA_INT;
		break;

	case OPCDEVIO_DATA_UINT:
		usDevIOType = DEVIO_DATA_UINT;
		break;

	case OPCDEVIO_DATA_ULONG:
		usDevIOType = DEVIO_DATA_ULONG;
		break;

	case OPCDEVIO_DATA_LONG:
		usDevIOType = DEVIO_DATA_LONG;
		break;

	case OPCDEVIO_DATA_FLOAT:
		usDevIOType = DEVIO_DATA_FLOAT;
		break;

	case OPCDEVIO_DATA_DOUBLE:
		usDevIOType = DEVIO_DATA_DOUBLE;
		break;
	
	case OPCDEVIO_DATA_STRING:
		usDevIOType = DEVIO_DATA_STRING;
		break;

	case OPCDEVIO_DATA_DAY_TIME:
		usDevIOType = DEVIO_DATA_DAY_TIME;
		break;

	case OPCDEVIO_DATA_ARRAY:
		usDevIOType = DEVIO_DATA_ARRAY;
		break;
	default:
		usDevIOType = DEVIO_NO_DATA;
		break;
	}

return usDevIOType;
}


USHORT DevIOType2OPCClientType(USHORT usDevIOType)
{
USHORT usOpcType = DEVIO_OK;


	switch(usDevIOType)
	{
	case DEVIO_DATA_BOOL:
		usOpcType = OPCDEVIO_DATA_BOOL;//Type Var 
		break;

	case DEVIO_DATA_BYTE:
		usOpcType = OPCDEVIO_DATA_BYTE;
		break;

	case DEVIO_DATA_CHAR:
		usOpcType = OPCDEVIO_DATA_CHAR;
		break;

	case DEVIO_DATA_USHORT:
		usOpcType = OPCDEVIO_DATA_USHORT;
		break;

	case DEVIO_DATA_SHORT:
		usOpcType = OPCDEVIO_DATA_SHORT;
		break;

	case DEVIO_DATA_INT:
		usOpcType = OPCDEVIO_DATA_INT;
		break;

	case DEVIO_DATA_UINT:
		usOpcType = OPCDEVIO_DATA_UINT;
		break;

	case DEVIO_DATA_ULONG:
		usOpcType = OPCDEVIO_DATA_ULONG;
		break;

	case DEVIO_DATA_LONG:
		usOpcType = OPCDEVIO_DATA_LONG;
		break;

	case DEVIO_DATA_FLOAT:
		usOpcType = OPCDEVIO_DATA_FLOAT;
		break;

	case DEVIO_DATA_DOUBLE:
		usOpcType = OPCDEVIO_DATA_DOUBLE;
		break;
	
	case DEVIO_DATA_STRING:
		usOpcType = OPCDEVIO_DATA_STRING;
		break;

	case DEVIO_DATA_DAY_TIME:
		usOpcType = OPCDEVIO_DATA_DAY_TIME;
		break;

	case DEVIO_DATA_ARRAY:
		usOpcType = OPCDEVIO_DATA_ARRAY;
		break;
	default:
		usOpcType = OPCDEVIO_DATA_NULL;
		break;
	}

return usOpcType;
}


VOID DevIOOPCClientValue2DevIOValue(OPCINFOVAR sOPCInfoVar, PDEVIO_SRV_OBJECT psObject)
{
	switch(sOPCInfoVar.usFormat)
	{
	case OPCDEVIO_DATA_BOOL:
		psObject->sValue.b = sOPCInfoVar.sValueRead.b; //Val de la var
//		printf("\n*** Val Item %u ***\n",psObject->sValue.b);

		break;

	case OPCDEVIO_DATA_BYTE:
		psObject->sValue.by = sOPCInfoVar.sValueRead.by;

		break;

	case OPCDEVIO_DATA_CHAR:
		psObject->sValue.c = sOPCInfoVar.sValueRead.c;


		break;

	case OPCDEVIO_DATA_USHORT:
		psObject->sValue.us = sOPCInfoVar.sValueRead.us;

		break;

	case OPCDEVIO_DATA_SHORT:
		psObject->sValue.s = sOPCInfoVar.sValueRead.s;

		break;

	case OPCDEVIO_DATA_INT:
		psObject->sValue.i = sOPCInfoVar.sValueRead.i;

		break;

	case OPCDEVIO_DATA_UINT:
		psObject->sValue.ui = sOPCInfoVar.sValueRead.ui;

		break;

	case OPCDEVIO_DATA_ULONG:
		psObject->sValue.ul = sOPCInfoVar.sValueRead.ul;

		break;

	case OPCDEVIO_DATA_LONG:
		psObject->sValue.l = sOPCInfoVar.sValueRead.l;

		break;

	case OPCDEVIO_DATA_FLOAT:
		psObject->sValue.f = sOPCInfoVar.sValueRead.f;

		break;

	case OPCDEVIO_DATA_DOUBLE:
		psObject->sValue.d = sOPCInfoVar.sValueRead.d;
		break;
	
	case OPCDEVIO_DATA_STRING:

		//psObject->sValue.sBuffer.usObjectType = sOPCInfoVar.sValueRead.sBuffer.usObjectType;
		//JR la longueur peut etre plus grande que la longueur configurer
		psObject->sValue.sBuffer.usLength = min(sOPCInfoVar.sValueRead.sBuffer.usLength,psObject->sValue.sBuffer.usLengthMax);
		memset((PUSHORT)psObject->sValue.sBuffer.pvData, 0, psObject->sValue.sBuffer.usLength);
		memcpy(psObject->sValue.sBuffer.pvData, sOPCInfoVar.sValueRead.sBuffer.pvData, psObject->sValue.sBuffer.usLength);
		break;

	case OPCDEVIO_DATA_DAY_TIME:
		break;

	case OPCDEVIO_DATA_ARRAY:
		break;
	default:
		break;
	}
}


USHORT DevIOOPCTypeOfValue2Write(PDEVIO_SRV_OBJECT psObject, POPCITEM psOpcVar, POPCINFOVAR psOPCInfoVar)
{
USHORT usError = DEVIO_OK;

	switch(psObject->usType)
	{
		case DEVIO_DATA_BOOL:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_BOOL;
			psOpcVar->sValue2Write.b = psObject->sValue.b;
			break;

		case DEVIO_DATA_BYTE:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_BYTE;
			psOpcVar->sValue2Write.by = psObject->sValue.by;			
			break;

		case DEVIO_DATA_CHAR:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_CHAR;
			psOpcVar->sValue2Write.c = psObject->sValue.c;
			break;

		case DEVIO_DATA_USHORT:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_USHORT;
			psOpcVar->sValue2Write.us = psObject->sValue.us;			
			break;

		case DEVIO_DATA_SHORT:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_SHORT;
			psOpcVar->sValue2Write.s = psObject->sValue.s;
			break;

		case DEVIO_DATA_UINT:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_UINT;
			psOpcVar->sValue2Write.ui = psObject->sValue.ui;		
			break;

		case DEVIO_DATA_INT:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_INT;
			psOpcVar->sValue2Write.i = psObject->sValue.i;
			break;	
			
		case DEVIO_DATA_ULONG:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_ULONG;
			psOpcVar->sValue2Write.ul = psObject->sValue.ul;	
			break;

		case DEVIO_DATA_LONG:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_LONG;
			psOpcVar->sValue2Write.l = psObject->sValue.l;
			break;	
			
		case DEVIO_DATA_FLOAT:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_FLOAT;
			psOpcVar->sValue2Write.f = psObject->sValue.f;
			break;

		case DEVIO_DATA_DOUBLE:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_DOUBLE;
			psOpcVar->sValue2Write.d = psObject->sValue.d;
			break;

		case DEVIO_DATA_STRING:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_STRING;
			psOpcVar->sValue2Write.sBuffer.pvData = psObject->sValue.sBuffer.pvData;
			psOpcVar->sValue2Write.sBuffer.usLength = min(psObject->sValue.sBuffer.usLength,psObject->sValue.sBuffer.usLengthMax);
			break;
		default:
			usError = DEVIO_NO_DATA;
			break;
	}
	return usError;
}


USHORT	DevIOOPCClientInterfaceEquipmentInitialisation(PDEVIO_SRV_INIT_INTERFACE_EQ pInit, PUSHORT pusLicense)
{
USHORT usErreur = DEVIO_OK, usOPCError = 0;

	// demande de trace écran
	sDevIOContext.bScreen = pInit->sEquipmentInterface.bScreen ;

	DevIOScreenMsgLog( sDevIOContext.bLog, sDevIOContext.aucInternalName, DEVIO_DEFAULT_LOG_SIZE );
	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n Initialisation <%s>",sDevIOContext.aucInternalName);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Data Base :  <%s> ",pInit->pszDataBase);


	// mémoriser le chemin pour les descriptions
	DevIOSetDataBasePath(pInit->pszDataBase);

	//Init OPC
	usOPCError = OPCClientInit( DevIoOPCClientCallBack );	
	
	//Etat retour des Fcts OPC en Etat DevIO
	usErreur = DevIOOPCClientReturn2DevIOReturn(usOPCError);

	// Pas d'erreur
	if(! usErreur)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Retour		:Initialisation OK \n");
		
		// Modif CF 16/02/05 Plus de controle de licence
		//if( DevIOSecure("DEVIOOPCCLIENT") == DEVIO_ILLEGAL)
		//	(*pusLicense) = DEVIO_NO_OK;

	}
	// initialisation des statuts en retour
	pInit->sHeader.sStatus.usBoard = DEVIO_OK;
	pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;


return usErreur;
}


USHORT DevIOOPCClientUnsollicitedDataCallBack(OPCINFOVAR sOPCInfoVar)
{/*
USHORT usErreur = DEVIO_SYSTEM_ERROR, usDevIOState = 0;
USHORT usRid;

PDEVIO_SRV_READ pReadData;

	// cette fonction est appelée par chaque callback associé aux items du server OPC

	// on alloue un service de lecture non sollicité pour UNE SEULE DONNEE
	pReadData = (PDEVIO_SRV_READ) DevIOMemAlloc(sizeof(DEVIO_SRV_READ) );

	if(pReadData)
	{	
		pReadData->sHeader.sStatus.usEquipment = DEVIO_OK;
		pReadData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
		pReadData->sHeader.sStatus.usChannelInterface = DEVIO_OK;

		pReadData->hEquipmentHandle = 0 ;
		strcpy(pReadData->aucEquipmentParameters,"");

		pReadData->hBlocHandle = DEVIO_NO_HANDLE;
		strcpy(pReadData->aucBlocParameters,"");

		// champs non pertinents en non sollicité
		pReadData->sHeader.usAcces  = 0 ;
		pReadData->sHeader.usClientRid = 0 ;

		pReadData->sObject[0].hHandle = 0;
		pReadData->usNumberOfData = 1;	


		//Type et Valeur OPC en DevIO
		pReadData->sObject->usType = DevIOOPCClientType2DevIOType(sOPCInfoVar);

		DevIOOPCClientValue2DevIOValue(sOPCInfoVar, &pReadData->sObject[0]);

		//Etat retour de la Fct OPC en Etat DevIO
		usDevIOState = DevIOOPCClientReturn2DevIOReturn(sOPCInfoVar.usState);
		pReadData->sObject[0].usState = usDevIOState;	
		
		// ****Nom du Serveur et du gr^p non remontes par la CallBack !!
		// initialiser les adresses qui servent à identifier la donnée dans la base, par le serveur DevIO
		
	//	if( strcmp(sOPCInfoVar.acNameServer,"") != 0 )
		//	strcpy(pReadData->aucEquipmentAddress, sOPCInfoVar.acNameServer);

	//	if( strcmp(sOPCInfoVar.acNameGroup,"") != 0)
	//		strcpy(pReadData->aucBlocAddress, sOPCInfoVar.acNameGroup);	
		

		if( strcmp(sOPCInfoVar.aucNomVar,"") !=0 )
			strcpy(pReadData->sObject[0].aucAddress, sOPCInfoVar.aucNomVar);		
		

		// on conserve le même type d'I/O pour identification
		switch(sOPCInfoVar.usTypeES) 
		{
		case OPCDEVIO_READ:
			pReadData->sObject[0].usTypeIO = pReadData->usBlocTypeIO = DEVIO_INPUT;
			break;
		case OPCDEVIO_WRITE:
			pReadData->sObject[0].usTypeIO = pReadData->usBlocTypeIO = DEVIO_OUTPUT;
			break;
		case OPCDEVIO_READ_WRITE:
			pReadData->sObject[0].usTypeIO = pReadData->usBlocTypeIO = DEVIO_INPUT_OUTPUT;
			break;
		default:
			break;
		}
		
		// 
		pReadData->sObject[0].sTime.ulTimeT = sOPCInfoVar.fTime.dwLowDateTime;//dwHighDateTime;
		//
		pReadData->sObject[0].sTime.usMs = 0;
					
		usRid = DEVIO_RID_UNSOLLICITED_READ; // requête de lecture

		// initialiser les pointeurs de tableaux dans la requête nouvelle
		usErreur = DevIOReqSetPointers(usRid, pReadData); //DevioUnsollicitedData.pReadData)



		// on emet la donnée non sollicité
		usErreur = DevIOReqSend(sDevIOContext.aucServerName,DEVIO_RID_UNSOLLICITED_READ,
						pReadData,sizeof(*pReadData),DEVIO_PRIORITY_MIDLE_HIGHT);

		
		DevIOMemFree((PCHAR)pReadData);
	}

	return usErreur;*/
	return DEVIO_OK;
}


USHORT DevIOOPCClientReadData(USHORT usRid, PDEVIO_SRV_READ pReadData)
{
USHORT usErreur = DEVIO_OK, usOPCError = 0, usDevIOType = 0;
USHORT usDevIOState = DEVIO_DISCONNECTION;
USHORT	usCtxEquip=0;
USHORT usCmp;
USHORT usOpcType = 0;
CHAR acItem[MAX_PATH + 1];
OPCITEM sOPCVar;
OPCINFOVAR sOPCInfoVar;



	//Modif CF test connexion
	if(pstrEquipOPCContext)
		{
			while(usCtxEquip < G_usOPCServerNumber)
			{
				if(pReadData->hEquipmentHandle == pstrEquipOPCContext[usCtxEquip].hHandle)
				{
					if(pstrEquipOPCContext[usCtxEquip].bConnect == TRUE)
						usErreur = DEVIO_EQUIPMENT_CONNECTION ;
					else
						usErreur = DEVIO_EQUIPMENT_DISCONNECTION;
					break;
				}	
				else
					usCtxEquip++;
			}
		}
		else
			usErreur = DEVIO_EQUIPMENT_DISCONNECTION;

	if( usErreur == DEVIO_EQUIPMENT_CONNECTION)
	{
		// pour toutes les entrées demandées
		for(usCmp = 0 ; usCmp < pReadData->usNumberOfData ; usCmp++)
		{
			// la deconnexion peut intervenir durant la lecture
			if( pstrEquipOPCContext[usCtxEquip].bConnect )
			{
				// les adresses sont concaténées et séparées par un point pour "devenir l'ITEM"
				usErreur = DevIOOPCCLientAdress2Item(pReadData->aucEquipmentParameters,//Param Equip. Separateur de group
														pReadData->aucBlocAddress, //Grp
														pReadData->sObject[usCmp].aucAddress, //Item
															acItem);	
				if(! usErreur)
				{
					strncpy( sOPCVar.acNameItem2ReadWrite, acItem, MAX_PATH );

					usOpcType = DevIOType2OPCClientType(pReadData->sObject[usCmp].usType);

					memset( &sOPCInfoVar, 0, sizeof( OPCINFOVAR ));
					sOPCInfoVar.usFormat = usOpcType;

					usOPCError = OPCClientRead(sOPCVar, &sOPCInfoVar);

					// Etat retour des Fcts OPC en Etat DevIO
					usErreur = DevIOOPCClientReturn2DevIOReturn(usOPCError);

					if( !usErreur)
					{
						//conversion du typ OPC en typ DevIO pour comp.
						usDevIOType = DevIOOPCClientType2DevIOType(sOPCInfoVar);

						if(usDevIOType == pReadData->sObject[usCmp].usType)
						{
							DevIOOPCClientValue2DevIOValue(sOPCInfoVar, &pReadData->sObject[usCmp]);
							DevIOOPCClientTimeOPCToTimeDevIO(sOPCInfoVar.fTime,&(pReadData->sObject[usCmp].sTime));
							
							// Etat de la Lecture Ecriture Dans Les fcts
							usDevIOState = DevIOOPCClientState2DevIOState(sOPCInfoVar.usState);
							pReadData->sObject[usCmp].usState = usDevIOState;
						}
						else
						{
							//Etat de la Lecture Ecriture Dans Les fcts
							pReadData->sObject[usCmp].usState = DEVIO_TOO_SMALL;
							DevIOOPCClientTimeOPCToTimeDevIO(sOPCInfoVar.fTime,&(pReadData->sObject[usCmp].sTime));
						}
					}
					else
					{	
						//Etat de la Lecture Ecriture Dans Les fcts
						usDevIOState = DevIOOPCClientState2DevIOState(sOPCInfoVar.usState);

						// si statut de deconnexion, l'equipement est il toujours connecte ?
						if( usDevIOState == DEVIO_DISCONNECTION )
						{
							pstrEquipOPCContext[usCtxEquip].bConnect = OPCClientServerIsConnect( pstrEquipOPCContext[usCtxEquip].acNameServer2Connect );
							pReadData->sObject[usCmp].usState = usDevIOState;
						}
						else if(( usErreur == DEVIO_NOT_FOUND ) && ( pReadData->sObject[usCmp].usState == DEVIO_OK ))
						{
							// "ca marche plus alors que ca marchait" (la donnee existait)
							pstrEquipOPCContext[usCtxEquip].bConnect = OPCClientServerIsConnect( pstrEquipOPCContext[usCtxEquip].acNameServer2Connect );
							if( !pstrEquipOPCContext[usCtxEquip].bConnect )
							{
								usDevIOState = DEVIO_DISCONNECTION;
								pReadData->sObject[usCmp].usState = usDevIOState;
							}
							else
								pReadData->sObject[usCmp].usState = usErreur;
						}
						else
							pReadData->sObject[usCmp].usState = usDevIOState;
						
						DevIOOPCClientTimeOPCToTimeDevIO(sOPCInfoVar.fTime,&(pReadData->sObject[usCmp].sTime));
					}
				}
				else
				{
					// donnée en erreur : adresses invalides
					pReadData->sObject[usCmp].usState = DEVIO_NO_DATA;//DEVIO_CONFIGURATION ;

					DevIOOPCClientTimeOPCToTimeDevIO(sOPCInfoVar.fTime,&(pReadData->sObject[usCmp].sTime));
				}
			}
			else
			{
				if( usDevIOState == DEVIO_DISCONNECTION )
					pReadData->sObject[usCmp].usState = usDevIOState;
			}
		}
		
		if( pstrEquipOPCContext[usCtxEquip].bConnect == FALSE )
		{
			DevIOScreenMsg( DEVIO_SCR_RED, "\n ** SERVER DISCONNECTED !!! **" );

			DevIOReqUnsollicitedCall(	sDevIOContext.aucServerName,
										DEVIO_RID_UNSOLLICITED_DISCONNECTION,
										"",
										"" ,
										pstrEquipOPCContext[usCtxEquip].acNameServer2Connect,
										"");

			pReadData->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;

			OPCClientDisconnect();
		}

		// initialisation des statuts en retour
		pReadData->sHeader.sStatus.usBoard = DEVIO_OK;
		pReadData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	}

return usErreur;
}


USHORT DevIOOPCCLientAdress2Item(CHAR acParamEquip[], CHAR acBlocAddress[], CHAR acAddress[], PCHAR pacItem)								
{
USHORT usError = DEVIO_OK;

	if( acAddress[0] != '\0' )
	{
	
		if(( acBlocAddress[0] == '\0' ) || ( strcmp( acBlocAddress, "NO_ADDRESS_NEEDED" ) == 0 ))
			strncpy( pacItem, acAddress, MAX_PATH );
		else
		{
			CHAR achKey[] = "-OPCSEP \"";
			PCHAR pcStr = strstr( acParamEquip, achKey );
			if( pcStr )
			{
				UINT uiOffset = strlen(achKey);
				if(( strlen( pcStr ) >= ( uiOffset + 2 )) && ( pcStr[uiOffset + 1] == '\"' ))
				{
					if( strlen( acBlocAddress ) + 1 + strlen( acAddress ) <= MAX_PATH )
						sprintf( pacItem, "%s%c%s", acBlocAddress, pcStr[uiOffset], acAddress );
					else
					{
						DevIOScreenMsg( DEVIO_SCR_RED, "\n address too long" );	
						usError = DEVIO_NO_DATA;
					}
				}
				else
					usError = DEVIO_NO_DATA;

			}
			else
				usError = DEVIO_NO_DATA;

		}
	}
	else
		return usError = DEVIO_NO_DATA;

return usError;
}
//JR formatage du temps OPC format spécifique du SDK dans le format ANS de DEVIO
//JR !DANGER c'est pas du tout la meme unité
VOID DevIOOPCClientTimeOPCToTimeDevIO(FILETIME fOpcTime,_PDEVIO_TIME pstrDevioTime)
{
	SYSTEMTIME systOpcTime,systOpcLocalTime;
	struct tm tmDevioTime;

	FileTimeToSystemTime(&fOpcTime,&systOpcTime);
	SystemTimeToTzSpecificLocalTime(NULL,&systOpcTime,&systOpcLocalTime);

	tmDevioTime.tm_hour = systOpcLocalTime.wHour;
	tmDevioTime.tm_min  = systOpcLocalTime.wMinute;
	tmDevioTime.tm_sec  = systOpcLocalTime.wSecond;

	tmDevioTime.tm_year = systOpcLocalTime.wYear - 1900;
	tmDevioTime.tm_mon  = systOpcLocalTime.wMonth - 1;
	tmDevioTime.tm_mday = systOpcLocalTime.wDay;

	tmDevioTime.tm_wday = systOpcLocalTime.wDayOfWeek;

	

	pstrDevioTime->ulTimeT =  mktime(&tmDevioTime);
	pstrDevioTime->usMs = systOpcTime.wMilliseconds;

}


USHORT DevIOOPCClientWriteData(USHORT usRid, PDEVIO_SRV_WRITE pWriteData)
{
USHORT usErreur = DEVIO_OK, usOPCError = 0, usDevIOState = 0;
USHORT usCmp = 0;
CHAR acItem[MAX_PATH];
OPCITEM sOPCVar;
OPCINFOVAR sOPCInfoVar;
USHORT	usCtxEquip=0;

	
	//Modif CF test connexion
	if(pstrEquipOPCContext)
		{
			while(usCtxEquip < G_usOPCServerNumber)
			{
				if(pWriteData->hEquipmentHandle == pstrEquipOPCContext[usCtxEquip].hHandle)
				{
					if(pstrEquipOPCContext[usCtxEquip].bConnect == TRUE)
						usErreur = DEVIO_EQUIPMENT_CONNECTION ;
					else
						usErreur = DEVIO_EQUIPMENT_DISCONNECTION;
					break;
				}	
				else
				{
					usCtxEquip++;
				}
			}
		}
		else
		{
			usErreur = DEVIO_EQUIPMENT_DISCONNECTION;
		}

	if(usErreur == DEVIO_EQUIPMENT_CONNECTION)
	{
		if(pWriteData->sHeader.usAcces != DEVIO_PERIODIC)
		{
			// C'est pas du cyclique : ontraite

			// pour toutes les entrées demandées
			for(usCmp = 0; usCmp < pWriteData->usNumberOfData; usCmp++)
			{
				// la deconnexion peut intervenir durant la lecture
				if( pstrEquipOPCContext[usCtxEquip].bConnect )
				{
					// les adresses sont concaténées et séparées par un point pour "devenir l'Item"
					usErreur = DevIOOPCCLientAdress2Item(pWriteData->aucEquipmentParameters,//Param Equip. Separateur de group,
															pWriteData->aucBlocAddress, //Grp
															pWriteData->sObject[usCmp].aucAddress, //Item
																acItem); //REtour Item Complet	

					if(! usErreur)
					{
						strncpy( sOPCVar.acNameItem2ReadWrite, acItem, MAX_PATH );

						//Retourne le type de la var et la valeur a ecrire
						usErreur = DevIOOPCTypeOfValue2Write(&pWriteData->sObject[usCmp], &sOPCVar, &sOPCInfoVar);

						if(! usErreur)
						{
							//Ecriture Srv OPC
							usOPCError = OPCClientWrite(sOPCVar, &sOPCInfoVar);


							// Etat retour des Fcts OPC en Etat DevIO
							usErreur = DevIOOPCClientReturn2DevIOReturn(usOPCError);

							if(! usErreur)
							{

								//Conversion des etats OPC en etat DevIO
								DevIOOPCClientType2DevIOType(sOPCInfoVar);				

								DevIOOPCClientTimeOPCToTimeDevIO(sOPCInfoVar.fTime,&(pWriteData->sObject[usCmp].sTime));

								//Etat de la Lecture Ecriture Dans Les fcts
								usDevIOState = DevIOOPCClientState2DevIOState(sOPCInfoVar.usState);
								pWriteData->sObject[usCmp].usState = usDevIOState;
							}
							else
							{	
								//Pour Connaitre le Detail de l'erreur !!
								//Etat de la Lecture Ecriture Dans Les fcts
								usDevIOState = DevIOOPCClientState2DevIOState(sOPCInfoVar.usState);

								// si statut de deconnexion, l'equipement est il toujours connecte ?
								if( usDevIOState == DEVIO_DISCONNECTION )
								{
									pstrEquipOPCContext[usCtxEquip].bConnect = OPCClientServerIsConnect( pstrEquipOPCContext[usCtxEquip].acNameServer2Connect );
									pWriteData->sObject[usCmp].usState = usDevIOState;
								}
								else if(( usErreur == DEVIO_NOT_FOUND ) && ( pWriteData->sObject[usCmp].usState == DEVIO_OK ))
								{
									// "ca marche plus alors que ca marchait" (la donnee existait)
									pstrEquipOPCContext[usCtxEquip].bConnect = OPCClientServerIsConnect( pstrEquipOPCContext[usCtxEquip].acNameServer2Connect );
									if( !pstrEquipOPCContext[usCtxEquip].bConnect )
									{
										usDevIOState = DEVIO_DISCONNECTION;
										pWriteData->sObject[usCmp].usState = usDevIOState;
									}
									else
										pWriteData->sObject[usCmp].usState = usErreur;
								}
								else
									pWriteData->sObject[usCmp].usState = usDevIOState;

								DevIOOPCClientTimeOPCToTimeDevIO(sOPCInfoVar.fTime,&(pWriteData->sObject[usCmp].sTime));
							}
						}
						else
						{
							// adresses invalides
							pWriteData->sObject[usCmp].usState = DEVIO_BAD_PARAMETERS;

							DevIOOPCClientTimeOPCToTimeDevIO(sOPCInfoVar.fTime,&(pWriteData->sObject[usCmp].sTime));
						}

					}
					else
					{
						// adresses invalides
						pWriteData->sObject[usCmp].usState = DEVIO_NO_DATA;
					}
				}
				else
				{
					if( usDevIOState == DEVIO_DISCONNECTION )
						pWriteData->sObject[usCmp].usState = usDevIOState;
				}
			}

			if( pstrEquipOPCContext[usCtxEquip].bConnect == FALSE )
			{
				DevIOScreenMsg( DEVIO_SCR_RED, "\n ** SERVER DISCONNECTED !!! **" );

				DevIOReqUnsollicitedCall(	sDevIOContext.aucServerName,
											DEVIO_RID_UNSOLLICITED_DISCONNECTION,
											"",
											"" ,
											pstrEquipOPCContext[usCtxEquip].acNameServer2Connect,
											"");

				pWriteData->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;

				OPCClientDisconnect();
			}
		}
		else
		{
			// Demande d'écriture cyclique : on ne fait pas

			// pour toutes les entrées demandées
			for(usCmp = 0; usCmp < pWriteData->usNumberOfData; usCmp++)
			{
				pWriteData->sObject[usCmp].usState = DEVIO_NO_BD_REFRESH;
			}
		}

		// initialisation des statuts en retour
		pWriteData->sHeader.sStatus.usBoard = DEVIO_OK;
		pWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	}
return(usErreur);
}


VOID DevIoOPCClientCallBack(OPCINFOVAR sOPCInfoVar)
{
	// appeler la fonction qui envoie un message de données 
		//non sollicitées au serveur DevIO

	DevIOOPCClientUnsollicitedDataCallBack(sOPCInfoVar);

}


USHORT DevIOOPCClientConnectEquipment(PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT usErreur = DEVIO_DISCONNECTION;
BOOL   bClient = FALSE, bConnect = FALSE;	
USHORT usCmp;
OPCSERVER sOpcServer;
USHORT usCmpServer=0;

	switch(psReqEquipment->sIoCtrl.usClass)
	{
	case DEVIO_CNX:
		// l'init est envoyée une seule fois au démarrage de la base, par le serveur DEVIO
		// l'init concerne une liste d'équipements.
		for(usCmp = 0 ; usCmp < psReqEquipment->usNumberOfEquipment; usCmp++)
		{
			// Modif CF 13/12/04
			if(pstrEquipOPCContext == NULL)
			{
				//on alloue un context par équipement
				pstrEquipOPCContext = (P_OPC_EQUIP_CONTEXT) DevIOMemAlloc(sizeof(OPC_EQUIP_CONTEXT));
				if(pstrEquipOPCContext)
				{
					usCmpServer = 0;
					G_usOPCServerNumber = 1;
					memset( pstrEquipOPCContext, 0, sizeof( OPC_EQUIP_CONTEXT ));
				}
				else
				{
					psReqEquipment->sEquipment[usCmp].sStatus.usEquipment  = DEVIO_SYSTEM_ERROR;
					usErreur = DEVIO_SYSTEM_ERROR ;
				}
			}
			else if(G_usOPCServerNumber >= 1)
			{
				// il s'agit peut etre d'un equipement deja connecte par le passe
				for( usCmpServer = 0; usCmpServer < G_usOPCServerNumber; usCmpServer++ )
				{
					if( pstrEquipOPCContext[usCmpServer].hHandle == psReqEquipment->sEquipment[usCmp].hHandle )
						break;
				}

				if( usCmpServer == G_usOPCServerNumber )
				{
					G_usOPCServerNumber++;
					pstrEquipOPCContext = (P_OPC_EQUIP_CONTEXT) DevIOMemReAlloc(pstrEquipOPCContext,(G_usOPCServerNumber * sizeof(OPC_EQUIP_CONTEXT)));
					if(!pstrEquipOPCContext)
					{
						psReqEquipment->sEquipment[usCmp].sStatus.usEquipment  = DEVIO_SYSTEM_ERROR;
						usErreur = DEVIO_SYSTEM_ERROR ;
					}
					else
						memset( &pstrEquipOPCContext[usCmpServer], 0, sizeof( OPC_EQUIP_CONTEXT ));
				}
			}

			if( usErreur != DEVIO_SYSTEM_ERROR )
			{
				if( (strcmp(psReqEquipment->sEquipment[usCmp].aucAddress,"")) != 0 )
				{
					// si le serveur n'est pas déjà connecté
					bConnect = OPCClientServerIsConnect(psReqEquipment->sEquipment[usCmp].aucAddress);

					if(!bConnect)
					{
						// CT: 12/07/2005: acRemoteAdr pose un pb s'il n'est pas vide
						memset (&sOpcServer, 0, sizeof(OPCSERVER));

						strncpy( sOpcServer.acNameServer2Connect, psReqEquipment->sEquipment[usCmp].aucAddress, MAX_PATH );
						sOpcServer.ulTimeRefresh = psReqEquipment->sEquipment[usCmp].ulTimeOut;

						//Connexion au serveur ! 
						usErreur = OPCClientConnect(sOpcServer);//psReqEquipment->sEquipment[usCmp].aucAddress);// ex: "DEVIO"
						
						// connect du server
						if(!usErreur)
						{	
							// mémoriser le serveur dans la liste des serveurs connectés
							psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;// Modif CF 30/11/04 DEVIO_EQUIPMENT_CONNECTION au lieu de 1
							DevIOScreenMsg(DEVIO_SCR_BLUE,"\n ** Connected Server **\n");	
							//Ajout CF 13/12/04
							pstrEquipOPCContext[usCmpServer].hHandle = psReqEquipment->sEquipment[usCmp].hHandle;
							pstrEquipOPCContext[usCmpServer].bConnect = TRUE ;
							strncpy( pstrEquipOPCContext[usCmpServer].acNameServer2Connect, psReqEquipment->sEquipment[usCmp].aucAddress, MAX_PATH );
						}
						else
						{
							DevIOScreenMsg(DEVIO_SCR_RED,"\n ** Erreur Connexion ** \n");
							psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
							//Ajout CF 13/12/04
							pstrEquipOPCContext[usCmpServer].hHandle = psReqEquipment->sEquipment[usCmp].hHandle;
							pstrEquipOPCContext[usCmpServer].bConnect = FALSE ;
							strncpy( pstrEquipOPCContext[usCmpServer].acNameServer2Connect, psReqEquipment->sEquipment[usCmp].aucAddress, MAX_PATH );
						}
					}
					else// pas d'erreur, server déjà connecté.
					{
						psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = DEVIO_CONNECTION;
						DevIOScreenMsg(DEVIO_SCR_BLUE,"\n **  Already Connected Server **\n");	
						//Ajout CF 13/12/04
						pstrEquipOPCContext[usCmpServer].hHandle = psReqEquipment->sEquipment[usCmp].hHandle;
						pstrEquipOPCContext[usCmpServer].bConnect = TRUE ;
					}

				}
				else
				{
					DevIOScreenMsg(DEVIO_SCR_RED,"\n ** Pas de Server Erreur Connection **\n");	

					 //on ne peut pas trouver le nom du server !!!
					psReqEquipment->sEquipment[usCmp].sStatus.usEquipment = usErreur;
					//Ajout CF 13/12/04
					pstrEquipOPCContext[usCmpServer].hHandle = psReqEquipment->sEquipment[usCmp].hHandle;
					pstrEquipOPCContext[usCmpServer].bConnect = TRUE ;
				}
			}
		}

		break;

	case DEVIO_DISCNX:
		if( pstrEquipOPCContext )
		{
			for( usCmpServer = 0; usCmpServer < G_usOPCServerNumber; usCmpServer++ )
			{
				if( pstrEquipOPCContext[usCmpServer].hHandle == psReqEquipment->sEquipment[0].hHandle )
				{
					DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDisconnection server %s", pstrEquipOPCContext[usCmpServer].acNameServer2Connect );
					OPCClientDisconnect();
					pstrEquipOPCContext[usCmpServer].bConnect = FALSE;
					psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				}
			}
		}

		break;
	}

return usErreur;
}


VOID DevIOOPCClientStop()
{
USHORT usIndex;

	if( pstrEquipOPCContext )
	{
		for( usIndex = 0; usIndex < G_usOPCServerNumber; usIndex++ )
		{
			if( pstrEquipOPCContext[usIndex].bConnect )
			{
				DevIOScreenMsg( DEVIO_SCR_WHITE, "\n STOP: Disconnection server %s", pstrEquipOPCContext[usIndex].acNameServer2Connect );
				OPCClientDisconnect();
			}
		}
	}
}


VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT usCmp =0 ;
		USHORT usError = DEVIO_BAD_PARAMETERS;		// par défaut : OPCClient pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		USHORT usLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PVOID  pRequest;						// pointeur sur les requêtes reçues.

		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
		// client (qui est généralement le serveur OPC/DDE).

		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		while(usCmp < Argc)
		{
			if(stricmp(Argv[usCmp],"-SERVER")==0)
			{
				// les interfaces reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strncpy( sDevIOContext.aucServerName, Argv[usCmp+1], DEVIO_NAME_LAYER );

				usCmp += 1 ;

			}

			if(stricmp(Argv[usCmp],"-NAME")==0)
			{
				// les interfaces reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strncpy( sDevIOContext.aucInternalName, Argv[usCmp+1], DEVIO_NAME_LAYER );

				// il faut s'enregistre dans DEVIO.
				usError = DevIOOpen(sDevIOContext.aucInternalName,sDevIOContext.aucServerName);

				usCmp += 1 ;
			}

			if(stricmp(Argv[usCmp],"-HANDLE")==0)
			{
				// les interfaces reçoivent en argument leur handle, pour information
				// Mémorisation facultative
				sDevIOContext.hHandle = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(stricmp(Argv[usCmp],"-NUMBER")==0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type 
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				sDevIOContext.usInterfaceNumber = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if( stricmp(Argv[usCmp], DEVIO_PREFIXE_LOG ) == 0 )
				sDevIOContext.bLog = TRUE;
			
		usCmp += 1 ;	
		}

 		//  version 
		DevIOScreenMsg(DEVIO_SCR_RED,"(c) TECHNILOG 1999-2004 - OPC Client %s",pszOPCClientVersion);
 		DevIOScreenMsg(DEVIO_SCR_RED,"\n <%s> - H(%lu) Server DevIO Connection %s \n",
							sDevIOContext.aucInternalName,
							sDevIOContext.hHandle,DevIOStatus2Text(usError));

		
		if(!usError)
		{

			do{
				// on est déclaré dans le système DEVIO
				// on se place à l'écoute de demandes issues du serveur
				usError = DevIOReqWait(sDevIOContext.aucInternalName,
										pszSource,&usRid,&usLength,&usPriority,&ulId,
										DEVIO_REQUEST_WAIT);
				if(usError == DEVIO_OK)
				{
					// on alloue la taille
					pRequest = DevIOMemAlloc((ULONG)usLength);

					if(pRequest)
					{
						// une requête reçue: on la lit
						usError = DevIOReqReceiveId(sDevIOContext.aucInternalName,
															pszSource,&usRid,pRequest,
															&usLength,&usPriority,ulId);
						if(!usError)
						{
							// dump de la demande du serveur
							DevIOScreenReq(DEVIO_REQUEST, usRid,pRequest);
							
							// on traite la demande.
							switch(usRid)
							{
							case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
								// initialisation de l'interface equipement

								DevIOOPCClientInterfaceEquipmentInitialisation(pRequest, &usError);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
								// à partir de la, on tient compte de la demande de trace ou non
								DevIOScreenSet(sDevIOContext.bScreen);

								break;
						
							case DEVIO_RID_EQUIPMENT:
								
								// on connecte ou déconnecte logiquement l'équipement..

								DevIOOPCClientConnectEquipment(pRequest);

								break;

							case DEVIO_RID_READ :

								DevIOOPCClientReadData(usRid,pRequest);
								break ;

							case DEVIO_RID_WRITE :
								
								DevIOOPCClientWriteData(usRid,pRequest);
								break ;
							
							case DEVIO_RID_STOP :
								// arret de DevIO & Srv OPC
								DevIOOPCClientStop();

								usError = DEVIO_NO_OK; 
								break;

							default :
									
								// la demande est inconnue : on signale l'erreur dans le statut
								break;
							}

							// dump de la réponse
							DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

							// On émet le compte rendu en retournant la requête complète
							DevIOReqSend(sDevIOContext.aucServerName,
												usRid,pRequest,usLength,usPriority);

						}
						
						DevIOMemFree(pRequest);
					}
				}

			}while( (usError != DEVIO_NO_OK) );

			// on se désenregistre de DEVIO.
			DevIOClose();
		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
