#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <conio.h>
#include <string.H>
#include <io.h>
#include <time.h>
#include <snmp.h>
#include <mgmtapi.h>

#include <sys\types.h>
#include <sys\stat.h>


#include "servren.h"
#include "serv.h"
#include "LNK.H"
#include "DevIOCreateThread.h"
#include "devio.h"
#include "DevIoKit.h"
#include "DevIOIESnmpManager.h"


PSZ pszSNMPVersion = "Technilog - DEVIOIESNMP V7.00";

USHORT		G_NumberOfEquipment=0;			//nombre d'equipement
DEVIO_CONTEXT DevIoContext;						// context de la L'interface
P_SNMP_EQUIP_CONTEXT pstrEquipSnmpContext=NULL;
USHORT	G_usAgentNumber = 0;
BOOL	G_bFirstConnect = FALSE;
HANDLE	G_hThreadTrap = NULL;
DWORD	G_dwThreadTrap;
BOOL	G_bCnxAuto=FALSE;

USHORT  G_usNBTrapData=0;
P_SNMP_TRAP_CONTEXT G_pSnmpTrapData;
BOOL G_bStop = FALSE;


HANDLE				G_hThread;
HANDLE				G_hThreadWrite;
DEVIO_MUTEX			hDevioSemEventAccesEq;
DEVIO_MUTEX			hDevioSemEventAccesRead; 
DEVIO_MUTEX			hDevioSemEventAccesWrite; 
DEVIO_THREAD_READ_WRITE CtxThread;
DEVIO_THREAD_READ_WRITE CtxThreadWrite;

extern DWORD WINAPI TrapEvent(LPVOID unused);
extern USHORT VarSNMPToVarDevIO(RFC1157VarBindList variableBindings,PDEVIO_SRV_OBJECT p_sObject);
extern USHORT VarDevIOToVarSNMP(RFC1157VarBindList *p_variableBindings,DEVIO_SRV_OBJECT sObject,PSZ * pszBuftoFree);
extern USHORT translateSnmpStatustoDevio(LONG SnmpError);
extern PUCHAR translateSnmpStatustoTexte(LONG SnmpError);


USHORT DevIOfoundData(DEVIO_SRV_OBJECT	sObject)
{
USHORT usRet = DEVIO_UNSIGNIFIANT_S;
USHORT usCmp;


	for(usCmp = 0;usCmp < G_usNBTrapData; usCmp++)
	{
		if(sObject.hHandle == G_pSnmpTrapData[usCmp].Handle)
		{
			usRet = usCmp;
			break;
		}
	}
	return(usRet);
}

VOID DevIOAddTrapData(SNMP_TRAP_CONTEXT sDataTrap)
{
	if(G_usNBTrapData == 0)
	{
		G_pSnmpTrapData = (P_SNMP_TRAP_CONTEXT) DevIOMemAlloc(sizeof(SNMP_TRAP_CONTEXT));
	}
	else
	{
		G_pSnmpTrapData = (P_SNMP_TRAP_CONTEXT) DevIOMemReAlloc(G_pSnmpTrapData,
													sizeof(SNMP_TRAP_CONTEXT)*(G_usNBTrapData+1));

	}
	//on memorise les info
	if(G_pSnmpTrapData)
	{
		memcpy(&G_pSnmpTrapData[G_usNBTrapData], &sDataTrap,sizeof(SNMP_TRAP_CONTEXT));
	}
	G_usNBTrapData++;
}

USHORT	DevIOInsertDataListTrap(PSZ pszDevIOFileName, USHORT usType,PSZ pszDataBase)
{
	USHORT		usError = DEVIO_OK;
	FILE		*pFile;
	_DEVIO_DATA sDevIOData;
	SNMP_TRAP_CONTEXT	sDataTrap;
	USHORT		usID, i;
	CHAR achPathFileBlock[255];
	FILE  *hFileVBlock;
	_DEVIO_BLOC sBlock;
	USHORT usNbCar;
	USHORT usIndiceBlocNumber;

	pFile = fopen(pszDevIOFileName,"rb");
	if(pFile)
	{
		usID=0;
		while(fread(&sDevIOData, 1, sizeof(sDevIOData), pFile) == sizeof(sDevIOData))
		{
			// L'entrée et/ou sortie est-elle gérée par l'interface ?
			for(i=0; i<G_NumberOfEquipment; i++)
			{
				if(sDevIOData.sHeaderIO.ulEquipmentNumber == pstrEquipSnmpContext[i].usEquipmentNumber)
				{
					//la data fait partie d'un equipement SNMP
					memset(&sDataTrap,0,sizeof(sDataTrap));

					//on ajoute seulement les entrées ou les entrées/sorties
					//if(sDevIOData.sHeaderIO.usIOType != DEVIO_OUTPUT)
						sDataTrap.Handle = sDevIOData.sHeader.hHandle;
						sDataTrap.usIOType = sDevIOData.sHeaderIO.usIOType;
						sprintf(sDataTrap.aucEquipmentAddress,"%s",pstrEquipSnmpContext[i].SNMPAgentName);
						sDataTrap.usObjectType = usType;
						sprintf(sDataTrap.aucObjectAddress,"%s",sDevIOData.sHeaderIO.aucAddress);
						memcpy(&sDataTrap.sDefaultValue,&sDevIOData.sDefaultValue,sizeof(_DEVIO_VALUE));
						if(sDevIOData.sHeaderIO.ulBlocNumber != DEVIO_UNSIGNIFIANT)
						{
							usIndiceBlocNumber = 0;
							sprintf(achPathFileBlock, "%s\\%s%hu.dvo", pszDataBase, DEVIO_DB_FILE_BLOCK, i );
							hFileVBlock = fopen(achPathFileBlock,"r+b");

							if(hFileVBlock)
							{
								if (fseek(hFileVBlock, sDevIOData.sHeaderIO.ulBlocNumber * sizeof(_DEVIO_BLOC), SEEK_SET) == 0)
								{
									usNbCar = (USHORT)fread(&sBlock, 1, sizeof(_DEVIO_BLOC), hFileVBlock);
									sprintf(sDataTrap.aucBlocAddress, "%s", sBlock.sHeaderIO.aucAddress);
									sDataTrap.bBlock = TRUE;
									fclose(hFileVBlock);
								}
							}
						}
						else
						{
							sprintf(sDataTrap.aucBlocAddress,"");
							sDataTrap.bBlock = FALSE;
						}
						if(strchr(sDataTrap.aucBlocAddress,'.'))
						{
							sprintf(sDataTrap.aucOID,"%s%s",
									sDataTrap.aucBlocAddress,
									sDataTrap.aucObjectAddress);
						}
						else
						{
							sprintf(sDataTrap.aucOID,"%s",sDataTrap.aucObjectAddress);
						}
						DevIOAddTrapData(sDataTrap);
						
							
				}
			}
		}
		fclose(pFile);
	}

	return(usError);
}

VOID DataMappingTrap(PDEVIO_SRV_INIT_INTERFACE_EQ pInit)
{
USHORT		usError = DEVIO_OK;
CHAR		szFileName[MAX_PATH+1];
USHORT		usType;


	// BOOL
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_BOOL);
	usType = DEVIO_DATA_BOOL;
	usError = DevIOInsertDataListTrap(szFileName, usType, pInit->pszDataBase);

	// BYTE
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_BYTE);
	usType = DEVIO_DATA_BYTE;
	usError = DevIOInsertDataListTrap(szFileName, usType, pInit->pszDataBase);

	// UCHAR
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_UCHAR);
	usType = DEVIO_DATA_UCHAR;
	usError = DevIOInsertDataListTrap(szFileName, usType, pInit->pszDataBase);

	// CHAR
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_CHAR);
	usType = DEVIO_DATA_CHAR;
	usError = DevIOInsertDataListTrap(szFileName, usType, pInit->pszDataBase);

	// USHORT
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_USHORT);
	usType = DEVIO_DATA_USHORT;
	usError = DevIOInsertDataListTrap(szFileName, usType, pInit->pszDataBase);

	// SHORT
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_SHORT);
	usType = DEVIO_DATA_SHORT;
	usError = DevIOInsertDataListTrap(szFileName, usType, pInit->pszDataBase);

	// UINT
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_UINT);
	usType = DEVIO_DATA_UINT;
	usError = DevIOInsertDataListTrap(szFileName, usType, pInit->pszDataBase);

	// INT
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_INT);
	usType = DEVIO_DATA_INT;
	usError = DevIOInsertDataListTrap(szFileName, usType, pInit->pszDataBase);

	// ULONG
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_ULONG);
	usType = DEVIO_DATA_ULONG;
	usError = DevIOInsertDataListTrap(szFileName, usType, pInit->pszDataBase);

	// LONG
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_LONG);
	usType = DEVIO_DATA_LONG;
	usError = DevIOInsertDataListTrap(szFileName, usType, pInit->pszDataBase);

	// FLOAT
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_FLOAT);
	usType = DEVIO_DATA_FLOAT;
	usError = DevIOInsertDataListTrap(szFileName, usType, pInit->pszDataBase);

	// ARRAY
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_ARRAY);
	usType = DEVIO_DATA_ARRAY;
	usError = DevIOInsertDataListTrap(szFileName, usType, pInit->pszDataBase);


	// STRING
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_STRING);
	usType = DEVIO_DATA_STRING;
	usError = DevIOInsertDataListTrap(szFileName, usType, pInit->pszDataBase);


}

USHORT	DevIOInterfaceEquipmentInitialisation(PDEVIO_SRV_INIT_INTERFACE_EQ pInit)
{
USHORT usErreur = DEVIO_OK;
//CHAR achPathFileEq[255];
//FILE  *hFileVEq;
//_DEVIO_EQUIPMENT sEq;
//USHORT usNbCar;
//USHORT				usEquipmentNumber=0;
//USHORT usCmp=0;
//PCHAR   pString;





	DevIoContext.bScreen = pInit->sEquipmentInterface.bScreen ; // debug ecran ?


		// initialisation des statuts en retour
	memset(&pInit->sHeader.sStatus,DEVIO_OK,sizeof(pInit->sHeader.sStatus));
	// mémoriser le chemin pour les descriptions
	DevIOSetDataBasePath(pInit->pszDataBase);
	DevIOScreenMsgLog(DevIoContext.bLog,DevIoContext.aucInternalName,DEVIO_DEFAULT_LOG_SIZE);


	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nDevIOInterfaceEquipmentInitialisation");
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n Initialisation <%s>",DevIoContext.aucInternalName);	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Data Base :  <%s> ",pInit->pszDataBase);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Board     :  <%s> ",pInit->sBoard.sHeader.aucName);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%s> ",pInit->sBoard.aucParameters);				
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%s> ",pInit->sBoard.aucAddress);	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%s> ",DevIOBoardType2Text(pInit->sBoard.usType));	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Interface :  <%s> - H(%lu) - N(%u) ",
						pInit->sEquipmentInterface.sHeader.aucName,
						pInit->sEquipmentInterface.sHeader.hHandle,
						pInit->usInterfaceNumber);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n           :  <%s> ",pInit->sEquipmentInterface.aucDirFile);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%u> ",pInit->sEquipmentInterface.usNbMaxServices);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%s> ",pInit->sEquipmentInterface.aucSlaves);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%lu> ",pInit->sEquipmentInterface.ulTimeOut);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%u> ",pInit->sEquipmentInterface.usMaxRetry);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%u> ",pInit->sEquipmentInterface.bScreen);
	

	/*
	printf("\n\n Initialisation <%s>",DevIoContext.aucInternalName);	
	printf("\n Data Base :  <%s> ",pInit->pszDataBase);
	
	// mémoriser le chemin pour les descriptions
	DevIOSetDataBasePath(pInit->pszDataBase);

	printf("\n Board     :  <%s> ",pInit->sBoard.sHeader.aucName);
	printf("\n			 :  <%s> ",pInit->sBoard.aucParameters);				
	printf("\n			 :  <%s> ",pInit->sBoard.aucAddress);	
	printf("\n			 :  <%s> ",DevIOBoardType2Text(pInit->sBoard.usType));	
	printf("\n Interface :  <%s> - H(%lu) - N(%u) ",
							pInit->sEquipmentInterface.sHeader.aucName,
							pInit->sEquipmentInterface.sHeader.hHandle,
							pInit->usInterfaceNumber);
	printf("\n           :  <%s> ",pInit->sEquipmentInterface.aucDirFile);
	printf("\n			 :  <%u> ",pInit->sEquipmentInterface.usNbMaxServices);
	printf("\n			 :  <%s> ",pInit->sEquipmentInterface.aucSlaves);
	printf("\n			 :  <%lu> ",pInit->sEquipmentInterface.ulTimeOut);
	printf("\n			 :  <%u> ",pInit->sEquipmentInterface.usMaxRetry);
	printf("\n			 :  <%u> ",pInit->sEquipmentInterface.bScreen);

	// initialisation des statuts en retour
	pInit->sHeader.sStatus.usBoard = DEVIO_OK;
	pInit->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pInit->sHeader.sStatus.usChannelInterface = DEVIO_OK;

	sprintf(achPathFileEq,"%s\\%s",pInit->pszDataBase,DEVIO_DB_FILE_EQUIPMENT);
	hFileVEq = fopen(achPathFileEq,"r+b");

	if(hFileVEq)
	{
		do{
			usNbCar = fread(&sEq,1,sizeof(_DEVIO_EQUIPMENT),hFileVEq);

			if(usNbCar == sizeof(_DEVIO_EQUIPMENT) )
			{
				if(sEq.usEquipmentInterfaceNumber == pInit->usInterfaceNumber)
				{
					// c'est un équipement géré par l'IE
			
					G_NumberOfEquipment++;
				}

				
			}

		}while(usNbCar);


		pstrEquipSnmpContext = (P_SNMP_EQUIP_CONTEXT) MemAlloc(sizeof(SNMP_EQUIP_CONTEXT)*G_NumberOfEquipment);

		if((!fseek(hFileVEq,0,SEEK_SET))&&
				(pstrEquipSnmpContext)	)
		{
			do{
				usNbCar = fread(&sEq,1,sizeof(_DEVIO_EQUIPMENT),hFileVEq);

				if(usNbCar == sizeof(_DEVIO_EQUIPMENT) )
				{
					if(sEq.usEquipmentInterfaceNumber == pInit->usInterfaceNumber)
					{
						
						// c'est un équipement géré par l'IE
						memset(&pstrEquipSnmpContext[usCmp],0,sizeof(SNMP_EQUIP_CONTEXT));

						//handle de l'objet
						pstrEquipSnmpContext[usCmp].hHandle = sEq.sHeader.hHandle;
						//On récupère l'adresse et le sparamètres de l'équipement
						sprintf(pstrEquipSnmpContext[usCmp].SNMPAgentName,"%s",
								sEq.aucAddress);

						pString = strstr(sEq.aucParameters,ARG_COMMUNITY);
						if(pString)
							sprintf(pstrEquipSnmpContext[usCmp].SNMPCommunity,"%s",
									&pString[strlen(ARG_COMMUNITY)]);
						else
							sprintf(pstrEquipSnmpContext[usCmp].SNMPCommunity,"%s",
									"public");
						pString = NULL;

						pString = strstr(sEq.aucParameters,ARG_TIMEOUT);
						if(pString)
							pstrEquipSnmpContext[usCmp].timeout = atoi(&pString[strlen(ARG_TIMEOUT)]);
						else
							pstrEquipSnmpContext[usCmp].timeout = TIMEOUT;
						pString = NULL;

						pString = strstr(sEq.aucParameters,ARG_RETRIES);
						if(pString)
							pstrEquipSnmpContext[usCmp].retries = atoi(&pString[strlen(ARG_RETRIES)]);
						else
							pstrEquipSnmpContext[usCmp].retries = RETRIES;

						pstrEquipSnmpContext[usCmp].usEquipmentNumber = usEquipmentNumber;
						
						pstrEquipSnmpContext[usCmp].usLastState = DEVIO_OK;


						usCmp++;

					}		
					usEquipmentNumber++;
				}
			}while(usNbCar);

		}
		fclose(hFileVEq);
	}
	//mapping des données pour les remontée non sollicité
	DataMappingTrap(pInit);

	if(G_hThreadTrap == NULL)
	{
		G_hThreadTrap   = DevIOCreateThread( NULL,
							0, 
							TrapEvent,
							NULL,				// paramètres du thread
							0,	
							&G_dwThreadTrap);
	}

	


	printf("\n Retour		:Initialisation OK");*/

		if(G_hThreadTrap == NULL)
	{
		G_hThreadTrap   = DevIOCreateThread( NULL,
							0, 
							TrapEvent,
							NULL,				// paramètres du thread
							0,	
							&G_dwThreadTrap);
	}

return(usErreur);
}

USHORT DevIOAutomatiqueConnexionAgentEquipment(PDEVIO_SRV_READ pReadWriteData,PUSHORT pusCtxEquip)
{
USHORT	usErreur;
BOOL    bTryCnx = FALSE;
BOOL    bFoundCtx = FALSE;
PCHAR   pString;
PCHAR   pSpace;
PUCHAR	pszTexte;
DWORD	dwErrorSnmp;

	*pusCtxEquip = 0;
	if(pstrEquipSnmpContext)
	{
		while(*pusCtxEquip < G_usAgentNumber)
		{
			if(pReadWriteData->hEquipmentHandle == pstrEquipSnmpContext[*pusCtxEquip].hHandle)
			{
				bFoundCtx = TRUE;
				if(pstrEquipSnmpContext[*pusCtxEquip].bConnect == TRUE)
				{
					usErreur = DEVIO_OK ;
					//l'agent est OK
					pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_OK;
				}	
				else
				{
					bTryCnx = TRUE;	
				}
				break;
			}	
			else
			{
				(*pusCtxEquip)++;
			}
		}
	}
	//si on a pas trouvé de contexte
	if(!bFoundCtx)
	{
		bTryCnx = TRUE;
		if(pstrEquipSnmpContext == NULL)
		{
			//on alloue un context par équipement
			pstrEquipSnmpContext = (P_SNMP_EQUIP_CONTEXT) MemAlloc(sizeof(SNMP_EQUIP_CONTEXT));
			if(pstrEquipSnmpContext)
			{
				G_usAgentNumber = 1;
				*pusCtxEquip = G_usAgentNumber-1;
				
			}
			else
			{
				pReadWriteData->sHeader.sStatus.usEquipment  = DEVIO_SYSTEM_ERROR;
				usErreur = DEVIO_SYSTEM_ERROR ;
			}
		}
		else if(G_usAgentNumber >= 1)
		{
			
			pstrEquipSnmpContext = MemRealloc(pstrEquipSnmpContext,((G_usAgentNumber +1) * sizeof(SNMP_EQUIP_CONTEXT)));
			if(pstrEquipSnmpContext)
			{
				G_usAgentNumber++;
				*pusCtxEquip = G_usAgentNumber-1;
			}
			else
			{
				pReadWriteData->sHeader.sStatus.usEquipment  = DEVIO_SYSTEM_ERROR;
				usErreur = DEVIO_SYSTEM_ERROR ;
			}

		}

	}

	if(bTryCnx)
	{
		//On récupère l'adresse et le sparamètres de l'équipement
		sprintf(pstrEquipSnmpContext[*pusCtxEquip].SNMPAgentName,"%s",
				pReadWriteData->aucEquipmentAddress);
		pString = strstr(pReadWriteData->aucEquipmentParameters,ARG_COMMUNITY);
		if(pString)
		{
			pSpace=NULL;
			pSpace = strchr(&pString[strlen(ARG_COMMUNITY)],32);
			if(pSpace)
			{
				pSpace[0]=0;
				sprintf(pstrEquipSnmpContext[*pusCtxEquip].SNMPCommunity,"%s",
					&pString[strlen(ARG_COMMUNITY)]);
				pSpace[0]=32;
			}
			pSpace=NULL;

		}
		else
			sprintf(pstrEquipSnmpContext[*pusCtxEquip].SNMPCommunity,"%s",
					"public");
		pString = NULL;

		pString = strstr(pReadWriteData->aucEquipmentParameters,ARG_TIMEOUT);
		if(pString)
		{
			
				pstrEquipSnmpContext[*pusCtxEquip].timeout = atoi(&pString[strlen(ARG_TIMEOUT)]);
				

		}
		else
			pstrEquipSnmpContext[*pusCtxEquip].timeout = TIMEOUT;
		pString = NULL;

		pString = strstr(pReadWriteData->aucEquipmentParameters,ARG_RETRIES);
		if(pString)
		{			
				pstrEquipSnmpContext[*pusCtxEquip].retries = atoi(&pString[strlen(ARG_RETRIES)]);				
		}
		else
			pstrEquipSnmpContext[*pusCtxEquip].retries = RETRIES;
		

		pstrEquipSnmpContext[*pusCtxEquip].SNMPsession = 
			SnmpMgrOpen(pstrEquipSnmpContext[*pusCtxEquip].SNMPAgentName,
						pstrEquipSnmpContext[*pusCtxEquip].SNMPCommunity,
						pstrEquipSnmpContext[*pusCtxEquip].timeout,
						pstrEquipSnmpContext[*pusCtxEquip].retries);

		if (pstrEquipSnmpContext[*pusCtxEquip].SNMPsession == NULL)
		{
			dwErrorSnmp = GetLastError();
			pszTexte = translateSnmpStatustoTexte( dwErrorSnmp );
			printf("\n Error on SnmpMgrOpen %d / %s", dwErrorSnmp, pszTexte );
			if( pszTexte )
				MemFree( pszTexte );
			pReadWriteData->sHeader.sStatus.usEquipment  = DEVIO_EQUIPMENT_DISCONNECTION;
			usErreur = DEVIO_EQUIPMENT_DISCONNECTION;
			pstrEquipSnmpContext[*pusCtxEquip].bConnect = FALSE;
			pstrEquipSnmpContext[*pusCtxEquip].hHandle = pReadWriteData->hEquipmentHandle;

		}
		else
		{
			pstrEquipSnmpContext[*pusCtxEquip].hHandle = pReadWriteData->hEquipmentHandle;	
			pReadWriteData->sHeader.sStatus.usEquipment  = DEVIO_EQUIPMENT_CONNECTION;
			usErreur = DEVIO_EQUIPMENT_CONNECTION;
			pstrEquipSnmpContext[*pusCtxEquip].bConnect = TRUE;
			if(G_hThreadTrap == NULL)
			{
					G_hThreadTrap   = DevIOCreateThread( NULL,
							0, 
							TrapEvent,
							NULL,				// paramètres du thread
							0,	
							&G_dwThreadTrap);
			}
		}
	}

return(usErreur);
}




USHORT DevIOAgentEquipment(PDEVIO_SRV_IOCTRL_EQUIPMENT pReqEquipment)
{
USHORT usErreur = DEVIO_OK ;
PCHAR  pString = NULL;
BOOL    bFoundCtx = FALSE;
BOOL	bTryCnx = FALSE;
USHORT  usCtxEquip = 0;
PUCHAR	pszTexte;
DWORD	dwErrorSnmp;
LPSNMP_MGR_SESSION SNMPsession;

	// accès a la liste d'equipement!
	DevIOMutexRequest(hDevioSemEventAccesEq,DEVIO_WAIT_MUTEX);

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nDevIOAgentEquipment");

	if(pstrEquipSnmpContext)
	{
		while(usCtxEquip < G_NumberOfEquipment)
		{
			if(pReqEquipment->sEquipment[0].hHandle == pstrEquipSnmpContext[usCtxEquip].hHandle)
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nFound ctx Eq %s",pReqEquipment->sEquipment[0].aucAddress);

				bFoundCtx = TRUE;
				break;
			}	
			else
			{
				usCtxEquip++;
			}
		}
		if(!bFoundCtx)
		{
			
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCreate ctx Eq %s",pReqEquipment->sEquipment[0].aucAddress);
			pstrEquipSnmpContext = (P_SNMP_EQUIP_CONTEXT) DevIOMemReAlloc(pstrEquipSnmpContext,((G_NumberOfEquipment+1) * sizeof(SNMP_EQUIP_CONTEXT)));
			usCtxEquip = G_NumberOfEquipment;
			G_NumberOfEquipment++;
		}

	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nCreate ctx first Eq %s",pReqEquipment->sEquipment[0].aucAddress);
		pstrEquipSnmpContext = (P_SNMP_EQUIP_CONTEXT) DevIOMemAlloc(sizeof(SNMP_EQUIP_CONTEXT));
		usCtxEquip = 0;
		G_NumberOfEquipment++;
	}

	// c'est un équipement géré par l'IE
	memset(&pstrEquipSnmpContext[usCtxEquip],0,sizeof(SNMP_EQUIP_CONTEXT));


	memcpy(&(pstrEquipSnmpContext[usCtxEquip].strEqCnxDcnx),pReqEquipment,sizeof(DEVIO_SRV_IOCTRL_EQUIPMENT));
	//handle de l'objet
	pstrEquipSnmpContext[usCtxEquip].hHandle = pReqEquipment->sEquipment[0].hHandle; 

	//On récupère l'adresse et le sparamètres de l'équipement
	sprintf(pstrEquipSnmpContext[usCtxEquip].SNMPAgentName,"%s",
								pReqEquipment->sEquipment[0].aucAddress);

	pString = strstr(pReqEquipment->sEquipment[0].aucParameters,ARG_COMMUNITY);
	if(pString)
		sprintf(pstrEquipSnmpContext[usCtxEquip].SNMPCommunity,"%s",
				&pString[strlen(ARG_COMMUNITY)]);
	else
		sprintf(pstrEquipSnmpContext[usCtxEquip].SNMPCommunity,"%s",
									"public");

	if(pReqEquipment->sEquipment[0].ulTimeOut)
		pstrEquipSnmpContext[usCtxEquip].timeout = (INT) pReqEquipment->sEquipment[0].ulTimeOut;
	else
		pstrEquipSnmpContext[usCtxEquip].timeout = TIMEOUT;


	if(pReqEquipment->sEquipment[0].usMaxRetry)
		pstrEquipSnmpContext[usCtxEquip].retries = (INT) pReqEquipment->sEquipment[0].usMaxRetry;
	else
		pstrEquipSnmpContext[usCtxEquip].retries = RETRIES;

	if(pstrEquipSnmpContext[usCtxEquip].hDevioSemEventAccesSNMP == NULL)
	{
		UCHAR aucNameSnmpSession[250];
		sprintf(aucNameSnmpSession,"accesSession%s",pstrEquipSnmpContext[usCtxEquip].SNMPAgentName);
		usErreur = DevIOMutexCreate(aucNameSnmpSession,TRUE,&pstrEquipSnmpContext[usCtxEquip].hDevioSemEventAccesSNMP); 
		if(!usErreur)
		{
			// libérer le sémâphore  
			DevIOMutexRelease(pstrEquipSnmpContext[usCtxEquip].hDevioSemEventAccesSNMP);
		}

	}
					

	switch(pReqEquipment->sIoCtrl.usClass)
	{
	case DEVIO_CNX :
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nDEVIO_CNX");
		if(pstrEquipSnmpContext[usCtxEquip].bConnect)
		{
			usErreur = DEVIO_OK ;
			//on est déja connecté avec cet agent  
			pReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		}
		else
		{
			//on ouvre une session SNMP
			SNMPsession = 
				SnmpMgrOpen(pstrEquipSnmpContext[usCtxEquip].SNMPAgentName,
							pstrEquipSnmpContext[usCtxEquip].SNMPCommunity,
							pstrEquipSnmpContext[usCtxEquip].timeout,
							pstrEquipSnmpContext[usCtxEquip].retries);

			if (SNMPsession == NULL)
			{
				dwErrorSnmp = GetLastError();
				pszTexte = translateSnmpStatustoTexte( dwErrorSnmp );
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Error on SnmpMgrOpen %d / %s", dwErrorSnmp, pszTexte );
				if( pszTexte )
					MemFree( pszTexte );
				pReqEquipment->sEquipment[0].sStatus.usEquipment  = DEVIO_EQUIPMENT_DISCONNECTION;
				usErreur = DEVIO_EQUIPMENT_DISCONNECTION;
				pstrEquipSnmpContext[usCtxEquip].bConnect = FALSE;
			}
			else
			{	
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSnmpMgrOpen OK" );
				pReqEquipment->sEquipment[0].sStatus.usEquipment  = DEVIO_EQUIPMENT_CONNECTION;
				usErreur = DEVIO_EQUIPMENT_CONNECTION;
				pstrEquipSnmpContext[usCtxEquip].bConnect = TRUE;
				//on deconnecte on a juste tester la connexion
				SnmpMgrClose(SNMPsession);
			}
			
		}
		break;
		

	case DEVIO_DISCNX :
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nDEVIO_DISCNX");
		if(pstrEquipSnmpContext[usCtxEquip].bConnect)
		{
			//SnmpMgrClose(pstrEquipSnmpContext[usCtxEquip].SNMPsession);
			pstrEquipSnmpContext[usCtxEquip].bConnect = FALSE;
			pReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			usErreur = DEVIO_OK;

		}
		else
		{
			//déja déconnecter
			pReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			usErreur = DEVIO_OK;
		}		
		break;
	default:
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}
	DevIOScreenMsg(DEVIO_SCR_GREEN,"\nDevIOAgentEquipment number of Equipment context %d",G_NumberOfEquipment); 

	DevIOMutexRelease(hDevioSemEventAccesEq);

return(usErreur);
}

VOID Disconnectionphysique(PDEVIO_SRV_READ pReadWriteData,USHORT usCmp)
{

	SnmpMgrClose(pstrEquipSnmpContext[usCmp].SNMPsession);
	pstrEquipSnmpContext[usCmp].bConnect = FALSE;
	pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

}





VOID SendStatusEquipment(_DEVIO_OBJECT_HANDLE hObjectHandle ,USHORT usStatus) 
{
	DEVIO_SRV_STATUS struct_status;

	struct_status.sObjectId.hObjectHandle = hObjectHandle;
	struct_status.sObjectId.usObjectType = DEVIO_EQUIPMENT;
	struct_status.sStatus.usEquipment = usStatus;
	if(struct_status.sStatus.usEquipment == DEVIO_EQUIPMENT_DISCONNECTION)
	{
		struct_status.bHeritage = TRUE;
		struct_status.usHeritageState = DEVIO_NOT_AVAILABLE;
	}
	else
	{
		struct_status.bHeritage = FALSE;
	}


	// On émet le compte rendu en retournant la requête complète
	DevIOReqSend(DevIoContext.aucServerName,
				 DEVIO_RID_STATUS,
				 (PVOID) &struct_status,
				 (USHORT) sizeof(struct_status),
				 DEVIO_PRIORITY_MIDLE_LOW);
}
VOID SendDisconnectEq(_DEVIO_OBJECT_HANDLE hEqHandle)
{
	USHORT usCtxEquip = 0;

	// accès a la liste d'equipement!
	DevIOMutexRequest(hDevioSemEventAccesEq,DEVIO_WAIT_MUTEX);


	if(pstrEquipSnmpContext)
	{
		while(usCtxEquip < G_NumberOfEquipment)
		{
			if(hEqHandle == pstrEquipSnmpContext[usCtxEquip].hHandle)
			{
				if(pstrEquipSnmpContext[usCtxEquip].bConnect == TRUE)
				{
					DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSendDisconnectEq found eq [%s] was connected",pstrEquipSnmpContext[usCtxEquip].SNMPAgentName);
					pstrEquipSnmpContext[usCtxEquip].bConnect = FALSE;
					pstrEquipSnmpContext[usCtxEquip].strEqCnxDcnx.sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
					pstrEquipSnmpContext[usCtxEquip].strEqCnxDcnx.sIoCtrl.usClass = DEVIO_DCNX_UNSOLLICITED;
					pstrEquipSnmpContext[usCtxEquip].strEqCnxDcnx.sIoCtrl.usClass = DEVIO_DCNX_UNSOLLICITED;
					DevIOReqSend(DevIoContext.aucServerName,
									DEVIO_RID_EQUIPMENT,
									(PCHAR) &(pstrEquipSnmpContext[usCtxEquip].strEqCnxDcnx),
								    sizeof(pstrEquipSnmpContext[usCtxEquip].strEqCnxDcnx),
									DEVIO_PRIORITY_HIGHT);
					DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_EQUIPMENT,&(pstrEquipSnmpContext[usCtxEquip].strEqCnxDcnx));
				}
				break;
			}	
			else
			{
				usCtxEquip++;
			}
		}
	}

	DevIOMutexRelease(hDevioSemEventAccesEq);
}
BOOL foundEqConnected(_DEVIO_OBJECT_HANDLE hEqHandle,P_SNMP_EQUIP_CONTEXT pCtx)
{
	BOOL bRet = FALSE;
	USHORT usCtxEquip = 0;

	// accès a la liste d'equipement!
	DevIOMutexRequest(hDevioSemEventAccesEq,DEVIO_WAIT_MUTEX);


	if(pstrEquipSnmpContext)
	{
		while(usCtxEquip < G_NumberOfEquipment)
		{
			if(hEqHandle == pstrEquipSnmpContext[usCtxEquip].hHandle)
			{
				if(pstrEquipSnmpContext[usCtxEquip].bConnect == TRUE)
				{
					memcpy(pCtx,&(pstrEquipSnmpContext[usCtxEquip]),sizeof(SNMP_EQUIP_CONTEXT));

					bRet = TRUE;
				}
				break;
			}	
			else
			{
				usCtxEquip++;
			}
		}
	}
	

	DevIOMutexRelease(hDevioSemEventAccesEq);
	return(bRet);

}



DWORD WINAPI ExecuteRequestWrite(P_DEVIO_THREAD_READ_WRITE pCtxThread /*PDEVIO_SRV_READ pReadWriteData*/)
{
USHORT usErreur = DEVIO_OK ;
DWORD  dwErrorSnmp;
INT iSnmpRetour=0;
USHORT usCmp = 0 ;
USHORT usCmpVar,usCmpVar2;
AsnInteger errorStatus, errorIndex;
BYTE byRequestType;
UCHAR aucVarAddress[2 * (DEVIO_LEN_ADDRESS+1)];
UCHAR aucVarPrefixAddress[(DEVIO_LEN_ADDRESS+1)] ;
AsnObjectIdentifier OID;
RFC1157VarBindList variableBindings;
RFC1157VarBind     Elt;
PCHAR    pBuffer;
PUCHAR	pszTexte;
USHORT	usCtxEquip=0;
LPSNMP_MGR_SESSION SNMPsession;
HANDLE hThread;
PDEVIO_SRV_READ pReadWriteData;
USHORT usFound;
USHORT usRid;							// identifiant de la requête.
USHORT usLength;						// longueur de la requête
USHORT usPriority;						// priorité de la requête
time_t ulTimeT = 0;

SNMP_EQUIP_CONTEXT strCtxlocal;

	hThread  = G_hThreadWrite;
	usRid = pCtxThread->usRid;
	usLength = pCtxThread->usLength;
	usPriority = pCtxThread->usPriority;
	pReadWriteData = pCtxThread->pReadWriteData;
	DevIOMutexRelease(hDevioSemEventAccesWrite);
	
	 
	variableBindings.list = &Elt;
	variableBindings.len = 1;
	memset(aucVarPrefixAddress, 0,DEVIO_LEN_ADDRESS);



	if(pReadWriteData->sHeader.usAcces != DEVIO_PERIODIC)
	{
		if(foundEqConnected(pReadWriteData->hEquipmentHandle,&strCtxlocal))
			usErreur = DEVIO_EQUIPMENT_CONNECTION ;
		else
			usErreur = DEVIO_EQUIPMENT_DISCONNECTION;

		
		if((!usErreur)||(usErreur == DEVIO_EQUIPMENT_CONNECTION))
		{		
			//on verrifie si cet equipement n'est pas déja interroger!
			if(strCtxlocal.hDevioSemEventAccesSNMP)
			{
				DevIOMutexRequest(strCtxlocal.hDevioSemEventAccesSNMP,DEVIO_WAIT_MUTEX);
			}

			SNMPsession = 
				SnmpMgrOpen(strCtxlocal.SNMPAgentName,
							strCtxlocal.SNMPCommunity,
							strCtxlocal.timeout,
							strCtxlocal.retries);
			if (SNMPsession == NULL)
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\nExecuteRequestWrite SnmpMgrOpen Error");
				pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				SendDisconnectEq(pReadWriteData->hEquipmentHandle);
				for(usCmpVar = 0;usCmpVar < pReadWriteData->usNumberOfData; usCmpVar++)
				{
					time(&ulTimeT);
					pReadWriteData->sObject[usCmpVar].sTime.ulTimeT = (ULONG)ulTimeT;
					pReadWriteData->sObject[usCmpVar].sTime.usMs = 0;
					pReadWriteData->sObject[usCmpVar].usState = DEVIO_EQUIPMENT_DISCONNECTION;

				}
			}
			else
			{

				pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_OK;
				byRequestType = SNMP_PDU_SET;
					
				if(strchr(pReadWriteData->aucBlocAddress,'.') != NULL) 
				{
					sprintf(aucVarPrefixAddress,"%s",pReadWriteData->aucBlocAddress);
				}
				for(usCmpVar = 0;usCmpVar < pReadWriteData->usNumberOfData; usCmpVar++)
				{
					if(pReadWriteData->sObject[usCmpVar].usTypeIO != DEVIO_INPUT)
					{

						usFound = DevIOfoundData(pReadWriteData->sObject[usCmpVar]);
						if(usFound != DEVIO_UNSIGNIFIANT_S)
						{
							sprintf(aucVarAddress,"%s",G_pSnmpTrapData[usFound].aucOID);
						}
						else
						{
							if(strlen(aucVarPrefixAddress)!= 0)
							{
								sprintf(aucVarAddress,"%s%s",aucVarPrefixAddress,
										pReadWriteData->sObject[usCmpVar].aucAddress);
							}
							else
							{
								sprintf(aucVarAddress,"%s",pReadWriteData->sObject[usCmpVar].aucAddress);
							}
						}


						iSnmpRetour = SnmpMgrStrToOid(aucVarAddress, &OID);
						if (iSnmpRetour == 0)
						{
							DevIOScreenMsg(DEVIO_SCR_RED,"\nExecuteRequestWrite SnmpMgrStrToOid Error: Invalid oid, %s, specified.\n", aucVarAddress);
							pReadWriteData->sObject[usCmpVar].usState = DEVIO_BAD_CONFIG;				
						}
						else
						{
							variableBindings.list->name = OID;
							if(VarDevIOToVarSNMP(&variableBindings,pReadWriteData->sObject[usCmpVar],&pBuffer) == DEVIO_OK);
							{


								iSnmpRetour = SnmpMgrRequest(	SNMPsession,
																byRequestType,
																&variableBindings,
																&errorStatus,
																&errorIndex);
								if (iSnmpRetour==0)
								{
									dwErrorSnmp = GetLastError();
									pszTexte = translateSnmpStatustoTexte( dwErrorSnmp );
									DevIOScreenMsg(DEVIO_SCR_RED,"\nExecuteRequestWrite error on SnmpMgrRequest %d / %s\n", dwErrorSnmp, pszTexte);
									if( pszTexte )
										MemFree( pszTexte );
									
									//erreur Snmp  
									usErreur = translateSnmpStatustoDevio(dwErrorSnmp);
									//envoi du status de l'équipement
									//SendStatusEquipment(pReadWriteData->hEquipmentHandle,usErreur);
									pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
									SendDisconnectEq(pReadWriteData->hEquipmentHandle);
									for(usCmpVar2=0;usCmpVar2 < pReadWriteData->usNumberOfData;usCmpVar2++)
									{
										pReadWriteData->sObject[usCmpVar2].usState = usErreur;

										time(&ulTimeT);
										pReadWriteData->sObject[usCmpVar2].sTime.ulTimeT = (ULONG)ulTimeT;
										pReadWriteData->sObject[usCmpVar2].sTime.usMs = 0;
									}
									//Disconnectionphysique(pReadWriteData,usCmp);
									break;

								}
								else if(errorStatus == SNMP_ERRORSTATUS_NOERROR)
								{
									pReadWriteData->sObject[usCmpVar].usState = DEVIO_OK;
								}
								else
								{
									pszTexte = translateSnmpStatustoTexte( errorStatus );
									DevIOScreenMsg(DEVIO_SCR_RED,"\nExecuteRequestWrite SnmpMgrRequest ok but errorstatus of request %d / %s\n", errorStatus, pszTexte);
									if( pszTexte )
										MemFree( pszTexte );
									usErreur = translateSnmpStatustoDevio(errorStatus);
									pReadWriteData->sObject[usCmpVar].usState = usErreur;

								}
								if(pBuffer != NULL)
								{
									MemFree(pBuffer);
								}
							}			
								
							
						}

						time(&ulTimeT);
						pReadWriteData->sObject[usCmpVar].sTime.ulTimeT = (ULONG)ulTimeT;
						pReadWriteData->sObject[usCmpVar].sTime.usMs = 0;
					}
					else
					{
						pReadWriteData->sObject[usCmpVar].usState = DEVIO_NO_BD_REFRESH;
					}

				}
				SnmpMgrClose(SNMPsession);
			}
			if(strCtxlocal.hDevioSemEventAccesSNMP)
			{
				DevIOMutexRelease(strCtxlocal.hDevioSemEventAccesSNMP);
			}
		}
		else
		{
			pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			SendDisconnectEq(pReadWriteData->hEquipmentHandle);
			for(usCmpVar = 0;usCmpVar < pReadWriteData->usNumberOfData; usCmpVar++)
			{
				time(&ulTimeT);
				pReadWriteData->sObject[usCmpVar].sTime.ulTimeT = (ULONG)ulTimeT;
				pReadWriteData->sObject[usCmpVar].sTime.usMs = 0;
				pReadWriteData->sObject[usCmpVar].usState = DEVIO_NOT_AVAILABLE;

			}
		}
	}
	else
	{
		// Create a session with a remote agent
		/*if(pstrEquipSnmpContext)
		{
			while(usCtxEquip < G_NumberOfEquipment)
			{
				if(pReadWriteData->hEquipmentHandle == pstrEquipSnmpContext[usCtxEquip].hHandle)
				{
					pReadWriteData->sHeader.sStatus.usEquipment = pstrEquipSnmpContext[usCtxEquip].usLastState;
					
					break;
				}	
			}
		}*/

		for(usCmp = 0; usCmp < pReadWriteData->usNumberOfData;usCmp++ )
		{
			pReadWriteData->sObject[usCmp].usState = DEVIO_NO_BD_REFRESH;
		}
	}
	DevIOReqSend(DevIoContext.aucServerName,
				 usRid,(PCHAR) pReadWriteData,usLength,usPriority);
	DevIOScreenReq(DEVIO_RESPONSE, usRid,pReadWriteData);

	DevIOMemFree((PCHAR) pReadWriteData);

	CloseHandle(hThread);

return (usErreur);
}


DWORD WINAPI ExecuteRequestRead(P_DEVIO_THREAD_READ_WRITE pCtxThread/*PDEVIO_SRV_READ pReadWriteData*/ )
{
USHORT usErreur = DEVIO_OK ;
DWORD  dwErrorSnmp;
INT iSnmpRetour=0;
USHORT usCmp = 0 ;
USHORT usCmpVar,usCmpVar2;
AsnInteger errorStatus, errorIndex;
BYTE byRequestType;
UCHAR aucVarAddress[2 * (DEVIO_LEN_ADDRESS+1)];
UCHAR aucVarPrefixAddress[(DEVIO_LEN_ADDRESS+1)] ;
//AsnObjectIdentifier OID;
RFC1157VarBindList variableBindings;
PUCHAR	pszTexte;
USHORT	usCtxEquip=0;
LPSNMP_MGR_SESSION SNMPsession;
HANDLE hThread;
PDEVIO_SRV_READ pReadWriteData;
USHORT usRid;							// identifiant de la requête.
USHORT usLength;						// longueur de la requête
USHORT usPriority;						// priorité de la requête

SNMP_EQUIP_CONTEXT strCtxlocal;
time_t ulTimeT = 0;

	hThread  = G_hThread;
	usRid = pCtxThread->usRid;
	usLength = pCtxThread->usLength;
	usPriority = pCtxThread->usPriority;
	pReadWriteData = pCtxThread->pReadWriteData;
	DevIOMutexRelease(hDevioSemEventAccesRead); 
	//Elt.value.asnType = ASN_NULL;
/*	variableBindings.list = (RFC1157VarBind *)	SnmpUtilMemAlloc((sizeof(RFC1157VarBind)+1024));
	if(variableBindings.list)
	{
		//variableBindings.list = &Elt;
		variableBindings.list[0].value.asnType = ASN_NULL;
		variableBindings.len = 1;*/
		
	memset(aucVarPrefixAddress, 0,DEVIO_LEN_ADDRESS);

	if(foundEqConnected(pReadWriteData->hEquipmentHandle,&strCtxlocal))
		usErreur = DEVIO_EQUIPMENT_CONNECTION ;
	else
		usErreur = DEVIO_EQUIPMENT_DISCONNECTION;

	if((!usErreur)||(usErreur == DEVIO_EQUIPMENT_CONNECTION))
	{	
		
		//on verrifie si cet equipement n'est pas déja interroger!
		if(strCtxlocal.hDevioSemEventAccesSNMP)
		{
			DevIOMutexRequest(strCtxlocal.hDevioSemEventAccesSNMP,DEVIO_WAIT_MUTEX);
		}
		
		SNMPsession = 
				SnmpMgrOpen(strCtxlocal.SNMPAgentName,
							strCtxlocal.SNMPCommunity,
							strCtxlocal.timeout,
							strCtxlocal.retries);
		
		if (SNMPsession == NULL)
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"ExecuteRequestRead SnmpMgrOpen Error");
			pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			SendDisconnectEq(pReadWriteData->hEquipmentHandle);
			for(usCmpVar = 0;usCmpVar < pReadWriteData->usNumberOfData; usCmpVar++)
			{
				time(&ulTimeT);
				pReadWriteData->sObject[usCmpVar].sTime.ulTimeT = (ULONG)ulTimeT;
				pReadWriteData->sObject[usCmpVar].sTime.usMs = 0;
				pReadWriteData->sObject[usCmpVar].usState = DEVIO_EQUIPMENT_DISCONNECTION;
			}
		}
		else
		{
			pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_OK;
			byRequestType = SNMP_PDU_GET;
				
			if(strchr(pReadWriteData->aucBlocAddress,'.') != NULL) 
			{
				sprintf(aucVarPrefixAddress,"%s",pReadWriteData->aucBlocAddress);
			}
			for(usCmpVar = 0;usCmpVar < pReadWriteData->usNumberOfData; usCmpVar++)
			{

				if(pReadWriteData->sObject[usCmpVar].usTypeIO != DEVIO_OUTPUT)
				{
					if(strlen(aucVarPrefixAddress)!= 0)
					{
						sprintf(aucVarAddress,"%s%s",aucVarPrefixAddress,
								pReadWriteData->sObject[usCmpVar].aucAddress);
					}
					else
					{
						sprintf(aucVarAddress,"%s",pReadWriteData->sObject[usCmpVar].aucAddress);
					}

					variableBindings.list = (RFC1157VarBind *)	SnmpUtilMemAlloc((sizeof(RFC1157VarBind)+1024));
					if(variableBindings.list)
					{
						//variableBindings.list = &Elt;
						variableBindings.list[0].value.asnType = ASN_NULL;
						variableBindings.len = 1;

						//iSnmpRetour = SnmpMgrStrToOid(aucVarAddress, &OID);
						iSnmpRetour = SnmpMgrStrToOid(aucVarAddress, &(variableBindings.list[0].name));
						if (iSnmpRetour == 0)
						{
							DevIOScreenMsg(DEVIO_SCR_RED,"ExecuteRequestRead SnmpMgrStrToOid Error: Invalid oid, %s, specified.\n", aucVarAddress);
							pReadWriteData->sObject[usCmpVar].usState = DEVIO_BAD_CONFIG;				
						}
						else
						{
							
							
							//variableBindings.list->name = OID;

							iSnmpRetour = SnmpMgrRequest(	SNMPsession,
															byRequestType,
																&variableBindings,
																&errorStatus,
																&errorIndex);
							if (iSnmpRetour==0)
							{
								dwErrorSnmp = GetLastError();
								pszTexte = translateSnmpStatustoTexte( dwErrorSnmp );
								DevIOScreenMsg(DEVIO_SCR_RED,"ExecuteRequestRead Error on SnmpMgrRequest %d / %s\n", dwErrorSnmp, pszTexte);
								if( pszTexte )
									MemFree( pszTexte );
								
								//erreur Snmp  
								usErreur = translateSnmpStatustoDevio(dwErrorSnmp);
								//envoi du status de l'équipement
								//SendStatusEquipment(pReadWriteData->hEquipmentHandle,usErreur);
								pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
								SendDisconnectEq(pReadWriteData->hEquipmentHandle);
								
								for(usCmpVar2=0;usCmpVar2 < pReadWriteData->usNumberOfData;usCmpVar2++)
								{
									pReadWriteData->sObject[usCmpVar2].usState = usErreur;

									time(&ulTimeT);
									pReadWriteData->sObject[usCmpVar2].sTime.ulTimeT = (ULONG)ulTimeT;
									pReadWriteData->sObject[usCmpVar2].sTime.usMs = 0;
								}
								//Disconnectionphysique(pReadWriteData,usCmp);
								break;

							}
							else if(errorStatus == SNMP_ERRORSTATUS_NOERROR)
							{
								VarSNMPToVarDevIO(variableBindings,&(pReadWriteData->sObject[usCmpVar]));					
							}
							else
							{
								pszTexte = translateSnmpStatustoTexte( errorStatus );
								DevIOScreenMsg(DEVIO_SCR_RED,"ExecuteRequestRead SnmpMgrRequest ok but errorstatus of request %d / %s\n", errorStatus, pszTexte);
								if( pszTexte )
									MemFree( pszTexte );
								usErreur = translateSnmpStatustoDevio(errorStatus);
								pReadWriteData->sObject[usCmpVar].usState = usErreur;

							}
							SnmpUtilOidFree(&(variableBindings.list[0].name));
							SnmpUtilAsnAnyFree(&(variableBindings.list[0].value));
							//SnmpUtilAsnAnyFree(&(Elt.value));
				
						}	
						SnmpUtilMemFree(variableBindings.list);		
					}
					time(&ulTimeT);
					pReadWriteData->sObject[usCmpVar].sTime.ulTimeT = (ULONG)ulTimeT;
					pReadWriteData->sObject[usCmpVar].sTime.usMs = 0;
				}
				else
				{
					pReadWriteData->sObject[usCmpVar].usState = DEVIO_NO_BD_REFRESH;
				}
			}
			SnmpMgrClose(SNMPsession);
		}
		//pstrEquipSnmpContext[usCtxEquip].usLastState = pReadWriteData->sHeader.sStatus.usEquipment;
		if(strCtxlocal.hDevioSemEventAccesSNMP)
		{
			DevIOMutexRelease(strCtxlocal.hDevioSemEventAccesSNMP);
		}
	}
	else
	{
		pReadWriteData->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		SendDisconnectEq(pReadWriteData->hEquipmentHandle);
		for(usCmpVar = 0;usCmpVar < pReadWriteData->usNumberOfData; usCmpVar++)
		{
			time(&ulTimeT);
			pReadWriteData->sObject[usCmpVar].sTime.ulTimeT = (ULONG)ulTimeT;
			pReadWriteData->sObject[usCmpVar].sTime.usMs = 0;
			pReadWriteData->sObject[usCmpVar].usState = DEVIO_EQUIPMENT_DISCONNECTION;

		}
	}

	
	DevIOReqSend(DevIoContext.aucServerName,
				  usRid,(PCHAR) pReadWriteData,usLength,usPriority);
	DevIOScreenReq(DEVIO_RESPONSE, usRid,pReadWriteData);

	DevIOMemFree((PCHAR) pReadWriteData);


	CloseHandle(hThread);

		//SnmpUtilMemFree(variableBindings.list);

return (usErreur);
}



VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT usCmp =0 ;
		USHORT usError;
		UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		USHORT usLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PVOID  pRequest;						// pointeur sur les requêtes reçues.
		DWORD				dwThreadID; 
		DWORD				dwThreadIDWrite; 


		DevIOScreenSet(TRUE); // à l'init on force l'affichage mode DEBUG...

		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
		// client (qui est généralement le serveur OPC/DDE).
		while(usCmp < Argc)
		{

			if(_stricmp(Argv[usCmp],"-SERVER")==0)
			{
				// les interfaces reçoivent en argument le nom du serveur
				// Ce nom doit être mémorisé.
				strcpy(DevIoContext.aucServerName,Argv[usCmp+1]);
				printf("\nname server[%s]",
						DevIoContext.aucServerName);

				usCmp += 1 ;
				//Beep(200,2000);
			}

			if(_stricmp(Argv[usCmp],"-NAME")==0)
			{
				// les interfaces reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(DevIoContext.aucInternalName,Argv[usCmp+1]);
				printf("\nname interface[%s]",
						DevIoContext.aucInternalName);

				// il faut s'enregistre dans DEVIO.
				

				usCmp += 1 ;
				//Beep(2000,2000);
			}

			if(_stricmp(Argv[usCmp],"-HANDLE")==0)
			{
				// les interfaces reçoivent en argument leur handle, pour information
				// Mémorisation facultative
				DevIoContext.hHandle = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
				
			}

			if(_stricmp(Argv[usCmp],"-NUMBER")==0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type 
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				DevIoContext.usInterfaceNumber = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
				
			}

			if(_stricmp(Argv[usCmp],"-CNX_AUTO")==0)
				G_bCnxAuto = TRUE;

			if(_stricmp(Argv[usCmp],DEVIO_PREFIXE_LOG)==0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type 
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				DevIoContext.bLog = TRUE;
			}

			usCmp += 1 ;	
		}

		DevIOScreenMsg(DEVIO_SCR_RED,"(c) TECHNILOG 2004-2005 DevioIESNMP %s",pszSNMPVersion);	
						
		usError = DevIOOpen(DevIoContext.aucInternalName,DevIoContext.aucServerName);

		DevIOScreenMsg(DEVIO_SCR_RED,"\n <%s> - H(%lu) Server DevIO Connection %s \n",
								DevIoContext.aucInternalName,
								DevIoContext.hHandle,DevIOStatus2Text(usError));

		// il faut créer le sémaphore de contrôle de la liste des equipement
		//pour ne pas la manipuler quand on la réaloue"
		usError = DevIOMutexCreate("accesEq",TRUE,&hDevioSemEventAccesEq); 

		if(!usError)
		{
			// libérer le sémâphore global 
			DevIOMutexRelease(hDevioSemEventAccesEq);
		}
		else
		{
			usError = DEVIO_SYSTEM_ERROR ;
		}
		usError = DevIOMutexCreate("accesRead",TRUE,&hDevioSemEventAccesRead); 
		if(!usError)
		{
			// libérer le sémâphore global 
			DevIOMutexRelease(hDevioSemEventAccesRead);
		}
		else
		{
			usError = DEVIO_SYSTEM_ERROR ;
		}
		usError = DevIOMutexCreate("accesWrite",TRUE,&hDevioSemEventAccesWrite); 
		if(!usError)
		{
			// libérer le sémâphore global 
			DevIOMutexRelease(hDevioSemEventAccesWrite);
		}
		else
		{
			usError = DEVIO_SYSTEM_ERROR ;
		}

		if(!usError)
		{

			do{
				// on est déclaré dans le système DEVIO
				// on se place à l'écoute de demandes issues du serveur
				usError = DevIOReqWait(DevIoContext.aucInternalName,
										pszSource,&usRid,&usLength,&usPriority,&ulId,
										DEVIO_REQUEST_WAIT);
				if(usError == DEVIO_OK)
				{
					// on alloue la taille
					pRequest = DevIOMemAlloc((ULONG)usLength);

					if(pRequest)
					{
						// une requête reçue: on la lit
						usError = DevIOReqReceiveId(DevIoContext.aucInternalName,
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
								DevIOInterfaceEquipmentInitialisation(pRequest);
								DevIOReqSend(DevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);
								DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
								DevIOMemFree(pRequest);
								break;
							case DEVIO_RID_EQUIPMENT:	// commande de connexion logique équipement
								DevIOAgentEquipment(pRequest);
								DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
								DevIOReqSend(DevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);
								DevIOMemFree(pRequest);
								break;
							case DEVIO_RID_READ :
								//pCtxThread =  (P_DEVIO_THREAD_READ_WRITE) DevIOMemAlloc(sizeof(DEVIO_THREAD_READ_WRITE));
								DevIOMutexRequest(hDevioSemEventAccesRead,DEVIO_WAIT_MUTEX);

								CtxThread.pReadWriteData= (PDEVIO_SRV_READ) pRequest;
								CtxThread.usLength = usLength;
								CtxThread.usRid = usRid;
								CtxThread.usPriority = usPriority; 
					
								/*ExecuteRequestRead(pRequest);
								DevIOReqSend(DevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);
								DevIOMemFree(pRequest);*/
								G_hThread = DevIOCreateThread( NULL,
																 0, 
																ExecuteRequestRead,
																&CtxThread,
																0,
																&dwThreadID );

								break;
							case DEVIO_RID_WRITE :
								//pCtxThreadWrite =  (P_DEVIO_THREAD_READ_WRITE) DevIOMemAlloc(sizeof(DEVIO_THREAD_READ_WRITE));
								DevIOMutexRequest(hDevioSemEventAccesWrite,DEVIO_WAIT_MUTEX);

								CtxThreadWrite.pReadWriteData= (PDEVIO_SRV_READ) pRequest;
								CtxThreadWrite.usLength = usLength;
								CtxThreadWrite.usRid = usRid;
								CtxThreadWrite.usPriority = usPriority; 

								
								/*ExecuteRequestWrite(pRequest);
								DevIOReqSend(DevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);
								DevIOMemFree(pRequest);*/
								G_hThreadWrite = DevIOCreateThread( NULL,
																 0, 
																ExecuteRequestWrite,
																&CtxThreadWrite,
																0,
																&dwThreadIDWrite );					
								break ;
							/*case DEVIO_RID_READ_DATETIME:		
							case DEVIO_RID_WRITE_DATETIME:		
								
								break ;*/
							case DEVIO_RID_FILE:			
								DevIOReqSend(DevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);
								DevIOMemFree(pRequest);
								break ;
							case DEVIO_RID_HISTORICAL:		
								DevIOReqSend(DevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);
								DevIOMemFree(pRequest);
								break ;

							case DEVIO_RID_IOCTRL :
										
								DevIOReqSend(DevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);
								DevIOMemFree(pRequest);
								// simulation d'un non sollicité
								//DevIoSimulIOControlUnsollicited(usRid,pRequest,usLength);													
								break ;
							
							case DEVIO_RID_STOP :
								// arret de DevIO
								//printf("\n\n Arrêt dans 3 secondes............");
								//Sleep(3000);
								G_bStop = TRUE;

								DevIOReqSend(DevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);
								DevIOMemFree(pRequest);
								usError = DEVIO_NO_OK; 
								break;

							default :
								// la demande est inconnue : on signale l'erreur dans le statut
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(DevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);
								DevIOMemFree(pRequest);
								break;
							}

							


						}
						
					
					}
				}

			}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));


			// on se désenregistre de DEVIO.
			DevIOClose();

		}

		//Sleep(10000);
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
