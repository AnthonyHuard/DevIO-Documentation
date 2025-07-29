//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2007					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
/******************************************************************************/
/**																		     **/
/** FILE NAME: DEVIOIENullFile.c					V1.O					 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Interface d'échange de simulation, venant en remplacement de n'importe
/**   quelle interface d'échange donnée. Utilisabledans tout type de 
/**   configuration réelle établie. Nécessite de lancer l'application réelle
/**   avec sa base DEVIO réelle, et  sur la même machine ou une autre machine
/**   DeviO avec la même base lancée avec l'OPTION SIMUL...
/**																			 **/
/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIENull.exe
/**		-------------------------------
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe ou DevIOICTcpIP.exe	 
/**																			 **/
/**		WINDOWS :		DEVIOIENULL.EXE										 **																		     
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -							2007		 **/
/**--------------------------------------------------------------------------**/																	
/**	Historicals Informations :												 **/
/**	04/09/2007	Création en vue de test de l'auto découverte				 **/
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
#include "devio_srv.h"

#include "DevioDBManagement.h"


#define DISCOVERY_MAX_SIZE_LINE 255

CHAR achPathDicoverySimulation[MAX_PATH + 1];


USHORT DiscoveryExtractParameter(PSZ pszAllParameters,PSZ pszParameterLookfor,PSZ pszValue)
{
USHORT usErreur=DEVIO_BAD_PARAMETERS;
CHAR  pszAllParametersSave[DISCOVERY_MAX_SIZE_LINE+1];
PSZ pszParameter,pszNext;

	strcpy(pszAllParametersSave,pszAllParameters);

	// rechercher la clé associé au paramètre, de type -XXXX
	if(pszParameter = strstr(pszAllParametersSave , pszParameterLookfor) )
	{
		// se placer derrière la chaine (XXXX=)
		pszParameter= pszParameter + strlen(pszParameterLookfor)  ;

		if(pszNext = strstr(pszParameter,";"))
		{
			// il y a encore des choses à venir
			*pszNext =0 ;
		}

		strcpy(pszValue,pszParameter);
		usErreur=DEVIO_OK;
	}

return(usErreur);
}

// HISTO:Name=xxx;Address=xxx;Parameters:xxxx;Description=xxx;IOType=xxx;Error=xxx;Others=Id1,xxxx/Id2,yyyy/  
USHORT DevIODiscoveryHisto (_DEVIO_OBJECT_HANDLE hHandleIn, PSZ pszHisto, _PDEVIO_OBJECT_HANDLE phHandleOut)
{
USHORT usErreur=DEVIO_OK;
_DEVIO_HISTORICAL_DATA sHisto;
CHAR achValue[DISCOVERY_MAX_SIZE_LINE+1];
USHORT usNumberOfOthersParameters=0;
//DEVIO_DISCOVERY_OTHERS_PARAMETERS	asOthersParameters[DISCOVERY_MAX_PARAMETERS];
_DEVIO_PSTRUCT sDb;
_DEVIO_ID sDevIOId;
_DEVIO_PASSPORT sPassport;

	sDb.psHistorical = &sHisto;

	memset(&sHisto,0,sizeof(sHisto));

	usErreur = DiscoveryExtractParameter(pszHisto,"Name=",achValue);

	if(!usErreur)
	{
		// Attributs obligatoires
		strcpy(sHisto.sHeader.aucName,achValue);

		usErreur = DiscoveryExtractParameter(pszHisto,"Address=",achValue);

		if(!usErreur)
		{
			strcpy(sHisto.sHeaderIO.aucAddress,achValue);

			usErreur = DiscoveryExtractParameter(pszHisto,"IOType=",achValue);

			if(!usErreur)
			{
				sHisto.sHeaderIO.usIOType = atoi(achValue);
			}
		}

		usErreur = DiscoveryExtractParameter(pszHisto,"Parameters=",achValue);

		if(!usErreur)
		{
			strcpy(sHisto.sHeaderIO.aucParameters,achValue);

		}
		else
		{
			usErreur = DEVIO_OK;
		}

		usErreur = DiscoveryExtractParameter(pszHisto,"Error=",achValue);

		if(!usErreur)
		{
			usErreur = (USHORT)atoi(achValue);
		}
		else
		{
			usErreur = DEVIO_OK;
		}

		//usErreur = DiscoveryExtractListParameters(pszHisto,&usNumberOfOthersParameters,asOthersParameters);

		// complete la structure
		usErreur = DevIOGetPassport (DEVIO_NO_NAME, hHandleIn, &sPassport);

		if (usErreur != DEVIO_NOT_FOUND)
		{
			sHisto.sHeaderIO.ulEquipmentNumber = sPassport.sId.ulObjectNumber;
			sHisto.sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;

			// entree !
			sHisto.sHeaderIO.usIOType = DEVIO_INPUT;

			// OPC
			sHisto.sHeader.ulClients = sHisto.sHeader.ulClients | DEVIO_OPC;

			usErreur = DevIoDBCreate (sHisto.sHeader.aucName, DEVIO_DATA_HISTORICAL, &sHisto, &sDevIOId);

			if (!usErreur)
				*phHandleOut = sDevIOId.hObjectHandle;
		}

	}

return(usErreur);
}


// LINK HISTO:Data=xxx;AddrBloc=xxx;AddrData=xxxx;  
USHORT DevIODiscoveryLinkHisto (_DEVIO_OBJECT_HANDLE hHandleIn, PSZ pszLinkHisto)
{
USHORT usErreur=DEVIO_OK;
_DEVIO_OBJECTHISTO_LINK sHistoLink;
CHAR achValue[DISCOVERY_MAX_SIZE_LINE+1];
_DEVIO_ID sDevIOId;
_DEVIO_PASSPORT sPassport;
UCHAR	aucName[DEVIO_LEN_OBJECT_NAME + 1];

	memset (&sHistoLink,0,sizeof(_DEVIO_OBJECTHISTO_LINK));

	usErreur = DevIOGetPassport (DEVIO_NO_NAME, hHandleIn, &sPassport);

	if (usErreur != DEVIO_NOT_FOUND)
	{
		sHistoLink.ulHistoNumber = sPassport.sId.ulObjectNumber;
		strcpy (aucName, sPassport.sId.aucName);

		// Attributs obligatoires
		usErreur = DiscoveryExtractParameter(pszLinkHisto,"Data=",achValue);

		if(!usErreur)
		{
			usErreur = DevIOGetPassport (achValue, DEVIO_NO_HANDLE, &sPassport);

			if(!usErreur)
			{
				sHistoLink.usDataType = sPassport.sId.usObjectType;
				sHistoLink.usDataNumber = sPassport.sId.ulObjectNumber;

				usErreur = DiscoveryExtractParameter(pszLinkHisto,"AddrBloc=",achValue);

				if(!usErreur)
				{
					strcpy (sHistoLink.aucBlocAddress,achValue);
				}
				else
				{
					sHistoLink.aucBlocAddress[0] = '\0';
				}

				usErreur = DiscoveryExtractParameter(pszLinkHisto,"AddrData=",achValue);

				if(!usErreur)
				{
					strcpy (sHistoLink.aucDataAddress,achValue);
				}
				else
				{
					sHistoLink.aucDataAddress[0] = '\0';
				}

				usErreur = DiscoveryExtractParameter(pszLinkHisto,"Error=",achValue);

				if(!usErreur)
				{
					usErreur = (USHORT)atoi(achValue);
				}
				else
				{
					usErreur = DEVIO_OK;
				}

				usErreur = DevIoDBCreate (aucName, DEVIO_DATA_HISTORICALS_RECORDS, &sHistoLink, &sDevIOId);
			}
		}
	}

return(usErreur);
}


// FILE:Name=xxx;Address=xxx;Parameters:xxxx;Description=xxx;IOType=xxx;PCPath=xxx;Error=xxx;Others=Id1,xxxx/Id2,yyyy/  
USHORT DevIODiscoveryFile (_DEVIO_OBJECT_HANDLE hHandleIn, PSZ pszFile, _PDEVIO_OBJECT_HANDLE phHandleOut)
{
USHORT usErreur=DEVIO_OK;
_DEVIO_FILE_DATA sFile;
CHAR achValue[DISCOVERY_MAX_SIZE_LINE+1];
USHORT usNumberOfOthersParameters=0;
//DEVIO_DISCOVERY_OTHERS_PARAMETERS	asOthersParameters[DISCOVERY_MAX_PARAMETERS];
_DEVIO_PSTRUCT sDb;
_DEVIO_ID sDevIOId;
_DEVIO_PASSPORT sPassport;

	sDb.psFile = &sFile;

	memset(&sFile,0,sizeof(sFile));

	usErreur = DiscoveryExtractParameter(pszFile,"Name=",achValue);

	if(!usErreur)
	{
		// Attributs obligatoires
		strcpy(sFile.sHeader.aucName,achValue);

		usErreur = DiscoveryExtractParameter(pszFile,"Address=",achValue);

		if(!usErreur)
		{
			strcpy(sFile.sHeaderIO.aucAddress,achValue);

			usErreur = DiscoveryExtractParameter(pszFile,"IOType=",achValue);

			if(!usErreur)
			{
				sFile.sHeaderIO.usIOType = atoi(achValue);
			}
		}

		usErreur = DiscoveryExtractParameter(pszFile,"Parameters=",achValue);

		if(!usErreur)
		{
			strcpy(sFile.sHeaderIO.aucParameters,achValue);

		}
		else
		{
			usErreur = DEVIO_OK;
		}

		usErreur = DiscoveryExtractParameter(pszFile,"PCPath=",achValue);

		if(!usErreur)
		{
			strcpy(sFile.sFileAttributs.aucDirFileSource,achValue);

		}
		else
		{
			usErreur = DEVIO_OK;
		}

		usErreur = DiscoveryExtractParameter(pszFile,"Error=",achValue);

		if(!usErreur)
		{
			usErreur = (USHORT)atoi(achValue);
		}
		else
		{
			usErreur = DEVIO_OK;
		}

		//usErreur = DiscoveryExtractListParameters(pszFile,&usNumberOfOthersParameters,asOthersParameters);
		
		// complete la structure
		usErreur = DevIOGetPassport (DEVIO_NO_NAME, hHandleIn, &sPassport);

		if (usErreur != DEVIO_NOT_FOUND)
		{
			sFile.sHeaderIO.ulEquipmentNumber = sPassport.sId.ulObjectNumber;
			sFile.sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;

			// OPC
			sFile.sHeader.ulClients = sFile.sHeader.ulClients | DEVIO_OPC;

			usErreur = DevIoDBCreate (sFile.sHeader.aucName, DEVIO_DATA_FILE, &sFile, &sDevIOId);

			if (!usErreur)
				*phHandleOut = sDevIOId.hObjectHandle;
		}
	}

return(usErreur);
}


// BLOC:Name=xxx;Address=xxx;Parameters:xxxx;Description=xxx;IOType=xxx;Error=xxx;Others=Id1,xxxx/Id2,yyyy/  
USHORT DevIODiscoveryBloc (_DEVIO_OBJECT_HANDLE hHandleIn, PSZ pszBloc, _PDEVIO_OBJECT_HANDLE phHandleOut, _PDEVIO_BLOC psBloc)
{
USHORT usErreur=DEVIO_OK;
_DEVIO_BLOC sBloc;
CHAR achValue[DISCOVERY_MAX_SIZE_LINE+1];
USHORT usNumberOfOthersParameters=0;
//DEVIO_DISCOVERY_OTHERS_PARAMETERS	asOthersParameters[DISCOVERY_MAX_PARAMETERS];
_DEVIO_PSTRUCT sDb;
_DEVIO_ID sDevIOId;
_DEVIO_PASSPORT sPassport;

	sDb.psBloc = &sBloc;

	memset(&sBloc,0,sizeof(sBloc));

	usErreur = DiscoveryExtractParameter(pszBloc,"Name=",achValue);

	if(!usErreur)
	{
		// Attributs obligatoires
		strcpy(sBloc.sHeader.aucName,achValue);

		usErreur = DiscoveryExtractParameter(pszBloc,"Address=",achValue);

		if(!usErreur)
		{
			strcpy(sBloc.sHeaderIO.aucAddress,achValue);

			usErreur = DiscoveryExtractParameter(pszBloc,"IOType=",achValue);

			if(!usErreur)
			{
				sBloc.sHeaderIO.usIOType = atoi(achValue);
			}
		}

		usErreur = DiscoveryExtractParameter(pszBloc,"Parameters=",achValue);

		if(!usErreur)
		{
			strcpy(sBloc.sHeaderIO.aucParameters,achValue);

		}
		else
		{
			usErreur = DEVIO_OK;
		}

		usErreur = DiscoveryExtractParameter(pszBloc,"Error=",achValue);

		if(!usErreur)
		{
			usErreur = (USHORT)atoi(achValue);
		}
		else
		{
			usErreur = DEVIO_OK;
		}

		//usErreur = DiscoveryExtractListParameters(pszBloc,&usNumberOfOthersParameters,asOthersParameters);
		
		// complete la structure
		usErreur = DevIOGetPassport (DEVIO_NO_NAME, hHandleIn, &sPassport);

		if (usErreur != DEVIO_NOT_FOUND)
		{
			sBloc.sHeaderIO.ulEquipmentNumber = sPassport.sId.ulObjectNumber;
			sBloc.sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;

			usErreur = DevIoDBCreate (sBloc.sHeader.aucName, DEVIO_BLOC, &sBloc, &sDevIOId);

			if (!usErreur)
				*phHandleOut = sDevIOId.hObjectHandle;
				memcpy (psBloc, &sBloc, sizeof(_DEVIO_BLOC) + ((sBloc.usNumberOfObjects - 1) * sizeof(_DEVIO_ELT_BLOC)));
		}
	}

return(usErreur);
}

// IO:Name=xxx;Address=xxx;Parameters:xxxx;Description=xxx;IOType=xxx;Format=xxxx;Error=xxx;Others=Id1,xxxx/Id2,yyyy/  
USHORT DevIODiscoveryIO (_DEVIO_OBJECT_HANDLE hHandleIn, PSZ pszIO, _PDEVIO_OBJECT_HANDLE phHandleOut)
{
USHORT usErreur=DEVIO_OK;
_DEVIO_DATA sData;
CHAR achValue[DISCOVERY_MAX_SIZE_LINE+1];
USHORT usNumberOfOthersParameters=0;
//DEVIO_DISCOVERY_OTHERS_PARAMETERS	asOthersParameters[DISCOVERY_MAX_PARAMETERS];
USHORT usType;
_DEVIO_PSTRUCT sDb;
_DEVIO_ID sDevIOId;
_DEVIO_PASSPORT sPassport;

	sDb.psData = &sData;

	memset(&sData,0,sizeof(sData));

	usErreur = DiscoveryExtractParameter(pszIO,"Name=",achValue);

	if(!usErreur)
	{
		// Attributs obligatoires
		strcpy(sData.sHeader.aucName,achValue);

		usErreur = DiscoveryExtractParameter(pszIO,"Address=",achValue);

		if(!usErreur)
		{
			strcpy(sData.sHeaderIO.aucAddress,achValue);

			usErreur = DiscoveryExtractParameter(pszIO,"IOType=",achValue);

			if(!usErreur)
			{
				sData.sHeaderIO.usIOType = atoi(achValue);

				usErreur = DiscoveryExtractParameter(pszIO,"Format=",achValue);

				if(!usErreur)
				{
					usType = (USHORT)atoi(achValue);
				}
			}
		}

		usErreur = DiscoveryExtractParameter(pszIO,"Parameters=",achValue);

		if(!usErreur)
		{
			strcpy(sData.sHeaderIO.aucParameters,achValue);

		}
		else
		{
			usErreur = DEVIO_OK;
		}

		usErreur = DiscoveryExtractParameter(pszIO,"Error=",achValue);

		if(!usErreur)
		{
			usErreur = (USHORT)atoi(achValue);
		}
		else
		{
			usErreur = DEVIO_OK;
		}

		//usErreur = DiscoveryExtractListParameters(pszIO,&usNumberOfOthersParameters,asOthersParameters);
		
		// complete la structure
		usErreur = DevIOGetPassport (DEVIO_NO_NAME, hHandleIn, &sPassport);

		if (usErreur != DEVIO_NOT_FOUND)
		{
			if (sPassport.sId.usObjectType == DEVIO_EQUIPMENT)
			{
				sData.sHeaderIO.ulEquipmentNumber = sPassport.sId.ulObjectNumber;
				sData.sHeaderIO.ulBlocNumber = DEVIO_UNSIGNIFIANT;
			}
			else
			{
				sData.sHeaderIO.ulEquipmentNumber = sPassport.ulNumEquipment;
				sData.sHeaderIO.ulBlocNumber = sPassport.sId.ulObjectNumber;
			}

			// OPC
			sData.sHeader.ulClients = sData.sHeader.ulClients | DEVIO_OPC;

			usErreur = DevIoDBCreate (sData.sHeader.aucName, usType, &sData, &sDevIOId);

			if (!usErreur)
				*phHandleOut = sDevIOId.hObjectHandle;
		}
	}

return(usErreur);
}

// EQUIPMENT:Name=xxx;Address=xxx;Parameters:xxxx;Description=xxx;TimeOut=xxx;Error=xxx;Others=Id1,xxxx/Id2,yyyy/  
USHORT DevIODiscoveryEquipment (PSZ pszEquipment, _PDEVIO_OBJECT_HANDLE phHandleOut)
{
USHORT usErreur=DEVIO_OK;
_DEVIO_EQUIPMENT sEquipment;
CHAR achValue[DISCOVERY_MAX_SIZE_LINE+1];
USHORT usNumberOfOthersParameters=0;
//DEVIO_DISCOVERY_OTHERS_PARAMETERS	asOthersParameters[DISCOVERY_MAX_PARAMETERS];
_DEVIO_PSTRUCT sDb;
_DEVIO_ID sDevIOId;
_DEVIO_PASSPORT sPassport ;
_DEVIO_OBJECT_HANDLE hDevIOHandle;

	sDb.psEquipment = &sEquipment;

	memset(&sEquipment,0,sizeof(sEquipment));

	usErreur = DiscoveryExtractParameter(pszEquipment,"Name=",achValue);

	if(!usErreur)
	{
		// Attributs obligatoires
		strcpy(sEquipment.sHeader.aucName,achValue);

		usErreur = DiscoveryExtractParameter(pszEquipment,"Address=",achValue);

		if(!usErreur)
		{
			strcpy(sEquipment.aucAddress,achValue);
		}

		usErreur = DiscoveryExtractParameter(pszEquipment,"Error=",achValue);

		if(!usErreur)
		{
			usErreur = (USHORT)atoi(achValue);
		}
		else
		{
			usErreur = DEVIO_OK;
		}

		//usErreur = DiscoveryExtractListParameters(pszEquipment,&usNumberOfOthersParameters,asOthersParameters);
		
		// supprrime un eventuel equipement de meme nom
		usErreur = DevIoDBSuppress (sEquipment.sHeader.aucName, DEVIO_NO_HANDLE, &sDevIOId, TRUE);

		// complete la structure
		hDevIOHandle = DEVIO_NO_HANDLE;

		usErreur = DevIOGetPassport ("INTERFEQ_NULL", hDevIOHandle, &sPassport);

		if (usErreur != DEVIO_NOT_FOUND)
		{
			sEquipment.ulEquipmentInterfaceNumber = sPassport.sId.ulObjectNumber;

			usErreur = DevIoDBCreate (sEquipment.sHeader.aucName, DEVIO_EQUIPMENT, &sEquipment, &sDevIOId);

			if (!usErreur)
				*phHandleOut = sDevIOId.hObjectHandle;
		}
	}

return(usErreur);
}

VOID TestCreateDiscovery (PSZ achPathDicoverySimulation)
{
USHORT usErreur=DEVIO_OK;
FILE *hFileDiscovery;
CHAR achBuffer[DISCOVERY_MAX_SIZE_LINE+1];
CHAR achEquipment[DISCOVERY_MAX_SIZE_LINE+1];
CHAR achBloc[DISCOVERY_MAX_SIZE_LINE+1];
CHAR achIO[DISCOVERY_MAX_SIZE_LINE+1];
CHAR achFile[DISCOVERY_MAX_SIZE_LINE+1];
CHAR achHisto[DISCOVERY_MAX_SIZE_LINE+1];
CHAR achLink[DISCOVERY_MAX_SIZE_LINE+1];
_DEVIO_OBJECT_HANDLE	hHandleDiscoveryEquipment, hHandleDiscoveryIO,hHandleDiscoveryHisto,hHandleDiscoveryFile;
_DEVIO_OBJECT_HANDLE hHandleDiscoveryBloc = DEVIO_NO_HANDLE;
PSZ pszLine,pszCmde;
USHORT	usNbElt = 0;
_PDEVIO_BLOC	psBloc = NULL;
_DEVIO_PASSPORT sPassport ;
_DEVIO_ID sDevIOId;

	strcpy(achEquipment,"");
	strcpy(achBloc,"");
	strcpy(achIO,"");
	strcpy(achFile,"");
	strcpy(achHisto,"");
	strcpy(achLink,"");

	//strcpy (achPathDicoverySimulation, "D:\\TEMP\\-PSTN 0169187300.txt");
		
	hFileDiscovery = fopen(achPathDicoverySimulation,"r+t");

	if(hFileDiscovery)
	{
		do{

			pszLine = fgets(achBuffer,DISCOVERY_MAX_SIZE_LINE,hFileDiscovery);

			if(pszLine)
			{
				if(pszCmde = strstr(achBuffer,"EQUIPMENT:") )
				{
					// nouvel équipement
					strcpy(achEquipment,pszCmde);

					usErreur = DevIODiscoveryEquipment (achEquipment, &hHandleDiscoveryEquipment);
				}

				if(pszCmde = strstr(achBuffer,"BLOC:") )
				{
					// nouveau BLOC
					strcpy(achBloc,pszCmde);

					// si 1 bloc a deja ete cree: reinit
					if (usNbElt != 0)
					{
						free (psBloc);
					}

					// mis a 0 pour traiter les donnees
					usNbElt = 0;
					psBloc = malloc (sizeof(_DEVIO_BLOC));

					if (psBloc)
					{
						psBloc->usNumberOfObjects = 1;
						psBloc->asIdElt[usNbElt].ulObjectNumber = DEVIO_UNSIGNIFIANT;
						psBloc->asIdElt[usNbElt].usObjectType = DEVIO_UNSIGNIFIANT_S;

						usErreur = DevIODiscoveryBloc (hHandleDiscoveryEquipment, achBloc, &hHandleDiscoveryBloc, psBloc);
					}
				}

				if(pszCmde = strstr(achBuffer,"IO:") )
				{
					// nouvelle IO
					strcpy(achIO,pszCmde);

					if (hHandleDiscoveryBloc != DEVIO_NO_HANDLE)
					{
						//usErreur = DevIODiscoveryIO (hHandleDiscoveryEquipment, achIO, &hHandleDiscoveryIO);
						usErreur = DevIODiscoveryIO (hHandleDiscoveryBloc, achIO, &hHandleDiscoveryIO);

						// suppression du bloc initial
						usErreur = DevIoDBSuppress (psBloc->sHeader.aucName, hHandleDiscoveryBloc, &sDevIOId, FALSE);

						usErreur = DevIOGetPassport (DEVIO_NO_NAME, hHandleDiscoveryIO, &sPassport);

						// recreation du bloc avec le nouvel element
						if (usNbElt == 0)
						{
							usNbElt = 1;
						}
						else
						{
							usNbElt = usNbElt + 1;
							psBloc = realloc (psBloc, sizeof(_DEVIO_BLOC) + ((usNbElt - 1) * sizeof(_DEVIO_ELT_BLOC)));
						}

						psBloc->usNumberOfObjects = usNbElt;
						psBloc->asIdElt[usNbElt - 1].ulObjectNumber = sPassport.sId.ulObjectNumber;
						psBloc->asIdElt[usNbElt- 1].usObjectType = sPassport.sId.usObjectType;

						// recree le bloc avec le nouvel element
						usErreur = DevIoDBCreate (psBloc->sHeader.aucName, DEVIO_BLOC, psBloc, &sDevIOId);
					}
					else
					{
						usErreur = DevIODiscoveryIO (hHandleDiscoveryEquipment, achIO, &hHandleDiscoveryIO);
					}
				}

				if(pszCmde = strstr(achBuffer,"FILE:") )
				{
					// nouveau Fichier 
					strcpy(achFile,pszCmde);

					usErreur = DevIODiscoveryFile (hHandleDiscoveryEquipment, achFile, &hHandleDiscoveryFile);
				}

				if(pszCmde = strstr(achBuffer,"HISTO:") )
				{
					// nouveau Histo
					strcpy(achHisto,pszCmde);

					usErreur = DevIODiscoveryHisto (hHandleDiscoveryEquipment, achHisto, &hHandleDiscoveryHisto);
				}

				if(pszCmde = strstr(achBuffer,"LINK:") )
				{
					// nouveau lien Histo
					strcpy(achLink,pszCmde);

					if (hHandleDiscoveryHisto != DEVIO_NO_HANDLE)
					{
						usErreur = DevIODiscoveryLinkHisto (hHandleDiscoveryHisto, achLink);
					}
				}
			}

		}while(pszLine && !usErreur);

		fclose(hFileDiscovery);
	}

}

USHORT TestDeleteDiscovery (PSZ pszObjectName, _DEVIO_OBJECT_HANDLE hDevIOHandle)
{
USHORT	usErreur = DEVIO_OK;
_DEVIO_PASSPORT sPassport;
_DEVIO_ID sDevIOId;

	usErreur = DevIOGetPassport (pszObjectName, hDevIOHandle, &sPassport);

	if (!usErreur)
	{
		DevIoDBSuppress (pszObjectName, sPassport.sId.hObjectHandle, &sDevIOId, FALSE);
	}

return (usErreur);
}