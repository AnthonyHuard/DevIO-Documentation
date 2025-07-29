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
/** FILE NAME: DEVIOIENullWrite.c					V1.O				 **/	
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



USHORT DevIONullValue2Text(PBYTE pbyPdu,USHORT usLenLPDUSend, USHORT usLenMaxLPDUSend,
								USHORT usObjectType, _DEVIO_VALUE sValue)
{
USHORT usLenValueLPDUSend;
USHORT usCmp;


	usLenValueLPDUSend = 0 ;

	switch(usObjectType)
	{
	case DEVIO_DATA_BOOL:
		usLenValueLPDUSend = sprintf(pbyPdu,"%u|%u|",usObjectType,(USHORT)sValue.b);
		break;
	case DEVIO_DATA_BYTE:
		usLenValueLPDUSend = sprintf(pbyPdu,"%u|%u|",usObjectType,(USHORT)sValue.by);
		break;
	case DEVIO_DATA_UCHAR:
		usLenValueLPDUSend = sprintf(pbyPdu,"%u|%u|",usObjectType,(USHORT)sValue.c);
		break;
	case DEVIO_DATA_CHAR:
		usLenValueLPDUSend = sprintf(pbyPdu,"%u|%u|",usObjectType,(USHORT)sValue.c);
		break;
	case DEVIO_DATA_USHORT:
		usLenValueLPDUSend = sprintf(pbyPdu,"%u|%u|",usObjectType,(USHORT)sValue.us);
		break;
	case DEVIO_DATA_SHORT:
		usLenValueLPDUSend = sprintf(pbyPdu,"%u|%u|",usObjectType,(USHORT)sValue.s);
		break;
	case DEVIO_DATA_UINT:
		usLenValueLPDUSend = sprintf(pbyPdu,"%u|%lu|",usObjectType,sValue.ui);
		break;
	case DEVIO_DATA_INT:
		usLenValueLPDUSend = sprintf(pbyPdu,"%u|%lu|",usObjectType,sValue.i);
		break;
	case DEVIO_DATA_ULONG:
		usLenValueLPDUSend = sprintf(pbyPdu,"%u|%lu|",usObjectType,sValue.ul);
		break;
	case DEVIO_DATA_LONG:
		usLenValueLPDUSend = sprintf(pbyPdu,"%u|%lu|",usObjectType,sValue.l);
		break;
	case DEVIO_DATA_FLOAT:
		usLenValueLPDUSend = sprintf(pbyPdu,"%u|%f|",usObjectType,sValue.f);
		break;
	case DEVIO_DATA_DOUBLE:
		usLenValueLPDUSend = sprintf(pbyPdu,"%u|%f|",usObjectType,(FLOAT)sValue.d);
		break;
	case DEVIO_DATA_ARRAY:
	case DEVIO_DATA_STRING:
	case DEVIO_DATA_STRUCTURE:
		// en entete le nombre les infos sur le buffer
		usLenValueLPDUSend = sprintf(pbyPdu,"%u|%u|%u|%u|",usObjectType,
														   sValue.sBuffer.usObjectType,
														   sValue.sBuffer.usLengthMax,
														   sValue.sBuffer.usLength);
		// derrière, les octets du buffers
		for(usCmp = 0 ; usCmp < sValue.sBuffer.usLength ; usCmp++)
		{
			// encore de la place...creer l'affichage de l avaleur de cet octet
			usLenValueLPDUSend += sprintf(&pbyPdu[usLenValueLPDUSend],"%u|",
												((PBYTE)(sValue.sBuffer.pvData))[usCmp]);
		}
		break;	
	}

	
return(usLenValueLPDUSend);
}


USHORT DevIONullSendWrite(USHORT usRid, USHORT usLength,USHORT usPriority,
							  PDEVIO_SRV_WRITE pWriteData)
{
USHORT usErreur = DEVIO_OK ;
PBYTE  pbyLPDUSend;	// trame à émettre, protocole de simulation...
USHORT usLenLPDUSend, usLenMaxLPDUSend;	
USHORT usCmp;

	usLenMaxLPDUSend = DEVIO_LEN_PDU_SIMUL;

	pbyLPDUSend = MemAlloc(usLenMaxLPDUSend);

	if(pbyLPDUSend)
	{
		// les trames sont du type 
		usLenLPDUSend = 0 ; // longueur minimale actuelle

		// service demandé 
		usLenLPDUSend += sprintf(&pbyLPDUSend[usLenLPDUSend],"<WRITE ");
		// équipement et bloc
		usLenLPDUSend += sprintf(&pbyLPDUSend[usLenLPDUSend],"@EQ%s@BL%s NB%u ",
														pWriteData->aucEquipmentAddress,
														pWriteData->aucBlocAddress,
														pWriteData->usNumberOfData);


		for( usCmp = 0 ; usCmp < pWriteData->usNumberOfData ; usCmp++)
		{
			if(pbyLPDUSend)
			{
				usLenLPDUSend += sprintf(&pbyLPDUSend[usLenLPDUSend],"@%s=",
											pWriteData->sObject[usCmp].aucAddress);

				usLenLPDUSend += DevIONullValue2Text(&pbyLPDUSend[usLenLPDUSend],usLenLPDUSend,
											usLenMaxLPDUSend,
											pWriteData->sObject[usCmp].usType,
											pWriteData->sObject[usCmp].sValue);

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
			if(strlen(pWriteData->sHeader.aucChannelInterface))
			{
				usErreur = DevIOLnkSend(pWriteData->sHeader.aucChannelInterface,	// IC
							pWriteData->sHeader.aucChannelAddress,		// canal
							"",
							DEVIO_RID_SEND_WITH_NO_ACK,		// on n'a pas besoin
															// de requête d'acquittement 
							usLenLPDUSend,					// longueur des data
							pbyLPDUSend,					// Data a transmettre
							0L);
			}


			if(sNull.hLogWrite)
			{
				fprintf(sNull.hLogWrite,"\n%s",pbyLPDUSend);
				fflush(sNull.hLogWrite);
			}

		}

		MemFree(pbyLPDUSend);
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}

USHORT DevIONullWriteData(USHORT usRid, USHORT usLength,USHORT usPriority,
							  PDEVIO_SRV_WRITE pWriteData)
{
USHORT usErreur = DEVIO_OK;
USHORT usCmp;
struct _timeb sTimePtr ;

	if(sNull.bAutoEvolution)
	{
		// simulation en auto incrémentation des ANA et FLIP / FLOP des BOOL
		for(usCmp = 0 ; usCmp < pWriteData->usNumberOfData ; usCmp++)
		{
			pWriteData->sObject[usCmp].usState = DEVIO_OK; // etat OK
		
			// Datation courante
			_ftime( &sTimePtr );
			pWriteData->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
			pWriteData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
		}
	}
	else
	{
		// on est en dialogue de simulateur à simulateur via RS232, MODEM ou TCPIP
		// on transmet l'affectation des valeur à l'autre...
		usErreur = DevIONullSendWrite(usRid,usLength,usPriority,pWriteData);	

		DevIONullSetStateAllData(usRid,(PDEVIO_SRV_HEADER)pWriteData,usErreur);
	}

return(usErreur);
}
