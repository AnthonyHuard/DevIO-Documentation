#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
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
#include "devio.h"
#include "DevIoKit.h"
#include "DevIOIESnmpManager.h"

extern DEVIO_CONTEXT DevIoContext;	
extern P_SNMP_EQUIP_CONTEXT pstrEquipSnmpContext;
extern USHORT	G_usAgentNumber ;
extern USHORT	G_NumberOfEquipment;			//nombre d'equipement

extern USHORT  G_usNBTrapData;
extern P_SNMP_TRAP_CONTEXT G_pSnmpTrapData;
extern BOOL G_bStop;

VOID Notiftrap(PCHAR pacAddressEquip,RFC1157VarBindList  variableBindings)
{
	PDEVIO_SRV_READWRITE	pReadData;
	USHORT					usLength;
	UINT i;
	USHORT usError = DEVIO_OK;
	USHORT usCmpVal;
	BOOL bFound=FALSE;
	BOOL bSend=FALSE;
	PUSHORT pusData;
	PCHAR string;
	time_t ulTimeT = 0;

	//SnmpMgrOidToStr(&variableBindings.list[i].name, &string);
	
	
	//on peut avoir plusieurs trap sur un equipement
	for (i = 0; i < variableBindings.len; i++)
	{
		string = SnmpUtilOidToA(&variableBindings.list[i].name);
		if (string)
		{

			/*for(usCmp = 0;usCmp < G_usNBTrapData;usCmp++)
			{
				if(strcmp(string,&G_pSnmpTrapData[usCmp].aucOID[1])==0)
				{
					bFound = TRUE;
					break;
				}
			}*/
			
			//on alooue le pointeur pour remonter les données
			if(variableBindings.list[i].value.asnType == ASN_OCTETSTRING)
			{
				usLength = sizeof(DEVIO_SRV_READWRITE)+(2*variableBindings.list[i].value.asnValue.string.length);
			}
			else
			{
				usLength = sizeof(DEVIO_SRV_READWRITE);
			}
				pReadData = (PDEVIO_SRV_READWRITE) DevIOMemAlloc(	(ULONG) usLength );
				if(pReadData)
				{
					memset(pReadData,0,usLength);
					sprintf(pReadData->aucEquipmentAddress,"%s",pacAddressEquip);
					//le données non-sollicité
					pReadData->sHeader.sStatus.usEquipment			= DEVIO_OK;
					
					//Nombre de données
					pReadData->usNumberOfData = 1;
					//on initialise le type de donné
					pReadData->sObject[0].usTypeIO = DEVIO_INPUT;
					sprintf(pReadData->sObject[0].aucAddress,".%s",string);

					pReadData->sObject[0].usState = DEVIO_OK;

					switch(variableBindings.list[i].value.asnType)
					{
						case ASN_INTEGER:
							pReadData->sObject[0].usType = DEVIO_DATA_INT;
							switch(pReadData->sObject[0].usType)
							{
								case DEVIO_DATA_LONG:
									pReadData->sObject[0].sValue.l = (LONG) variableBindings.list[i].value.asnValue.number;
								break;
								case DEVIO_DATA_ULONG:
									pReadData->sObject[0].sValue.ul = (ULONG) variableBindings.list[i].value.asnValue.number;
								break;
								case DEVIO_DATA_INT:
									pReadData->sObject[0].sValue.i = (INT) variableBindings.list[i].value.asnValue.number;
								break;
								case DEVIO_DATA_UINT:
									pReadData->sObject[0].sValue.ui = (UINT) variableBindings.list[i].value.asnValue.number;
								break;
								case DEVIO_DATA_SHORT:
									pReadData->sObject[0].sValue.s = (SHORT) variableBindings.list[i].value.asnValue.number;
								break;
								case DEVIO_DATA_USHORT:
									pReadData->sObject[0].sValue.us = (USHORT) variableBindings.list[i].value.asnValue.number;
								break;
								case DEVIO_DATA_CHAR:
									pReadData->sObject[0].sValue.c = (CHAR) variableBindings.list[i].value.asnValue.number;
								break;
								case DEVIO_DATA_UCHAR:
									pReadData->sObject[0].sValue.uc = (UCHAR) variableBindings.list[i].value.asnValue.number;
								break;
								case DEVIO_DATA_BYTE:
									pReadData->sObject[0].sValue.by= (BYTE) variableBindings.list[i].value.asnValue.number;
								break;
								case DEVIO_DATA_BOOL:
									if(variableBindings.list[i].value.asnValue.number == FALSE)
										pReadData->sObject[0].sValue.b = FALSE;
									else
										pReadData->sObject[0].sValue.b = TRUE;
								break;
								default:
									pReadData->sObject[0].usState = DEVIO_NO_OK;
								break;
							}	
						break;
						case ASN_OCTETSTRING:
							pReadData->sObject[0].usType = DEVIO_DATA_STRING;
							switch(pReadData->sObject[0].usType)
							{
								/*case DEVIO_DATA_FLOAT:
									pReadData->sObject[0].sValue.f = (FLOAT) atof(variableBindings.list[i].value.asnValue.string.stream);
								break;
								case DEVIO_DATA_ARRAY:
									if(	(G_pSnmpTrapData[usCmp].sDefaultValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)||
										(G_pSnmpTrapData[usCmp].sDefaultValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR)||
										(G_pSnmpTrapData[usCmp].sDefaultValue.sBuffer.usObjectType == DEVIO_DATA_BYTE)	)
									{
										pReadData->sObject[0].sValue.sBuffer.usObjectType = 
											G_pSnmpTrapData[usCmp].sDefaultValue.sBuffer.usObjectType;
										pReadData->sObject[0].sValue.sBuffer.usLengthMax = 
											G_pSnmpTrapData[usCmp].sDefaultValue.sBuffer.usLengthMax;
										pReadData->sObject[0].sValue.sBuffer.usLength = 
											min(variableBindings.list[i].value.asnValue.string.length,
												pReadData->sObject[0].sValue.sBuffer.usLengthMax);
										//on initialise le pointeur des données
										usError = DevIOReqSetPointers(DEVIO_RID_UNSOLLICITED_READ,pReadData);
										if(usError == DEVIO_OK)
										{
											memcpy(pReadData->sObject[0].sValue.sBuffer.pvData,
													variableBindings.list[i].value.asnValue.string.stream,
													pReadData->sObject[0].sValue.sBuffer.usLength);
											
										}
										else
										{
											pReadData->sObject[0].usState = DEVIO_NO_OK;
										}
									}
									else
									{
										pReadData->sObject[0].usState = DEVIO_NO_OK;
									}

								break;*/
								case DEVIO_DATA_STRING:
									pReadData->sObject[0].sValue.sBuffer.usObjectType = 
											DEVIO_DATA_USHORT;
									pReadData->sObject[0].sValue.sBuffer.usLengthMax = 
											variableBindings.list[i].value.asnValue.string.length*2;
									pReadData->sObject[0].sValue.sBuffer.usLength = 
										min(variableBindings.list[i].value.asnValue.string.length*2,
												pReadData->sObject[0].sValue.sBuffer.usLengthMax);
									usError = DevIOReqSetPointers(DEVIO_RID_UNSOLLICITED_READ,pReadData);
									if(usError == DEVIO_OK)
									{
										pusData = (PUSHORT) pReadData->sObject[0].sValue.sBuffer.pvData;
										for(usCmpVal = 0; usCmpVal < (pReadData->sObject[0].sValue.sBuffer.usLength/2);usCmpVal++)
										{
											pusData[usCmpVal] = (USHORT) variableBindings.list[i].value.asnValue.string.stream[usCmpVal];
										}
									}
									else
									{
										pReadData->sObject[0].usState = DEVIO_NO_OK;
									}
								break;
								default:
									pReadData->sObject[0].usState = DEVIO_NO_OK;
								break;
							}	
						break;
						default:
							pReadData->sObject[0].usState = DEVIO_NO_OK;
						break;
					}
					if(pReadData->sObject[0].usState == DEVIO_OK)
					{	//envoi de la requete nonsollicité
						time(&ulTimeT);
						pReadData->sObject[0].sTime.ulTimeT = (ULONG)ulTimeT;
						pReadData->sObject[0].sTime.usMs = 0;

						DevIOReqSend(DevIoContext.aucServerName,
										 DEVIO_RID_UNSOLLICITED_READ,
										 pReadData,
										 usLength,
										 DEVIO_PRIORITY_MIDLE_HIGHT);
						DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ,pReadData);
					}
					//On libère le pointeur de données
					DevIOMemFree((PCHAR) pReadData);
					pReadData = NULL;


				}
		
				
			
			SNMP_free(string);
		}
	}
}


DWORD WINAPI TrapEvent(LPVOID unused)
{
	AsnObjectIdentifier enterprise;
    AsnNetworkAddress   IPAddress;
    AsnInteger          genericTrap;
    AsnInteger          specificTrap;
    AsnTimeticks        timeStamp;
    RFC1157VarBindList  variableBindings;
	HANDLE hTrapAvailable=NULL;
	BOOL   bGetTrap=FALSE;
	DWORD dwResult;
	CHAR acAddressEquip[DEVIO_LEN_ADDRESS_EQUIPMENT];
	char *string = NULL;
	
    while(!G_bStop)
	{
	
		//cette fonction est appelé pour initialiser les traps
		if(SnmpMgrTrapListen(&hTrapAvailable))
		{
			do
			{
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nTrapEvent attente traps...\n");
				if ((dwResult = WaitForSingleObject(hTrapAvailable, 0xffffffff)) == 0xffffffff)
					DevIOScreenMsg(DEVIO_SCR_RED,"\nTrapEvent error on WaitForSingleObject %d\n", GetLastError());
				else if (!ResetEvent(hTrapAvailable))
					DevIOScreenMsg(DEVIO_SCR_RED,"\nTrapEvent error on ResetEvent %d\n", GetLastError());
				else
				{
					while(SnmpMgrGetTrap(&enterprise, &IPAddress, &genericTrap, &specificTrap, &timeStamp, &variableBindings))
					{
						sprintf(acAddressEquip,"%d.%d.%d.%d",(int)IPAddress.stream[0],
															(int)IPAddress.stream[1],
															(int)IPAddress.stream[2],
															(int)IPAddress.stream[3]);

						DevIOScreenMsg(DEVIO_SCR_GREEN,"\nTrapEvent SnmpMgrGetTrap of EQ:%s", acAddressEquip);
						/*for(i = 0;i < G_NumberOfEquipment;i++)
						{
							if(strcmp(acAddressEquip,pstrEquipSnmpContext[i].SNMPAgentName)==0)
							{*/
						Notiftrap(acAddressEquip,variableBindings);
							/*	break;
							}
							
						}*/
						SnmpUtilOidFree(&enterprise);
						SnmpUtilVarBindListFree(&variableBindings);
					}
				}
				Sleep(100);
			}while(1);
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"\nTrapEvent error on SnmpMgrTrapListen %d\n", GetLastError());
		}
		Sleep(100);
	}
	
	return 0;
}