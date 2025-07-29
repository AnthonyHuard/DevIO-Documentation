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
/** FILE NAME: DEVIOIENullRead.c					V1.O				 **/	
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
/**		IE DevIO : DevIOIENull.exe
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

#include "DevIOIENull.h"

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
		psValue->f += (FLOAT) 0.1;
		break;
	case DEVIO_DATA_DOUBLE :	
		psValue->d += 0.001;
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
				if (usDevIOObjectType == DEVIO_DATA_STRING)
				{
					*((PUSHORT)DevIOAddressOfValueInBuffer(psValue,usCmp)) = (*((PUSHORT)DevIOAddressOfValueInBuffer(psValue,usCmp))) ? (USHORT)'A' : (USHORT)'B';
				}
				else
				{
					*((PUSHORT)DevIOAddressOfValueInBuffer(psValue,usCmp)) = 
									(*((PUSHORT)DevIOAddressOfValueInBuffer(psValue,usCmp)))+1;
				}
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

USHORT DevIONullReadData(USHORT usRid, USHORT usLength,USHORT usPriority,
							  PDEVIO_SRV_READ pReadData)
{
USHORT usErreur = DEVIO_OK ;
PBYTE  pbyLPDUSend;	// trame à émettre, protocole de simulation...
USHORT usLenLPDUSend, usLenMaxLPDUSend;	
USHORT usCmp;
struct _timeb sTimePtr ;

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

		//@@@@@@@@@@@@@@@@@@@@@@@@@@@@
		/*
		if (pReadData->sObject[usCmp].usType == DEVIO_DATA_DAY_TIME)
		{
			pReadData->sObject[usCmp].sValue.sTime = pReadData->sObject[usCmp].sTime;
		}
		*/
		//@@@@@@@@@@@@@@@@@@@@@@@@@@@@

	}

	if (sNull.ulSpeedFactorB != 0)
		Sleep(100 + pReadData->usNumberOfData * sNull.ulSpeedFactorA / sNull.ulSpeedFactorB);

	// on transmet la simulation de la question
	if(strlen(pReadData->sHeader.aucChannelInterface))
	{
		usLenMaxLPDUSend = DEVIO_LEN_PDU_SIMUL;

		pbyLPDUSend = MemAlloc(usLenMaxLPDUSend);

		if(pbyLPDUSend)
		{
			// les trames sont du type 
			usLenLPDUSend = 0 ; // longueur minimale actuelle

			// service demandé 
			usLenLPDUSend += sprintf(&pbyLPDUSend[usLenLPDUSend],"<READ ");
			// équipement et bloc
			usLenLPDUSend += sprintf(&pbyLPDUSend[usLenLPDUSend],"@EQ%s@BL%s NB%u ",
															pReadData->aucEquipmentAddress,
															pReadData->aucBlocAddress,
															pReadData->usNumberOfData);

			for( usCmp = 0 ; usCmp < pReadData->usNumberOfData ; usCmp++)
			{
				if(pbyLPDUSend)
				{
					usLenLPDUSend += sprintf(&pbyLPDUSend[usLenLPDUSend],"@%s",
												pReadData->sObject[usCmp].aucAddress);

					if(usLenLPDUSend > usLenMaxLPDUSend / 2 )
					{
						// 50 % de pris, on réalloue
						usLenMaxLPDUSend += DEVIO_LEN_PDU_SIMUL;
						pbyLPDUSend = MemRealloc(pbyLPDUSend,usLenMaxLPDUSend);
					}
				}
				else
				{
					usErreur = DEVIO_TOO_SMALL;
					break;
				}
			}



			if(!usErreur)
			{
				// fin de trame de simulation
				usLenLPDUSend += sprintf(&pbyLPDUSend[usLenLPDUSend],">");

				//Emission complete vers la couche canal (RS232 ou TAPI ou TCP/IP ?)
				usErreur = DevIOLnkSend(pReadData->sHeader.aucChannelInterface,	// IC
								pReadData->sHeader.aucChannelAddress,		// canal
								"",
								DEVIO_RID_SEND_WITH_NO_ACK,		// on n'a pas besoin
																// de requête d'acquittement 
								usLenLPDUSend,					// longueur des data
								pbyLPDUSend,					// Data a transmettre
								0L);
			}

			MemFree(pbyLPDUSend);
		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}

return(usErreur);
}

