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



USHORT UTWDeleteProgMemNumDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_OK;
PDEVIO_SRV_FILE psSrvFile;
INT iModuleType,iModuleNumber,iNumProgramme,iGroupeAxe;
PINT piRingSize;
INT iMaxLineSize;
CHAR	achFileLine[UTW_FILE_MAX_LINE+1];
INT		iFileType;
PBYTE	pbyNumProgram,pbyiNumProgram;

	*pusLenDataPdu = 0 ;

	// Ouverture d'une séquence de suppression de programme mémoire de la NUM
	psSrvFile = (PDEVIO_SRV_FILE)psSrvDevIO;

	// les fichiers sont des entités de type FILE auquelles sont associés de manière optionnels 
	// un ensemble d'entités standardisées configurées en bloc :
	// ces entités fonctionnelles sont banalisées toutes CN confondues. Elles permettent le "suivi" 
	// et le "contrôle" du téléchargement d'un fichier.
		
	*pusLenDataPdu	= 0 ; // pas d'octet de données par défaut

	if(!usErreur)
	{

		// la requête contient les données suivantes dans son champ  <data_liaison> :
		
		// COMPLEMENT_CODE_REQUËTE (byte) =  0x46
		// TYPE-FICHIER	(byte)
		//				 06 : binaires automates assembleur, langage C, Ficiers textes (dépend de l'automate)		
		//				 07 : binaire automate lader, langage C, fichier textes (dépend de l'automate)
		//			     0x41 :langage C, (dépend de l'automate)
		//			     0x61 :fichier texte, (dépend de l'automate)
		//				 0x12 : Programme pièce pour stockage mémoire

		//  COMPLEMENT_1 (byte) : 
		//  COMPLEMENT_2 (byte) :
		//  COMPLEMENT_3 (byte) :
		//				Dépend du TYPE_FICHIER :
		//				 si 06 : 
		//							COMPLEMENT_1 = COMPLEMENT_2 = COMPLEMENT_3 = 0			
		//				 si 07 : 
		//							COMPLEMENT_1 :  1= %TSi ,   2=%TFi,		3=%SPi,		4=%THi,		5=%INI	16=tous les modules ladder et C
		//							COMPLEMENT_2 :  0
		//							COMPLEMENT_3 :  0<=i<=4     0<=i<=15	0<=i<=255	0<=i<=15	0		0
		//			     si 0x41 : non significatif
		//			     si 0x61 : non significatif
		//				 si 0x12 : numéro de programme indexé par le groupe d'axes
		//				 	
		//	 COMPLEMENT_4  (long word)	: 
		//				Dépend du TYPE_FICHIER :
		//				6,7, 41,61	:	noms significatif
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

			if(!usErreur)
			{
				// le dernier champs des infos complémentaire n'est pas significatif en déchargement
				iMaxLineSize = 0 ;
				usErreur = DEVIO_OK ;
			}

			if(!usErreur && (iFileType == UTW_FILE_DNC_MEM ))
			{
				// y a-t il une valeur dans le bloc associée au numéro de programme
				usErreur = UTWGetValueIntInBlocFile(psSrvFile,
												UTW_PREFIXE_PARAM_FILE_ADRESS, 
												&iNumProgramme,NULL,NULL);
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
				
				if(!usErreur)
				{	
					// on y va, on encode la requête de manière cohérente, en fontction des 
					// possibilités...
					// le PDU est par défaut à 0 pour tout ces octets : on ne complète donc
					// que les champs significatifs...
					
					
					// Attention + 1 car il y a un code COMPLEMENT REQUETE
					abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER] = UTW_REQ_DEL_COMPLEMENT_REQUEST ; // code complément requête
					abyPdu[UTW_PDU_OFFSET_FILE_TYPE+1] = (BYTE)iFileType;	// type de fichier 2,3,,6,7,

					switch(iFileType)	// le type ne peut as être en mode PASSANT !!! (PASS)
					{
					case	UTW_FILE_BIN_ASM			:
						//  les octets informations restent à zéro
						// les octets extension et nom fichier également
						// Attention + 1 car il y a un code COMPLEMENT REQUETE
						
						// INTEL
						// piNumProgram = (PINT)&abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER+1] ;
						//*piNumProgram  =  iNumProgramme ;
						
						// MOTOROLA
						pbyNumProgram = &abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER+1];
						pbyiNumProgram = (PBYTE)&iNumProgramme ;

							// INTEL
							pbyNumProgram[0] =  pbyiNumProgram[0]  ;
							pbyNumProgram[1] =  pbyiNumProgram[1]  ;
							pbyNumProgram[2] =  pbyiNumProgram[2]  ;

						piRingSize = (PINT)&abyPdu[UTW_PDU_OFFSET_RING_SIZE+1] ;
						piRingSize = 0 ; // pour remettre l'octet 5 à 0..
						*pusLenDataPdu = 5; // un long mot + COMPLEMENT
						break;
					case	UTW_FILE_C_LANGAGE			:
					case	UTW_FILE_TEXT				:
						// Attention + 1 car il y a un code COMPLEMENT REQUETE
						//piNumProgram = (PINT)&abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER+1] ;
						//*piNumProgram =  iNumProgramme ;

						// MOTOROLA
						pbyNumProgram = &abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER+1];
						pbyiNumProgram = (PBYTE)&iNumProgramme ;

							// INTEL
							pbyNumProgram[0] =  pbyiNumProgram[0]  ;
							pbyNumProgram[1] =  pbyiNumProgram[1]  ;
							pbyNumProgram[2] =  pbyiNumProgram[2]  ;

						piRingSize = (PINT)&abyPdu[UTW_PDU_OFFSET_RING_SIZE+1] ;
						piRingSize = 0 ; // pour remettre l'octet 5 à 0..
						//  les octets informations restent à zéro
						abyPdu[UTW_PDU_OFFSET_EXTENSION+1] = TRUE ;
						// taille du nom de fichier
						abyPdu[UTW_PDU_OFFSET_FILE_NAME_SIZE+1] = 
								(BYTE)(min(UTW_PDU_MAX_SIZE_FILE_NAME,
								strlen(psSrvFile->sFile.aucDirFileEquipment)));
						strncpy(&abyPdu[UTW_PDU_OFFSET_FILE_NAME+1],
									psSrvFile->sFile.aucDirFileEquipment,
									UTW_PDU_MAX_SIZE_FILE_NAME) ;
						*pusLenDataPdu = 6 + abyPdu[UTW_PDU_OFFSET_FILE_NAME_SIZE+1] ;//  un long mot + extension + taille nom fichier
						break;
					case	UTW_FILE_BIN_LADDER			:
						// Attention + 1 car il y a un code COMPLEMENT REQUETE
						abyPdu[UTW_PDU_OFFSET_MODULE_TYPE+1] = (BYTE)iModuleType; // type module
						abyPdu[UTW_PDU_OFFSET_MODULE_NUMBER+1] = (BYTE)iModuleNumber; // numéro de module 
						*pusLenDataPdu = 5; // un long mot  + COMPLEMENT
						break;
					case	UTW_FILE_DNC_MEM			:
						// Attention + 1 car il y a un code COMPLEMENT REQUETE
						//piNumProgram = (PINT)&abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER+1] ;
						//*piNumProgram =  iNumProgramme ;

						// MOTOROLA ou INTEL
						pbyNumProgram = &abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER+1];
						pbyiNumProgram = (PBYTE)&iNumProgramme ;
						
							// INTEL
							pbyNumProgram[0] =  pbyiNumProgram[0]  ;
							pbyNumProgram[1] =  pbyiNumProgram[1]  ;
							pbyNumProgram[2] =  pbyiNumProgram[2]  ;

						piRingSize = (PINT)&abyPdu[UTW_PDU_OFFSET_RING_SIZE+1] ;
						*piRingSize = 0 ; // pour remettre l'octet 5 à 0..
						*pusLenDataPdu = 5; // un long mot + COMPLEMENT
						break;
					default :
						usErreur = DEVIO_BAD_PARAMETERS;
						break;
					}

					if(!usErreur)
					{
						// on prépare le DELETE
						
						// numéro de segment = 0..
						psSrvFile->sFile.ulPositionHigh =0  ;
						// on mémorise la taille d'une ligne à lire = 0
						psSrvFile->sFile.ulPositionLow = 0 ;

						// on positionne les variables du bloc associé :
						// ETAT = on démarre
						UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_STATE,0,DEVIO_OK,NULL);
						// DELETE EN COURS
						UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_IN_PROCESS,TRUE,DEVIO_OK,NULL);			
						// POURCENTAGE
						UTWSetValueDoubleInBlocFile(psSrvFile,UTW_PREFIXE_ADR_POURCENT_FILE_LOAD,0.0,DEVIO_OK,NULL);	
						// TAILLE FICHIER
						UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_FILE_SIZE,0,DEVIO_OK,NULL);			
		
						// on lit une ligne pour l'affichage
						memset(achFileLine,0,sizeof(achFileLine));

						UTWSetValueArrayInBlocFile(psSrvFile,UTW_PREFIXE_ADR_CURRENT_LINE,
												   iMaxLineSize,achFileLine,DEVIO_OK,NULL);
						
						// transmettre les variables associées de manière non sollicitées.
						UTWServiceSendUnsollicitedDevIOAllFileData(
										usLength,usPriority,psSrvFile,usErreur);
		
						DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Delete file <%s> <%s> ! ",
											psSrvFile->sFile.aucDirFileSource,
											psSrvFile->sFile.aucDirFileEquipment);
									
						// le delete est lancé 
						usErreur = DEVIO_OK;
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


USHORT UTWDeleteProgMemNumNetResponse(
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							USHORT usLenPDU)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PDEVIO_SRV_FILE psSrvFile;

	psSrvFile = (PDEVIO_SRV_FILE)psSrvDevIO;

	// la réponse est parvenue : on décode et on acquitte le serveur DEVIO
	
	// Réponse positive ou négative ?
	if(abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE] == sPDUInfos.byCodeRespAck)
	{
		// la requête contient en terme de données 
		// COMPLEMENT_CODE_RESPONSE (byte) =  0x76
		//  l'état (byte):
		//  0 = requête exécutée.
		//  2 = requête rejetée, manipulation dans la zone programme
		//  5 = requête rejetée, fichier inexsistant
		//  10 = Requête rejetée, programme ou sous-programme en cous d'exécution
		//		 Etat automate incompatible avec une destruction de fichier.	

		if(abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE+1] == UTW_REQ_DEL_COMPLEMENT_RESPONSE)
		{
			// Attention + 1 car il y a un code COMPLEMENT RESPONSE
			/*UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_STATE,
								abyPdu[UTW_PDU_OFFSET_FILE_STATE+1],DEVIO_OK,NULL);*/
			// %MODIF	
			// Attention + 1 car il y a un code COMPLEMENT RESPONSE
			UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_STATE,
								abyPdu[UTW_PDU_OFFSET_FILE_STATE],DEVIO_OK,NULL);			

			usErreur = DEVIO_OK ;			
		}
		else
		{
			/*// Attention + 1 car il y a un code COMPLEMENT RESPONSE
			UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_STATE,
								abyPdu[UTW_PDU_OFFSET_FILE_STATE+1],DEVIO_ACCES_DENIED,NULL);*/

			// %MODIF	
			// Attention + 1 car il y a un code COMPLEMENT RESPONSE
			UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_STATE,
								abyPdu[UTW_PDU_OFFSET_FILE_STATE],DEVIO_ACCES_DENIED,NULL);			


			usErreur = DEVIO_ACCES_DENIED ;
		}
	}
	else
	{
		/*UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_STATE,
								abyPdu[UTW_PDU_OFFSET_FILE_STATE+1],DEVIO_ACCES_DENIED,NULL);*/
		 // %MODIF	
		 // Attention + 1 car il y a un code COMPLEMENT RESPONSE
		 UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_STATE,
					 		abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE],DEVIO_ACCES_DENIED,NULL);			

		usErreur = DEVIO_ACCES_DENIED ;
	}

	// DELETE EN COURS
	UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_IN_PROCESS,FALSE,DEVIO_OK,NULL);			

return(usErreur);
}


USHORT UTWDeleteProgMemNumNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
BYTE   byUTWError;
UCHAR  acFileName[MAX_PATH+1];
BOOL bSucess;


	// on forme un nom de fichier avec tout ça...

	// Attention + 1 car il y a un code COMPLEMENT REPONSE
	sprintf(acFileName,UTW_FORMAT_NAME_FILE_SERVER,UTW_PATH_SIMUL_NUM,
		(USHORT)abyPdu[UTW_PDU_OFFSET_FILE_TYPE+1],
		(USHORT)abyPdu[UTW_PDU_OFFSET_MODULE_TYPE+1],
		(USHORT)abyPdu[UTW_PDU_OFFSET_MODULE_NUMBER+1],
		(USHORT)abyPdu[UTW_PDU_OFFSET_RING_SIZE+1],
		(ULONG)(abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER+1] * 65536 +
				abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER+2] * 256 +
				abyPdu[UTW_PDU_OFFSET_PROGRAM_NUMBER+3]),
		(USHORT)abyPdu[UTW_PDU_OFFSET_EXTENSION+1],
		(USHORT)abyPdu[UTW_PDU_OFFSET_FILE_NAME_SIZE+1],
		&abyPdu[UTW_PDU_OFFSET_FILE_NAME+1]);

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nDevio query DELETE file <%s>",acFileName);

	bSucess = DeleteFile(acFileName);

	if(bSucess)
	{
		byUTWError = DEVIO_OK ;
		usErreur = DEVIO_OK ;
	}
	else
	{
		usErreur = DEVIO_ERROR_OPEN ;
		byUTWError = UTW_ERROR_FILE_NOT_EXISTING;
	}

		// la requête contient en terme de données 
		// COMPLEMENT_CODE_RESPONSE (byte) =  0x76
		//  l'état (byte):
		//  0 = requête exécutée.
		//  2 = requête rejetée, manipulation dans la zone programme
		//  5 = requête rejetée, fichier inexsistant
		//  10 = Requête rejetée, programme ou sous-programme en cous d'exécution
		//		 Etat automate incompatible avec une destruction de fichier.	


	// Attention + 1 car il y a un code COMPLEMENT REPONSE
	abyPdu[UTW_PDU_OFFSET_FILE_STATE - UTW_PDU_OFFSET_DATA_RESPONSE] = UTW_REQ_DEL_COMPLEMENT_RESPONSE;
	abyPdu[UTW_PDU_OFFSET_FILE_STATE - UTW_PDU_OFFSET_DATA_RESPONSE+1] = byUTWError ;
	DevIOScreenMsg(DEVIO_SCR_YELLOW,"\nDELETE FILE return code %u :",(USHORT)byUTWError);

	// la réponse contient un octet de données (code réponse et erreur)
	*pusLenPDU = 2 ;

return(usErreur);
}


USHORT UTWDeleteProgMemNum(PSZ pszEquipmentAdr,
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
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nDevio query DELETE file ");
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		usErreur = UTWDeleteProgMemNumDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nNet response DELETE file");
		// réponse formulée par une station à la question de DEVIO.
		usErreur = UTWDeleteProgMemNumNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,*pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\nNet query DELETE file");
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		usErreur = UTWDeleteProgMemNumNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}