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

#include "DevIOIENull.h"

#include "DevIOIdParameters.h"


#define DISCOVERY_MAX_SIZE_LINE		1024
#define DISCOVERY_MAX_PARAMETERS	20

CHAR achOthersParameters[DISCOVERY_MAX_PARAMETERS][DISCOVERY_MAX_SIZE_LINE];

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

// Others=Id1,xxxx/Id2,yyyy/
USHORT DiscoveryExtractListParameters(PSZ pszEntity,PUSHORT pusNumberOfOthersParameters,
												PDEVIO_DISCOVERY_OTHERS_PARAMETERS psOthersParameters)
{
USHORT usErreur;
PSZ pszParameter,pszSlash,pszVirgule;

	*pusNumberOfOthersParameters = 0 ;
	
	// attributs facultatifs
	usErreur = DiscoveryExtractParameter(pszEntity,"Description=",achOthersParameters[*pusNumberOfOthersParameters]);

	if(!usErreur)
	{
		psOthersParameters[*pusNumberOfOthersParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
		psOthersParameters[*pusNumberOfOthersParameters].pszValue = achOthersParameters[*pusNumberOfOthersParameters];
		*pusNumberOfOthersParameters = 1  ;
	}
	else
	{
		usErreur = DEVIO_OK;
	}

	if(pszParameter = strstr(pszEntity,"Others="))
	{
		// se placer derrière la chaine (XXXX=)
		pszSlash = pszParameter= pszParameter + strlen("Others")  ;

		while((pszVirgule = strchr(pszSlash,',')) && (*pusNumberOfOthersParameters < DISCOVERY_MAX_PARAMETERS))
		{
			psOthersParameters[*pusNumberOfOthersParameters].usID = (USHORT)atoi(pszSlash+1);

			if(pszSlash = strchr(pszVirgule,'/'))
			{
				*pszSlash = 0 ;
				strcpy(achOthersParameters[*pusNumberOfOthersParameters],pszVirgule+1);
				psOthersParameters[*pusNumberOfOthersParameters].pszValue = achOthersParameters[*pusNumberOfOthersParameters];
				*pusNumberOfOthersParameters += 1  ;
				*pszSlash = '/' ;
			}
		}
	}

return(usErreur);
}

// HISTOLINK:LongName=1;Name=xxx;DataAddress=xxx;BlocAddress=xxxx;
USHORT DevIODiscoveryHistoLink(BOOL bGeneric, PCHAR achEqName, DEVIO_DISCOVERY_OBJECT_HANDLE hHandleIn,PSZ pszHistoLink,
							   PDEVIO_DISCOVERY_OBJECT_HANDLE		phHandleOut)
{
USHORT usErreur=DEVIO_OK;
_DEVIO_HISTORICAL_LINK sHistoricalLink;
CHAR achValue[DISCOVERY_MAX_SIZE_LINE+1];
_DEVIO_PSTRUCT sDb;

	memset( &sHistoricalLink, 0, sizeof(sHistoricalLink) );
	
	sDb.psHistoricalLink = &sHistoricalLink;

	usErreur = DiscoveryExtractParameter(pszHistoLink,"NameLong=",achValue);

	if(!usErreur)
	{
		sHistoricalLink.bLongName = atoi(achValue);

		usErreur = DiscoveryExtractParameter(pszHistoLink,"Name=",achValue);

		if(!usErreur)
		{
			// Attributs obligatoires
			if(!bGeneric)
				strcpy(sHistoricalLink.aucName,achValue);
			else
				sprintf(sHistoricalLink.aucName,"%s:%s",achEqName,achValue);

			usErreur = DiscoveryExtractParameter(pszHistoLink,"DataAddress=",achValue);

			if(!usErreur)
			{
				strcpy(sHistoricalLink.aucDataAddress,achValue);

				usErreur = DiscoveryExtractParameter(pszHistoLink,"BlocAddress=",achValue);

				if(!usErreur)
				{
					strcpy(sHistoricalLink.aucBlocAddress,achValue);
				}
				else
				{
					usErreur = DEVIO_OK;
				}
			}

			// déclaration des liens Historiques.
			DevIOStartDiscovery(hHandleIn,DEVIO_LINK_HISTORICAL,sDb,0,NULL,phHandleOut,DEVIO_NO_FLAG);		
		}
	}

return(usErreur);
}

// HISTO:Name=xxx;Address=xxx;Parameters:xxxx;Description=xxx;IOType=xxx;Error=xxx;Others=Id1,xxxx/Id2,yyyy/  
USHORT DevIODiscoveryHisto(DEVIO_DISCOVERY_OBJECT_HANDLE hHandleIn,PSZ pszHisto,
							   PDEVIO_DISCOVERY_OBJECT_HANDLE		phHandleOut)
{
USHORT usErreur=DEVIO_OK;
_DEVIO_HISTORICAL_DATA sHisto;
CHAR achValue[DISCOVERY_MAX_SIZE_LINE+1];
USHORT usNumberOfOthersParameters=0;
DEVIO_DISCOVERY_OTHERS_PARAMETERS	asOthersParameters[DISCOVERY_MAX_PARAMETERS];
_DEVIO_PSTRUCT sDb;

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

		usErreur = DiscoveryExtractListParameters(pszHisto,&usNumberOfOthersParameters,
												asOthersParameters);

	}

	usErreur= DevIOStartDiscovery(
		hHandleIn, // handle retourné par un appel précédent à DevIOStartDiscovery
											 // ou adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
	
		DEVIO_DATA_HISTORICAL, // Type de l'entité découverte : DEVIO_EQUIPMENT à DEVIO_DATA_FILE	
		sDb,			// structure DB Devio renseignés pour les champs découverts..
		usNumberOfOthersParameters, // Nombre de paramètres "suplémentaires", non DevIO
		asOthersParameters,	// tableaux des paramètres "suplémentaires", non DeIO
		phHandleOut,DEVIO_NO_FLAG);		

return(usErreur);
}


// FILE:Name=xxx;Address=xxx;Parameters:xxxx;Description=xxx;IOType=xxx;PCPath=xxx;Error=xxx;Others=Id1,xxxx/Id2,yyyy/  
USHORT DevIODiscoveryFile(DEVIO_DISCOVERY_OBJECT_HANDLE hHandleIn,PSZ pszFile,
							   PDEVIO_DISCOVERY_OBJECT_HANDLE		phHandleOut)
{
USHORT usErreur=DEVIO_OK;
_DEVIO_FILE_DATA sFile;
CHAR achValue[DISCOVERY_MAX_SIZE_LINE+1];
USHORT usNumberOfOthersParameters=0;
DEVIO_DISCOVERY_OTHERS_PARAMETERS	asOthersParameters[DISCOVERY_MAX_PARAMETERS];
_DEVIO_PSTRUCT sDb;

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

		usErreur = DiscoveryExtractListParameters(pszFile,&usNumberOfOthersParameters,
												asOthersParameters);

	}

	usErreur= DevIOStartDiscovery(
		hHandleIn, // handle retourné par un appel précédent à DevIOStartDiscovery
											 // ou adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
	
		DEVIO_DATA_FILE, // Type de l'entité découverte : DEVIO_EQUIPMENT à DEVIO_DATA_FILE	
		sDb,			// structure DB Devio renseignés pour les champs découverts..
		usNumberOfOthersParameters, // Nombre de paramètres "suplémentaires", non DevIO
		asOthersParameters,	// tableaux des paramètres "suplémentaires", non DeIO
		phHandleOut,DEVIO_NO_FLAG);		
							
return(usErreur);
}


// BLOC:Name=xxx;Address=xxx;Parameters:xxxx;Description=xxx;IOType=xxx;Error=xxx;Others=Id1,xxxx/Id2,yyyy/  
USHORT DevIODiscoveryBloc(DEVIO_DISCOVERY_OBJECT_HANDLE hHandleIn,PSZ pszBloc,
						PDEVIO_DISCOVERY_OBJECT_HANDLE		phHandleOut)
{
USHORT usErreur=DEVIO_OK;
_DEVIO_BLOC sBloc;
CHAR achValue[DISCOVERY_MAX_SIZE_LINE+1];
USHORT usNumberOfOthersParameters=0;
DEVIO_DISCOVERY_OTHERS_PARAMETERS	asOthersParameters[DISCOVERY_MAX_PARAMETERS];
_DEVIO_PSTRUCT sDb;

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

		usErreur = DiscoveryExtractListParameters(pszBloc,&usNumberOfOthersParameters,
												asOthersParameters);

	}

	sBloc.sHeaderIO.ulPeriodicity = 1000 ;

	usErreur= DevIOStartDiscovery(
		hHandleIn, // handle retourné par un appel précédent à DevIOStartDiscovery
											 // ou adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
	
		DEVIO_BLOC, // Type de l'entité découverte : DEVIO_EQUIPMENT à DEVIO_DATA_FILE	
		sDb,			// structure DB Devio renseignés pour les champs découverts..		usNumberOfOthersParameters, // Nombre de paramètres "suplémentaires", non DevIO
		usNumberOfOthersParameters,
		asOthersParameters,	// tableaux des paramètres "suplémentaires", non DeIO
		phHandleOut,DEVIO_NO_FLAG);		
							
return(usErreur);
}

// IO:Name=xxx;Address=xxx;Parameters:xxxx;Description=xxx;IOType=xxx;Format=xxxx;Error=xxx;Others=Id1,xxxx/Id2,yyyy/  
USHORT DevIODiscoveryIO(DEVIO_DISCOVERY_OBJECT_HANDLE hHandleIn,PSZ pszIO,
							   PDEVIO_DISCOVERY_OBJECT_HANDLE		phHandleOut)
{
USHORT usErreur=DEVIO_OK;
_DEVIO_DATA sData;
CHAR achValue[DISCOVERY_MAX_SIZE_LINE+1];
USHORT usNumberOfOthersParameters=0;
DEVIO_DISCOVERY_OTHERS_PARAMETERS	asOthersParameters[DISCOVERY_MAX_PARAMETERS];
USHORT usType;
_DEVIO_PSTRUCT sDb;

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

		usErreur = DiscoveryExtractListParameters(pszIO,&usNumberOfOthersParameters,
												asOthersParameters);

	}

	sData.sHeaderIO.ulPeriodicity = 1000 ;

	usErreur= DevIOStartDiscovery(
		hHandleIn, // handle retourné par un appel précédent à DevIOStartDiscovery
											 // ou adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
	
		usType, // Type de l'entité découverte : DEVIO_EQUIPMENT à DEVIO_DATA_FILE	
		sDb,			// structure DB Devio renseignés pour les champs découverts..
		usNumberOfOthersParameters, // Nombre de paramètres "suplémentaires", non DevIO
		asOthersParameters,	// tableaux des paramètres "suplémentaires", non DeIO
		phHandleOut,DEVIO_NO_FLAG);		
			
	Sleep(1000);
	
return(usErreur);
}

// EQUIPMENT:Name=xxx;Address=xxx;Parameters:xxxx;Description=xxx;TimeOut=xxx;Error=xxx;Others=Id1,xxxx/Id2,yyyy/  
USHORT DevIODiscoveryEquipment(BOOL bGeneric, PDEVIO_SRV_EQUIPMENT_DISCOVERY psReqDiscovery,PSZ pszEquipment,
							   PDEVIO_DISCOVERY_OBJECT_HANDLE		phHandleOut)
{
USHORT usErreur=DEVIO_OK;
_DEVIO_EQUIPMENT sEquipment;
CHAR achValue[DISCOVERY_MAX_SIZE_LINE+1];
USHORT usNumberOfOthersParameters=0;
DEVIO_DISCOVERY_OTHERS_PARAMETERS	asOthersParameters[DISCOVERY_MAX_PARAMETERS];
_DEVIO_PSTRUCT sDb;

	sDb.psEquipment = &sEquipment;

	memset(&sEquipment,0,sizeof(sEquipment));

	usErreur = DiscoveryExtractParameter(pszEquipment,"Name=",achValue);

	if(!usErreur)
	{
		// Attributs obligatoires
		if(!bGeneric)
			strcpy(sEquipment.sHeader.aucName,achValue);
		else
			strcpy(sEquipment.sHeader.aucName,psReqDiscovery->sHeader.sPassport.sId.aucName);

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

		usErreur = DiscoveryExtractListParameters(pszEquipment,&usNumberOfOthersParameters,
												asOthersParameters);

	}

	usErreur= DevIOStartDiscovery(
		psReqDiscovery, // handle retourné par un appel précédent à DevIOStartDiscovery
											 // ou adresse de la requête DEVIO_SRV_EQUIPMENT_DISCOVERY pour l'équipement.										  
	
		DEVIO_EQUIPMENT, // Type de l'entité découverte : DEVIO_EQUIPMENT à DEVIO_DATA_FILE	
		 sDb    ,			// structure DB Devio renseignés pour les champs découverts..		usNumberOfOthersParameters, // Nombre de paramètres "suplémentaires", non DevIO
		usNumberOfOthersParameters,
		asOthersParameters,	// tableaux des paramètres "suplémentaires", non DeIO
		phHandleOut,DEVIO_NO_FLAG);		
							
return(usErreur);
}

USHORT DevIODiscovery(USHORT usRid,USHORT usLength, USHORT usPriority,
								PDEVIO_SRV_EQUIPMENT_DISCOVERY psReqDiscovery)
{
USHORT usErreur=DEVIO_OK;
CHAR achPathDicoverySimulation[MAX_PATH+1];
FILE *hFileDiscovery;
CHAR achBuffer[DISCOVERY_MAX_SIZE_LINE+1];
CHAR achEquipment[DISCOVERY_MAX_SIZE_LINE+1];
CHAR achBloc[DISCOVERY_MAX_SIZE_LINE+1];
CHAR achIO[DISCOVERY_MAX_SIZE_LINE+1];
CHAR achFile[DISCOVERY_MAX_SIZE_LINE+1];
CHAR achHisto[DISCOVERY_MAX_SIZE_LINE+1];
CHAR achHistoLink[DISCOVERY_MAX_SIZE_LINE+1];
DEVIO_DISCOVERY_OBJECT_HANDLE	hHandleDiscoveryEquipment,hHandleDiscoveryBloc,
								hHandleDiscoveryIO,hHandleDiscoveryHisto,hHandleDiscoveryFile,
								hHandleDiscoveryHistoLink;
PSZ pszLine,pszCmde;
BOOL bGeneric = FALSE;

	strcpy(achEquipment,"");
	strcpy(achBloc,"");
	strcpy(achIO,"");
	strcpy(achFile,"");
	strcpy(achHisto,"");
	strcpy(achHistoLink,"");

	// on demande l'auto découverte d'un équipement.		
	sprintf(achPathDicoverySimulation,"%s//discovery//%s.txt",
						sNull.aucDataBase,psReqDiscovery->aucEquipmentCallAddress);

		
	hFileDiscovery = fopen(achPathDicoverySimulation,"r+t");

	if(hFileDiscovery == NULL)
	{
		bGeneric = TRUE;

		sprintf(achPathDicoverySimulation,"%s//discovery//Simuldiscovery.txt",sNull.aucDataBase);
			
		hFileDiscovery = fopen(achPathDicoverySimulation,"r+t");

		if(hFileDiscovery == NULL)
		{
			sprintf(achPathDicoverySimulation,"%s//discovery//Simuldiscovery%u.txt",sNull.aucDataBase,sNull.bIdSimulDiscovery);
			
			sNull.bIdSimulDiscovery = !sNull.bIdSimulDiscovery;
				
			hFileDiscovery = fopen(achPathDicoverySimulation,"r+t");
		}
	}

	if(hFileDiscovery)
	{
		do{

			pszLine = fgets(achBuffer,DISCOVERY_MAX_SIZE_LINE,hFileDiscovery);

			if(pszLine)
			{
				if(pszCmde = strstr(achBuffer,"EQUIPMENT:") )
				{
					if(strlen(achHisto))
					{
						// fin de découverte de l'histo précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryHisto,DEVIO_OK,DEVIO_OK);
						strcpy(achHisto,"");
					}

					if(strlen(achFile))
					{
						// fin de découverte du Fichier précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryFile,DEVIO_OK,DEVIO_OK);
						strcpy(achFile,"");
					}

					if(strlen(achIO))
					{
						// fin de découverte de l'IO précédente
						usErreur= DevIOStopDiscovery(hHandleDiscoveryIO,DEVIO_OK,DEVIO_OK);
						strcpy(achIO,"");
					}

					if(strlen(achBloc))
					{
						// fin de découverte du bloc précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryBloc,DEVIO_OK,DEVIO_OK);
						strcpy(achBloc,"");
					}
					// découverte d'un équipement : normalement un seul équipement à chaque demande
					// donc fichier mais... à des fins de robustesse du serveur...
					if(strlen(achEquipment))
					{
						// fin de découverte de l'équipement précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryEquipment,DEVIO_OK,DEVIO_OK);
					}

					// nouvel équipement
					strcpy(achEquipment,pszCmde);

					usErreur = DevIODiscoveryEquipment(bGeneric,psReqDiscovery,achEquipment,
															&hHandleDiscoveryEquipment);
				}

				if(pszCmde = strstr(achBuffer,"BLOC:") )
				{
					if(strlen(achHisto))
					{
						// fin de découverte du Fichier précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryHisto,DEVIO_OK,DEVIO_OK);
						strcpy(achHisto,"");
					}

					if(strlen(achFile))
					{
						// fin de découverte du Fichier précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryFile,DEVIO_OK,DEVIO_OK);
						strcpy(achFile,"");
					}

					if(strlen(achIO))
					{
						// fin de découverte de l'IO précédente
						usErreur= DevIOStopDiscovery(hHandleDiscoveryIO,DEVIO_OK,DEVIO_OK);
						strcpy(achIO,"");
					}

					// découverte d'un bloc : 
					if(strlen(achBloc))
					{
						// fin de découverte du bloc précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryBloc,DEVIO_OK,DEVIO_OK);
						strcpy(achBloc,"");
					}

					// nouveau BLOC
					strcpy(achBloc,pszCmde);

					usErreur = DevIODiscoveryBloc(hHandleDiscoveryEquipment,achBloc, &hHandleDiscoveryBloc);
				}

				if(pszCmde = strstr(achBuffer,"IO:") )
				{
					if(strlen(achHisto))
					{
						// fin de découverte du Fichier précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryHisto,DEVIO_OK,DEVIO_OK);
						strcpy(achHisto,"");
					}

					if(strlen(achFile))
					{
						// fin de découverte du Fichier précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryFile,DEVIO_OK,DEVIO_OK);
						strcpy(achFile,"");
					}

					// découverte d'une IO : 
					if(strlen(achIO))
					{
						// fin de découverte de l'IO précédente
						usErreur= DevIOStopDiscovery(hHandleDiscoveryIO,DEVIO_OK,DEVIO_OK);
						strcpy(achIO,"");
					}

					// nouvelle IO
					strcpy(achIO,pszCmde);

					if(strlen(achBloc))
					{
						usErreur = DevIODiscoveryIO(hHandleDiscoveryBloc,achIO,&hHandleDiscoveryIO);
					}
					else
					{
						usErreur = DevIODiscoveryIO(hHandleDiscoveryEquipment,achIO,&hHandleDiscoveryIO);
					}
				}

				if(pszCmde = strstr(achBuffer,"FILE:") )
				{
					if(strlen(achHisto))
					{
						// fin de découverte du Fichier précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryHisto,DEVIO_OK,DEVIO_OK);
						strcpy(achHisto,"");
					}

					if(strlen(achFile))
					{
						// fin de découverte du Fichier précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryFile,DEVIO_OK,DEVIO_OK);
						strcpy(achFile,"");
					}

					// découverte d'une IO : 
					if(strlen(achIO))
					{
						// fin de découverte de l'équipement précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryIO,DEVIO_OK,DEVIO_OK);
						strcpy(achIO,"");
					}


					if(strlen(achBloc))
					{
						// fin de découverte du bloc précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryBloc,DEVIO_OK,DEVIO_OK);
						strcpy(achBloc,"");
					}

					// nouveau Fichier 
					strcpy(achFile,pszCmde);

					usErreur = DevIODiscoveryFile(hHandleDiscoveryEquipment,achFile,	&hHandleDiscoveryFile);
				}

				if(pszCmde = strstr(achBuffer,"HISTO:") )
				{
					if(strlen(achHisto))
					{
						// fin de découverte de l'histo précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryHisto,DEVIO_OK,DEVIO_OK);
						strcpy(achHisto,"");
					}

					if(strlen(achFile))
					{
						// fin de découverte du Fichier précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryFile,DEVIO_OK,DEVIO_OK);
						strcpy(achFile,"");
					}

					// découverte d'une IO : 
					if(strlen(achIO))
					{
						// fin de découverte de l'équipement précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryIO,DEVIO_OK,DEVIO_OK);
						strcpy(achIO,"");
					}


					if(strlen(achBloc))
					{
						// fin de découverte du bloc précédent
						usErreur= DevIOStopDiscovery(hHandleDiscoveryBloc,DEVIO_OK,DEVIO_OK);
						strcpy(achBloc,"");
					}

					// nouvel hiostorique
					strcpy(achHisto,pszCmde);

					usErreur = DevIODiscoveryHisto(hHandleDiscoveryEquipment,achHisto,&hHandleDiscoveryHisto);
				}

				if(pszCmde = strstr(achBuffer,"HISTOLINK:") )
				{
					if(hHandleDiscoveryHisto)
					{
						// histo en cours

						// nouveau lien histo
						strcpy(achHistoLink,pszCmde);

						usErreur = DevIODiscoveryHistoLink(bGeneric,psReqDiscovery->sHeader.sPassport.sId.aucName,
															hHandleDiscoveryHisto,achHistoLink,&hHandleDiscoveryHistoLink);					
					}
				}
			}

		}while(pszLine && !usErreur);

		if(strlen(achEquipment))
		{
			if(strlen(achHisto))
			{
				// fin de découverte de l'histo précédent
				usErreur= DevIOStopDiscovery(hHandleDiscoveryHisto,DEVIO_OK,DEVIO_OK);
				strcpy(achHisto,"");
			}

			if(strlen(achFile))
			{
				// fin de découverte du Fichier précédent
				usErreur= DevIOStopDiscovery(hHandleDiscoveryFile,DEVIO_OK,DEVIO_OK);
				strcpy(achFile,"");
			}

			// découverte d'une IO : 
			if(strlen(achIO))
			{
				// fin de découverte de l'équipement précédent
				usErreur= DevIOStopDiscovery(hHandleDiscoveryIO,DEVIO_OK,DEVIO_OK);
			}


			if(strlen(achBloc))
			{
				// fin de découverte du bloc précédent
				usErreur= DevIOStopDiscovery(hHandleDiscoveryBloc,DEVIO_OK,DEVIO_OK);
				strcpy(achBloc,"");
			}

			DevIOReqUnsollicitedCall(sNull.aucServerName,
										  DEVIO_RID_UNSOLLICITED_DISCONNECTION, 
										  psReqDiscovery->sHeader.aucChannelInterface,
										  psReqDiscovery->sHeader.aucChannelAddress,
										  "",
										  "");


			// fin de découverte de l'équipement		
			usErreur= DevIOStopDiscovery(hHandleDiscoveryEquipment,DEVIO_OK,DEVIO_OK);
		}

		fclose(hFileDiscovery);
	

		memset(&psReqDiscovery->sHeader.sStatus,0,sizeof(psReqDiscovery->sHeader.sStatus));
	}

return(usErreur);
}

