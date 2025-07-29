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

#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIEDLLUtw.h"
#include "DevIOIEDLLUtwMasterSlave.h"
#include "DevIOIEUtwAddress.h"

#include "DevIOIEUniTe.h"


FILE *pNUMServerFile; // HANDLE sur le fichier en cours d'échange , UNI-TE en fonction SERVER
					  // si != NULL : transfert en cours !!	

ULONG ulStartServerFile;	// GettIckCount de l'instant de dernier échange sur ce fichier simulé

USHORT usNUMServerCourantSegment;	// Numéro de segment courant en cours d'échange. UNI-TE SERVER


typedef struct _UTWFileInProcess{
	CHAR achChannelInterface[DEVIO_LEN_OBJECT_NAME+1];
	CHAR achChannel[DEVIO_LEN_OBJECT_NAME+1];
	CHAR achEquipmentAddress[DEVIO_LEN_ADDRESS_EQUIPMENT+1];
	PDEVIO_SRV_FILE psSrvFile;
}UTW_FILE_IN_PROCESS,*PUTW_FILE_IN_PROCESS;

#define MAX_FILE_IN_PROCESS		20	// nombre de fichiers simultanément en chargement

USHORT usUTWMaxFileInProcessLoad;   // pour permettre paramétrage dynamique via ARGUMENT IE.
USHORT usUTWNbFileInProcessLoad;
PUTW_FILE_IN_PROCESS psUTWFileInProcess;

// enregitre un fichier comme étant en cours de traitement.

USHORT UTWRegisterFileInProcess(PSZ pszChannelInterface, PSZ pszChannel, PSZ pszEquipmentAddress,
								PDEVIO_SRV_FILE psSrvFile)
{
USHORT usErreur = DEVIO_TOO_SMALL ;
USHORT usCmp;

	if(!usUTWMaxFileInProcessLoad)					
		usUTWMaxFileInProcessLoad = MAX_FILE_IN_PROCESS ; // par défaut,

	if(!usUTWNbFileInProcessLoad)
	{
		// aucun fichier en cours;
		psUTWFileInProcess = (PUTW_FILE_IN_PROCESS)DevIOMemAlloc(sizeof(UTW_FILE_IN_PROCESS)* usUTWMaxFileInProcessLoad);
		// on rédémarre des téléchargement, télédéchargement
		usUTWNbFileInProcessLoad = 0 ;
	}

	if(usUTWNbFileInProcessLoad < usUTWMaxFileInProcessLoad )
	{
		if(psUTWFileInProcess)
		{
			for(usCmp = 0 ; usCmp < usUTWMaxFileInProcessLoad ; usCmp++)
			{
				if((strcmp(psUTWFileInProcess[usCmp].achChannel,pszChannel) == 0 ) &&
				   (strcmp(psUTWFileInProcess[usCmp].achChannelInterface,pszChannelInterface) == 0) &&						
				   (strcmp(psUTWFileInProcess[usCmp].achEquipmentAddress,pszEquipmentAddress) == 0 ))						
				{
					// l'équipement est déjà en transfert de fichier : un seul à la fois d'après UNI-TE
					usErreur = DEVIO_ALREADY ;
					DevIOScreenMsg(DEVIO_SCR_RED,"\n File in process for %s %s %s",
						pszChannelInterface,pszChannel,pszEquipmentAddress);
					break;
				}
			}

			if(usErreur != DEVIO_ALREADY)
			{
				for(usCmp = 0 ; usCmp < usUTWMaxFileInProcessLoad ; usCmp++)
				{
					if(strlen(psUTWFileInProcess[usCmp].achEquipmentAddress) == 0 )
					{
						// un fichier en plus
						strcpy(psUTWFileInProcess[usCmp].achChannel,pszChannel);
						strcpy(psUTWFileInProcess[usCmp].achChannelInterface,pszChannelInterface);						
						strcpy(psUTWFileInProcess[usCmp].achEquipmentAddress,pszEquipmentAddress);						
						psUTWFileInProcess[usCmp].psSrvFile = psSrvFile;
						usUTWNbFileInProcessLoad += 1 ;
						DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Start file in process for %s %s %s",
										pszChannelInterface,pszChannel,pszEquipmentAddress);
						usErreur = DEVIO_OK ;
						break;
					}
				}
			}
		}
		else
		{
			usErreur = DEVIO_SYSTEM_ERROR ;
			DevIOScreenMsg(DEVIO_SCR_RED,"\n Start file in process for %s %s %s error system !!",
							pszChannelInterface,pszChannel,pszEquipmentAddress);

		}
	}

return(usErreur);
}

// Le fichier n'est plus en cours de traitement.

USHORT UTWUnregisterFileInProcess(PSZ pszChannelInterface, PSZ pszChannel, PSZ pszEquipmentAddress)
{
USHORT usErreur = DEVIO_NOT_FOUND ;
USHORT usCmp;
	//	
	for(usCmp = 0 ; usCmp < usUTWNbFileInProcessLoad ; usCmp++)
	{
		if((strcmp(psUTWFileInProcess[usCmp].achChannel,pszChannel) == 0 ) &&
		   (strcmp(psUTWFileInProcess[usCmp].achChannelInterface,pszChannelInterface) == 0) &&						
		   (strcmp(psUTWFileInProcess[usCmp].achEquipmentAddress,pszEquipmentAddress) == 0 ))						
		{
			// place libre et chaude
			psUTWFileInProcess[usCmp].psSrvFile = 0;
			strcpy(psUTWFileInProcess[usCmp].achEquipmentAddress,"");
			usUTWNbFileInProcessLoad -= 1 ;

			usErreur = DEVIO_OK;

			if(usUTWNbFileInProcessLoad == 0)
			{
				// plus de transfert en cours
				DevIOMemFree((PCHAR)psUTWFileInProcess);
				psUTWFileInProcess = NULL ;
			}
		}
	}

return(usErreur);
}

//
// vérifie si un fichier est en cours de traitement
//
BOOL UTWFileIsInProcess(PSZ pszChannelInterface, PSZ pszChannel, PSZ pszEquipmentAddress,
						PDEVIO_SRV_FILE *ppsSrvFile)
{
BOOL bInProcess= FALSE;
USHORT usCmp;

	//	
	for(usCmp = 0 ; usCmp < usUTWNbFileInProcessLoad ; usCmp++)
	{
		if((strcmp(psUTWFileInProcess[usCmp].achChannel,pszChannel) == 0 ) &&
		   (strcmp(psUTWFileInProcess[usCmp].achChannelInterface,pszChannelInterface) == 0) &&						
		   (strcmp(psUTWFileInProcess[usCmp].achEquipmentAddress,pszEquipmentAddress) == 0 ))						
		{
			if ( ppsSrvFile != 0 )
				*ppsSrvFile = psUTWFileInProcess[usCmp].psSrvFile;
			bInProcess = TRUE;
			break;
		}
	}

return(bInProcess);
}


FILE *UTWOpenFileRead(PDEVIO_SRV_FILE psSrvFile, INT iTypeFile)
{
FILE *pFile;

	if(strstr(psSrvFile->aucFileParameters,UTW_PREFIXE_PARAM_FILE_TYPE_BIN) )
		{
			// c'est un binaire, on ouvre en binaire
			pFile = fopen(psSrvFile->sFile.aucDirFileSource,"rb");
		}
	else if(strstr(psSrvFile->aucFileParameters,UTW_PREFIXE_PARAM_FILE_TYPE_ASCII) )
	{
		// c'est un ASCII on ouvre en A ski (vive les vacances à la montagne )
		pFile = fopen(psSrvFile->sFile.aucDirFileSource,"rt");
	}
	else
	{
		switch(iTypeFile)
		{
		case UTW_FILE_AXE_CALIBRATION	 :
		case UTW_FILE_MACROS			:	
		case UTW_FILE_MACHINE_PARAMETERS:	
		case UTW_FILE_BIN_ASM			:
		case UTW_FILE_BIN_LADDER		:	
		case UTW_FILE_C_LANGAGE			:
		case UTW_FILE_TEXT				:
		case UTW_FILE_EEPROM			:	
		case UTW_FILE_DNC_PASS			:
		case UTW_FILE_UTILITY			:
		case UTW_FILE_DNC_MEM			:
			{
			// c'est un BIN
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Open file <%s> in binary mode",
							psSrvFile->sFile.aucDirFileSource);

			pFile = fopen(psSrvFile->sFile.aucDirFileSource,"rb");
			}
			break;
		default:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Open file <%s> in ASCII mode",
							psSrvFile->sFile.aucDirFileSource);

			// c'est un ASCII on ouvre en A ski (vive les vacances à la montagne )
			pFile = fopen(psSrvFile->sFile.aucDirFileSource,"rt");
			break;
		}
	}

return(pFile);
}


USHORT UTWInitSeqChargementDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_FILE psSrvFile;
INT iModuleType,iModuleNumber,iRingSize,iNumProgramme, iGroupeAxe;
PINT piRingSize;
FILE *pFile;
struct   stat sStatFile;
USHORT usNoFile;
INT iMaxLineSize;
CHAR  achFileLine[UTW_FILE_MAX_LINE+1];
INT iFileType,iNbRead;
PBYTE	pbyNumProgram,pbyiNumProgram;

	*pusLenDataPdu = 0 ;

	// Ouverture d'une séquence de téléchargement.
	psSrvFile = (PDEVIO_SRV_FILE)psSrvDevIO;

	// les fichiers sont des entités de type FILE auquelles sont associés de manière optionnels 
	// un ensemble d'entités standardisées configurées en bloc :
	// ces entités fonctionnelles sont banalisées toutes CN confondues. Elles permettent le "suivi" 
	// et le "contrôle" du téléchargement d'un fichier.
		
	*pusLenDataPdu	= 0 ; // pas d'octet de données par défaut


	// D'après monsieur UNI-TE, on ne peut charger ou décharger qu'un fichier à la fois par 
	// équipement
	// Attention, un seul téléchargement par équipement...par canal
	usErreur =	UTWRegisterFileInProcess(psSrvFile->sHeader.aucChannelInterface,
										psSrvFile->sHeader.aucChannelAddress,
										psSrvFile->aucEquipmentAddress,
										psSrvFile);


	if(!usErreur)
	{
		// la requête contient les données suivantes dans son champ  <data_liaison> :
		
		// TYPE-FICHIER	(byte)
		//				 02 : calibration d'axes
		//				 03 : macros
		//				 05 : paramètres machine
		//				 06 : binaires automates assembleur, langage C, Ficiers textes (dépend de l'automate)		
		//				 07 : binaire automate lader, langage C, fichier textes (dépend de l'automate)
		//			     0x41 :langage C, (dépend de l'automate)
		//			     0x61 :fichier texte, (dépend de l'automate)
		//				 0x0c : Programme pièce en mode passant
		//				 0x12 : Programme pièce pour stockage mémoire

		//  COMPLEMENT_1 (byte) : 
		//  COMPLEMENT_2 (byte) :
		//  COMPLEMENT_3 (byte) :
		//				Dépend du TYPE_FICHIER :
		//				 si 02 : non significatif
		//				 si 03 : non significatif	
		//				 si 05 : non significatif	
		//				 si 06 : 
		//							COMPLEMENT_1 = COMPLEMENT_2 = COMPLEMENT_3 = 0			
		//				 si 07 : 
		//							COMPLEMENT_1 :  1= %TSi ,   2=%TFi,		3=%SPi,		4=%THi,		5=%INI	16=tous les modules ladder et C
		//							COMPLEMENT_2 :  0
		//							COMPLEMENT_3 :  0<=i<=4     0<=i<=15	0<=i<=255	0<=i<=15	0		0
		//			     si 0x41 : non significatif
		//			     si 0x61 : non significatif
		//				 si 0x0c : numéro de programme indexé par le groupe d'axes
		//				 si 0x12 : numéro de programme indexé par le groupe d'axes
		//				 	
		//	 COMPLEMENT_4  (long word)	: 
		//				Dépend du TYPE_FICHIER :
		//				2,3,5,6,7	:	noms significatif
		//				0x0C 		:	taille du buffer en anneau i pair et 2040 <= i <= 32768
		//				0x12		:   non significatif
			
		// les informations relatives aux fichiers sont soient :
		//  - statiques et précisés en configuration au travers des adresses et paramètres 
		//  - Dynamiques et précisées aux travesr de valeurs d'informations mises dans le bloc associé au fichier
		//	  (les adresses de ces infos sont normalisées DEVIO )
		//  - Prises par défaut, si non présentent dans la conf ou les infos associées

		// y a-t il une valeur dans le bloc associée au TYPE FICHIER ? 
		usErreur = UTWGetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_PARAM_FILE_TYPE, &iFileType,NULL,NULL);
		
		if(usErreur)
		{
			// Non : y a t-il une valeur statique en conf pour 
			// sinon valeur par défaut
			usErreur = UTWExtractTypeFile(psSrvFile->aucFileParameters,
												UTW_PREFIXE_PARAM_FILE_TYPE,
												UTW_FILE_TYPE_DEFAULT,
												&iFileType);
		}
		else
		{
			usErreur = UTWConvertTypeFile(&iFileType);
		}

		if(!usErreur)
		{
			// OK, un type de fichier : est-il bon ?
			usErreur = UTWFileTypeOk(iFileType);

			if(!usErreur && (iFileType == UTW_FILE_BIN_LADDER ))
			{
				// y-a-t-il une valeur dans le bloc associées à l'ID File1 = %TSi, %TFi..
				// dans les paramètre, on place vraiment la chîne 
				usErreur = UTWExtractObjectFileIdentity(psSrvFile,
															&iModuleType,&iModuleNumber);		
										  
				if(usErreur)
				{
					// Non : y a t-il une valeur statique en conf pour l'ID File1 = %TSi, %TFi..
					// sinon valeur par défaut
					usErreur = UTWExtractParamFileIdentity(psSrvFile->aucFileParameters,
													UTW_FILE_IDENT_DEFAULT,
													&iModuleType,&iModuleNumber);		
				}
			}

			if(!usErreur  && (iFileType == UTW_FILE_DNC_PASS ))
			{
				// y a-t il une valeur dans le bloc associée à la taille du buffer en anneau
				usErreur = UTWGetValueIntInBlocFile(psSrvFile,
												UTW_PREFIXE_PARAM_FILE_RING_SIZE, &iRingSize,NULL,NULL);
				if(usErreur)
				{
					// Non : y a t-il une valeur statique en conf pour la taille du buffer en anneau
					// sinon valeur par défaut
					DevIOStringParameter2Int(psSrvFile->aucFileParameters,
											UTW_PREFIXE_PARAM_FILE_RING_SIZE,
											UTW_FILE_RING_SIZE_DEFAULT,&iRingSize);
					usErreur = DEVIO_OK ; // PK car par défaut s'il le faut
				}
			}

			if(!usErreur)
			{
				// y a-t il une valeur dans le bloc associée à la maximale d'une ligne à télécharger
				// 
				usErreur = UTWGetValueIntInBlocFile(psSrvFile,
												UTW_PREFIXE_PARAM_FILE_SIZE_LINE,
												&iMaxLineSize,NULL,NULL);
				if(usErreur)
				{
					// Non : y a t-il une valeur statique en conf pour la taille du buffer en anneau
					// sinon valeur par défaut
					 DevIOStringParameter2Int(psSrvFile->aucFileParameters,
											UTW_PREFIXE_PARAM_FILE_SIZE_LINE,
											UTW_FILE_SIZE_LINE_DEFAULT,&iMaxLineSize);
					usErreur = DEVIO_OK ;
				}
			}

			if(!usErreur)
			{
				// y a-t il une valeur dans le bloc associée au nombre de groupe d'axes 
				// 
				usErreur = UTWGetValueIntInBlocFile(psSrvFile,
												UTW_PREFIXE_PARAM_GRP_AXE,
												&iGroupeAxe,NULL,NULL);
				if(usErreur)
				{
					// Non : y a t-il une valeur statique en conf 
					DevIOStringParameter2Int(psSrvFile->aucFileParameters,
											UTW_PREFIXE_PARAM_GRP_AXE,
											UTW_FILE_GRP_AXE_DEFAULT,&iGroupeAxe);
					usErreur = DEVIO_OK ;
				}
			}

			//%MODIF
			if(!usErreur )//&& ((iFileType == UTW_FILE_DNC_PASS )||(iFileType == UTW_FILE_DNC_MEM )))
			{
				// y a-t il une valeur dans le bloc associée au numéro de programme
				usErreur = UTWGetValueIntInBlocFile(psSrvFile,
												UTW_PREFIXE_PARAM_FILE_ADRESS, 
												&iNumProgramme,NULL,NULL);
				//%MODIF
				if( iFileType != UTW_FILE_BIN_LADDER )
				{
					if(usErreur)
					{
						// Adresse dans le champ fichier de destination
						if(strlen(psSrvFile->sFile.aucDirFileEquipment))
						{
							PCHAR endptr = 0;
							// l'adresse est dans la configuration		
							iNumProgramme = (int)strtol( psSrvFile->sFile.aucDirFileEquipment, &endptr, 10 );
							iNumProgramme *= 10;
							if ( *endptr == '.' )
							{
								iNumProgramme += atoi( endptr + 1 );
							}
							usErreur = DEVIO_OK;
						}
					}
				}

				if(!usErreur)
				{	
					// on y va, on encode la requête de manière cohérente, en fontction des 
					// possibilités...
					// le PDU est par défaut à 0 pour tout ces octets : on ne complète donc
					// que les champs significatifs...
					abyPdu[UTW_PDU_OFFSET_FILE_TYPE] = (BYTE)iFileType;	// type de fichier 2,3,,6,7,

					switch(iFileType)
					{
					case	UTW_FILE_AXE_CALIBRATION	:
					case	UTW_FILE_MACROS				:
					case	UTW_FILE_MACHINE_PARAMETERS	:
					case	UTW_FILE_BIN_ASM			:
					case    UTW_FILE_EEPROM				:
					case    UTW_FILE_UTILITY				:
						//  les octets informations restent à zéro
						// les octets extension et nom fichier également
						//piNumProgram = (PINT)&abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER] ;
						//*piNumProgram =  iNumProgramme ;

						// MOTOROLA
						pbyNumProgram = &abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER];
						pbyiNumProgram = (PBYTE)&iNumProgramme ;
							// INTEL
							pbyNumProgram[0] =  pbyiNumProgram[0]  ;
							pbyNumProgram[1] =  pbyiNumProgram[1]  ;
							pbyNumProgram[2] =  pbyiNumProgram[2]  ;
							//pbyNumProgram[3] =  pbyiNumProgram[3]  ;

						piRingSize = (PINT)&abyPdu[UTW_PDU_OFFSET_RING_SIZE] ;
						piRingSize = 0 ; // pour remettre l'octet 5 à 0..
						*pusLenDataPdu = 8; // deux long mots
						break;
					case	UTW_FILE_C_LANGAGE			:
					case	UTW_FILE_TEXT				:
						// piNumProgram = (PINT)&abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER] ;
						// *piNumProgram =  iNumProgramme ;
						// MOTOROLA
						pbyNumProgram = &abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER];
						pbyiNumProgram = (PBYTE)&iNumProgramme ;

							// INTEL
							pbyNumProgram[0] =  pbyiNumProgram[0]  ;
							pbyNumProgram[1] =  pbyiNumProgram[1]  ;
							pbyNumProgram[2] =  pbyiNumProgram[2]  ;
							//pbyNumProgram[3] =  pbyiNumProgram[3]  ;

						piRingSize = (PINT)&abyPdu[UTW_PDU_OFFSET_RING_SIZE] ;
						piRingSize = 0 ; // pour remettre l'octet 5 à 0..
						//  les octets informations restent à zéro
						abyPdu[UTW_PDU_OFFSET_EXTENSION] = TRUE ;
						// taille du nom de fichier
						abyPdu[UTW_PDU_OFFSET_FILE_NAME_SIZE] = 
								(BYTE)(min(UTW_PDU_MAX_SIZE_FILE_NAME,
								strlen(psSrvFile->sFile.aucDirFileEquipment)));
						strncpy(&abyPdu[UTW_PDU_OFFSET_FILE_NAME],
									psSrvFile->sFile.aucDirFileEquipment,
									UTW_PDU_MAX_SIZE_FILE_NAME) ;
						*pusLenDataPdu = 9 + abyPdu[UTW_PDU_OFFSET_FILE_NAME_SIZE] ;//  deux long mots + extension + taille nom fichier
						break;
					case	UTW_FILE_BIN_LADDER			:
						abyPdu[UTW_PDU_OFFSET_MODULE_TYPE] = (BYTE)iModuleType; // type module
						abyPdu[UTW_PDU_OFFSET_MODULE_NUMBER] = (BYTE)iModuleNumber; // numéro de module 
						*pusLenDataPdu = 8; // deux long mots
						break;
					case	UTW_FILE_DNC_PASS			:
						// piNumProgram = (PINT) &abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER] ;
						// *piNumProgram =  iNumProgramme ;

						// MOTOROLA
						pbyNumProgram = &abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER];
						pbyiNumProgram = (PBYTE)&iNumProgramme ;

							// INTEL
							pbyNumProgram[0] =  pbyiNumProgram[0]  ;
							pbyNumProgram[1] =  pbyiNumProgram[1]  ;
							pbyNumProgram[2] =  pbyiNumProgram[2]  ;
							//pbyNumProgram[3] =  pbyiNumProgram[3]  ;
						
						piRingSize = (PINT)&abyPdu[UTW_PDU_OFFSET_RING_SIZE] ;
						*piRingSize = iRingSize;
						*pusLenDataPdu = 8; // deux long mots
						break;
					case	UTW_FILE_DNC_MEM			:
						// piNumProgram = (PINT)&abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER] ;
						// *piNumProgram =  iNumProgramme ;

						// MOTOROLA
						pbyNumProgram = &abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER];
						pbyiNumProgram = (PBYTE)&iNumProgramme ;

							// INTEL
							pbyNumProgram[0] =  pbyiNumProgram[0]  ;
							pbyNumProgram[1] =  pbyiNumProgram[1]  ;
							pbyNumProgram[2] =  pbyiNumProgram[2]  ;
							//pbyNumProgram[3] =  pbyiNumProgram[3]  ;

						piRingSize = (PINT)&abyPdu[UTW_PDU_OFFSET_RING_SIZE] ;
						*piRingSize = 0 ; // pour remettre l'octet 5 à 0..
						*pusLenDataPdu = 8; // deux long mots
						break;
					default :
						usErreur = DEVIO_BAD_PARAMETERS;
						break;
					}
				
					if(!usErreur)
					{
						// on prépare le chargement : on se positionne en début de fichier
						
						// numéro de segment = 1 au départ pour le premier à venir..
						psSrvFile->sFile.ulPositionHigh =1  ;
						// on mémorise la taille d'une ligne à lire
						psSrvFile->sFile.ulPositionLow = (ULONG)iMaxLineSize ;

						//%%MODIF
						//Longueur deja transmise
						psSrvFile->sFile.ulSize = 0;
						//Taille de chaque segment transmis
						G_iSizeSeg = 0;

						// on vérifie si le fichier existe sur le répertoire source
						// par défaut, ouverture en mode suivant le type FICHIER
						// mais on peut surpasser en paramétrage DEVIO
						pFile = UTWOpenFileRead(psSrvFile,iFileType);

						if(pFile)
						{
      						usNoFile	= _fileno(pFile);
      						usErreur	= fstat(usNoFile,&sStatFile);
							// A bon, on est rassuré, le fichier est bien là
						
							// pas de PB, on peut ourir le téléchargement sur cet équipement.

							// on positionne les variables du bloc associé :
							// ETAT = on démarre
							//UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_STATE,DEVIO_TASK_START,DEVIO_OK,NULL);
							//%MODIF
							  UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_STATE,DEVIO_OK,DEVIO_OK,NULL);
							// TRANSFER EN COURS
							UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_IN_PROCESS,TRUE,DEVIO_OK,NULL);			
							// POURCENTAGE
							UTWSetValueDoubleInBlocFile(psSrvFile,UTW_PREFIXE_ADR_POURCENT_FILE_LOAD,0.0,DEVIO_OK,NULL);	
							// TAILLE FICHIER
							UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_FILE_SIZE,sStatFile.st_size,DEVIO_OK,NULL);			
							// TAILLE TRANSFEREE EN COURS
							UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_CURRENT_SIZE_TRANSMIT,0,DEVIO_OK,NULL);			

							// ligne courante
							
							// on lit une ligne pour l'affichage
							memset(achFileLine,0,sizeof(achFileLine));

							iNbRead = fread(achFileLine,iMaxLineSize,sizeof(BYTE),pFile);

							UTWSetValueArrayInBlocFile(psSrvFile,UTW_PREFIXE_ADR_CURRENT_LINE,
													   iMaxLineSize,achFileLine,DEVIO_OK,NULL);
							
							// transmettre les variables associées de manière non sollicitées.
							UTWServiceSendUnsollicitedDevIOAllFileData(
											usLength,usPriority,psSrvFile,usErreur);
			
							DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Start file <%s> <%s> ! ",
												psSrvFile->sFile.aucDirFileSource,
												psSrvFile->sFile.aucDirFileEquipment);
										
							// le transfert va se poursuivre, la demande DEVIO reste mémorisé tantque
							// le fichier n'est pas transféré ou en erreur
							usErreur = DEVIO_OK;

							fclose(pFile);
							}
						else
						{
							DevIOScreenMsg(DEVIO_SCR_RED,"file error open for %s %s %s",
											psSrvFile->sHeader.aucChannelInterface,
											psSrvFile->sHeader.aucChannelAddress,
											psSrvFile->aucEquipmentAddress);

							// ils ont bu côté applicatif !! il n'y a pas de fichier !
							usErreur = DEVIO_ERROR_OPEN ;
						}
					}
					else
					{
						// le type fichier reste incorrect...
						DevIOScreenMsg(DEVIO_SCR_RED,"\nBad file object for %s %s %s",
										psSrvFile->sHeader.aucChannelInterface,
										psSrvFile->sHeader.aucChannelAddress,
										psSrvFile->aucEquipmentAddress);
					}
				}
			}
			else
			{
				// le type fichier reste incorrect...
				DevIOScreenMsg(DEVIO_SCR_RED,"\nBad file object for %s %s %s",
										psSrvFile->sHeader.aucChannelInterface,
										psSrvFile->sHeader.aucChannelAddress,
										psSrvFile->aucEquipmentAddress);

				usErreur = DEVIO_BAD_OBJECT ;
			}
		}
		else 
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"\nBad config (file type ?) for %s %s %s",
										psSrvFile->sHeader.aucChannelInterface,
										psSrvFile->sHeader.aucChannelAddress,
										psSrvFile->aucEquipmentAddress);

			usErreur = DEVIO_BAD_CONFIG ;
		}
	
		if(usErreur)
		{
			UTWUnregisterFileInProcess(psSrvFile->sHeader.aucChannelInterface,
										psSrvFile->sHeader.aucChannelAddress,
										psSrvFile->aucEquipmentAddress);
		}


	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\nFile in process for %s %s %s",
										psSrvFile->sHeader.aucChannelInterface,
										psSrvFile->sHeader.aucChannelAddress,
										psSrvFile->aucEquipmentAddress);

		usErreur = DEVIO_ALREADY ;
		// transfert en cours sur l'équipement
	}
		


return(usErreur);
}


USHORT UTWInitSeqChargementNetResponse(
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							USHORT usLenPDU)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PDEVIO_SRV_FILE psSrvFile;
DEVIOIEDLLSENDRECEIVE  sSend;
UTWPDU sPDUInfoLoad;

	psSrvFile = (PDEVIO_SRV_FILE)psSrvDevIO;

	// la réponse est parvenue : on décode et on acquitte le serveur DEVIO
	
	// Réponse positive ou négative ?
	if(abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE] == sPDUInfos.byCodeRespAck)
	{
		// la requête contient en terme de données 
		//  l'état :
		//  0 = requête exécutée.
		//  1 = fichier déjà existant
		//  2 = autre chargement ou modification de programme en cours
		//  3 = place mémoire inférieure à 128 octest
		//  10 = la CN n'est pas en état RAZ
		//  11 = numéro de programme incohérnt ou taille buffer ppp incorrecte
		//  21 = type de fichier non reconnu
		//  28 = erreur système

		if(abyPdu[UTW_PDU_OFFSET_FILE_STATE] == DEVIO_OK)
		{
			UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_STATE,abyPdu[UTW_PDU_OFFSET_FILE_STATE],DEVIO_OK,NULL);//DEVIO_TASK_RUN
			
			// transmettre les variables associées de manière non sollicitées.
			UTWServiceSendUnsollicitedDevIOAllFileData(usLength,usPriority,psSrvFile,usErreur);

			memset( &sSend, 0, sizeof sSend );

			// INformation pour la couche inférieure LIAISON RESEAU UNITELWAY
			strcpy(sSend.aucEquipmentCallAddress,psSrvFile->aucEquipmentCallAddress);
			strcpy(sSend.aucEquipmentAddress,psSrvFile->aucEquipmentAddress);
			strcpy(sSend.aucEquipmentParameters,psSrvFile->aucEquipmentParameters);
			strcpy(sSend.aucChannelInterface,psSrvFile->sHeader.aucChannelInterface);
			strcpy(sSend.aucChannelAddress,psSrvFile->sHeader.aucChannelAddress);

			// pas encore traité par la couche
			sSend.bProcess = FALSE;
			sSend.pNext = NULL; // pour être propre sur soi...
			// Pour association des questions DEVIO au réponse acquiitées à DEVIO
			sSend.psServerDevIORequest = psSrvDevIO;
			sSend.bDNS = FALSE;
			sSend.byIdQuestionReponse = UTWGetIdQuestion(psSrvFile->aucEquipmentAddress);
			sSend.byCodeRequete = UTW_REQ_LOAD_SEG ;
			sSend.usRid = usRid;
			sSend.usLength = usLength ;
			sSend.usPriority = usPriority;

			// mise à zéro par défaut
			memset(sSend.aucPDU,0,sizeof(sSend.aucPDU));

			sSend.aucPDU[UTW_PDU_OFFSET_REQUETE]	= UTW_REQ_LOAD_SEG ;

			// catégorie prise par l'IE. par défaut APPLICATION_EXTERNE (superviseur)
			// modifiable par les arguments de l'IE
			sSend.aucPDU[UTW_PDU_OFFSET_CATEGORIE] = sUTW.byCategorie;		
			sSend.usPDULen = 0 ;

			// obtenir les infos sur la requêtes de téléchargement de segments
			usErreur = UTWCodeCategorie2InfosPDU(UTW_REQ_LOAD_SEG, //code req transfert segment
												sUTW.byCategorie, 
												&sPDUInfoLoad);
			
			if(!usErreur)
			{
		
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Response OK Start file <%s> <%s> ! ",
											psSrvFile->sFile.aucDirFileSource,
											psSrvFile->sFile.aucDirFileEquipment);

				// appel à la fonction d'encodage chargement de segment
				usErreur = UTWEcritureSeqChargement("",					
								UTW_DEVIO_QUERY,
								usRid, usLength, usPriority,
								sPDUInfoLoad,
								psSrvDevIO,
								&(sSend.aucPDU[UTW_PDU_OFFSET_DATA_QUERY]),
								&sSend.usPDULen, // attention seule la longeur des <data> est retournée
								0, // pas d'adresse min et max.
								0,
								0);//Pour le mode passant

				if(usErreur == DEVIO_BUSY)
				{
					sSend.usPDULen += 2 ; // pour le code requête et la catégorie.
					sSend.bResponse = TRUE ; //  c'est  une réponse à une question issue du réseau..

					// emettre la requête à la couche inférieure
					sUTW.UTWSend(&sSend);

					// le transfert va se poursuivre, la demande DEVIO reste mémorisé tantque
					// le fichier n'est pas transféré ou en erreur
					usErreur = DEVIO_BUSY;
				}
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR ;
			}
		}
		else
		{
			usErreur = DEVIO_ACCES_DENIED ;
		}
	}
	else
	{
		usErreur = DEVIO_ACCES_DENIED ;

	}

	if(usErreur != DEVIO_BUSY)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\n Response NOK (%s) Start file <%s> <%s> ! ",
											DevIOStatus2Text(usErreur),
											psSrvFile->sFile.aucDirFileSource,
											psSrvFile->sFile.aucDirFileEquipment);

		UTWFinTransfert(usLength,usPriority,psSrvFile,
								(USHORT)abyPdu[UTW_PDU_OFFSET_FILE_STATE],usErreur );
	}

return(usErreur);
}


USHORT UTWInitSeqChargementNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
BYTE   byUTWError;
UCHAR  acFileName[MAX_PATH+1];

	/* le PDU est organisé comme suit :
	UTW_PDU_OFFSET_FILE_TYPE			1    
	UTW_PDU_OFFSET_MODULE_TYPE			2    
	UTW_PDU_OFFSET_MODULE_NUMBER		4    
	UTW_PDU_OFFSET_RING_SIZE			5    
	UTW_PDU_OFFSET_PROGRAM_NUMBER		2    
	UTW_PDU_OFFSET_EXTENSION			9    
	UTW_PDU_OFFSET_FILE_NAME_SIZE		10   
	UTW_PDU_OFFSET_FILE_NAME			11   abyPdu[UTW_PDU_OFFSET_FILE_STATE] == (BYTE)byUTWError
	*/

	// y-a-t-il un transfert en cours ?
	if(!pNUMServerFile)
	{
		// non, ok, on bosse..

		// on forme un nom de fichier avec tout ça...
		sprintf(acFileName,UTW_FORMAT_NAME_FILE_SERVER,UTW_PATH_SIMUL_NUM,
			(USHORT)abyPdu[UTW_PDU_OFFSET_FILE_TYPE],
			(USHORT)abyPdu[UTW_PDU_OFFSET_MODULE_TYPE],
			(USHORT)abyPdu[UTW_PDU_OFFSET_MODULE_NUMBER],
			(USHORT)abyPdu[UTW_PDU_OFFSET_RING_SIZE],
		(ULONG)(abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER] * 65536 +
				abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER+1] * 256 +
				abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER+2]),
			(USHORT)abyPdu[UTW_PDU_OFFSET_EXTENSION],
			(USHORT)abyPdu[UTW_PDU_OFFSET_FILE_NAME_SIZE],
			&abyPdu[UTW_PDU_OFFSET_FILE_NAME]);

		pNUMServerFile = fopen(acFileName,"wt");

		if(pNUMServerFile)
		{
			// le premier segment attendu sera le 1..
			usNUMServerCourantSegment = 1 ;
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\nSequence initialisation OK file <%s>",acFileName);
			
			// mémoriser l'instant de départ.
			ulStartServerFile = GetTickCount();
			
			byUTWError = DEVIO_OK ;
			usErreur = DEVIO_OK ;
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"\nSequence initialisation NOK : file <%s> exist ?",acFileName);
			byUTWError = UTW_ERROR_FILE_EXIST ;
			usErreur = DEVIO_ERROR_OPEN ;

		}
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\nSequence initialisation NOK : Load/Unload in process  !");
	
		if((ulStartServerFile - GetTickCount() ) > MAX_TIME_LOAD_IN_PROCESS )
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"\nAbort Sequence Load/Unload in process  ");
			fclose(pNUMServerFile);
			pNUMServerFile = NULL ;
		}
		
		byUTWError = UTW_ERROR_FILE_INPROCESSLOAD;
		usErreur = DEVIO_NOT_AVAILABLE;
	}

	// la requête contient en terme de données 
	//  l'état :
	//  0 = requête exécutée.
	//  1 = fichier déjà existant
	//  2 = autre chargement ou modification de programme en cours
	//  3 = place mémoire inférieure à 128 octest
	//  10 = la CN n'est pas en état RAZ
	//  11 = numéro de programme incohérnt ou taille buffer ppp incorrecte
	//  21 = type de fichier non reconnu
	//  28 = erreur système
	abyPdu[UTW_PDU_OFFSET_FILE_STATE - UTW_PDU_OFFSET_DATA_RESPONSE] = byUTWError ;
	DevIOScreenMsg(DEVIO_SCR_YELLOW,"\nSequence initialisation Return code %u :",(USHORT)byUTWError);

	// la réponse contient un octet de données (code réponse et erreur)
	*pusLenPDU = 1 ;

return(usErreur);
}


USHORT UTWInitSeqChargement(PSZ pszEquipmentAdr,
							UTW_REQ_ACCES byService, 
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							PUSHORT pusLenDataPdu,
							USHORT usAddressObjectMin,
							USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;

	// traitement des lecture de bits internes en fonction CLIENT ou SERVEUR
	// entre DEVIO et des stations UNI-TE sur le réseau de communication.

	switch(byService)		
	{
	// DEVIO est client UNI-TE...

	case UTW_DEVIO_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nDevio query file load sequence initialisation");
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		usErreur = UTWInitSeqChargementDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nNet response file load sequence initialisation");
		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWInitSeqChargementNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,*pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nNet query file load sequence initialisation");
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWInitSeqChargementNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}