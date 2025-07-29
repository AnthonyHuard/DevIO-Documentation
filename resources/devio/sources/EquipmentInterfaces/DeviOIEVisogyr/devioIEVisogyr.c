#include <windows.h>

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>
     
//Include de DEVIO ( analyseur ,msg erreur...)
#include "DevIOCreateThread.h"
#include "Devio.h"
#include "Deviokit.h"
#include "DevioIEVisogyr.h"


DEVIO_VISOGYR_GLOBAL_INFOS sDevioIEVisogyr;		  // context global de fonctionnement
FILE  *hDevIoRequestAnalyser;
CHAR G_achPathTestCycl[MAX_PATH];



PSZ pszVISOGYRVersion = "Technilog - DEVIOIEVISOGYR VJ.00";
PDEVIO_EQUIP_VISOGYR       pCtxEquip;          //contexte par equipements
USHORT		G_NumberOfEquipment=0;		   //nombre d'équipements


PDEVIO_CHANNEL_VISOGYR     pCtxChannel;
USHORT		G_usNumberOfChannel=0;

USHORT					G_usNBUnsollData=0;
P_SNMP_UNSOLL_CONTEXT	G_pSnmpUnsollData;

UCHAR					GcurrentaucEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];

USHORT DevioVisogyrChannelFoundOrCreateCtxChannel(PSZ pszChannelInterface,
											 PSZ pszChannelAddress,
											 PUSHORT pusIndiceChannel)
{
USHORT	usError=DEVIO_NOT_FOUND;
USHORT  usCmp=0;
	

	if(pCtxChannel)
	{
		for(usCmp=0; usCmp < G_usNumberOfChannel;usCmp++)
		{
			if(	(strcmp(pCtxChannel[usCmp].aucChannelInterface,pszChannelInterface)==0)&&
				(strcmp(pCtxChannel[usCmp].aucChannelAddress,pszChannelAddress)==0))		
			{

				usError = DEVIO_OK;
				break;
			}
		}
	}
	if(usError)
	{


		if(pCtxChannel)
		{
			pCtxChannel = (PDEVIO_CHANNEL_VISOGYR) DevIOMemReAlloc(pCtxChannel,(G_usNumberOfChannel+1)*sizeof(DEVIO_CHANNEL_VISOGYR));
			if(pCtxChannel)
			{
				usCmp = G_usNumberOfChannel;
				//on ne la pas trouver alors on le créé
				sprintf(pCtxChannel[usCmp].aucChannelInterface,"%s",
					pszChannelInterface);
				sprintf(pCtxChannel[usCmp].aucChannelAddress,"%s",
					pszChannelAddress);
				pCtxChannel[usCmp].bStartReponse = FALSE;
				pCtxChannel[usCmp].usLenLPDUReceive = FALSE;
				usError = DEVIO_OK;
				G_usNumberOfChannel++;
			}
		}
		else
		{
			pCtxChannel = (PDEVIO_CHANNEL_VISOGYR) DevIOMemAlloc(sizeof(DEVIO_CHANNEL_VISOGYR));
			if(pCtxChannel)
			{
				usCmp = G_usNumberOfChannel;
				//on ne la pas trouver alors on le créé
				sprintf(pCtxChannel[usCmp].aucChannelInterface,"%s",
					pszChannelInterface);
				sprintf(pCtxChannel[usCmp].aucChannelAddress,"%s",
					pszChannelAddress);
				pCtxChannel[usCmp].bStartReponse = FALSE;
				pCtxChannel[usCmp].usLenLPDUReceive = FALSE;
				G_usNumberOfChannel++;
				usError = DEVIO_OK;
			}
		}
	}
	*pusIndiceChannel = usCmp;

return(usError);
}
USHORT DevioVisogyrChannelFoundCtxChannel(PSZ pszChannelInterface,
											 PSZ pszChannelAddress,
											 PUSHORT pusIndiceChannel)
{
USHORT	usError=DEVIO_NOT_FOUND;
USHORT  usCmp=0;
	

	if(pCtxChannel)
	{
		for(usCmp=0; usCmp < G_usNumberOfChannel;usCmp++)
		{
			if(	(strcmp(pCtxChannel[usCmp].aucChannelInterface,pszChannelInterface)==0)&&
				(strcmp(pCtxChannel[usCmp].aucChannelAddress,pszChannelAddress)==0))		
			{

				usError = DEVIO_OK;
				break;
			}
		}
	}
	*pusIndiceChannel = usCmp;

return(usError);
}

BOOL RecupereChamps(PCHAR pchChaine, USHORT usLength,
					USHORT usNbChps, PWISOGYR_FIELD_RECEIVE psChamps)
{
BOOL bRetour = TRUE;
USHORT usIndSeparateur,usIndChps,i;


	usIndChps = 0;
	usIndSeparateur = 0;
	// securite
	if(psChamps )
	{
		for(i=0; i<usLength ; i++)
		{
			// attention a ne pas prendre les separateur entre guillemet
			// Ex : le nom du WIT ("BASE 01")
			if((pchChaine[i] == ' ')||(pchChaine[i] == 0x00))
			{
				if( (pchChaine[i+1] != ' ' )&&
					(pchChaine[i+1] != 0x00 )&&
					(pchChaine[i+1] != '&' )	)
				{
					usIndSeparateur++;
					usIndChps=0;
					if(usIndSeparateur >= usNbChps )
					{
						bRetour = FALSE;
						break;
					}
				}
			}
			else
			{

				if((pchChaine[i] != '*')&&(pchChaine[i] != '&'))
				{
					if(usIndChps >= 8)
					{

						usIndSeparateur++;
						usIndChps=0;
						if(usIndSeparateur >= usNbChps )
						{
							bRetour = FALSE;
							break;
						}
					
					}
					psChamps[usIndSeparateur].acField[usIndChps++] = pchChaine[i];
				}
				
			}
		
		}
	}
	else
	{
		bRetour = FALSE;
	}
return(bRetour);
}


USHORT VisogyrCalculNbChps(PSZ pszChaine,USHORT usLength)
{
	USHORT usNbChamps =0;
	BOOL bDebutGuillemet= FALSE;
	USHORT i;
	USHORT usNbByte = 0;

	if(usLength != 0)
	{
		// on a minimum un champs
		usNbChamps =1;

		for (i=0; i<usLength; i++)
		{		
			if( (pszChaine[i] == ' ' )||
				(pszChaine[i] == 0x00 )	)
			{
				
				if( (pszChaine[i+1] != ' ' )&&
					(pszChaine[i+1] != 0x00 )&&
					(pszChaine[i+1] != '&' )	)
				{
					usNbChamps++;
					usNbByte = 0;
				}
			}
			else
			{
				if(pszChaine[i] != '&' )	   
				{
					
					if(usNbByte >= 8)
					{
					   usNbChamps++;
					   usNbByte=0;
					}
					usNbByte++;
				}
				else
				{
					break;
				}
			}
		}
	}
	return (usNbChamps);
}



USHORT VisogyrSetHistoRecord(HANDLE hHistoricalHandle,DEVIO_SRV_OBJECT sObjet)
{
_DEVIO_HISTO_RECORD sRecord;
USHORT usErreur;

	memset(&sRecord,0,sizeof(sRecord));

	// tous les historiques sont dans le même bloc..d'adresse "Histo", en accord avec l'IMPORT XML
	strcpy(sRecord.aucBlocAddress,"Histo");
	// pas d'erreur possible à ce stade..
	sRecord.usState = sRecord.usFreeState = sObjet.usState ;

	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE_ALARM;

	sRecord.usObjectType = sObjet.usType;
	sprintf(sRecord.aucDataAddress,"H%s",sObjet.aucAddress);

	sRecord.sValue = sObjet.sValue;
	sRecord.sTime = sObjet.sTime;

	usErreur = DevIOSetHistoricalRecord(hHistoricalHandle,sRecord);

return(usErreur);							
}



VOID VisogyrDecodeTrame(PSZ pszChannelInterfaceName, PDEVIO_SRV_SEND psReceiveData,PSZ psztrame,USHORT usLength,USHORT usIndCanal)
{
USHORT usNbChps;
BYTE PDUSend[4]; 
PWISOGYR_FIELD_RECEIVE psChamps;
USHORT usError;
PDEVIO_SRV_READWRITE	pReadData;
ULONG					ulLengthData;
UCHAR	aucObjectAddress[DEVIO_LEN_ADDRESS+1];
BOOL bFound=FALSE;
//USHORT usCmpDataUnsoll,usCmpEq,usCmpVal;
//PUSHORT pusData;
INT iTypetransmission;
INT iNumVoie;
BOOL bTrameOk = FALSE;
USHORT usIndiceChannel;
HANDLE  hHistoricalHandle=NULL;
DEVIO_SRV_HISTORICAL sHisto;

	memset(&sHisto,0,sizeof(sHisto));

	usNbChps = VisogyrCalculNbChps(psztrame,usLength);
	
	if((usNbChps == 8)||(usNbChps == 6))
	{
		// allocation du nb de champs
		psChamps = (PWISOGYR_FIELD_RECEIVE)DevIOMemAlloc((usNbChps) * sizeof(WISOGYR_FIELD_RECEIVE));
		if(psChamps)
		{
			memset(psChamps,0,(usNbChps) * sizeof(WISOGYR_FIELD_RECEIVE));

			if(RecupereChamps(psztrame, usLength, usNbChps, psChamps))
			{
				//il faut verifier la trame!
				if(usNbChps == 8)
				{
					if(	(strcmp(psChamps[0].acField,psChamps[4].acField)==0)&&
						(strcmp(psChamps[1].acField,psChamps[5].acField)==0)&&
						(strcmp(psChamps[2].acField,psChamps[6].acField)==0)&&	
						(strcmp(psChamps[3].acField,psChamps[7].acField)==0)	)
					{
						bTrameOk = TRUE;
					}
				}
				else if(usNbChps == 6)
				{
					if(	(strcmp(psChamps[0].acField,psChamps[3].acField)==0)&&
						(strcmp(psChamps[1].acField,psChamps[4].acField)==0)&&
						(strcmp(psChamps[2].acField,psChamps[5].acField)==0)	)
					{
						bTrameOk = TRUE;
					}
				}
				if(bTrameOk)
				{
					iTypetransmission = atoi(psChamps[1].acField);
					iNumVoie		  = atoi(psChamps[2].acField);

					//adresse d'un objet == "code protocole"_"num voie"
					//sprintf(aucObjectAddress,"%d_%d",iTypetransmission,iNumVoie);
					if((iTypetransmission != 1)&&(iTypetransmission != 2)&&
					   (iTypetransmission != 0))
						sprintf(aucObjectAddress,"%s_%d",psChamps[2].acField,iTypetransmission);
					else //if(usNbChps == 6)
						sprintf(aucObjectAddress,"%s",psChamps[2].acField);
					/*else
						sprintf(aucObjectAddress,"%s_%d",psChamps[2].acField,iTypetransmission);*/



					if(DevioVisogyrChannelFoundCtxChannel(pszChannelInterfaceName,psReceiveData->aucChannelAddress,&usIndiceChannel)==DEVIO_OK)
					{	
						if(strcmp(psChamps[0].acField,pCtxChannel[usIndiceChannel].aucCurrentEquipmentAddress)!=0)
						{
							DevIOReqUnsollicitedCall(    sDevioIEVisogyr.aucServerName,
										 DEVIO_RID_UNSOLLICITED_CONNECTION,
										 pszChannelInterfaceName,
										 psReceiveData->aucChannelAddress,
										 psChamps[0].acField,
										 "");

							// memo de l'adresse equipement sur le canal, au cas ou l'equipement enverrait plusieurs trames
							strcpy( pCtxChannel[usIndiceChannel].aucCurrentEquipmentAddress, psChamps[0].acField );
						}						
					}
					else
					{
						DevIOReqUnsollicitedCall(    sDevioIEVisogyr.aucServerName,
										 DEVIO_RID_UNSOLLICITED_CONNECTION,
										 pszChannelInterfaceName,
										 psReceiveData->aucChannelAddress,
										 psChamps[0].acField,
										 "");

					}


					
					/*sprintf(aucObjectAddress,"%s",psChamps[2].acField);

					

					for(usCmpEq=0;usCmpEq <G_NumberOfEquipment;usCmpEq++)
					{	
						if(strcmp(pCtxEquip[usCmpEq].aucEquipmentAddress,psChamps[0].acField)==0)
						{
							//on connait l'equipement! on le connecte juste pour info
							DevIOReqUnsollicitedCall(    sDevioIEVisogyr.aucServerName,
										 DEVIO_RID_UNSOLLICITED_CONNECTION,
										 pszChannelInterfaceName,
										 psReceiveData->aucChannelAddress,
										 pCtxEquip[usCmpEq].aucEquipmentAddress);
							break;
						}

					}

					for(usCmpDataUnsoll=0;usCmpDataUnsoll < G_usNBUnsollData;usCmpDataUnsoll++)
					{
						//si on a un objet avec la meme adresse et meme adresse équipement 
						//on est contant
						if( (strcmp(G_pSnmpUnsollData[usCmpDataUnsoll].aucEquipmentAddress,psChamps[0].acField)==0)&&
							(strcmp(G_pSnmpUnsollData[usCmpDataUnsoll].aucObjectAddress,aucObjectAddress)==0)	)
						{
							bFound = TRUE;

							break;
						}
					}
					if(!bFound)
					{
						sprintf(aucObjectAddress,"%s_%d",psChamps[2].acField,iTypetransmission);					
						
						for(usCmpDataUnsoll=0;usCmpDataUnsoll < G_usNBUnsollData;usCmpDataUnsoll++)
						{
							//si on a un objet avec la meme adresse et meme adresse équipement 
							//on est contant
							if( (strcmp(G_pSnmpUnsollData[usCmpDataUnsoll].aucEquipmentAddress,psChamps[0].acField)==0)&&
								(strcmp(G_pSnmpUnsollData[usCmpDataUnsoll].aucObjectAddress,aucObjectAddress)==0)	)
							{
								bFound = TRUE;

								break;
							}
						}
					}*/
					bFound = TRUE;
					if(bFound)
					{

						ulLengthData = sizeof(DEVIO_SRV_READWRITE);
						/*if(	(G_pSnmpUnsollData[usCmpDataUnsoll].usObjectType != DEVIO_DATA_ARRAY)&&
							(G_pSnmpUnsollData[usCmpDataUnsoll].usObjectType != DEVIO_DATA_STRING)	)
						{
							usLengthData = sizeof(DEVIO_SRV_READWRITE);
						}
						else
						{
							usLengthData = sizeof(DEVIO_SRV_READWRITE)+G_pSnmpUnsollData[usCmpDataUnsoll].sDefaultValue.sBuffer.usLengthMax;

						}*/
						pReadData = (PDEVIO_SRV_READWRITE) DevIOMemAlloc(	ulLengthData );
						if(pReadData)
						{
							memset(pReadData,0,ulLengthData);
							// copy de l'adresse de l'equipement. c'est le premier element de la trame
							sprintf(pReadData->aucEquipmentAddress,"%s",psChamps[0].acField);
							/*sprintf(pReadData->aucEquipmentAddress,"%s",G_pSnmpUnsollData[usCmpDataUnsoll].aucEquipmentAddress);*/
							//le données non-sollicité
							pReadData->sHeader.sStatus.usEquipment			= DEVIO_OK;					
							//Nombre de données
							pReadData->usNumberOfData = 1;


							if(!hHistoricalHandle)
							{
								// on ouvre un contexte d'historiques pour DevI/O : 
								strcpy(sHisto.sHistorical.aucDirFileEquipment,"Histo");
								strcpy(sHisto.aucEquipmentAddress,pReadData->aucEquipmentAddress);
								sHisto.hEquipmentHandle = DEVIO_NO_HANDLE;
								sHisto.hHandle = DEVIO_NO_HANDLE;

								DevIOStartHistoricalRecord(&sHisto,&hHistoricalHandle);
							}

							sprintf(pReadData->sObject[0].aucAddress,"%s",aucObjectAddress);
							pReadData->sObject[0].usTypeIO = DEVIO_INPUT;
							/*pReadData->sObject[0].usTypeIO = G_pSnmpUnsollData[usCmpDataUnsoll].usIOType;*/
							/*sprintf(pReadData->sObject[0].aucAddress,"%s",G_pSnmpUnsollData[usCmpDataUnsoll].aucObjectAddress);*/
							

							pReadData->sObject[0].usState = DEVIO_OK;
							switch(iTypetransmission)
							{
								case 0:
								case 1:
								case 2:
									//if(usNbChps == 6)
										pReadData->sObject[0].usType = DEVIO_DATA_BOOL;
									/*else
										pReadData->sObject[0].usType = DEVIO_DATA_FLOAT;*/
									break;
								case 6:
									pReadData->sObject[0].usType = DEVIO_DATA_UINT;
									break;
								case 8:
									pReadData->sObject[0].usType = DEVIO_DATA_FLOAT;
									break;
								default:
									pReadData->sObject[0].usType = DEVIO_DATA_FLOAT;
									break;
							}
							/*pReadData->sObject[0].usType = G_pSnmpUnsollData[usCmpDataUnsoll].usObjectType;*/

							switch(	pReadData->sObject[0].usType)
							{
								
								case DEVIO_DATA_BOOL:
									
									if(strcmp(pReadData->sObject[0].aucAddress,"00")==0)
									{ //c'est le test cyclique ça valeur ne change pas!
									  // on va lalire dans un fichier
									  FILE     *pFile = NULL;
									  char  achPathEq[MAX_PATH];
									  //pour DDM à venir on avait le meme fichier pour tous le monde
									  sprintf(achPathEq,"%s\\StratelTestCycl_%s.txt",G_achPathTestCycl,pReadData->aucEquipmentAddress);
									  pFile = fopen(achPathEq,"a+");
									  if(pFile)
									  {
										  int iErreur;
										  CHAR achFileValue[20];
										  BOOL bFileValue;

										  fseek (pFile,0, SEEK_SET);

										  //on lit dans le fichier
										  iErreur=fscanf(pFile,"%s",achFileValue);	
										  if((strlen(achFileValue) > 0) && (iErreur > 0))
										  {
												
												bFileValue = atoi(achFileValue);	
										  }
										  else
										  {
												bFileValue = FALSE;
										  }
										  //on inverse la value
										  if(bFileValue == FALSE)
											  bFileValue = TRUE;
										  else
											  bFileValue = FALSE;

										  pReadData->sObject[0].sValue.b = bFileValue;						
										  
										  fclose(pFile);

										  //pour DDM à venir! 
										  // on ecrase le contenu du fichier
										  pFile = fopen(achPathEq,"w");
										  if(pFile)
										  {
											  fprintf(pFile,"%d",bFileValue);
											  fclose(pFile);
										  }
									  }
									}
									else
									{
										if(iTypetransmission != 0)
										{
											if(	atoi(psChamps[1].acField) == 1)
												pReadData->sObject[0].sValue.b = TRUE;
											else if(atoi(psChamps[1].acField) == 2)
												pReadData->sObject[0].sValue.b = FALSE;
										}
										else
										{
											pReadData->sObject[0].sValue.b = atoi(psChamps[3].acField);
										}
									}									
								break;
								case DEVIO_DATA_BYTE:
								case DEVIO_DATA_UCHAR:
								case DEVIO_DATA_CHAR:
								case DEVIO_DATA_USHORT:
								case DEVIO_DATA_SHORT:
								case DEVIO_DATA_UINT:
								case DEVIO_DATA_INT:
								case DEVIO_DATA_ULONG:
								case DEVIO_DATA_LONG:
									pReadData->sObject[0].sValue.i = atoi(psChamps[3].acField);
								break;
								case DEVIO_DATA_FLOAT:
									if(sDevioIEVisogyr.bNapac)
									{
										FLOAT fvalue;

										fvalue = (FLOAT) atof(psChamps[3].acField);
										pReadData->sObject[0].sValue.f = ((fvalue-1000)/10);
									}
									else
									{
										pReadData->sObject[0].sValue.f = (FLOAT) atof(psChamps[3].acField);
									}
								break;
								/*case DEVIO_DATA_ARRAY:
									if(	(G_pSnmpUnsollData[usCmpDataUnsoll].sDefaultValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)||
										(G_pSnmpUnsollData[usCmpDataUnsoll].sDefaultValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR)||
										(G_pSnmpUnsollData[usCmpDataUnsoll].sDefaultValue.sBuffer.usObjectType == DEVIO_DATA_BYTE)	)
									{
										pReadData->sObject[0].sValue.sBuffer.usObjectType = 
											G_pSnmpUnsollData[usCmpDataUnsoll].sDefaultValue.sBuffer.usObjectType;
										pReadData->sObject[0].sValue.sBuffer.usLengthMax = 
											G_pSnmpUnsollData[usCmpDataUnsoll].sDefaultValue.sBuffer.usLengthMax;
										pReadData->sObject[0].sValue.sBuffer.usLength = 
											min(strlen(psChamps[3].acField),
												pReadData->sObject[0].sValue.sBuffer.usLengthMax);
										//on initialise le pointeur des données
										usError = DevIOReqSetPointers(DEVIO_RID_UNSOLLICITED_READ,pReadData);
										if(usError == DEVIO_OK)
										{
											memcpy(pReadData->sObject[0].sValue.sBuffer.pvData,
													psChamps[3].acField,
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

								break;
								case DEVIO_DATA_STRING:
									pReadData->sObject[0].sValue.sBuffer.usObjectType = 
											G_pSnmpUnsollData[usCmpDataUnsoll].sDefaultValue.sBuffer.usObjectType;
									pReadData->sObject[0].sValue.sBuffer.usLengthMax = 
											G_pSnmpUnsollData[usCmpDataUnsoll].sDefaultValue.sBuffer.usLengthMax;
									pReadData->sObject[0].sValue.sBuffer.usLength = 
										min(	(strlen(psChamps[3].acField))*2,
												pReadData->sObject[0].sValue.sBuffer.usLengthMax);
									usError = DevIOReqSetPointers(DEVIO_RID_UNSOLLICITED_READ,pReadData);
									if(usError == DEVIO_OK)
									{
										pusData = (PUSHORT) pReadData->sObject[0].sValue.sBuffer.pvData;
										for(usCmpVal = 0; usCmpVal < (pReadData->sObject[0].sValue.sBuffer.usLength/2);usCmpVal++)
										{
											pusData[usCmpVal] = (USHORT) psChamps[3].acField[usCmpVal];
										}
									}
									else
									{
										pReadData->sObject[0].usState = DEVIO_NO_OK;
									}
								break;*/
								default:
									pReadData->sObject[0].usState = DEVIO_NO_OK;
								break;

							}
							DevIOGetTime(&(pReadData->sObject[0].sTime));

							// transmision des données vers le serveur
							DevIOReqSendL((PSZ)sDevioIEVisogyr.aucServerName,
									(USHORT)DEVIO_RID_UNSOLLICITED_READ,
									(PVOID)pReadData,
									ulLengthData ,
									(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);

							DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ,pReadData);

							VisogyrSetHistoRecord(hHistoricalHandle,pReadData->sObject[0]);
						}


						
						
						//On libère le pointeur de données
						DevIOMemFree((PCHAR) pReadData);
					}

					//on acquitte la trame qui etait bonne
					PDUSend[0] = '3';
					PDUSend[1] = 0x0D;
					PDUSend[2] = 0x0A;	

					usError = DevIOLnkSend(pCtxChannel[usIndCanal].aucChannelInterface,		// IC
											pCtxChannel[usIndCanal].aucChannelAddress,// canal
											"",
											DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																			 // de requête d'acquittement 
											3, // longueur des data
											PDUSend, // Data a transmettre
											0L);
				}
				else
				{
					//on peut pas etre sur de la trame si sa repetition n'est pas bonne
					// la trame n'est pas correcte

					// on  redemande la trame
					PDUSend[0] = '2';
					PDUSend[1] = 0x0D;
					PDUSend[2] = 0x0A;	

					usError = DevIOLnkSend(pCtxChannel[usIndCanal].aucChannelInterface,		// IC
											pCtxChannel[usIndCanal].aucChannelAddress,// canal
											"",
											DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																			 // de requête d'acquittement 
											3, // longueur des data
											PDUSend, // Data a transmettre
											0L);
					
				}
				

			}
			else
			{
				// on  redemande la trame
				PDUSend[0] = '2';
				PDUSend[1] = 0x0D;
				PDUSend[2] = 0x0A;	

				usError = DevIOLnkSend(pCtxChannel[usIndCanal].aucChannelInterface,		// IC
											pCtxChannel[usIndCanal].aucChannelAddress,// canal
											"",
											DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																			 // de requête d'acquittement 
											3, // longueur des data
											PDUSend, // Data a transmettre
											0L);

			}
			DevIOMemFree((PCHAR) psChamps);
		}
	}
	/*else if(usNbChps == 6)
	{
		// allocation du nb de champs
		psChamps = (PWISOGYR_FIELD_RECEIVE)DevIOMemAlloc((usNbChps) * sizeof(WISOGYR_FIELD_RECEIVE));
		if(psChamps)
		{
			memset(psChamps,0,(usNbChps) * sizeof(WISOGYR_FIELD_RECEIVE));

			if(RecupereChamps(psztrame, usLength, usNbChps, psChamps))
			{
				//il faut verifier la trame!
				if(	(strcmp(psChamps[0].acField,psChamps[3].acField)==0)&&
					(strcmp(psChamps[1].acField,psChamps[4].acField)==0)&&
					(strcmp(psChamps[2].acField,psChamps[5].acField)==0)	)
				{

					iTypetransmission = atoi(psChamps[1].acField);
					iNumVoie		  = atoi(psChamps[2].acField);

					//adresse d'un objet == "code protocole"_"num voie"
					//sprintf(aucObjectAddress,"%d_%d",iTypetransmission,iNumVoie);					
					sprintf(aucObjectAddress,"%s",psChamps[2].acField);

					for(usCmpEq=0;usCmpEq <G_NumberOfEquipment;usCmpEq++)
					{	
						if(strcmp(pCtxEquip[usCmpEq].aucEquipmentAddress,psChamps[0].acField)==0)
						{
							//on connait l'equipement! on le connecte juste pour info
							DevIOReqUnsollicitedCall(    sDevioIEVisogyr.aucServerName,
										 DEVIO_RID_UNSOLLICITED_CONNECTION,
										 pszChannelInterfaceName,
										 psReceiveData->aucChannelAddress,
										 pCtxEquip[usCmpEq].aucEquipmentAddress);
							break;
						}

					}

					for(usCmpDataUnsoll=0;usCmpDataUnsoll < G_usNBUnsollData;usCmpDataUnsoll++)
					{
						//si on a un objet avec la meme adresse et meme adresse équipement 
						//on est contant
						if( (strcmp(G_pSnmpUnsollData[usCmpDataUnsoll].aucEquipmentAddress,psChamps[0].acField)==0)&&
							(strcmp(G_pSnmpUnsollData[usCmpDataUnsoll].aucObjectAddress,aucObjectAddress)==0)	)
						{
							bFound = TRUE;

							break;
						}
					}
					if(!bFound)
					{
						sprintf(aucObjectAddress,"%s_%d",psChamps[2].acField,iTypetransmission);					
						sprintf(aucObjectAddress,"%s",psChamps[2].acField);
						for(usCmpDataUnsoll=0;usCmpDataUnsoll < G_usNBUnsollData;usCmpDataUnsoll++)
						{
							//si on a un objet avec la meme adresse et meme adresse équipement 
							//on est contant
							if( (strcmp(G_pSnmpUnsollData[usCmpDataUnsoll].aucEquipmentAddress,psChamps[0].acField)==0)&&
								(strcmp(G_pSnmpUnsollData[usCmpDataUnsoll].aucObjectAddress,aucObjectAddress)==0)	)
							{
								bFound = TRUE;

								break;
							}
						}
					}
					if(bFound)
					{
						
	


						if(	(G_pSnmpUnsollData[usCmpDataUnsoll].usObjectType != DEVIO_DATA_ARRAY)&&
							(G_pSnmpUnsollData[usCmpDataUnsoll].usObjectType != DEVIO_DATA_STRING)	)
						{
							usLengthData = sizeof(DEVIO_SRV_READWRITE);
						}
						else
						{
							usLengthData = sizeof(DEVIO_SRV_READWRITE)+G_pSnmpUnsollData[usCmpDataUnsoll].sDefaultValue.sBuffer.usLengthMax;

						}
						pReadData = (PDEVIO_SRV_READWRITE) DevIOMemAlloc(	(ULONG) usLengthData );
						if(pReadData)
						{
							memset(pReadData,0,usLengthData);
							// copy de l'adresse de l'equipement. c'est le premier element de la trame
							sprintf(pReadData->aucEquipmentAddress,"%s",G_pSnmpUnsollData[usCmpDataUnsoll].aucEquipmentAddress);
							//le données non-sollicité
							pReadData->sHeader.sStatus.usEquipment			= DEVIO_OK;					
							//Nombre de données
							pReadData->usNumberOfData = 1;
							pReadData->sObject[0].usTypeIO = G_pSnmpUnsollData[usCmpDataUnsoll].usIOType;
							sprintf(pReadData->sObject[0].aucAddress,"%s",G_pSnmpUnsollData[usCmpDataUnsoll].aucObjectAddress);

							pReadData->sObject[0].usState = DEVIO_OK;

							pReadData->sObject[0].usType = G_pSnmpUnsollData[usCmpDataUnsoll].usObjectType;

							switch(	pReadData->sObject[0].usType)
							{
								
								case DEVIO_DATA_BOOL:
									
									if(	atoi(psChamps[1].acField) == 1)
										pReadData->sObject[0].sValue.b = TRUE;
									else if(atoi(psChamps[1].acField) == 2)
										pReadData->sObject[0].sValue.b = FALSE;
									
								break;
								default:
									pReadData->sObject[0].usState = DEVIO_NO_OK;
								break;

							}
							DevIOGetTime(&(pReadData->sObject[0].sTime));

							// transmision des données vers le serveur
							DevIOReqSendL((PSZ)sDevioIEVisogyr.aucServerName,
									(USHORT)DEVIO_RID_UNSOLLICITED_READ,
									(PVOID)pReadData,
									usLengthData ,
									(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);
						}
						//On libère le pointeur de données
						DevIOMemFree((PCHAR) pReadData);
					}

					//on acquitte la trame qui etait bonne
					PDUSend[0] = '3';
					PDUSend[1] = 0x0D;
					PDUSend[2] = 0x0A;	

					usError = DevIOLnkSend(pCtxChannel[usIndCanal].aucChannelInterface,		// IC
											pCtxChannel[usIndCanal].aucChannelAddress,// canal
											"",
											DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																			 // de requête d'acquittement 
											3, // longueur des data
											PDUSend, // Data a transmettre
											0L);
				}
				else
				{
					//on peut pas etre sur de la trame si sa repetition n'est pas bonne
					// la trame n'est pas correcte

					// on  redemande la trame
					PDUSend[0] = '2';
					PDUSend[1] = 0x0D;
					PDUSend[2] = 0x0A;	

					usError = DevIOLnkSend(pCtxChannel[usIndCanal].aucChannelInterface,		// IC
											pCtxChannel[usIndCanal].aucChannelAddress,// canal
											"",
											DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																			 // de requête d'acquittement 
											3, // longueur des data
											PDUSend, // Data a transmettre
											0L);
					
				}
				

			}
			else
			{
				// on  redemande la trame
				PDUSend[0] = '2';
				PDUSend[1] = 0x0D;
				PDUSend[2] = 0x0A;	

				usError = DevIOLnkSend(pCtxChannel[usIndCanal].aucChannelInterface,		// IC
											pCtxChannel[usIndCanal].aucChannelAddress,// canal
											"",
											DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																			 // de requête d'acquittement 
											3, // longueur des data
											PDUSend, // Data a transmettre
											0L);

			}
			DevIOMemFree((PCHAR) psChamps);
		}
	}*/
	else
	{
		// la trame n'est pas correcte
		// on  redemande la trame
		PDUSend[0] = '2';
		PDUSend[1] = 0x0D;
		PDUSend[2] = 0x0A;	

		usError = DevIOLnkSend(pCtxChannel[usIndCanal].aucChannelInterface,		// IC
								pCtxChannel[usIndCanal].aucChannelAddress,// canal
								"",
								DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																 // de requête d'acquittement 
								3, // longueur des data
								PDUSend, // Data a transmettre
								0L);

	}

	
	if(hHistoricalHandle)
	{
		// on a créer un histo: on libère
		DevIOStopHistoricalRecord(hHistoricalHandle,DEVIO_OK);
	}
}



// Fonction de traitement des événement sur les canaux
VOID VisogyrEventChannel(PSZ pszChannelInterfaceName, PDEVIO_SRV_SEND psReceiveData)
{
USHORT usCarTrame = 0;
USHORT usIndCanal ;
BOOL bEmplacementCanalLibre = FALSE;
BOOL	bCheckSumOK = TRUE;
BYTE PDUSend[4];
USHORT usError;



	if(psReceiveData->sStatus.usChannel == DEVIO_DISCONNECTION)
	{
		//déconnexion physique entrante
		// faire suivre au serveur
		if(sDevioIEVisogyr.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\n->DEVIO_DISCONNECTION IC[%s] CHANNEL[%s] CALLADD[%s]",
						pszChannelInterfaceName,
						psReceiveData->aucChannelAddress,
						psReceiveData->aucEquipmentCallAddress);

		DevIOReqUnsollicitedCall(    sDevioIEVisogyr.aucServerName,
									 DEVIO_RID_UNSOLLICITED_DISCONNECTION,
									 pszChannelInterfaceName,
									 psReceiveData->aucChannelAddress,
									 "",
									 "");

	}
	else if(psReceiveData->sStatus.usChannel == DEVIO_INCOMING_CALL)
	{
		//connexion physique entrante
		// faire suivre au serveur
		//déconnexion physique entrante
		// faire suivre au serveur
		if(sDevioIEVisogyr.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\n->DEVIO_CONNECTION IC[%s] CHANNEL[%s] CALLADD[%s]",
						pszChannelInterfaceName,
						psReceiveData->aucChannelAddress,
						psReceiveData->aucEquipmentCallAddress);

	/*	DevIOReqUnsollicitedCall(    sDevioIEVisogyr.aucServerName,
									 DEVIO_RID_UNSOLLICITED_CONNECTION,
									 pszChannelInterfaceName,
									 psReceiveData->aucChannelAddress,
									 "");*/

	}
	else if(psReceiveData->sStatus.usChannel == DEVIO_OK)
	{
		//traitement de la trame "*NNNNN_T_CC_MMMMMMMMNNNNN_T_CC_MMMMMMMM&<CR><LF>

		if(!DevioVisogyrChannelFoundOrCreateCtxChannel(pszChannelInterfaceName,psReceiveData->aucChannelAddress,&usIndCanal))
		{
			for(usCarTrame = 0;usCarTrame < psReceiveData->ulNumberOfByte;usCarTrame++ )
			{
				if(pCtxChannel[usIndCanal].bStartReponse == FALSE)
				{
						//si on a pas dectecté le debut de la trame
					pCtxChannel[usIndCanal].usLenLPDUReceive = 0;
					if(psReceiveData->abyFrame[usCarTrame] == '*')
					{
						if(sDevioIEVisogyr.bScreen)
							DevIOScreenMsg(DEVIO_SCR_YELLOW,"\n->RECEIVE IC[%s] CHANNEL[%s] CALLADD[%s]: STARTTRAME(%02x)",
												pszChannelInterfaceName,
												psReceiveData->aucChannelAddress,
												psReceiveData->aucEquipmentCallAddress,
												psReceiveData->abyFrame[usCarTrame]);

						pCtxChannel[usIndCanal].bStartReponse = TRUE;
						pCtxChannel[usIndCanal].pszLPDUReceive[pCtxChannel[usIndCanal].usLenLPDUReceive] = psReceiveData->abyFrame[usCarTrame]; 
						pCtxChannel[usIndCanal].usLenLPDUReceive++;
					}
					if(psReceiveData->abyFrame[usCarTrame] == '&')
					{
							
						// la trame n'est pas correcte
						// on  redemande la trame
						PDUSend[0] = '2';
						PDUSend[1] = 0x0D;
						PDUSend[2] = 0x0A;	

						usError = DevIOLnkSend(pCtxChannel[usIndCanal].aucChannelInterface,		// IC
												pCtxChannel[usIndCanal].aucChannelAddress,// canal
												"",
												DEVIO_RID_SEND_WITH_NO_ACK,		 // on n'a pas besoin
																				 // de requête d'acquittement 
												3, // longueur des data
												PDUSend, // Data a transmettre
												0L);


					}
				}
				else
				{
					if(psReceiveData->abyFrame[usCarTrame] == '&')
					{
						if(pCtxChannel[usIndCanal].usLenLPDUReceive < LEN_BUFFER_LPDU+1)
						{
							UCHAR aucLPDUReceive[LEN_BUFFER_LPDU+2];
							memset(aucLPDUReceive,0,LEN_BUFFER_LPDU+2);
							//fin de trame
							pCtxChannel[usIndCanal].pszLPDUReceive[pCtxChannel[usIndCanal].usLenLPDUReceive] = psReceiveData->abyFrame[usCarTrame];
							pCtxChannel[usIndCanal].usLenLPDUReceive++;

							memcpy(aucLPDUReceive,pCtxChannel[usIndCanal].pszLPDUReceive,pCtxChannel[usIndCanal].usLenLPDUReceive);

							if(sDevioIEVisogyr.bScreen)
								DevIOScreenMsg(DEVIO_SCR_YELLOW,"\n->RECEIVE IC[%s] CHANNEL[%s] CALLADD[%s]: TRAME END \nRECEIVE:%s ",
												pszChannelInterfaceName,
												psReceiveData->aucChannelAddress,
												psReceiveData->aucEquipmentCallAddress,aucLPDUReceive);

							VisogyrDecodeTrame(pszChannelInterfaceName, psReceiveData,pCtxChannel[usIndCanal].pszLPDUReceive,pCtxChannel[usIndCanal].usLenLPDUReceive,usIndCanal);
							pCtxChannel[usIndCanal].bStartReponse = FALSE;

						}
						else
						{
							if(sDevioIEVisogyr.bScreen)
								DevIOScreenMsg(DEVIO_SCR_YELLOW,"\n->RECEIVE IC[%s] CHANNEL[%s] CALLADD[%s]: TRAME OUT OF LIMIT ",
												pszChannelInterfaceName,
												psReceiveData->aucChannelAddress,
												psReceiveData->aucEquipmentCallAddress);
							pCtxChannel[usIndCanal].bStartReponse = FALSE;

						}
					}
					else
					{
						if(pCtxChannel[usIndCanal].usLenLPDUReceive < LEN_BUFFER_LPDU+1)
						{
							// on stocke le caract
							pCtxChannel[usIndCanal].pszLPDUReceive[pCtxChannel[usIndCanal].usLenLPDUReceive] = psReceiveData->abyFrame[usCarTrame];
							pCtxChannel[usIndCanal].usLenLPDUReceive++;
						}
						else
						{
							if(sDevioIEVisogyr.bScreen)
								DevIOScreenMsg(DEVIO_SCR_YELLOW,"\n->RECEIVE IC[%s] CHANNEL[%s] CALLADD[%s]: TRAME OUT OF LIMIT ",
												pszChannelInterfaceName,
												psReceiveData->aucChannelAddress,
												psReceiveData->aucEquipmentCallAddress);
							pCtxChannel[usIndCanal].bStartReponse = FALSE;

						}
					}
				}
			}
		}

		
	}



}
//
//THREAD de reception des interfaces canaux
//
DWORD WINAPI VisogyrHandlerEventChannel(LPVOID unused)
{
BOOL bFin = FALSE;
USHORT usErreur = DEVIO_BAD_PARAMETERS;	// par défaut : simul pas d'arguments
UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
USHORT usRid;							// identifiant de la requête.
USHORT usLength;						// longueur de la requête
USHORT usPriority;						// priorité de la requête
ULONG  ulId	;							// Identifiant unique de la requete.	
PVOID  pRequest;						// pointeur sur les requêtes reçues.
PSZ pszName = NULL;						// Nom de la boite d'attente de la reponse du CI

	do
	{
		pszName = DevIOGetNameMbxEvent(sDevioIEVisogyr.aucInternalName);
		usErreur = DevIOReqWait(pszName,pszSource,&usRid,&usLength,&usPriority,&ulId,
								DEVIO_REQUEST_WAIT);


		if (usErreur == DEVIO_OK)
		{
			// on alloue la taille
			pRequest = DevIOMemAlloc((ULONG)usLength);

			if(pRequest)
			{
				// une requête reçue: on la lit
				usErreur = DevIOReqReceiveId(pszName,pszSource,&usRid,pRequest,
													&usLength,&usPriority,ulId);
				if(!usErreur)
				{
					// on traite la demande.
					switch(usRid)
					{
						case DEVIO_RID_EVENT_CHANNEL :
							//DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Receive Event on Channel" );
							VisogyrEventChannel(pszSource,pRequest);
							break;
						default:
							break;
					}
						
				}
				DevIOMemFree(pRequest);
			}
		}

	}while( 1 );

	return 0;
}
//
// Fonction de connexion/deconnection des equipements
//
USHORT DevIOReqCnxDcnx(USHORT usRid, ULONG ulLength, USHORT usPriority,
					   PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT usErreur = DEVIO_OK;
//USHORT usCmp;
BOOL	bFound = FALSE;
USHORT usIndiceChannel;
	switch(psReqEquipment->sIoCtrl.usClass)
	{
		case DEVIO_CNX:

		/*	if(pCtxEquip)
			{
				for(usCmp=0;usCmp<G_NumberOfEquipment;usCmp++)
				{
					if(pCtxEquip[usCmp].hEquipmentHandle == psReqEquipment->sEquipment[0].hHandle)
					{	
						bFound=TRUE;
						break;
					}
				}
			}
			if(bFound)
			{
				pCtxEquip[usCmp].pUnsolDcnx = (PDEVIO_SRV_IOCTRL_EQUIPMENT) DevIOMemAlloc(usLength);
				if(pCtxEquip[usCmp].pUnsolDcnx)
						memcpy(pCtxEquip[usCmp].pUnsolDcnx,psReqEquipment,usLength);
				pCtxEquip[usCmp].ulTimeOut = psReqEquipment->sEquipment[0].ulTimeOut;
				pCtxEquip[usCmp].usMaxRetry = psReqEquipment->sEquipment[0].usMaxRetry;
				psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
				pCtxEquip[usCmp].bLogon = TRUE;
			}*/
			if(DevioVisogyrChannelFoundCtxChannel(psReqEquipment->sHeader.aucChannelInterface,psReqEquipment->sHeader.aucChannelAddress,&usIndiceChannel)==DEVIO_OK)
			{	
				sprintf(pCtxChannel[usIndiceChannel].aucCurrentEquipmentAddress,psReqEquipment->sEquipment[0].aucAddress);
			}
			
			psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
			if(sDevioIEVisogyr.bScreen)
				DevIOScreenReq(DEVIO_RESPONSE, usRid,psReqEquipment);
			DevIOReqSendL(sDevioIEVisogyr.aucServerName,usRid,psReqEquipment,ulLength,usPriority);
		break;
		case DEVIO_DISCNX:
			/*if(pCtxEquip)
			{
				for(usCmp=0;usCmp<G_NumberOfEquipment;usCmp++)
				{
					if(pCtxEquip[usCmp].hEquipmentHandle == psReqEquipment->sEquipment[0].hHandle)
					{	
						bFound=TRUE;
						break;
					}
				}
			}
			if(bFound)
				pCtxEquip[usCmp].bLogon = FALSE;*/
			if(DevioVisogyrChannelFoundCtxChannel(psReqEquipment->sHeader.aucChannelInterface,psReqEquipment->sHeader.aucChannelAddress,&usIndiceChannel)==DEVIO_OK)
			{	
				memset(pCtxChannel[usIndiceChannel].aucCurrentEquipmentAddress,0,DEVIO_LEN_ADDRESS_EQUIPMENT+1);
			}
			
			psReqEquipment->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			if(sDevioIEVisogyr.bScreen)
				DevIOScreenReq(DEVIO_RESPONSE, usRid,psReqEquipment);
			DevIOReqSendL(sDevioIEVisogyr.aucServerName,usRid,psReqEquipment,ulLength,usPriority);
		break;
	}
return usErreur;
}

VOID DevIOAddUnsollData(SNMP_UNSOLL_CONTEXT sDataUnsoll)
{
	if(G_usNBUnsollData == 0)
	{
		G_pSnmpUnsollData = (P_SNMP_UNSOLL_CONTEXT) DevIOMemAlloc(sizeof(SNMP_UNSOLL_CONTEXT));
	}
	else
	{
		G_pSnmpUnsollData = (P_SNMP_UNSOLL_CONTEXT) DevIOMemReAlloc(G_pSnmpUnsollData,
													sizeof(SNMP_UNSOLL_CONTEXT)*(G_usNBUnsollData+1));

	}
	//on memorise les info
	if(G_pSnmpUnsollData)
	{
		memcpy(&G_pSnmpUnsollData[G_usNBUnsollData], &sDataUnsoll,sizeof(SNMP_UNSOLL_CONTEXT));
	}
	G_usNBUnsollData++;
}

USHORT	DevIOInsertDataList(PSZ pszDevIOFileName, USHORT usType,PSZ pszDataBase)
{
	USHORT		usError = DEVIO_OK;
	FILE		*pFile;
	_DEVIO_DATA sDevIOData;
	SNMP_UNSOLL_CONTEXT	sDataTrap;
	USHORT		usID, i;


	pFile = fopen(pszDevIOFileName,"rb");
	if(pFile)
	{
		usID=0;
		while(fread(&sDevIOData, 1, sizeof(sDevIOData), pFile) == sizeof(sDevIOData))
		{
			// L'entrée et/ou sortie est-elle gérée par l'interface ?
			for(i=0; i<G_NumberOfEquipment; i++)
			{
				if(sDevIOData.sHeaderIO.ulEquipmentNumber == pCtxEquip[i].usEquipmentNumber)
				{
					//la data fait partie d'un equipement SNMP
					memset(&sDataTrap,0,sizeof(sDataTrap));

					//on ajoute seulement les entrées ou les entrées/sorties
					//if(sDevIOData.sHeaderIO.usIOType != DEVIO_OUTPUT)
					sDataTrap.Handle = sDevIOData.sHeader.hHandle;
					sDataTrap.usIOType = sDevIOData.sHeaderIO.usIOType;
					sprintf(sDataTrap.aucEquipmentAddress,"%s",pCtxEquip[i].aucEquipmentAddress);
					sDataTrap.usObjectType = usType;
					sprintf(sDataTrap.aucObjectAddress,"%s",sDevIOData.sHeaderIO.aucAddress);
					memcpy(&sDataTrap.sDefaultValue,&sDevIOData.sDefaultValue,sizeof(_DEVIO_VALUE));
					
					DevIOAddUnsollData(sDataTrap);
						
							
				}
			}
		}
		fclose(pFile);
	}

	return(usError);
}

VOID DataMapping(PDEVIO_SRV_INIT_INTERFACE_EQ pInit)
{
USHORT		usError = DEVIO_OK;
CHAR		szFileName[MAX_PATH+1];
USHORT		usType;


	// BOOL
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_BOOL);
	usType = DEVIO_DATA_BOOL;
	usError = DevIOInsertDataList(szFileName, usType, pInit->pszDataBase);

	// BYTE
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_BYTE);
	usType = DEVIO_DATA_BYTE;
	usError = DevIOInsertDataList(szFileName, usType, pInit->pszDataBase);

	// UCHAR
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_UCHAR);
	usType = DEVIO_DATA_UCHAR;
	usError = DevIOInsertDataList(szFileName, usType, pInit->pszDataBase);

	// CHAR
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_CHAR);
	usType = DEVIO_DATA_CHAR;
	usError = DevIOInsertDataList(szFileName, usType, pInit->pszDataBase);

	// USHORT
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_USHORT);
	usType = DEVIO_DATA_USHORT;
	usError = DevIOInsertDataList(szFileName, usType, pInit->pszDataBase);

	// SHORT
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_SHORT);
	usType = DEVIO_DATA_SHORT;
	usError = DevIOInsertDataList(szFileName, usType, pInit->pszDataBase);

	// UINT
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_UINT);
	usType = DEVIO_DATA_UINT;
	usError = DevIOInsertDataList(szFileName, usType, pInit->pszDataBase);

	// INT
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_INT);
	usType = DEVIO_DATA_INT;
	usError = DevIOInsertDataList(szFileName, usType, pInit->pszDataBase);

	// ULONG
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_ULONG);
	usType = DEVIO_DATA_ULONG;
	usError = DevIOInsertDataList(szFileName, usType, pInit->pszDataBase);

	// LONG
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_LONG);
	usType = DEVIO_DATA_LONG;
	usError = DevIOInsertDataList(szFileName, usType, pInit->pszDataBase);

	// FLOAT
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_FLOAT);
	usType = DEVIO_DATA_FLOAT;
	usError = DevIOInsertDataList(szFileName, usType, pInit->pszDataBase);

	// ARRAY
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_ARRAY);
	usType = DEVIO_DATA_ARRAY;
	usError = DevIOInsertDataList(szFileName, usType, pInit->pszDataBase);


	// STRING
	sprintf(szFileName, "%s\\%s", pInit->pszDataBase, DEVIO_DB_FILE_DATA_STRING);
	usType = DEVIO_DATA_STRING;
	usError = DevIOInsertDataList(szFileName, usType, pInit->pszDataBase);


}
//
// Fonction d'initialisation de l'interface
//
USHORT	DevIOSetup(USHORT usRid, PDEVIO_SRV_INIT_INTERFACE_EQ psSetup)
{
USHORT usErreur = DEVIO_OK;
DWORD  dwThreadID;	// ID du thread .
HANDLE hThread;
//_DEVIO_EQUIPMENT sEq;
//CHAR G_achPathFile[255];	
//FILE  *hFileV;
USHORT usCmp=0;
//USHORT usNbCar;
USHORT				usEquipmentNumber=0;

	
	

	sDevioIEVisogyr.bScreen = psSetup->sEquipmentInterface.bScreen ; // debug ecran ?

	// initialisation des statuts en retour
	memset(&psSetup->sHeader.sStatus,DEVIO_OK,sizeof(psSetup->sHeader.sStatus));
	// mémoriser le chemin pour les descriptions
	DevIOSetDataBasePath(psSetup->pszDataBase);
	DevIOScreenMsgLog(sDevioIEVisogyr.bLog,sDevioIEVisogyr.aucInternalName,DEVIO_DEFAULT_LOG_SIZE);
	// démarrer le THREAD d'écoute des recéptions canaux 	
	hThread = DevIOCreateThread(NULL,
							0, 
							VisogyrHandlerEventChannel,
							NULL,	// paramètres du thread
							0,	
							&dwThreadID);

	if(!hThread)
	{
		psSetup->sHeader.sStatus.usEquipmentInterface = usErreur = DEVIO_SYSTEM_ERROR ;
		if(sDevioIEVisogyr.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"\nERROR VisogyrHandlerEventChannel hThread");
	}
	else
	{
		psSetup->sHeader.sStatus.usEquipmentInterface = usErreur = DEVIO_OK ;
		if(sDevioIEVisogyr.bScreen)
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nVisogyrHandlerEventChannel hThread OK");
	}

	sprintf(G_achPathTestCycl,"%s",psSetup->pszDataBase);
/*
	sprintf(achPathFile,"%s\\%s",psSetup->pszDataBase,DEVIO_DB_FILE_EQUIPMENT);
	
	hFileV = fopen(achPathFile,"r+b");

	if(hFileV)
	{
		if(sDevioIEVisogyr.bScreen)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\nBASE <%s> open",achPathFile);
		do{
			usNbCar = fread(&sEq,1,sizeof(_DEVIO_EQUIPMENT),hFileV);

			if(usNbCar == sizeof(_DEVIO_EQUIPMENT) )
			{
				if(sEq.usEquipmentInterfaceNumber == psSetup->usInterfaceNumber)
				{
					// c'est un équipement géré par l'IE
			
					G_NumberOfEquipment++;
				}

				
			}

		}while(usNbCar);

		if(sDevioIEVisogyr.bScreen)
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\nNumber of equipments = %d",G_NumberOfEquipment);

		pCtxEquip = (PDEVIO_EQUIP_VISOGYR) DevIOMemAlloc(sizeof(DEVIO_EQUIP_VISOGYR)*G_NumberOfEquipment);

		if((!fseek(hFileV,0,SEEK_SET))&&
			(pCtxEquip)	)
		{
			do{
				usNbCar = fread(&sEq,1,sizeof(_DEVIO_EQUIPMENT),hFileV);

				if(usNbCar == sizeof(_DEVIO_EQUIPMENT) )
				{
					if(sEq.usEquipmentInterfaceNumber == psSetup->usInterfaceNumber)
					{
						// c'est un équipement géré par l'IE
						memset(&pCtxEquip[usCmp],0,sizeof(DEVIO_EQUIP_VISOGYR));

						sprintf(pCtxEquip[usCmp].aucEquipmentAddress,"%s",
								sEq.aucAddress);
						sprintf(pCtxEquip[usCmp].aucEquipmentParameters,"%s",
								sEq.aucParameters);
						pCtxEquip[usCmp].hEquipmentHandle = sEq.sHeader.hHandle;

						pCtxEquip[usCmp].usNumberTimeout=0;

						pCtxEquip[usCmp].bLogon = FALSE;
						pCtxEquip[usCmp].usEquipmentNumber = usEquipmentNumber;


						usCmp++;
					}	
					usEquipmentNumber++;
				}

			}while(usNbCar);
		}
		else
		{
			psSetup->sHeader.sStatus.usEquipmentInterface = usErreur = DEVIO_SYSTEM_ERROR ;
		}

		fclose(hFileV);
	}
	else
	{
		if(sDevioIEVisogyr.bScreen)
			DevIOScreenMsg(DEVIO_SCR_RED,"BASE <%s> not open",achPathFile);
		psSetup->sHeader.sStatus.usEquipmentInterface = usErreur = DEVIO_SYSTEM_ERROR ;
	}



	if(psSetup->sHeader.sStatus.usEquipmentInterface == DEVIO_OK)
	{
		//mapping des données pour les remontée non sollicité
		DataMapping(psSetup);
	}
*/
return(usErreur);
}
//
// point d'entree du programme
//
VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT usCmp =0 ;
		USHORT usError = DEVIO_BAD_PARAMETERS;		// par défaut : simul pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		ULONG  ulLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PVOID  pRequest;						// pointeur sur les requêtes reçues.

		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
		// client (qui est généralement le serveur OPC/DDE).

		DevIOScreenSet(TRUE); // à l'init on force l'affichage mode DEBUG...

		
		while(usCmp < Argc)
		{
			if(_stricmp(Argv[usCmp],"-SERVER")==0)
			{
				// les interfaces reçoivent en argument le nom du serveur
				// Ce nom doit être mémorisé.
				strcpy(sDevioIEVisogyr.aucServerName,Argv[usCmp+1]);
				usCmp += 1 ;
				/*if(DevioSearchInRegistryDevIOServer("","PATH_BIN",pszRepBin))
				{
					sprintf(pszRepBinWhithServer,"%s\\%s",pszRepBin,sDevioIEVisogyr.aucServerName);
					CreateDirectory(pszRepBinWhithServer,NULL);
				}
				else
				{
					sprintf(pszRepBinWhithServer,"");
				}*/

			}

			if(_stricmp(Argv[usCmp],"-NAME")==0)
			{
				// les interfaces reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(sDevioIEVisogyr.aucInternalName,Argv[usCmp+1]);

				// il faut s'enregistre dans DEVIO.
				usError = DevIOOpen(sDevioIEVisogyr.aucInternalName,sDevioIEVisogyr.aucServerName);

				usCmp += 1 ;
			}
			
			if(_stricmp(Argv[usCmp],"-HANDLE")==0)
			{
				// les interfaces reçoivent en argument leur handle, pour information
				// Mémorisation facultative
				sDevioIEVisogyr.hIEHandle = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}
			if(_stricmp(Argv[usCmp],"-NUMBER")==0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type 
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				usCmp += 1 ;
			}
			if(_stricmp(Argv[usCmp],DEVIO_PREFIXE_LOG)==0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type 
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				sDevioIEVisogyr.bLog = TRUE;
				Beep(500,500);
			}
			if(_stricmp(Argv[usCmp],"-DATA_NAPAC")==0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type 
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				sDevioIEVisogyr.bNapac = TRUE;
			}

		usCmp += 1 ;	
		}
		


		DevIOScreenMsg(DEVIO_SCR_RED,"(c) TECHNILOG 2004-2005 DevioIEVisogyr %s",pszVISOGYRVersion);
		
 		DevIOScreenMsg(DEVIO_SCR_RED,"\n <%s> - H(%lu) Server DevIO Connection %s \n",
								sDevioIEVisogyr.aucInternalName,
								sDevioIEVisogyr.hIEHandle,DevIOStatus2Text(usError));
		if(!usError)
		{
			do{
				// on est déclaré dans le système DEVIO
				// on se place à l'écoute de demandes issues du serveur
				usError = DevIOReqWaitL(sDevioIEVisogyr.aucInternalName,
										pszSource,&usRid,&ulLength,&usPriority,&ulId,
										DEVIO_REQUEST_WAIT);
				if(usError == DEVIO_OK)
				{
					// on alloue la taille
					pRequest = DevIOMemAlloc(ulLength);

					if(pRequest)
					{
						// une requête reçue: on la lit
						usError = DevIOReqReceiveIdL(sDevioIEVisogyr.aucInternalName,
															pszSource,&usRid,pRequest,
															&ulLength,&usPriority,ulId);
					
						if(!usError)
						{
							// dump de la demande du serveur
						
							DevIOScreenReq(DEVIO_REQUEST, usRid,pRequest);

							// on traite la demande.
							switch(usRid)
							{
							case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
								// initialisation de l'interface equipement
								DevIOSetup(usRid,pRequest);
								// l'initialisation est séquentielle : on émet le compte rendu
								DevIOReqSendL(sDevioIEVisogyr.aucServerName,usRid,pRequest,
												ulLength,usPriority);
								// dump de la réponse
								if(sDevioIEVisogyr.bScreen)
									DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
								// à partir de la, on tient compte de la demande de trace ou non

								//DevIOScreenSet(sDevioIEVisogyr.bScreen); // à l'init on force l'affichage
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break;
							case DEVIO_RID_EQUIPMENT:	// commande de connexion logique équipement
								DevIOReqCnxDcnx(usRid,ulLength,usPriority,pRequest);
								

								// On émet le compte rendu en retournant la requête complète							
								// les connexion et déconnexions sont "synchrones"
								// dump de la réponse
								
								break;
							case DEVIO_RID_READ :
							case DEVIO_RID_WRITE :
							case DEVIO_RID_READ_DAYTIME:
							case DEVIO_RID_WRITE_DAYTIME:
							case DEVIO_RID_FILE:
							case DEVIO_RID_HISTORICAL:
								//il n'y a pas de lecture ou d'ecriture c'est les équipement qui communique avec nous!
								
								break ;
							
							case DEVIO_RID_STOP :
								// arret de l'interface
								usError = DEVIO_WAIT_INIT; 
								// dump de la réponse
								if(sDevioIEVisogyr.bScreen)
									DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

								DevIOReqSendL(sDevioIEVisogyr.aucServerName,usRid,pRequest,
												ulLength,usPriority);
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								// le temps de lire à l'écran !!
								Sleep(2000);
								break;

							default :
								// la demande est inconnue : on signale l'erreur dans le statut
								break;
							}
						}
					}
				}
			}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));

			// on se désenregistre de DEVIO.
			DevIOClose();

			// Rideau !!
			if(hDevIoRequestAnalyser)
			{
				fclose(hDevIoRequestAnalyser);
			}
		}
		else
		{
			// en erreur de lancement !!
			Sleep(5000);
			Beep(1000,1000);
		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
