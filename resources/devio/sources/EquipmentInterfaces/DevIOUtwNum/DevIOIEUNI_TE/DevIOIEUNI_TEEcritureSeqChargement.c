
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

#include "DevIOCreateThread.h"
#include "DevIO.h"
#include "DevIOKit.h"

#include "DevIOIEDLLUtw.h"
#include "DevIOIEDLLUtwMasterSlave.h"
#include "DevIOIEUtwAddress.h"

#include "DevIOIEUniTe.h"

HANDLE G_hThreadDevIOQuery;

typedef struct _ThDEVIOQUERY
{
	UTW_REQ_ACCES byService;
	USHORT usRid;
	USHORT usLength;
	USHORT usPriority;
	UTWPDU sPDUInfos;
	PDEVIO_SRV_HEADER psSrvDevIO;
	DEVIOIEDLLSENDRECEIVE  sSend;
}TH_DEVIO_QUERY, *PTH_DEVIO_QUERY;

TH_DEVIO_QUERY stThreadDevIOQuery;

DWORD WINAPI ThreadDevIOQuery(PTH_DEVIO_QUERY pstThreadDevIOQuery)
{
HANDLE hThread;
USHORT usErreur = DEVIO_OK;

	hThread = G_hThreadDevIOQuery;

	Sleep(5000);
	
	// appel à la fonction d'encodage chargement de segment
	usErreur = UTWEcritureSeqChargement("",					
						pstThreadDevIOQuery->byService,
						pstThreadDevIOQuery->usRid, pstThreadDevIOQuery->usLength, 
						pstThreadDevIOQuery->usPriority,
						pstThreadDevIOQuery->sPDUInfos,
						pstThreadDevIOQuery->psSrvDevIO,
						&pstThreadDevIOQuery->sSend.aucPDU[UTW_PDU_OFFSET_DATA_QUERY],
						&pstThreadDevIOQuery->sSend.usPDULen, // attention seule la longeur des <data> est retournée
						0, // pas d'adresse min et max.
						0,
						TRUE); //mode Passant

	if(usErreur == DEVIO_BUSY)
	{
		// Le transfert de fichier se poursuit : soit en cour de segment, soit en terme de
		// PDU de fin de transfert.. DEVIO n'est pas acquitté maintenant
		pstThreadDevIOQuery->sSend.usPDULen += 2 ; // pour le code requête et la catégorie.
		pstThreadDevIOQuery->sSend.bResponse = TRUE ; //  c'est  émission suite à un dialogue

		// emettre la requête à la couche inférieure
		sUTW.UTWSend(&pstThreadDevIOQuery->sSend);
	}

	CloseHandle(hThread);

	return 0;
}


// Fin de transfert normal ou anormal
USHORT UTWFinTransfert(USHORT usLength, USHORT usPriority, PDEVIO_SRV_FILE psSrvFile,USHORT usTransfertState, USHORT usObjectState)
{
USHORT usErreur;
USHORT usObjectNumber;
DEVIO_SRV_FILE sDevioUnsolDataFile;

	memset(&sDevioUnsolDataFile, 0, sizeof(DEVIO_SRV_FILE));

	// Abandon du transfert ou arrêt normal
	UTWUnregisterFileInProcess(psSrvFile->sHeader.aucChannelInterface,
								psSrvFile->sHeader.aucChannelAddress,
								psSrvFile->aucEquipmentAddress);
	//%%MODIF
	// ETAT du TRANSFERT = 
	usErreur = UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_STATE,(INT)usTransfertState,
							  	DEVIO_OK, &usObjectNumber);//DEVIO_OK,NULL);usObjectState

	if (usErreur == DEVIO_OK)
		UTWServiceSendUnsollicitedDevIOOneFileData(usPriority, psSrvFile, 
															 UTW_PREFIXE_ADR_STATE,usTransfertState,
															 usObjectNumber);

	// TRANSFER EN COURS = Faux
	usErreur = UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_IN_PROCESS,FALSE, 
								usObjectState, NULL);//DEVIO_OK,NULL);usObjectState

	// on envoie les variables reflets de l'activité de transfert vers DEVIO.
	// transmettre les variables associées de manière non sollicitées.

	// l'acquittement final du service DEVIO aura lieu lors de la réception du PDU de 
	// réponse à la fermeture du chargement
	if (usErreur == DEVIO_OK)
		UTWServiceSendUnsollicitedDevIOAllFileData(usLength,usPriority,
								 				psSrvFile,usObjectState);

return(usErreur);
}


USHORT UTWReqFinTransfert(PDEVIO_SRV_HEADER psSrvDevIO, struct stat sStatFile,
						  USHORT usRid, USHORT usLength, USHORT usPriority,
						  BOOL bAbort)
{
USHORT usErreur;
PDEVIO_SRV_FILE psSrvFile;
DEVIOIEDLLSENDRECEIVE  sSend;
UTWPDU sPDUInfosTelechargement;
					
	psSrvFile = (PDEVIO_SRV_FILE)psSrvDevIO;

	// tout est transmis.. on envoie le PDU de Fin
	sSend.byCodeRequete =  UTW_REQ_LOAD_END;
	sSend.aucPDU[UTW_PDU_OFFSET_REQUETE] = UTW_REQ_LOAD_END ;

	//Les anciennes val sont gardés si le transfert a ete annulé
	if(! bAbort)
	{
		// POURCENTAGE
		UTWSetValueDoubleInBlocFile(psSrvFile,UTW_PREFIXE_ADR_POURCENT_FILE_LOAD,
									100.0,DEVIO_OK,NULL);	

		// TAILLE TRANSFEREE EN COURS
		UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_CURRENT_SIZE_TRANSMIT,
									sStatFile.st_size,DEVIO_OK,NULL);
	}

	// obtenir les infos sur la requêtes de téléchargement de segments
	usErreur = UTWCodeCategorie2InfosPDU(UTW_REQ_LOAD_END, //code req transfert segment
										sUTW.byCategorie, 
										&sPDUInfosTelechargement);
	if(!usErreur)
	{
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

		// Le transfert de fichier se poursuit : soit en cour de segment, soit en terme de
		// PDU de fin de transfert.. DEVIO n'est pas acquitté maintenant
		sSend.usPDULen = 2 ; // pour le code requête et la catégorie.
		sSend.bResponse = TRUE ; //  c'est  émission suite à un dialogue issue du réseau

		// emettre la requête à la couche inférieure
		sUTW.UTWSend(&sSend);

		// le transfert se poursuit.......
		usErreur = DEVIO_BUSY;
	}

return usErreur;
}


USHORT UTWEcritureSeqChargementDevIOQuery(USHORT usRid, USHORT usLength, USHORT usPriority,
									  UTWPDU sPDUinfos, 
									  PDEVIO_SRV_HEADER psSrvDevIO,
									  PBYTE abyPdu,
									  PUSHORT pusLenDataPdu,
									  USHORT usAddressObjectMin,
									  USHORT usAddressObjectMax,
									  BOOL bRepriseModPassant)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
PDEVIO_SRV_FILE psSrvFile;
PUSHORT pusNumSegment, pusLenSegment;
PBYTE pbyDataSegment;
FILE *pFile ;
DOUBLE dPourcent;
struct   stat sStatFile={0};
USHORT usNoFile;
LONG iTailleTransmise,iCmpBytesRead;
INT iFileType;
DEVIOIEDLLSENDRECEIVE  sSend;
UTWPDU sPDUInfosTelechargement;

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


		pFile = UTWOpenFileRead(psSrvFile,iFileType);

		if(pFile)
		{
      		usNoFile	= _fileno(pFile);
      		usErreur	= fstat(usNoFile,&sStatFile);

			// position Higth compte le numéro du segment (= un enregistrement) à transmettre 
			// position Low contient la taille paramétre de la longeur d'une ligne (cf InitSegchargement)
			//iTailleTransmise = (psSrvFile->sFile.ulPositionHigh -1 ) * psSrvFile->sFile.ulPositionLow ;
			//%%MODIF
			//psSrvFile->sFile.ulSize => taille réellement transmise
			iTailleTransmise = psSrvFile->sFile.ulSize;

			// TAILLE TRANSFEREE EN COURS
			UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_CURRENT_SIZE_TRANSMIT,iTailleTransmise,DEVIO_OK,NULL);			

			if(iTailleTransmise >= 0 && iTailleTransmise < sStatFile.st_size)
			{
				if(!bRepriseModPassant)
				{
					// ok on sait ou l'on en est et on renseigne le PDU
					pusNumSegment	= (PUSHORT)abyPdu;
					// segment suivant, le premier étant le 1
					*pusNumSegment = (USHORT)(psSrvFile->sFile.ulPositionHigh);
					// derriere la longeur du segment
					pusLenSegment	= pusNumSegment + 1;
					// derriere le record..	
					pbyDataSegment = (PBYTE)(pusLenSegment + 1);

					fseek(pFile,iTailleTransmise, SEEK_SET);
					// on lit un segment (taille dans low)
					iCmpBytesRead = fread(pbyDataSegment,1,psSrvFile->sFile.ulPositionLow,pFile);
					
					//%%MODIF Si il y a plus d'un caractere et que le dernier est LF, on le retire
					if( iCmpBytesRead > 1 && pbyDataSegment[iCmpBytesRead-1] == UTW_LF )//&& pbyDataSegment[iCmpBytesRead-2] == 0x0D )
					{
						//Taille envoyée moins le caractere
						psSrvFile->sFile.ulSize += iCmpBytesRead -= 1;
					}	
					else
					{
						psSrvFile->sFile.ulSize += iCmpBytesRead;
					}
					//%%MODIF Taille du segment envoyé pour un eventuel retour en mode passant
					G_iSizeSeg = iCmpBytesRead;

					//caractere de fin
					pbyDataSegment[iCmpBytesRead] = 0;
					
					//Numero du segment en cours pour le traitement eventuel du mode passant
					G_UlNumSeg = psSrvFile->sFile.ulPositionHigh;

					psSrvFile->sFile.ulPositionHigh += 1 ; // un segment en plus
				}
				//Rerpise mode passant
				else
				{
					// ok on sait ou l'on en est et on renseigne le PDU
					pusNumSegment	= (PUSHORT)abyPdu;
					// segment suivant, le premier étant le 1
					*pusNumSegment = (USHORT)G_UlNumSeg;
					// derriere la longeur du segment
					pusLenSegment	= pusNumSegment + 1;
					// derriere le record..	
					pbyDataSegment = (PBYTE)(pusLenSegment + 1);

					fseek(pFile,(iTailleTransmise-G_iSizeSeg), SEEK_SET);

					// on lit un segment (taille dans low)
					iCmpBytesRead = fread(pbyDataSegment,1,psSrvFile->sFile.ulPositionLow,pFile);

					//caractere de fin
					pbyDataSegment[iCmpBytesRead] = 0;
				}

				if(iCmpBytesRead)
				{
					DevIOScreenMsg(DEVIO_SCR_BLACK,
						"\n Write file segment %u Len %u <%s> <%s> size %lu %lu! ",
											*pusNumSegment,iCmpBytesRead,
											psSrvFile->sFile.aucDirFileSource,
											psSrvFile->sFile.aucDirFileEquipment,
											iTailleTransmise,sStatFile.st_size);

					// des données à émettre
					*pusLenSegment = (USHORT)iCmpBytesRead;

					// Segment (2 octets) + longeur segment (2octets) + datas..
					*pusLenDataPdu	= 4 + *pusLenSegment  ;

					usErreur = DEVIO_OK ;

					// POURCENTAGE de transfert effectué
					dPourcent = ((DOUBLE)(iTailleTransmise) * 100 ) / sStatFile.st_size ;
							
					UTWSetValueDoubleInBlocFile(psSrvFile,UTW_PREFIXE_ADR_POURCENT_FILE_LOAD,
												dPourcent,DEVIO_OK,NULL);	

					// Ligne en cours de transfert
					UTWSetValueArrayInBlocFile(psSrvFile,UTW_PREFIXE_ADR_CURRENT_LINE,
														iCmpBytesRead,pbyDataSegment,DEVIO_OK,NULL);

					// transmettre les variables associées de manière non sollicitées.
					UTWServiceSendUnsollicitedDevIOAllFileData(usLength,usPriority,
											psSrvFile,usErreur);
					
					// transfert en cours
					usErreur = DEVIO_BUSY;
				}
				else
				{
					// anormal : puisque normalement on avait encore des octets à transférer d'après
					// le calcul !!
					
					// on envoie la requête de fin de transfert
					DevIOScreenMsg(DEVIO_SCR_RED,"\n Write file error 1 <%s> <%s> ! ",
											psSrvFile->sFile.aucDirFileSource,
											psSrvFile->sFile.aucDirFileEquipment);

					// On acquitte DEVIO
					//%MODIF
					UTWFinTransfert(usLength,usPriority,psSrvFile,DEVIO_OK, usErreur);//DEVIO_TASK_STOP,usErreur);
				}
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\n error File  <%s> <%s> is transfered !... ",
											psSrvFile->sFile.aucDirFileSource,
											psSrvFile->sFile.aucDirFileEquipment);

				// Anormale car la fonction réponse traite les fins de fichiers 
				// on envoie la requête de fin de transfert
				// le transfert n'est pas ncore achevé: il faut attendre le PDU de fermeture
				usErreur = DEVIO_OK ;
			}
			
			// fermeture annuelle !!
			fclose(pFile);
		}
		else
		{
			// ils ont bu côté applicatif !! il n'y a pas de fichier !
			usErreur = DEVIO_ERROR_OPEN ;

			DevIOScreenMsg(DEVIO_SCR_RED,"\n Write file error 3 <%s> <%s> ! ",
											psSrvFile->sFile.aucDirFileSource,
											psSrvFile->sFile.aucDirFileEquipment);

			// on envoie la requête de fin de transfert
			UTWFinTransfert(usLength,usPriority,psSrvFile, DEVIO_OK, usErreur);//DEVIO_TASK_STOP, usErreur);
		}
	}
	else
	{
		//usErreur = DEVIO_BUSY;
		// le transfert sur cet équipement a été interrompu depuis.
		//usErreur = DEVIO_OK ; // pas d'erreur en soit... tout sera acquitté

		DevIOScreenMsg(DEVIO_SCR_RED,"\n Write file error 4 <%s> <%s> ! ",
											psSrvFile->sFile.aucDirFileSource,
											psSrvFile->sFile.aucDirFileEquipment);
		//%%MODIF
		// PDU de fin de transfert
	//	UTWReqFinTransfert(psSrvDevIO, sStatFile, usRid, usLength, usPriority, TRUE);
		// tout est transmis.. on envoie le PDU de Fin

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
			
		sSend.byCodeRequete =  UTW_REQ_LOAD_END;
		sSend.aucPDU[UTW_PDU_OFFSET_REQUETE] = UTW_REQ_LOAD_END ;			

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
			usErreur = DEVIO_BUSY;
		}

		// on envoie la requête de fin de transfert
		//%% Fin de transfert emis a la reception de la cn
		//UTWFinTransfert(usLength,usPriority,psSrvFile,DEVIO_TASK_STOP,usErreur);
	}

return(usErreur);
}


USHORT UTWEcritureSeqChargementNetResponse(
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
struct   stat sStatFile;
USHORT usNoFile;
INT iTailleTransmise;
INT iFileType;
//TH_DEVIO_QUERY stThreadDevIOQuery;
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

		//Mode passant. L'anneau est saturé, reprise du dernier segment envoyé
		//Code type : 0xOC, etat : 7
		if(abyPdu[UTW_PDU_OFFSET_FILE_STATE] == DEVIO_OK ||
			 abyPdu[UTW_PDU_OFFSET_FILE_STATE] == UTW_ERROR_ANNEAU_SATURE )
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Response Write file sequence OK <%s> <%s> ! ",
										psSrvFile->sFile.aucDirFileSource,
										psSrvFile->sFile.aucDirFileEquipment);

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

			pFile = UTWOpenFileRead(psSrvFile,iFileType);

			if(pFile)
			{
      			usNoFile	= _fileno(pFile);
      			usErreur	= fstat(usNoFile,&sStatFile);

				// position Higth compte le numéro du segment (= un enregistrement) à transmettre 
				// position Low contient la taille paramétre de la longeur d'une ligne (cf InitSegchargement)
				//iTailleTransmise = (psSrvFile->sFile.ulPositionHigh -1 ) * psSrvFile->sFile.ulPositionLow ;
			
				//psSrvFile->sFile.ulSize => taille réellement transmise. Retrait ou non du caractere LF
				iTailleTransmise = psSrvFile->sFile.ulSize;
				
				if(iTailleTransmise >= 0 && iTailleTransmise < sStatFile.st_size)
				{
					sSend.byCodeRequete = sPDUInfos.byCodeRequete ;
					sSend.aucPDU[UTW_PDU_OFFSET_REQUETE] = UTW_REQ_LOAD_SEG ;
					sSend.byCodeRequete = UTW_REQ_LOAD_SEG ;

					// obtenir les infos sur la requêtes de téléchargement de segments
					usErreur = UTWCodeCategorie2InfosPDU(UTW_REQ_LOAD_SEG, //code req transfert segment
														sUTW.byCategorie, 
														&sPDUInfosTelechargement);
					if(!usErreur)
					{
						if( abyPdu[UTW_PDU_OFFSET_FILE_STATE] == DEVIO_OK)
						{
							// appel à la fonction d'encodage chargement de segment
							usErreur = UTWEcritureSeqChargement("",					
											UTW_DEVIO_QUERY,
											usRid, usLength, usPriority,
											sPDUInfosTelechargement,
											psSrvDevIO,
											&(sSend.aucPDU[UTW_PDU_OFFSET_DATA_QUERY]),
											&sSend.usPDULen, // attention seule la longeur des <data> est retournée
											0, // pas d'adresse min et max.
											0,
											FALSE); //Pas de mode passant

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
						else if(abyPdu[UTW_PDU_OFFSET_FILE_STATE] == UTW_ERROR_ANNEAU_SATURE)
						{/*
							// appel à la fonction d'encodage chargement de segment
							usErreur = UTWEcritureSeqChargement("",					
											UTW_DEVIO_QUERY,
											usRid, usLength, usPriority,
											sPDUInfosTelechargement,
											psSrvDevIO,
											&(sSend.aucPDU[UTW_PDU_OFFSET_DATA_QUERY]),
											&sSend.usPDULen, // attention seule la longeur des <data> est retournée
											0, // pas d'adresse min et max.
											0,
											TRUE); //mode Passant*/
							memset(&stThreadDevIOQuery, 0, sizeof(TH_DEVIO_QUERY) );

							stThreadDevIOQuery.byService = UTW_DEVIO_QUERY;
							stThreadDevIOQuery.usRid = usRid;
							stThreadDevIOQuery.usLength = usLength;
							stThreadDevIOQuery.usPriority = usPriority;
							stThreadDevIOQuery.sPDUInfos = sPDUInfosTelechargement;
							stThreadDevIOQuery.psSrvDevIO = psSrvDevIO;
							stThreadDevIOQuery.sSend = sSend;

							usErreur = DEVIO_BUSY;
							//thread declenchant la reprise dans 5sec.
							G_hThreadDevIOQuery = DevIOCreateThread( NULL, 0, 
															ThreadDevIOQuery,
															&stThreadDevIOQuery,
															0, NULL);
							if( G_hThreadDevIOQuery == NULL)
							{
								//Erreur creation thread
								DevIOScreenMsg(DEVIO_SCR_RED,"\n error thread <%s> <%s> ! ",
																psSrvFile->sFile.aucDirFileSource,
																psSrvFile->sFile.aucDirFileEquipment);
								usErreur = DEVIO_ACCES_DENIED ;
								// on envoie la requête de fin de transfert
								//UTWFinTransfert(usLength,usPriority,psSrvFile,DEVIO_TASK_STOP, usErreur);
								//%MODIF
								UTWFinTransfert(usLength,usPriority,psSrvFile,abyPdu[UTW_PDU_OFFSET_FILE_STATE], usErreur);
							}
						}

						/*if(usErreur == DEVIO_BUSY)
						{
							// Le transfert de fichier se poursuit : soit en cour de segment, soit en terme de
							// PDU de fin de transfert.. DEVIO n'est pas acquitté maintenant
							sSend.usPDULen += 2 ; // pour le code requête et la catégorie.
							sSend.bResponse = TRUE ; //  c'est  émission suite à un dialogue

							// emettre la requête à la couche inférieure
							sUTW.UTWSend(&sSend);

							// le transfert se poursuit.......
							usErreur = DEVIO_BUSY;
						}*/
					}
				}
				else
				{
					//%%MODIF
					// tout est transmis.. on envoie le PDU de Fin
					//usErreur = UTWReqFinTransfert(psSrvDevIO, sStatFile, usRid, usLength, usPriority, FALSE);
					
					// tout est transmis.. on envoie le PDU de Fin
					sSend.byCodeRequete =  UTW_REQ_LOAD_END;
					sSend.aucPDU[UTW_PDU_OFFSET_REQUETE] = UTW_REQ_LOAD_END ;

					if( (ULONG)iTailleTransmise != 0xFFFFFFFFF)
					{
						// POURCENTAGE
						UTWSetValueDoubleInBlocFile(psSrvFile,UTW_PREFIXE_ADR_POURCENT_FILE_LOAD,
													100.0,DEVIO_OK,NULL);	

						// TAILLE TRANSFEREE EN COURS
						UTWSetValueIntInBlocFile(psSrvFile,UTW_PREFIXE_ADR_CURRENT_SIZE_TRANSMIT,
													sStatFile.st_size,DEVIO_OK,NULL);
					}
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
						usErreur = DEVIO_BUSY;
					}
				}
			
			fclose(pFile);
			}
		}
		//NOK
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


USHORT UTWEcritureSeqChargementNetQuery(UTWPDU sPDUInfos,PBYTE abyPdu, PUSHORT pusLenPDU)
{
USHORT  usErreur = DEVIO_NOT_SUPPORTED;
PUSHORT pusNumSegment,pusLenSegment;
PBYTE   pbyDataSegment;
INT		iCmpWrite;
BYTE	byUTWError;

	// y-a-t-il un transfert en cours ?
	if(pNUMServerFile)
	{
		// oui donc on décharge... car on a accepter avant l'ouverture
		// la requête contient dans son champ  <data_liaison> :
	
		// Numéro du segment	(word)  : premier record = 1 et incrémenté par suite
		// longueur du segment	(word)	: (nombre de donnée maxi 122) 
		// data du record		(X byte)  122 byte maxi = record	

		// ok on sait ou l'on en est et on renseigne les valeurs
		pusNumSegment	= (PUSHORT)abyPdu;
		// derriere la longeur du segment
		pusLenSegment	= pusNumSegment + 1 ;
		// derriere le record..	
		pbyDataSegment = (PBYTE)(pusLenSegment + 1);

		if(usNUMServerCourantSegment ==  *pusNumSegment)
		{
			// prochain segment
			usNUMServerCourantSegment += 1 ;

			// on lit un segment (taille dans low)
			iCmpWrite = fwrite(pbyDataSegment,1,*pusLenSegment,pNUMServerFile);

			if(iCmpWrite > 0 )
			{
				DevIOScreenMsg(DEVIO_SCR_BLACK,"\nFile Write Segment %u Len %u OK  !!",
													*pusNumSegment, iCmpWrite);
				byUTWError = DEVIO_OK ;
				usErreur = DEVIO_OK ;

				// mémoriser l'instant d'accès
				ulStartServerFile = GetTickCount();
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"\nFile Write Segment %u Len %u erreor write !!",
													*pusNumSegment, iCmpWrite);

				byUTWError = UTW_ERROR_FILE_SYSTEM; 
				usErreur = DEVIO_SYSTEM_ERROR;
			}
		}
		else
		{	
			DevIOScreenMsg(DEVIO_SCR_RED,"\nFile Write Sequence NOK : Segment %u ?= %u error ",
												usNUMServerCourantSegment,*pusNumSegment);
			byUTWError = UTW_ERROR_FILE_PRG_PPP; 
			usErreur = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"File Write Sequence NOK : No file open !!");
		byUTWError = UTW_ERROR_FILE_CNRAZ;
		usErreur = DEVIO_ERROR_OPEN;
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
	abyPdu[UTW_PDU_OFFSET_FILE_STATE- UTW_PDU_OFFSET_DATA_RESPONSE] = byUTWError ;
	DevIOScreenMsg(DEVIO_SCR_YELLOW,"\n File Write Sequence  Return code %u :",(USHORT)byUTWError);

	// la réponse contient un octet de données (code erreur de chargement)
	*pusLenPDU = 1 ;

return(usErreur);
}


USHORT UTWEcritureSeqChargement(PSZ pszEquipmentAdr,
								UTW_REQ_ACCES byService, 
							USHORT usRid, USHORT usLength, USHORT usPriority,
							UTWPDU sPDUInfos, 
							PDEVIO_SRV_HEADER psSrvDevIO,
							PBYTE abyPdu,
							PUSHORT pusLenDataPdu,
							USHORT usAddressObjectMin,
							USHORT usAddressObjectMax,
							BOOL bRepriseModPassant)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;

	// traitement des lecture de bits internes en fonction CLIENT ou SERVEUR
	// entre DEVIO et des stations UNI-TE sur le réseau de communication.

	switch(byService)		
	{
	// DEVIO est client UNI-TE...

	case UTW_DEVIO_QUERY:
		// demande issue de DEVIO : le PDU de question est à créer et émettre
		 usErreur = UTWEcritureSeqChargementDevIOQuery(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,pusLenDataPdu,
							usAddressObjectMin,usAddressObjectMax,bRepriseModPassant);
		break;
	case UTW_NET_RESPONSE:
		// réponse formulée par une station à la question de DEVIO.
		 usErreur = UTWEcritureSeqChargementNetResponse(usRid, usLength, usPriority,
							sPDUInfos,psSrvDevIO,abyPdu,*pusLenDataPdu);
		break;

	// DEVIO est serveur UNI-TE...

	case UTW_NET_QUERY:
		// Question issue d'une station UNI-TE sur le réseau de communication 
		// le PDU Question existe et on renseigne le PDU réponse pour le réseau, en consultant
		// la mémoire du serveur Interne simulé
		 usErreur = UTWEcritureSeqChargementNetQuery(sPDUInfos,abyPdu,pusLenDataPdu);
		break;
	default:
		break;
	}

return(usErreur);
}