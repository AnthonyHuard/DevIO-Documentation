//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2004					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIESimulatorRead.c					V1.O				 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Interface d'échange de simulation, venant en remplacement de n'importe
/**   quelle interface d'échange donnée. Utilisabledans tout type de 
/**   configuration réelle établie. Nécessite de lancer l'application réelle
/**   avec sa base DEVIO réelle, et  sur la même machine ou une autre machine
/**   DeviO avec la même base lancée avec l'OPTION SIMUL...

/**   Simulation des connexion, déconexion logiques équipements
/**																			 **/
/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIESimulator.exe
/**		-------------------------------
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe ou DevIOICTcpIP.exe	 
/**																			 **/
/**		WINDOWS :		DEVIOIEUNI_TE.EXE
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2004		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	23/08/2004	Création en vue de la laison Maître							 **/
/******************************************************************************/
#define INCL_BASE

#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>
#include <sys/timeb.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIESimulator.h"

VOID DevIoSimulAutoEvolution(USHORT usDevIOObjectType, _PDEVIO_VALUE psValue)
{
USHORT usCmp;

	// c'est une union : on incrément le float, cela va changer les autres valeurs.
	switch(usDevIOObjectType)
	{
	case DEVIO_DATA_BOOL :
		psValue->b = ! psValue->b ;
		break;
	case DEVIO_DATA_BYTE :
		++psValue->by   ;
		break;
	case DEVIO_DATA_UCHAR :
		++psValue->uc ;
		break;
	case DEVIO_DATA_CHAR :
		++psValue->c ;
		break;
	case DEVIO_DATA_USHORT : 
		++psValue->us ;
		break;
	case DEVIO_DATA_SHORT :       
		++psValue->s ;
		break;
	case DEVIO_DATA_UINT :
		++psValue->c ;
		break;
	case DEVIO_DATA_INT :
		++psValue->i ;
		break;
	case DEVIO_DATA_ULONG :
		++psValue->ul ;
		break;
	case DEVIO_DATA_LONG :
		++psValue->l ;
		break;
	case DEVIO_DATA_FLOAT :
		++psValue->f ;
		break;
	case DEVIO_DATA_DOUBLE :	
		++psValue->d ;
		break;
	case DEVIO_DATA_ARRAY :	
	case DEVIO_DATA_STRING :	
		/// simulation des tableaux
		// longueur rélle qui varie..pour simulation
		if(psValue->sBuffer.usLength == psValue->sBuffer.usLengthMax)
		{
			psValue->sBuffer.usLength = 0 ;
		}
		else if(psValue->sBuffer.usLength == 0  )
		{
			psValue->sBuffer.usLength = psValue->sBuffer.usLengthMax / 2 ;
		}
		else
		{
			psValue->sBuffer.usLength = psValue->sBuffer.usLengthMax  ;
		}

		for(usCmp = 0 ; usCmp < DevIOMaxNumberOfValueInBuffer(psValue) ; usCmp++ )
		{
			switch(psValue->sBuffer.usObjectType)
			{
			case DEVIO_DATA_BOOL :
				*((PBOOL)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								!(*((PBOOL)DevIOAddressOfValueInBuffer(psValue,usCmp)));
				break;
			case DEVIO_DATA_BYTE :
				*((PBYTE)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PBYTE)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_UCHAR :
				*((PUCHAR)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PUCHAR)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_CHAR :
				*((PUCHAR)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PUCHAR)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_USHORT : 
				*((PUSHORT)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PUSHORT)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_SHORT :       
				*((PSHORT)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PSHORT)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_UINT :
				*((PUINT)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PUINT)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_INT :
				*((PINT)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PINT)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_ULONG :
				*((PBYTE)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PBYTE)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_LONG :
				*((PULONG)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PULONG)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				break;
			case DEVIO_DATA_FLOAT :
				*((PFLOAT)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PFLOAT)DevIOAddressOfValueInBuffer(psValue,usCmp)))+(FLOAT)1.01;
				break;
			case DEVIO_DATA_DOUBLE :	
				*((PDOUBLE)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
								(*((PDOUBLE)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1.01;
				break;
			}
		}
		break;
	}
}

USHORT DevIOSimulatorReadData(USHORT usRid, USHORT usLength,USHORT usPriority,
							  PDEVIO_SRV_READ pReadData)
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;
struct _timeb sTimePtr ;

	if(sSimulator.bAutoEvolution)
	{
		// simulation en auto incrémentation des ANA et FLIP / FLOP des BOOL
		for(usCmp = 0 ; usCmp < pReadData->usNumberOfData ; usCmp++)
		{
			DevIoSimulAutoEvolution(pReadData->sObject[usCmp].usType,
										&pReadData->sObject[usCmp].sValue);

			pReadData->sObject[usCmp].usState = DEVIO_OK; // etat OK
		
			// Datation courante
			_ftime( &sTimePtr );
			pReadData->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
			pReadData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
		}
	}

return(usErreur);
}

USHORT DevIOUnsollicitedRead(PBYTE pbyPDU)
{
USHORT usLenPDUAnalyse;
PDEVIO_SRV_READ psSrvRead;
PBYTE pbySeparateur;
USHORT usCmp;
PBYTE  pbyData,pbyStartPdu;
USHORT usTotalLengthArray,usLengthArray;
BOOL   bError = FALSE ;
USHORT usLength;
CHAR   aucDescription[DEVIO_LEN_OBJECT_DESCRIPTION+1];

	// début du PDU
	pbyStartPdu = pbyPDU ;

	usLenPDUAnalyse = strlen(pbyPDU);

	// l'écriture des infos par le serveur distant est tansmise au serveur sous forme 
	// d'une lecture  sollicitée... car les handles sont connus
	psSrvRead = MemAlloc(sizeof(DEVIO_SRV_READ));

	if(psSrvRead)
	{
		// les trames sont HEQ|HBL|NBD|HDA|TYP|[STY|NBV|]Value1|[Value2|..] [...] 
		usTotalLengthArray = 0 ;		

		memset(&psSrvRead->sHeader,0,sizeof(psSrvRead->sHeader));
		psSrvRead->sHeader.usAcces	= DEVIO_ASYNCHRONE ;
		memset(&psSrvRead->sHeader.sStatus,0,sizeof(_DEVIO_STATUS) ) ;
		
		// En premier, le HANDLE équipement,
		psSrvRead->hEquipmentHandle = atoi(pbyPDU);

		DevIOGetDescription(NULL,psSrvRead->hEquipmentHandle,aucDescription);

		DevIOScreenMsg(DEVIO_SCR_BLUE,"\nUnsollicited read from Equipment <%s>",aucDescription);
	
		pbySeparateur = strchr(pbyPDU,'|');

		if(pbySeparateur)
		{
			// en second, le Handle Bloc
			pbyPDU = pbySeparateur + 1;
			psSrvRead->hBlocHandle = atoi(pbyPDU);

			pbySeparateur = strchr(pbyPDU,'|');

			if(pbySeparateur)
			{
				pbyPDU = pbySeparateur + 1;
				psSrvRead->sHeader.sPassport.usNumBloc = (USHORT)atoi(pbyPDU);

				pbySeparateur = strchr(pbyPDU,'|');

				if(pbySeparateur)
				{
					pbyPDU = pbySeparateur + 1;
					psSrvRead->sHeader.sPassport.sId.usObjectType = (USHORT)atoi(pbyPDU);

					pbySeparateur = strchr(pbyPDU,'|');

					if(pbySeparateur)
					{
						// ensuite , le nombre de données
						pbyPDU = pbySeparateur + 1;
						psSrvRead->usNumberOfData = (USHORT)atoi(pbyPDU);

						if(psSrvRead->usNumberOfData > 1)
						{
							// c'est un bloc : on alloue pour le nombre d'objets..
							psSrvRead = MemRealloc(psSrvRead,sizeof(DEVIO_SRV_READ) + 
										psSrvRead->usNumberOfData * sizeof(DEVIO_SRV_OBJECT));			
						}

						if(psSrvRead)
						{
							usTotalLengthArray = 0 ;

							for(usCmp = 0 ; usCmp < psSrvRead->usNumberOfData ; usCmp++)
							{
								pbySeparateur = strchr(pbyPDU,'|');
								
								if(pbySeparateur)
								{
									// pour chaqque données : le HANDLE
									pbyPDU = pbySeparateur + 1;
									psSrvRead->sObject[usCmp].hHandle = atoi(pbyPDU);

									pbySeparateur = strchr(pbyPDU,'|');
									
									if(pbySeparateur)
									{
										pbyPDU = pbySeparateur + 1;
										// pour chaqque données : le type
										psSrvRead->sObject[usCmp].usType = atoi(pbyPDU);

										switch(psSrvRead->sObject[usCmp].usType)
										{
										case DEVIO_DATA_ARRAY :
										case DEVIO_DATA_STRING :
										case DEVIO_DATA_STRUCTURE :
												pbySeparateur = strchr(pbyPDU,'|');
												
												if(pbySeparateur)
												{
													// pour les données de type tableaux, le sous-type
													pbyPDU = pbySeparateur + 1;
													psSrvRead->sObject[usCmp].sValue.sBuffer.usObjectType = atoi(pbyPDU);
											
													pbySeparateur = strchr(pbyPDU,'|');
													
													if(pbySeparateur)
													{
														pbyPDU = pbySeparateur + 1;
														// pour les données de type tableaux, la longueur Max
														psSrvRead->sObject[usCmp].sValue.sBuffer.usLengthMax = atoi(pbyPDU);
												
														pbySeparateur = strchr(pbyPDU,'|');
														
														if(pbySeparateur)
														{
															// pour les données de type tableaux, la longueur réelle
															pbyPDU = pbySeparateur + 1;
															psSrvRead->sObject[usCmp].sValue.sBuffer.usLength = atoi(pbyPDU);

															usTotalLengthArray += psSrvRead->sObject[usCmp].sValue.sBuffer.usLengthMax ;
															// les données.
															// On réalloue le Header, les objects et les données tableaux
															psSrvRead = MemRealloc(psSrvRead,sizeof(DEVIO_SRV_READ) + 
																				psSrvRead->usNumberOfData * sizeof(DEVIO_SRV_OBJECT) + 
																				usTotalLengthArray);			

															if(psSrvRead)
															{
																// ok on stocke les octest du tableau derrière les données
																// existantes
																pbyData = (PBYTE)psSrvRead + sizeof(DEVIO_SRV_READ) + 
																		  ( (psSrvRead->usNumberOfData - 1 ) * sizeof(DEVIO_SRV_OBJECT) ) +
																		  usTotalLengthArray - psSrvRead->sObject[usCmp].sValue.sBuffer.usLengthMax ;
																
																// pointeur sur le données du message
																psSrvRead->sObject[usCmp].sValue.sBuffer.pvData = (PVOID)pbyData ;

																for(usLengthArray = 0 ; usLengthArray < psSrvRead->sObject[usCmp].sValue.sBuffer.usLength; usLengthArray++)
																{
																	pbySeparateur = strchr(pbyPDU,'|');

																	if(pbySeparateur)
																	{
																		pbyData[usLengthArray] = atoi(pbyPDU);
																		pbyPDU = pbySeparateur + 1;
																	}
																	else
																	{
																		bError = TRUE ;
																		break;
																	}
																}

															}
														}										
														else
														{
															bError = TRUE ;
														}
													}										
												}										
												else
												{
													bError = TRUE ;
												}
											break;

										case DEVIO_DATA_FLOAT:
											// données codées en flottants
											pbySeparateur = strchr(pbyPDU,'|');
											
											if(pbySeparateur)
											{
												pbyPDU = pbySeparateur + 1;
												// l'union fait la force... ou la sauce... au choix
												psSrvRead->sObject[usCmp].sValue.f = (FLOAT)atof(pbyPDU);
											}									
											else
											{
												bError = TRUE ;
											}
											break;
										case DEVIO_DATA_DOUBLE:
											// données codées en flottants
											pbySeparateur = strchr(pbyPDU,'|');
											
											if(pbySeparateur)
											{
												pbyPDU = pbySeparateur + 1;
												// l'union fait la force... ou la sauce... au choix
												psSrvRead->sObject[usCmp].sValue.d = atof(pbyPDU);
											}									
											else
											{
												bError = TRUE ;
											}
											break;
										
										default:
											// donnée de type autre que tableau;
											pbySeparateur = strchr(pbyPDU,'|');
											
											if(pbySeparateur)
											{
												pbyPDU = pbySeparateur + 1;
												// l'union fait la force... ou la sauce... au choix
												psSrvRead->sObject[usCmp].sValue.i = atoi(pbyPDU);
											}									
											else
											{
												bError = TRUE ;
											}
											break;
										}
									}
								}
								else
								{
									bError = TRUE ;
								}
							}

						// se caler sur le dernier séparateur
						pbySeparateur = strchr(pbyPDU,'|');
						
						// en dédiure la taille du PDU analysé : attention,
						// un potal, des poteaux , un intervale, des intervaux... 
						// donc +1..
						usLenPDUAnalyse = (pbySeparateur - pbyStartPdu) + 1 ;
						}
					}
					else
					{
						bError = TRUE ;
					}
				}
				else
				{
					bError = TRUE ;
				}
			}
			else
			{
				bError = TRUE ;
			}
		}
		else
		{
			bError = TRUE ;
		}

		if(!bError)
		{
			usLength = sizeof(DEVIO_SRV_READ) + 
				((psSrvRead->usNumberOfData - 1 ) * sizeof(DEVIO_SRV_OBJECT) ) +
				  usTotalLengthArray  ;

			// on transmet cette mise à jour au serveur : READ car les HANDLE Sont connus..
			DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ,psSrvRead);
			
			// ED FD le 29/03/2001
			psSrvRead->sHeader.sPassport.sId.hObjectHandle = DEVIO_NO_HANDLE;

			DevIOReqSend(sSimulator.aucServerName,
										DEVIO_RID_READ,
										psSrvRead,
										usLength,
										DEVIO_PRIORITY_MIDLE_HIGHT);
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED," PDU Error  !!" ) ;

		}

		// On transmet la demande de mise à jour...
		MemFree(psSrvRead);
	}

return(usLenPDUAnalyse);
}
