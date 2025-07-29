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


USHORT UTWEcritureSeqDechargementDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PUSHORT pusNumSegment;
PDEVIO_SRV_FILE psSrvFile;

	psSrvFile = (PDEVIO_SRV_FILE)psSrvDevIO;
	
	// on teste si le fichier est toujours en demande de transfert : l'application peut
	// faire un ABORT à tout instant
	if(UTWFileIsInProcess(psSrvFile->sHeader.aucChannelInterface,
							psSrvFile->sHeader.aucChannelAddress, 
							psSrvFile->aucEquipmentAddress,
							0))
	{

		// la requête contient dans son champ  <data_liaison> :
		// Numéro du segment	(word)  : premier record = 1 et incrémenté par suite
		pusNumSegment = (PUSHORT)abyPdu ;
		*pusNumSegment = (USHORT)psSrvFile->sFile.ulPositionHigh ;
		psSrvFile->sFile.ulPositionHigh += 1 ;
		*pusLenDataPdu = 2 ; // un word
		usErreur = DEVIO_BUSY ;
	}
	else
	{
		// le transfert sur cet équipement a été interrompu depuis.
		usErreur = DEVIO_OK ; // pas d'erreur en soit... tout sera acquitté

		DevIOScreenMsg(DEVIO_SCR_RED,"\n Write file UNLOAD error 4 <%s> <%s> ! ",
											psSrvFile->sFile.aucDirFileSource,
											psSrvFile->sFile.aucDirFileEquipment);

		// on envoie la requête de fin de transfert
		//UTWFinTransfert(usLength,usPriority,psSrvFile,DEVIO_TASK_STOP,usErreur);
		//%MODIF
		UTWFinTransfert(usLength,usPriority,psSrvFile,DEVIO_OK,usErreur);
	}

return(usErreur);
}


USHORT UTWEcritureSeqDechargementNetResponse(
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							USHORT usLenPDU)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PDEVIO_SRV_FILE psSrvFile;
DEVIOIEDLLSENDRECEIVE  sSend;
UTWPDU sPDUInfosTelechargement;
FILE *pFile ;
PUSHORT pusNumSegment, pusLenSegment;
INT iFileType;
DOUBLE dPourcent;
INT iTailleTransmise,iCmpBytesWrite;
PBYTE pbyDataSegment;
struct   stat sStatFile;
USHORT usNoFile;

	psSrvFile = (PDEVIO_SRV_FILE)psSrvDevIO;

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
	sSend.usRid = usRid;
	sSend.usLength = usLength ;
	sSend.usPriority = usPriority;

	// mise à zéro par défaut
	memset(sSend.aucPDU,0,sizeof(sSend.aucPDU));

	// catégorie prise par l'IE. par défaut APPLICATION_EXTERNE (superviseur)
	// modifiable par les arguments de l'IE
	sSend.aucPDU[UTW_PDU_OFFSET_CATEGORIE] = sUTW.byCategorie;		
	sSend.usPDULen = 0 ;

	// la réponse est parvenue : on décode et on acquitte le serveur DEVIO ou 
	// on poursuit le transfert

	// Réponse positive ou négative ?
	if(abyPdu[UTW_PDU_OFFSET_CODE_RESPONSE] == sPDUInfos.byCodeRespAck)
	{

		// la requête contient dans son champ  <data_liaison> :
		// Etat		(byte)		: état du transfert
		// Numéro du segment	(word)  : premier record = 1 et incrémenté par suite
		// longueur du segment	(word)	: (nombre de donnée maxi 122) 
		// data du record		(X byte)  122 byte maxi = record	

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

		pFile = UTWOpenFileWrite(psSrvFile,iFileType);


		if(pFile)
		{
			fseek(pFile,0, SEEK_END);

      		usNoFile	= _fileno(pFile);
      		usErreur	= fstat(usNoFile,&sStatFile);

			// position High compte le numéro du segment (= un enregistrement) à transmettre 
			// position Low contient la taille paramétre de la longeur d'une ligne (cf InitSegchargement)
			iTailleTransmise = sStatFile.st_size ;

			// TAILLE TRANSFEREE EN COURS
			UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_CURRENT_SIZE_TRANSMIT,
									iTailleTransmise,DEVIO_OK,NULL);			


			// la requête contient en terme de données 
			//  l'état :
			//  0 = requête exécutée.
			//  4 = pas de déchargement en cours
			//  15 = requête exécutée, plus de données, fermeture automatqiue du fichier.
			//  20 = autre décjhargement en cours, erreur émetteur
			//  25 = erreur de séquencement
			//  28 = erreur système
			
			if(abyPdu[UTW_PDU_OFFSET_FILE_STATE] == DEVIO_OK && psSrvFile->sFile.ulSize != 0xFFFFFFFF)
			{
				// il reste des données à venir....
				
				// est-ce le segment atendu ?
				pusNumSegment = (PUSHORT)(&abyPdu[UTW_PDU_OFFSET_FILE_STATE+1]);

				if(*pusNumSegment == psSrvFile->sFile.ulPositionHigh-1)
				{
					// la longeur du segment est derière le numéro de 
					pusLenSegment = pusNumSegment + 1 ;
					// les données sont derrière la longeur du segment
					pbyDataSegment = (PBYTE)(pusLenSegment + 1 );

					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Response Write file UNLOAD sequence OK <%s> <%s> ! ",
											psSrvFile->sFile.aucDirFileSource,
											psSrvFile->sFile.aucDirFileEquipment);
				
					psSrvFile->sFile.ulPositionLow = *pusLenSegment;

					// on lit un segment (taille dans low)
					iCmpBytesWrite = fwrite(pbyDataSegment,1,*pusLenSegment,pFile);

					if(iCmpBytesWrite)
					{
						DevIOScreenMsg(DEVIO_SCR_BLACK,
							"\n Write file UNLOAD segment %u Len %u <%s> <%s> size %lu ! ",
												*pusNumSegment,iCmpBytesWrite,
												psSrvFile->sFile.aucDirFileSource,
												psSrvFile->sFile.aucDirFileEquipment,
												iTailleTransmise);

						// POURCENTAGE de transfert effectué inconnu..
						dPourcent = 0.0 ;
								
						UTWSetValueDoubleInBlocFile(psSrvFile,UTW_PREFIXE_ADR_POURCENT_FILE_LOAD,
													dPourcent,DEVIO_NOT_SUPPORTED,NULL);	

						// Ligne en cours de transfert
						UTWSetValueArrayInBlocFile(psSrvFile,UTW_PREFIXE_ADR_CURRENT_LINE,
												iCmpBytesWrite,pbyDataSegment,DEVIO_OK,NULL);

						// transmettre les variables associées de manière non sollicitées.
						UTWServiceSendUnsollicitedDevIOAllFileData(usLength,usPriority,
												psSrvFile,usErreur);
						
						// transfert en cours
						usErreur = DEVIO_BUSY;
					}

					sSend.byCodeRequete = sPDUInfos.byCodeRequete ;
					sSend.aucPDU[UTW_PDU_OFFSET_REQUETE]	= UTW_REQ_UNLOAD_SEG ;
					sSend.byCodeRequete = UTW_REQ_UNLOAD_SEG ;

					// obtenir les infos sur la requêtes de téléchargement de segments
					usErreur = UTWCodeCategorie2InfosPDU(UTW_REQ_UNLOAD_SEG, //code req transfert segment
														sUTW.byCategorie, 
														&sPDUInfosTelechargement);
					if(!usErreur)
					{
						// appel à la fonction d'encodage chargement de segment
						usErreur = UTWEcritureSeqDechargement("",					
										UTW_DEVIO_QUERY,
										usRid, usLength, usPriority,
										sPDUInfosTelechargement,
										psSrvDevIO,
										&(sSend.aucPDU[UTW_PDU_OFFSET_DATA_QUERY]),
										&sSend.usPDULen, // attention seule la longeur des <data> est retournée
										0, // pas d'adresse min et max.
										0);

						if(usErreur == DEVIO_BUSY)
						{
							// Le transfert de fichier se poursuit : soit en cour de segment, soit en terme de
							// PDU de fin de transfert.. DEVIO n'est pas acquitté maintenant
							sSend.usPDULen += 2 ; // pour le code requête et la catégorie.
							sSend.bResponse = TRUE ; //  c'est  émission suite à un dialogue

							// emettre la requête à la couche inférieure
							sUTW.UTWSend(&sSend);

							// le transfert se poursuit.......
							usErreur = DEVIO_BUSY;
						}
					}
				}
				else
				{
					usErreur = DEVIO_DATA_ERROR ;
				}
			}

			//* Fermeture automatique du fichier
			// on emet pas de requete de fermeture!!
			else if(abyPdu[UTW_PDU_OFFSET_FILE_STATE] == UTW_NOERROR_FILE_ENDED)
			{
				// est-ce le segment atendu ?
				pusNumSegment = (PUSHORT)(&abyPdu[UTW_PDU_OFFSET_FILE_STATE+1]);

				if(*pusNumSegment == psSrvFile->sFile.ulPositionHigh-1)
				{
					// la longeur du segment est derière le numéro de 
					pusLenSegment = pusNumSegment + 1 ;
					// les données sont derrière la longeur du segment
					pbyDataSegment = (PBYTE)(pusLenSegment + 1 );

					DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Response Write file UNLOAD sequence OK <%s> <%s> ! ",
											psSrvFile->sFile.aucDirFileSource,
											psSrvFile->sFile.aucDirFileEquipment);
				
					psSrvFile->sFile.ulPositionLow = *pusLenSegment;

					// on lit un segment (taille dans low)
					iCmpBytesWrite = fwrite(pbyDataSegment,1,*pusLenSegment,pFile);

					if(iCmpBytesWrite)
					{
						DevIOScreenMsg(DEVIO_SCR_BLACK,
							"\n LAST Write file UNLOAD segment %u Len %u <%s> <%s> size %lu ! ",
												*pusNumSegment,iCmpBytesWrite,
												psSrvFile->sFile.aucDirFileSource,
												psSrvFile->sFile.aucDirFileEquipment,
												iTailleTransmise);

						// POURCENTAGE de transfert effectué inconnu..
						dPourcent = 100.00;

						UTWSetValueDoubleInBlocFile(psSrvFile,UTW_PREFIXE_ADR_POURCENT_FILE_LOAD,
													dPourcent,DEVIO_OK,NULL);
						// Ligne en cours de transfert
						UTWSetValueArrayInBlocFile(psSrvFile,UTW_PREFIXE_ADR_CURRENT_LINE,
												iCmpBytesWrite,pbyDataSegment,DEVIO_OK,NULL);

						usErreur = DEVIO_OK;
						UTWFinTransfert(usLength,usPriority,psSrvFile,DEVIO_OK, usErreur);

/*
						// transmettre les variables associées de manière non sollicitées.
						UTWServiceSendUnsollicitedDevIOAllFileData(usLength,usPriority,
												psSrvFile,usErreur);
						
						// transfert en cours
						usErreur = DEVIO_BUSY;
*/
					}
				}
			}
			//Abort
			else if(psSrvFile->sFile.ulSize == 0xFFFFFFFF)
			{
				// tout est transmis.. on envoie le PDU de Fin
				sSend.byCodeRequete =  UTW_REQ_UNLOAD_END;
				sSend.aucPDU[UTW_PDU_OFFSET_REQUETE]	= UTW_REQ_UNLOAD_END ;

				// obtenir les infos sur la requêtes de téléchargement de segments
				usErreur = UTWCodeCategorie2InfosPDU(UTW_REQ_LOAD_END, //code req transfert segment
													sUTW.byCategorie, 
													&sPDUInfosTelechargement);
				if(!usErreur)
				{
					// Le transfert de fichier se poursuit : soit en cour de segment, soit en terme de
					// PDU de fin de transfert.. DEVIO n'est pas acquitté maintenant
					sSend.usPDULen = 2 ; // pour le code requête et la catégorie.
					sSend.bResponse = TRUE ; //  c'est  émission suite à un dialogue issue du réseau

					// emettre la requête à la couche inférieure
					sUTW.UTWSend(&sSend);

					// le transfert se poursuit.......
					usErreur = DEVIO_OK;
				}
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\n Response Write file error 2 <%s> <%s> ! ",
												psSrvFile->sFile.aucDirFileSource,
												psSrvFile->sFile.aucDirFileEquipment);

				usErreur = DEVIO_ACCES_DENIED ;
				// on envoie la requête de fin de transfert
				 //UTWFinTransfert(usLength,usPriority,psSrvFile,DEVIO_TASK_STOP, usErreur);
				//%MODIF
				UTWFinTransfert(usLength,usPriority,psSrvFile,abyPdu[UTW_PDU_OFFSET_FILE_STATE], usErreur);
			}

		fclose(pFile);
		}
	}
	else
	{
		usErreur = DEVIO_ACCES_DENIED ;

		DevIOScreenMsg(DEVIO_SCR_RED,"\n Response Write file error 3 <%s> <%s> ! ",
											psSrvFile->sFile.aucDirFileSource,
											psSrvFile->sFile.aucDirFileEquipment);

		// on envoie la requête de fin de transfert
		//UTWFinTransfert(usLength,usPriority,psSrvFile,DEVIO_TASK_STOP, usErreur);

		//%MODIF
		UTWFinTransfert(usLength,usPriority,psSrvFile,abyPdu[UTW_PDU_OFFSET_FILE_STATE], usErreur);

	}

return(usErreur);
}


USHORT UTWEcritureSeqDechargementNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT  usErreur = DEVIO_NOT_SUPPORTED;
PUSHORT pusNumSegment,pusLenSegment;
PBYTE   pbyDataSegment;
INT		iCmpRead;
PBYTE	pbyState = NULL;

	// y-a-t-il un transfert en cours ?
	if(pNUMServerFile)
	{
		// oui donc on décharge... car on a accepter avant l'ouverture
		
		// la requête reçue contient dans son champ  <data_liaison> :
		// Numéro du segment	(word)  : premier record = 1 et incrémenté par suite

		// la requête émise contient dans son champ  <data_liaison> :
		// Etat		(byte)		: état du transfert
		// Numéro du segment	(word)  : premier record = 1 et incrémenté par suite
		// longueur du segment	(word)	: (nombre de donnée maxi 122) 
		// data du record		(X byte)  122 byte maxi = record	

		// ok on sait ou l'on en est et on renseigne les valeurs
		pusNumSegment	= (PUSHORT)abyPdu;
		pbyState = abyPdu ;

		if(usNUMServerCourantSegment ==  *pusNumSegment)
		{
			pusNumSegment	= (PUSHORT)(pbyState + 1 ) ;
			*pusNumSegment = usNUMServerCourantSegment;
			
			// prochain segment
			usNUMServerCourantSegment += 1 ;

			// derriere la longeur du segment 
			pusLenSegment	= pusNumSegment + 1 ;
			// derriere le record..	
			pbyDataSegment = (PBYTE)(pusLenSegment + 1);

			// on lit un segment (taille dans low)
			iCmpRead = fread(pbyDataSegment,1,UTW_PDU_FILE_MAX_LINE,pNUMServerFile);

			*pusLenSegment = (USHORT)iCmpRead ;

			if(iCmpRead > 0 )
			{
				// mémoriser l'instant d'accès
				ulStartServerFile = GetTickCount();

				DevIOScreenMsg(DEVIO_SCR_BLACK,"\nFile Read Segment %u Len %u OK  !!",
													*pusNumSegment, iCmpRead);
				*pbyState = DEVIO_OK ;
				usErreur = DEVIO_OK ;
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\nFile Write Segment %u Len %u  END FILE !!",
													*pusNumSegment, iCmpRead);

				*pbyState = UTW_NOERROR_FILE_ENDED; 
				usErreur = DEVIO_OK;
			}
		}
		else
		{	
			DevIOScreenMsg(DEVIO_SCR_RED,"\nFile Write Sequence NOK : Segment %u ?= %u error ",
												usNUMServerCourantSegment,*pusNumSegment);
			*pbyState = UTW_ERROR_FILE_PRG_PPP; 
			usErreur = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"File Write Sequence NOK : No file open !!");
		usErreur = DEVIO_ERROR_OPEN;
	}

	DevIOScreenMsg(DEVIO_SCR_YELLOW,"\n File Write Sequence  Return code %u :",(USHORT)*pbyState);

	// la réponse contient un byte et deux word et <data> donnée (code erreur de chargement)
	*pusLenPDU = UTW_PDU_FILE_MAX_LINE + 5 ;

return(usErreur);
}


USHORT UTWEcritureSeqDechargement(PSZ pszEquipmentAdr,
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
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		 usErreur = UTWEcritureSeqDechargementDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax);
		break;
	case UTW_NET_RESPONSE:
		// réponse formulée par une station à la question de DEVIO.
		 usErreur = UTWEcritureSeqDechargementNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,*pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		 usErreur = UTWEcritureSeqDechargementNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}