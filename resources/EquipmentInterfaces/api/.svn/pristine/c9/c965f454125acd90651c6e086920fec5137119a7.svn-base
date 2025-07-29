/******************************************************************************/
//
// NOM DU FICHIER: suspendresume.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions de mise en pause et reprise de pause des objets.
// les pauses sont assimilés à des inhinitions pour les objets non programmes
// et des arret d'activités momentanés pour les interfaces logicielles.
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			08/02/2002
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	    
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"
#include "DevIO_srv.h"

typedef struct _DEVIO_DATA_SUSPENDED_INFO{
	_DEVIO_OBJECT_HANDLE	hHandle;
	_DEVIO_VALUE			sFirstValue1;
	_DEVIO_VALUE			sFirstValue2;
	_DEVIO_FILE_ATTRIBUTS	sFirstFile;
	USHORT					usFirstStatus;
	_DEVIO_TIME				sFirstTime;
	_DEVIO_VALUE			sValue1;
	_DEVIO_VALUE			sValue2;
	_DEVIO_FILE_ATTRIBUTS	sFile;
	USHORT					usStatus;
	_DEVIO_TIME				sTime;
	BOOL					bChange;
}_DEVIO_DATA_SUSPENDED_INFO, *_PDEVIO_DATA_SUSPENDED_INFO;

// Nombre maxi d'informations inhibées à sauvegarder
USHORT	G_usMaxSavedSuspendedInfo = 0;
// Nombre d'informations inhibées sauvegardées
USHORT	G_usSavedSuspendedInfo = 0;
// Liste des infos inhibées sauvegardées
_PDEVIO_DATA_SUSPENDED_INFO G_psDataSuspendedList = NULL;

_DEVIO_INHIBITION sDevIOInhibition; // tables des inhbitions d'entités sur trigger Logiques (EL ou VL)



BOOL DevIOCheckSuspendInfo(_DEVIO_DATA_SUSPENDED_INFO sDataSuspended)
{
	BOOL			bChange = FALSE;
	USHORT			usErreur, usCmp;
	_DEVIO_PASSPORT sPassport;

	// Changement de status ?
	if(sDataSuspended.usStatus != sDataSuspended.usFirstStatus)
	{
		bChange = TRUE;
	}
	else
	{
		// Changement de valeur ?

		usErreur = DevIOGetPassport("",sDataSuspended.hHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			switch(sPassport.sId.usObjectType)
			{
			case DEVIO_BOARD :
			case DEVIO_CHANNEL_INTERFACE :
			case DEVIO_CHANNEL :
			case DEVIO_EQUIPMENT_INTERFACE :
			case DEVIO_EQUIPMENT :
				if(sDataSuspended.sValue1.us != sDataSuspended.sFirstValue1.us)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_BOOL :
				if(sDataSuspended.sValue1.b != sDataSuspended.sFirstValue1.b)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_BYTE :
				if(sDataSuspended.sValue1.by != sDataSuspended.sFirstValue1.by)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_UCHAR :
				if(sDataSuspended.sValue1.uc != sDataSuspended.sFirstValue1.uc)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_CHAR :
				if(sDataSuspended.sValue1.c != sDataSuspended.sFirstValue1.c)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_USHORT :
				if(sDataSuspended.sValue1.us != sDataSuspended.sFirstValue1.us)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_SHORT :
				if(sDataSuspended.sValue1.s != sDataSuspended.sFirstValue1.s)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_UINT :
				if(sDataSuspended.sValue1.ui != sDataSuspended.sFirstValue1.ui)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_INT :
				if(sDataSuspended.sValue1.i != sDataSuspended.sFirstValue1.i)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_ULONG :
				if(sDataSuspended.sValue1.ul != sDataSuspended.sFirstValue1.ul)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_LONG :
				if(sDataSuspended.sValue1.l != sDataSuspended.sFirstValue1.l)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_FLOAT :
				if(sDataSuspended.sValue1.f != sDataSuspended.sFirstValue1.f)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_DOUBLE :
				if(sDataSuspended.sValue1.d != sDataSuspended.sFirstValue1.d)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_ARRAY :
			case DEVIO_DATA_STRING :
			case DEVIO_DATA_STRUCTURE :
				if(sDataSuspended.sValue1.sBuffer.usLength != 
								sDataSuspended.sValue1.sBuffer.usLength)
				{
					bChange = TRUE;
				}
				else
				{
					for(usCmp = 0 ; usCmp < sDataSuspended.sValue1.sBuffer.usLength ; usCmp++)
					{
						if( (((PBYTE)(sDataSuspended.sValue1.sBuffer.pvData))[usCmp]) != 
							(((PBYTE)(sDataSuspended.sFirstValue1.sBuffer.pvData))[usCmp]) )
						{
							// un octet à changer dans la structure ou le tableau =>
							bChange = TRUE ; 
							break;
						}
					}
				}
				break;
			case DEVIO_DATA_DAY_TIME :
				if((sDataSuspended.sValue1.sTime.ulTimeT != sDataSuspended.sFirstValue1.sTime.ulTimeT) ||
				   (sDataSuspended.sValue1.sTime.usMs != sDataSuspended.sFirstValue1.sTime.usMs) )
				{
					bChange = TRUE ; 
				}
				break;
			case DEVIO_DATA_PHYSICAL :
				if(sDataSuspended.sValue1.d != sDataSuspended.sFirstValue1.d)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_LOGICAL :
			case DEVIO_DATA_ALARM:
				if(sDataSuspended.sValue1.b != sDataSuspended.sFirstValue1.b)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_COUNTER :
				if(sDataSuspended.sValue1.b != sDataSuspended.sFirstValue1.b)
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_CHRONOMETER :
				if( (sDataSuspended.sValue1.b != sDataSuspended.sFirstValue1.b) ||
					(sDataSuspended.sValue2.b != sDataSuspended.sFirstValue2.b) )
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_DATA_FILE :			
				if( (sDataSuspended.sFile.ulLastAccessTime != sDataSuspended.sFirstFile.ulLastAccessTime) ||
					(sDataSuspended.sFile.ulPositionHigh != sDataSuspended.sFirstFile.ulPositionHigh) ||
					(sDataSuspended.sFile.ulPositionLow != sDataSuspended.sFirstFile.ulPositionLow) ||
					(sDataSuspended.sFile.ulSize != sDataSuspended.sFirstFile.ulSize) ||
					(sDataSuspended.sFile.usIoCtrl != sDataSuspended.sFirstFile.usIoCtrl) ||
					(strcmp(sDataSuspended.sFile.aucDirFileEquipment,
					        sDataSuspended.sFirstFile.aucDirFileEquipment)!=0) ||
					(strcmp(sDataSuspended.sFile.aucDirFileSource,
					        sDataSuspended.sFirstFile.aucDirFileSource)!=0) )
				{
					bChange = TRUE;
				}
				break;
			case DEVIO_TASK :
				if(sDataSuspended.sValue1.us != sDataSuspended.sFirstValue1.us)
				{
					bChange = TRUE;
				}
				break;
			}
		} 

	}

	return bChange;
}

// Sauvegarde du handle, de la valeur, du status et de l'horodatage d'une information inhibée
VOID DevIOSaveSuspendInfo(	_DEVIO_OBJECT_HANDLE hHandle, 
							_DEVIO_VALUE sValue1, 
							_DEVIO_VALUE sValue2, 
							_DEVIO_FILE_ATTRIBUTS sFile,
							USHORT usStatus,
							_DEVIO_TIME sTime )
{
USHORT				usCmp;
BOOL				bTrouve = FALSE;
_DEVIO_PASSPORT		sPassport;
BOOL				bBuffer = FALSE;


	if(DevIOGetPassport("",hHandle,&sPassport) != DEVIO_NOT_FOUND)
	{
		switch(sPassport.sId.usObjectType)
		{
			case DEVIO_DATA_ARRAY :
			case DEVIO_DATA_STRING :
			case DEVIO_DATA_STRUCTURE :
				bBuffer=TRUE;
				break;
		}
	}


	if( G_usMaxSavedSuspendedInfo == 0 )
	{
		// La liste n'existe pas, on la créée
		G_psDataSuspendedList = MemAlloc( sizeof( _DEVIO_DATA_SUSPENDED_INFO ) );
		if( G_psDataSuspendedList )
		{
			// Un espace alloué
			G_usMaxSavedSuspendedInfo += 1;

			// Sauvegarde (première sauvegarde de l'info)
			G_psDataSuspendedList[G_usSavedSuspendedInfo].hHandle = hHandle;
			G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstValue1 = sValue1;
			G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstValue2 = sValue2;
			G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstFile   = sFile;
			G_psDataSuspendedList[G_usSavedSuspendedInfo].usFirstStatus = usStatus;
			G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstTime = sTime;
			G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue1 = sValue1;
			G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue2 = sValue2;
			G_psDataSuspendedList[G_usSavedSuspendedInfo].sFile   = sFile;
			G_psDataSuspendedList[G_usSavedSuspendedInfo].usStatus = usStatus;
			G_psDataSuspendedList[G_usSavedSuspendedInfo].sTime = sTime;
			G_psDataSuspendedList[G_usSavedSuspendedInfo].bChange = FALSE;

			// Si buffer à allouer
			if(bBuffer)
			{
				G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue1.sBuffer.pvData = 
					MemAlloc(sValue1.sBuffer.usLengthMax);

				if( G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue1.sBuffer.pvData &&
					sValue1.sBuffer.usLength && 
					(sValue1.sBuffer.usLength <= sValue1.sBuffer.usLengthMax))
				{
					memcpy(G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue1.sBuffer.pvData,
						   sValue1.sBuffer.pvData,
						   sValue1.sBuffer.usLength);
				}

				G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstValue1.sBuffer.pvData =
					MemAlloc(sValue1.sBuffer.usLengthMax);

				if( G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstValue1.sBuffer.pvData &&
					sValue1.sBuffer.usLength && 
					(sValue1.sBuffer.usLength <= sValue1.sBuffer.usLengthMax))
				{
					memcpy(G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstValue1.sBuffer.pvData,
						   sValue1.sBuffer.pvData,
						   sValue1.sBuffer.usLength);
				}
			}

			// Une info sauvegardée
			G_usSavedSuspendedInfo += 1;
		}
	}
	else
	{
		// L'information est peut-être déjà dans la liste
		for( usCmp=0; usCmp<G_usMaxSavedSuspendedInfo; usCmp++ )
		{
			if( G_psDataSuspendedList[usCmp].hHandle == hHandle )
			{
				// Information trouvée donc DEJA INHIBEE
				bTrouve = TRUE;

				// Mise à jour
				G_psDataSuspendedList[usCmp].sValue1 = sValue1;
				G_psDataSuspendedList[usCmp].sValue2 = sValue2;
				G_psDataSuspendedList[usCmp].sFile   = sFile;
				G_psDataSuspendedList[usCmp].usStatus = usStatus;
				G_psDataSuspendedList[usCmp].sTime = sTime;

				// Si buffer
				if(bBuffer)
				{
					if( G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue1.sBuffer.pvData &&
						sValue1.sBuffer.usLength && 
						(sValue1.sBuffer.usLength <= G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue1.sBuffer.usLengthMax))
					{
						memcpy(G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue1.sBuffer.pvData,
							   sValue1.sBuffer.pvData,
							   sValue1.sBuffer.usLength);
					}
				}

				//
				// A t'on un changement par rapport au début de l'inhibition ?
				//
				G_psDataSuspendedList[usCmp].bChange = DevIOCheckSuspendInfo(G_psDataSuspendedList[usCmp]);

				// Arrêt de la recherche
				break;
			}
		}

		if( !bTrouve )
		{
			// L'information n'est pas dans la liste
			if( G_usMaxSavedSuspendedInfo > G_usSavedSuspendedInfo )
			{
				// Il reste de la place dans la liste
				for( usCmp=0; usCmp<G_usMaxSavedSuspendedInfo; usCmp++ )
				{
					// Recherche de l'emplacement disponible
					if( G_psDataSuspendedList[usCmp].hHandle == DEVIO_NO_HANDLE )
					{
						// Emplacement trouvé
						// Sauvegarde (première sauvegarde de l'info)
						G_psDataSuspendedList[usCmp].hHandle = hHandle;
						G_psDataSuspendedList[usCmp].sFirstValue1 = sValue1;
						G_psDataSuspendedList[usCmp].sFirstValue2 = sValue2;
						G_psDataSuspendedList[usCmp].sFirstFile   = sFile;
						G_psDataSuspendedList[usCmp].usFirstStatus = usStatus;
						G_psDataSuspendedList[usCmp].sFirstTime = sTime;
						G_psDataSuspendedList[usCmp].sValue1 = sValue1;
						G_psDataSuspendedList[usCmp].sValue2 = sValue2;
						G_psDataSuspendedList[usCmp].sFile   = sFile;
						G_psDataSuspendedList[usCmp].usStatus = usStatus;
						G_psDataSuspendedList[usCmp].sTime = sTime;
						G_psDataSuspendedList[G_usSavedSuspendedInfo].bChange = FALSE;

						// Si buffer à allouer
						if(bBuffer)
						{
							G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue1.sBuffer.pvData = 
								MemAlloc(sValue1.sBuffer.usLengthMax);

							if( G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue1.sBuffer.pvData &&
								sValue1.sBuffer.usLength && 
								(sValue1.sBuffer.usLength <= sValue1.sBuffer.usLengthMax))
							{
								memcpy(G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue1.sBuffer.pvData,
									   sValue1.sBuffer.pvData,
									   sValue1.sBuffer.usLength);
							}

							G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstValue1.sBuffer.pvData =
								MemAlloc(sValue1.sBuffer.usLengthMax);

							if( G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstValue1.sBuffer.pvData &&
								sValue1.sBuffer.usLength && 
								(sValue1.sBuffer.usLength <= sValue1.sBuffer.usLengthMax))
							{
								memcpy(G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstValue1.sBuffer.pvData,
									   sValue1.sBuffer.pvData,
									   sValue1.sBuffer.usLength);
							}
						}

						// Une info sauvegardée
						G_usSavedSuspendedInfo += 1;
						// Arrêt de la recherche
						break;
					}
				}
			}
			else
			{
				// La liste est pleine, il faut rajouter un emplacement
				G_psDataSuspendedList = MemRealloc( G_psDataSuspendedList, (G_usMaxSavedSuspendedInfo+1)*sizeof( _DEVIO_DATA_SUSPENDED_INFO ) );
				if( G_psDataSuspendedList )
				{
					// Un espace supplémentaire alloué
					G_usMaxSavedSuspendedInfo += 1;
					// Sauvegarde (première sauvegarde de l'info)
					G_psDataSuspendedList[G_usSavedSuspendedInfo].bChange = FALSE;
					G_psDataSuspendedList[G_usSavedSuspendedInfo].hHandle = hHandle;
					G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstValue1 = sValue1;
					G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstValue2 = sValue2;
					G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstFile   = sFile;
					G_psDataSuspendedList[G_usSavedSuspendedInfo].usFirstStatus = usStatus;
					G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstTime = sTime;
					G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue1 = sValue1;
					G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue2 = sValue2;
					G_psDataSuspendedList[G_usSavedSuspendedInfo].sFile   = sFile;
					G_psDataSuspendedList[G_usSavedSuspendedInfo].usStatus = usStatus;
					G_psDataSuspendedList[G_usSavedSuspendedInfo].sTime = sTime;
					G_psDataSuspendedList[G_usSavedSuspendedInfo].bChange = FALSE;

					// Si buffer à allouer
					if(bBuffer)
					{
						G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue1.sBuffer.pvData = 
							MemAlloc(sValue1.sBuffer.usLengthMax);

						if( G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue1.sBuffer.pvData &&
							sValue1.sBuffer.usLength && 
							(sValue1.sBuffer.usLength <= sValue1.sBuffer.usLengthMax))
						{
							memcpy(G_psDataSuspendedList[G_usSavedSuspendedInfo].sValue1.sBuffer.pvData,
								   sValue1.sBuffer.pvData,
								   sValue1.sBuffer.usLength);
						}

						G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstValue1.sBuffer.pvData =
							MemAlloc(sValue1.sBuffer.usLengthMax);

						if( G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstValue1.sBuffer.pvData &&
							sValue1.sBuffer.usLength && 
							(sValue1.sBuffer.usLength <= sValue1.sBuffer.usLengthMax))
						{
							memcpy(G_psDataSuspendedList[G_usSavedSuspendedInfo].sFirstValue1.sBuffer.pvData,
								   sValue1.sBuffer.pvData,
								   sValue1.sBuffer.usLength);
						}
					}
					// Une info sauvegardée
					G_usSavedSuspendedInfo += 1;		
				}
			}
		}
	}
}

// Effacement d'une information contenue dans la liste des info inhibées sauvegardées
// Retourne la derniere valeur, le dernier état et le dernier horodatage de l'info
USHORT DevIOUnsaveSuspendInfo(	_DEVIO_OBJECT_HANDLE hHandle,
								_PDEVIO_VALUE psValue1, 
								_PDEVIO_VALUE psValue2, 
								_PDEVIO_FILE_ATTRIBUTS psFile,
								PUSHORT pusStatus,
								_PDEVIO_TIME psTime,
								BOOL *pbChange)
{
USHORT				usCmp, usErreur;
_DEVIO_PASSPORT		sPassport;
BOOL				bBuffer = FALSE;

	// Par défaut
	usErreur = DEVIO_NOT_FOUND;


	if(DevIOGetPassport("",hHandle,&sPassport) != DEVIO_NOT_FOUND)
	{
		switch(sPassport.sId.usObjectType)
		{
			case DEVIO_DATA_ARRAY :
			case DEVIO_DATA_STRING :
			case DEVIO_DATA_STRUCTURE :
				bBuffer=TRUE;
				break;
		}
	}

	if( G_psDataSuspendedList )
	{
		// La liste existe
		for( usCmp=0; usCmp<G_usMaxSavedSuspendedInfo; usCmp++ )
		{
			// Recherche de l'info par son handle
			if( G_psDataSuspendedList[usCmp].hHandle == hHandle )
			{
				// Information trouvée
				usErreur = DEVIO_OK;

				// Recopie pour le retour
				*psValue1 = G_psDataSuspendedList[usCmp].sValue1;
				*psValue2 = G_psDataSuspendedList[usCmp].sValue2;
				*psFile	  = G_psDataSuspendedList[usCmp].sFile;
				*pusStatus = G_psDataSuspendedList[usCmp].usStatus;
				*psTime = G_psDataSuspendedList[usCmp].sTime;
				*pbChange = G_psDataSuspendedList[usCmp].bChange;

				// Libération de l'emplacement
				G_psDataSuspendedList[usCmp].hHandle = DEVIO_NO_HANDLE;
				if(bBuffer)
				{
					MemFree(G_psDataSuspendedList[usCmp].sValue1.sBuffer.pvData);
					G_psDataSuspendedList[usCmp].sValue1.sBuffer.pvData=NULL;
				}
				// Une information en moins
				G_usSavedSuspendedInfo -= 1;
				// Arrêt de la recherche
				break;
			}
		}

		// La liste est vide
		if( G_usSavedSuspendedInfo == 0 )
		{
			// Libération de la mémoire
			MemFree( G_psDataSuspendedList );
			G_psDataSuspendedList = NULL;
			G_usMaxSavedSuspendedInfo = 0;
		}
	}

	return usErreur;
}

VOID DevIOSaveSuspendInfoInternal(_DEVIO_PASSPORT sPassport)
{
	_DEVIO_TIME				sTime;
	_DEVIO_VALUE			sValue,sValue2;
	_DEVIO_FILE_ATTRIBUTS	sFile;
	USHORT					usStatus;

	memset(&sValue, 0, sizeof(sValue));
	memset(&sValue2, 0, sizeof(sValue2));
	memset(&sFile, 0, sizeof(sFile));

	switch(sPassport.sId.usObjectType)
	{
	case DEVIO_BOARD :
		sValue.us = sPassport.psBoard->sHeader.usStatus;
		sTime     = sPassport.psBoard->sHeader.sTime;
		usStatus  = sPassport.psBoard->sHeader.usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_CHANNEL_INTERFACE :
		sValue.us = sPassport.psChannelInterface->sHeader.usStatus;
		sTime     = sPassport.psChannelInterface->sHeader.sTime;
		usStatus  = sPassport.psChannelInterface->sHeader.usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_CHANNEL :
		sValue.us = sPassport.psChannel->sHeader.usStatus;
		sTime     = sPassport.psChannel->sHeader.sTime;
		usStatus  = sPassport.psChannel->sHeader.usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_EQUIPMENT_INTERFACE :
		sValue.us = sPassport.psEquipmentInterface->sHeader.usStatus;
		sTime     = sPassport.psEquipmentInterface->sHeader.sTime;
		usStatus  = sPassport.psEquipmentInterface->sHeader.usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_EQUIPMENT :
		sValue.us = sPassport.psEquipment->sHeader.usStatus;
		sTime     = sPassport.psEquipment->sHeader.sTime;
		usStatus  = sPassport.psEquipment->sHeader.usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_BOOL :
		sValue.b  = sPassport.sMem.psData->sElectricalValue.b;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_BYTE :
		sValue.by = sPassport.sMem.psData->sElectricalValue.by;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_UCHAR :
		sValue.uc = sPassport.sMem.psData->sElectricalValue.uc;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_CHAR :
		sValue.c  = sPassport.sMem.psData->sElectricalValue.c;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_USHORT :
		sValue.us = sPassport.sMem.psData->sElectricalValue.us;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_SHORT :
		sValue.s = sPassport.sMem.psData->sElectricalValue.s;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_UINT :
		sValue.ui = sPassport.sMem.psData->sElectricalValue.ui;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_INT :
		sValue.i  = sPassport.sMem.psData->sElectricalValue.i;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_ULONG :
		sValue.ul = sPassport.sMem.psData->sElectricalValue.ul;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_LONG :
		sValue.l  = sPassport.sMem.psData->sElectricalValue.l;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_FLOAT :
		sValue.f  = sPassport.sMem.psData->sElectricalValue.f;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_DOUBLE :
		sValue.d  = sPassport.sMem.psData->sElectricalValue.d;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_ARRAY :
	case DEVIO_DATA_STRING :
	case DEVIO_DATA_STRUCTURE :
		sValue.sBuffer.usLength  = sPassport.sMem.psData->sElectricalValue.sBuffer.usLength;
		sValue.sBuffer.pvData	 = sPassport.sMem.psData->sElectricalValue.sBuffer.pvData;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_DAY_TIME :
		sValue.sTime  = sPassport.sMem.psDayTime->sDayTime.sTime;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_PHYSICAL :
		sValue.d  = sPassport.sMem.psPhysical->dValue;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_LOGICAL :
		sValue.b  = sPassport.sMem.psLogical->bValue;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_ALARM:
		sValue.b  = sPassport.sMem.psAlarm->sLogical.bValue;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_COUNTER :
		sValue.b  = sPassport.sMem.psCounter->bEquationResult;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_CHRONOMETER :
		sValue.b  = sPassport.sMem.psChronometer->bEquationStartResult;
		sValue2.b = sPassport.sMem.psChronometer->bEquationStopResult;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_DATA_FILE :			
		sFile	  = sPassport.sMem.psFile->sFileAttributs;
		sTime     = sPassport.sMem.psHeader->sTime;
		usStatus  = sPassport.sMem.psHeader->usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	case DEVIO_TASK :
		sValue.us = sPassport.sMem.psTask->sHeader.usStatus;
		sTime     = sPassport.sMem.psTask->sHeader.sTime;
		usStatus  = sPassport.sMem.psTask->sHeader.usStatus;
		DevIOSaveSuspendInfo(sPassport.sId.hObjectHandle,
			                 sValue,sValue2,sFile,
							 usStatus, sTime );	
		break;
	}
}

VOID DevIODbSetStatus(_DEVIO_PASSPORT sPassport, USHORT usState)
{
_DEVIO_TIME		sTime;
_DEVIO_VALUE    sValue,sValue2;

	// heure courante 
	DevIOGetTime(&sTime) ;

	switch(sPassport.sId.usObjectType)
	{
	case DEVIO_BOARD :
		DevIODbSetBoardStatut(	sPassport.sId.aucName,
								sPassport.sId.ulObjectNumber,
								usState);
		break;
	case DEVIO_CHANNEL_INTERFACE :
		DevIODbSetChannelInterfaceStatut(	sPassport.sId.aucName,
											sPassport.sId.ulObjectNumber,
											usState);
		break;
	case DEVIO_CHANNEL :
		DevIODbSetChannelStatut(sPassport.sId.aucName,
								sPassport.sId.ulObjectNumber,
								usState, "" );
		break;
	case DEVIO_EQUIPMENT_INTERFACE :
		DevIODbSetInterfaceEqStatut(sPassport.sId.aucName,
									sPassport.sId.ulObjectNumber,
									usState);
		break;
	case DEVIO_EQUIPMENT :
		DevIODbSetEquipementStatut(sPassport.sId.aucName,
									sPassport.sId.ulObjectNumber,
									usState);
		break;
	case DEVIO_DATA_BOOL :
	case DEVIO_DATA_BYTE :
	case DEVIO_DATA_UCHAR :
	case DEVIO_DATA_CHAR :
	case DEVIO_DATA_USHORT :
	case DEVIO_DATA_SHORT :
	case DEVIO_DATA_UINT :
	case DEVIO_DATA_INT :
	case DEVIO_DATA_ULONG :
	case DEVIO_DATA_LONG :
	case DEVIO_DATA_FLOAT :
	case DEVIO_DATA_DOUBLE :
	case DEVIO_DATA_ARRAY :
	case DEVIO_DATA_STRING :
	case DEVIO_DATA_STRUCTURE :
		DevIODbSetIo( &sPassport, sPassport.sMem.psData->sElectricalValue, &usState, sTime);
		break;
	case DEVIO_DATA_DAY_TIME :
		DevIODbSetIoTime( &sPassport, sPassport.sMem.psDayTime->sDayTime, &usState, sTime );
		break;
	case DEVIO_DATA_PHYSICAL :
		// valeur initiale de la variable.
		sValue.d = sPassport.sMem.psPhysical->dValue ;
		DevIODbSetInterpretedIo(&sPassport,
								sValue, sValue,
								usState, sTime);
		break;
	case DEVIO_DATA_LOGICAL :
		// valeur initiale de la variable.
		sValue.b = sPassport.sMem.psLogical->bValue ;
		DevIODbSetInterpretedIo(&sPassport,
								sValue, sValue,
								usState, sTime);
		break;
	case DEVIO_DATA_ALARM:
		// valeur initiale de la variable.
		sValue.b = sPassport.sMem.psAlarm->sLogical.bValue ;
		DevIODbSetInterpretedIo(&sPassport,
								sValue, sValue,
								usState, sTime);
		break;
	case DEVIO_DATA_COUNTER :
		// POURQUOI DES DOUBLES ????
		/*
		sValue.d = (DOUBLE) sPassport.sMem.psCounter->bEquationResult ;
		*/
		sValue.b = sPassport.sMem.psCounter->bEquationResult ;
		DevIODbSetInterpretedIo(&sPassport,
								sValue, sValue,
								usState, sTime);
		break;
	case DEVIO_DATA_CHRONOMETER :
		// POURQUOI DES DOUBLES ????
		/*
		sValue.d = (DOUBLE) sPassport.sMem.psChronometer->bEquationStartResult ;
		sValue2.d = (DOUBLE) sPassport.sMem.psChronometer->bEquationStopResult ;
		*/
		sValue.b = sPassport.sMem.psChronometer->bEquationStartResult ;
		sValue2.b = sPassport.sMem.psChronometer->bEquationStopResult ;
		DevIODbSetInterpretedIo(&sPassport,
								sValue, sValue2,
								usState, sTime);
		break;
	case DEVIO_DATA_FILE :			
		DevIODbSetIoFile(	&sPassport,
							sPassport.sMem.psFile->sFileAttributs,
							usState, sTime);
		break;

	case DEVIO_TASK :
		DevIODbSetTaskStatut(	sPassport.sId.aucName,
								sPassport.sId.ulObjectNumber,
								usState);
		break;
	}
}

VOID DevIODbSet(	_DEVIO_PASSPORT sPassport, 
					_DEVIO_VALUE sValue1, _DEVIO_VALUE sValue2,_DEVIO_FILE_ATTRIBUTS sFile,
					USHORT usState, _DEVIO_TIME	sTime )
{

	switch(sPassport.sId.usObjectType)
	{
	case DEVIO_BOARD :
		DevIODbSetBoardStatut(	sPassport.sId.aucName,
								sPassport.sId.ulObjectNumber,
								usState);
		break;
	case DEVIO_CHANNEL_INTERFACE :
		DevIODbSetChannelInterfaceStatut(	sPassport.sId.aucName,
											sPassport.sId.ulObjectNumber,
											usState);
		break;
	case DEVIO_CHANNEL :
		DevIODbSetChannelStatut(sPassport.sId.aucName,
								sPassport.sId.ulObjectNumber,
								usState, "" );
		break;
	case DEVIO_EQUIPMENT_INTERFACE :
		DevIODbSetInterfaceEqStatut(sPassport.sId.aucName,
									sPassport.sId.ulObjectNumber,
									usState);
		break;
	case DEVIO_EQUIPMENT :
		DevIODbSetEquipementStatut(sPassport.sId.aucName,
									sPassport.sId.ulObjectNumber,
									usState);
		break;
	case DEVIO_DATA_BOOL :
	case DEVIO_DATA_BYTE :
	case DEVIO_DATA_UCHAR :
	case DEVIO_DATA_CHAR :
	case DEVIO_DATA_USHORT :
	case DEVIO_DATA_SHORT :
	case DEVIO_DATA_UINT :
	case DEVIO_DATA_INT :
	case DEVIO_DATA_ULONG :
	case DEVIO_DATA_LONG :
	case DEVIO_DATA_FLOAT :
	case DEVIO_DATA_DOUBLE :
	case DEVIO_DATA_ARRAY :
	case DEVIO_DATA_STRING :
	case DEVIO_DATA_STRUCTURE :
		DevIODbSetIo( &sPassport, sValue1, &usState, sTime);
		break;
	case DEVIO_DATA_DAY_TIME :
		DevIODbSetIoTime( &sPassport, sPassport.sMem.psDayTime->sDayTime, &usState, sTime );
		break;
	case DEVIO_DATA_PHYSICAL :
	case DEVIO_DATA_LOGICAL :
	case DEVIO_DATA_ALARM:
	case DEVIO_DATA_COUNTER :
		DevIODbSetInterpretedIo(&sPassport,
								sValue1, sValue1,
								usState, sTime);
		break;
	case DEVIO_DATA_CHRONOMETER :
		DevIODbSetInterpretedIo(&sPassport,
								sValue1, sValue2,
								usState, sTime);
		break;
	case DEVIO_DATA_FILE :			
		DevIODbSetIoFile(	&sPassport,
							sFile,
							usState, sTime);
		break;

	case DEVIO_TASK :
		DevIODbSetTaskStatut(	sPassport.sId.aucName,
								sPassport.sId.ulObjectNumber,
								usState);
		break;
	}
}

USHORT DevIOStatePassportInibit(_DEVIO_PASSPORT sPassport)
{
USHORT usState = DEVIO_OK ;

	if(sPassport.psBoard)
	{
		// l'entité appartient à un bloc
		if(sPassport.psBoard->sHeader.ulClients &  DEVIO_SUSPEND)
		{
			// le bloc est inhibé
			usState = DEVIO_INHIBITION ;
		}
	}

	if(sPassport.psEquipmentInterface)
	{
		// l'entité appartient à un bloc
		if(sPassport.psEquipmentInterface->sHeader.ulClients &  DEVIO_SUSPEND)
		{
			// le bloc est inhibé
			usState = DEVIO_INHIBITION ;
		}
	}

	if(sPassport.psEquipment)
	{
		// l'entité appartient à un bloc
		if(sPassport.psEquipment->sHeader.ulClients &  DEVIO_SUSPEND)
		{
			// le bloc est inhibé
			usState = DEVIO_INHIBITION ;
		}
	}
		
	if(sPassport.psBloc)
	{
		// l'entité appartient à un bloc
		if(sPassport.psBloc->sHeader.ulClients &  DEVIO_SUSPEND)
		{
			// le bloc est inhibé
			usState = DEVIO_INHIBITION ;
		}
	}

	if(sPassport.sMem.psHeader)	
	{
		if(sPassport.sMem.psHeader->ulClients & DEVIO_SUSPEND)
		{
			// l'entité elle même est inhibée
			usState = DEVIO_INHIBITION ;
		}
	}

return(usState);
}

DEVIO_API USHORT DevIOStateInhibit(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
									_PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_WAIT_INIT;
_DEVIO_PASSPORT sPassport ;

	if(!sDevIOClient.bStop)
	{
		usErreur = DevIoDBLock("DevIOStateInhibit");

		if(!usErreur)
		{

			// récupérer tous les adress DB liées à cette données et son
			// identité (Handle, type, num...
			usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

			if(usErreur != DEVIO_NOT_FOUND)
			{
				if(psDevIOId)
				{
					// retourner les informations
					*psDevIOId = sPassport.sId ;  
				}
				
			usErreur = DevIOStatePassportInibit(sPassport);
			}

			DevIoDBUnLock("DevIOStateInhibit");
		}

	}

return(usErreur);
}

USHORT DevIOSuspendInternal(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
							  _PDEVIO_ID psDevIOId,USHORT usTypeSuspend)
{
USHORT usErreur = DEVIO_NOT_FOUND ;
_DEVIO_PASSPORT sPassport ;
//_DEVIO_TIME		sTime;
//_DEVIO_VALUE    sValue;
_DEVIO_OBJECT_HANDLE hHandleEntiteGroup;
ULONG	ulCmp2;

	if(!sDevIOClient.bStop)
	{
		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(!usErreur)
		{
			// Si déjà suspendu, on ne fait rien
			if(!(sPassport.sMem.psHeader->ulClients & DEVIO_SUSPEND))
			{

				if(psDevIOId)
				{
					// retourner les informations
					*psDevIOId = sPassport.sId ;  
				}

				// Sauvegarde de l'info (état et valeur) avant inhibition
				DevIOSaveSuspendInfoInternal(sPassport);

				// Mise à jour du statut
				DevIODbSetStatus( sPassport, usTypeSuspend );

				sPassport.sMem.psHeader->ulClients |= DEVIO_SUSPEND;

				// si type Groupe
				if(sPassport.sId.usObjectType == DEVIO_GROUP)
				{
					// Inhiber tous les entites du groupe
					for(ulCmp2 = 0 ; ulCmp2 < sDevIOGroupLink.ulNumber ; ulCmp2++)
					{
						// si le groupe de la table de liaison (GroupLink)
						// correspond a celui a inhiber
						if(sPassport.sId.ulObjectNumber ==
							sDevIOGroupLink.psGroupLink[ulCmp2].usGroupNumber )
						{
							usErreur = DevIONumType2Handle(
							sDevIOGroupLink.psGroupLink[ulCmp2].usObjectType ,
							sDevIOGroupLink.psGroupLink[ulCmp2].ulObjectNumber ,
										&hHandleEntiteGroup);
							if(!usErreur)
							{
								// @@ BG reentrence
								DevIOSuspendInternal(NULL,hHandleEntiteGroup,psDevIOId,usTypeSuspend);
							}
						}
					}
				}
			}
		}
	}

return(usErreur);
}

DEVIO_API USHORT DevIOSuspend(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
							  _PDEVIO_ID psDevIOId)

{
USHORT usErreur = DEVIO_NOT_FOUND ;

	usErreur = DevIoDBLock("DevIOSuspend");

	if(!usErreur)
	{
		usErreur = DevIOSuspend2(pszName,hDevIOHandle,psDevIOId);
	
		DevIoDBUnLock("DevIOSuspend");
	}

return(usErreur);
}

DEVIO_API USHORT DevIOSuspend2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
							  _PDEVIO_ID psDevIOId)

{
USHORT usErreur = DEVIO_NOT_FOUND ;

	usErreur = DevIOSuspendInternal(pszName,hDevIOHandle,psDevIOId,DEVIO_INHIBITION_ON);

return(usErreur);
}

USHORT DevIOResumeInternal(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
							 _PDEVIO_ID psDevIOId,USHORT usTypeSuspend)
{
USHORT usErreur = DEVIO_NOT_FOUND ;
_DEVIO_PASSPORT sPassport ;
_DEVIO_OBJECT_HANDLE hHandleEntiteGroup;
ULONG	ulCmp2;

_DEVIO_TIME		sLastTime;
_DEVIO_VALUE    sLastValue1, sLastValue2;
_DEVIO_FILE_ATTRIBUTS sLastFileAtt;
USHORT			usLastState;
BOOL			bChange;

	if(!sDevIOClient.bStop)
	{
		// récupérer tous les adress DB liées à cette données et son
		// identité (Handle, type, num...
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(!usErreur )
		{
			if(psDevIOId)
			{
				// retourner les informations
				*psDevIOId = sPassport.sId ;  
			}

			sPassport.sMem.psHeader->ulClients &= ~DEVIO_SUSPEND;

			// Mise à jour du statut
			DevIODbSetStatus( sPassport, usTypeSuspend );

			// S.M. 22/06/04 
			// Récupération des dernieres modifications qui se sont passées durant l'inhibition
			usErreur = DevIOUnsaveSuspendInfo( hDevIOHandle, &sLastValue1, &sLastValue2, &sLastFileAtt,
												&usLastState, &sLastTime, &bChange );

			if( usErreur != DEVIO_NOT_FOUND )
			{
				// On met à jour s'il y a eu des modifs
				if(bChange)
				{
					DevIODbSet( sPassport, sLastValue1, sLastValue2, sLastFileAtt, usLastState, sLastTime );
				}
			}
			else
			{
				usErreur = DEVIO_OK;
			}

			// FD 30/11/2005 : Si c'est une variable qui est désinhibée, il faut la recalculer
			if(sPassport.sId.usObjectType == DEVIO_DATA_PHYSICAL    ||
			   sPassport.sId.usObjectType == DEVIO_DATA_LOGICAL     ||
			   sPassport.sId.usObjectType == DEVIO_DATA_ALARM       ||
			   sPassport.sId.usObjectType == DEVIO_DATA_COUNTER     ||
			   sPassport.sId.usObjectType == DEVIO_DATA_CHRONOMETER    )
			{
				DevIOInterpreteEquation(sPassport.sId.hObjectHandle,
										sPassport.sId.usObjectType,
										sPassport.sId.ulObjectNumber);
			}

			// si type Groupe
			if(sPassport.sId.usObjectType == DEVIO_GROUP)
			{
				// Inhiber tous les entites du groupe
				for(ulCmp2 = 0 ; ulCmp2 < sDevIOGroupLink.ulNumber ; ulCmp2++)
				{
					// si le groupe de la table de liaison (GroupLink)
					// correspond a celui a inhiber
					if(sPassport.sId.ulObjectNumber ==
						sDevIOGroupLink.psGroupLink[ulCmp2].usGroupNumber )
					{
						usErreur = DevIONumType2Handle(
						sDevIOGroupLink.psGroupLink[ulCmp2].usObjectType ,
						sDevIOGroupLink.psGroupLink[ulCmp2].ulObjectNumber ,
									&hHandleEntiteGroup);
						if(!usErreur)
						{
							// @@ BG reentrence
							DevIOResumeInternal(NULL,hHandleEntiteGroup,psDevIOId,usTypeSuspend);
						}
					}
				}
			}

		}
	}

return(usErreur);
}

DEVIO_API USHORT DevIOResume(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
							  _PDEVIO_ID psDevIOId)

{
USHORT usErreur = DEVIO_NOT_FOUND ;

	usErreur = DevIoDBLock("DevIOResume");

	if(!usErreur)
	{
		usErreur = DevIOResume2(pszName,hDevIOHandle,psDevIOId);

		DevIoDBUnLock("DevIOResume");
	}

return(usErreur);
}

DEVIO_API USHORT DevIOResume2(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
							  _PDEVIO_ID psDevIOId)

{
USHORT usErreur = DEVIO_NOT_FOUND ;

	usErreur = DevIOResumeInternal(pszName,hDevIOHandle,psDevIOId,DEVIO_INHIBITION_OFF);

return(usErreur);
}

DEVIO_API USHORT DevIOAddTriggerSuspendResume(
		PSZ pszTriggerName,_DEVIO_OBJECT_HANDLE	hDevIOTriggerHandle,
		PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,USHORT usInitialState,
		BOOL bExclusively,
		_PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_OK;
ULONG ulCmp,ulCmpFree;
_DEVIO_ID sDevIOId;
_DEVIO_PASSPORT sPassport ;
UCHAR pszNameOrigine[DEVIO_LEN_OBJECT_LONG_NAME +1];

	ulCmpFree = DEVIO_UNSIGNIFIANT;

	usErreur = DevIoDBLock("DevIOAddTriggerSuspendResume");

	if(!usErreur)
	{
		// obtenir le passport de l'inhibé
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			for(ulCmp = 0 ; ulCmp < sDevIOInhibition.ulNumber ; ulCmp++)
			{
				// on regarde si l'entité est dans la table, comme déja inhibable
				// il peut y avoir plusieurs enregistrement pour une même entité...
				if((sDevIOInhibition.psInhibition[ulCmp].ulDestinationObjectNumber == 
						sPassport.sId.ulObjectNumber ) &&
					(sDevIOInhibition.psInhibition[ulCmp].usDestinationObjectType == 
						sPassport.sId.usObjectType ) && 
						( sDevIOInhibition.psInhibition[ulCmp].usOriginObjectType == DEVIO_TASK
						&& sDevIOInhibition.psInhibition[ulCmp].ulOriginObjectNumber != DEVIO_UNSIGNIFIANT) )
				{
					if(bExclusively)
					{
						// on ne peut pas le faire
						// on indique en retour l'inhibant
						if(psDevIOId)
						{
							// on retourne qui inhibe
							usErreur = DevIONumType2Handle(
								sDevIOInhibition.psInhibition[ulCmp].usOriginObjectType,
								sDevIOInhibition.psInhibition[ulCmp].ulOriginObjectNumber,
											&psDevIOId->hObjectHandle);
							if(!usErreur)
							{
								usErreur = DevIOGetIdentity(pszNameOrigine,
														hDevIOHandle,
														psDevIOId);
							}
						}

						// on  veut être inhibé que par une source
						usErreur = DEVIO_INHIBITION ;
						break;
					}
				}
				else
				{
					if(sDevIOInhibition.psInhibition[ulCmp].ulOriginObjectNumber 
										== DEVIO_UNSIGNIFIANT)
					{
						// on repère cette place
						ulCmpFree = ulCmp ;
					}
				}
			}	
		}

		if(!usErreur)
		{
			if(ulCmpFree == DEVIO_UNSIGNIFIANT)
			{
				if(sDevIOInhibition.ulNumber)
				{
					// pas de place de libre : il faut réalouer et prendre le dernier
					sDevIOInhibition.psInhibition = MemRealloc(sDevIOInhibition.psInhibition,
																(sDevIOInhibition.ulNumber+1)*
																sizeof(_DEVIO_OBJECT_LINK));
				}
				else
				{
					// pas de place de libre : il faut allouer
					sDevIOInhibition.psInhibition = MemAlloc((sDevIOInhibition.ulNumber+1)*
																sizeof(_DEVIO_OBJECT_LINK));
				}

				if(sDevIOInhibition.psInhibition)
				{
					ulCmpFree = sDevIOInhibition.ulNumber; // le nouveau
					// un en plus
					sDevIOInhibition.ulNumber += 1 ;
				}
			}

			usErreur = DevIOGetIdentity(pszTriggerName,
											hDevIOTriggerHandle,
											&sDevIOId);
			if(!usErreur)
			{
				sDevIOInhibition.psInhibition[ulCmpFree].usOriginObjectType = sDevIOId.usObjectType;
				sDevIOInhibition.psInhibition[ulCmpFree].ulOriginObjectNumber = sDevIOId.ulObjectNumber;
				sDevIOInhibition.psInhibition[ulCmpFree].usDestinationObjectType = sPassport.sId.usObjectType;
				sDevIOInhibition.psInhibition[ulCmpFree].ulDestinationObjectNumber = sPassport.sId.ulObjectNumber;

				// on a mis l'entité sous contrôle d'inhibition.
				// on la place dans l'état initial INIBEE / ACTIVE.
				switch(usInitialState)
				{
				case DEVIO_INHIBITION_ON:
					DevIOSuspendInternal(NULL,sPassport.sId.hObjectHandle,&sDevIOId,DEVIO_INHIBITION_ON);
					break;
				case DEVIO_INHIBITION_OFF:
					DevIOResumeInternal(NULL,sPassport.sId.hObjectHandle,&sDevIOId,DEVIO_INHIBITION_OFF);
					break;
				default :
					break;
				}

				//sauvegarder dans le fichier
				usErreur = DevIOUpDateInhibitionFile();

				if(psDevIOId)
				{
					// on retourne qui inhibe
					*psDevIOId = sDevIOId;
				}
			}
		}

		DevIoDBUnLock("DevIOAddTriggerSuspendResume");
	}
return (usErreur);
}


DEVIO_API USHORT DevIOSuppressTriggerSuspendResume(
		PSZ pszTriggerName,_DEVIO_OBJECT_HANDLE	hDevIOTriggerHandle,
		PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,USHORT usInitialState,
		_PDEVIO_ID psDevIOId)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_PASSPORT sPassport,sPassportTrigger ;
ULONG	ulCmp;

	usErreur = DevIoDBLock("DevIOSuppressTriggerSuspendResume");

	if(!usErreur)
	{

		// obtenir le passport de l'inhibé
		usErreur = DevIOGetPassport(pszName,hDevIOHandle,&sPassport) ;

		if(usErreur != DEVIO_NOT_FOUND)
		{
			// obtenir le passport de l'inhibant
			usErreur = DevIOGetPassport(pszTriggerName,hDevIOTriggerHandle,&sPassportTrigger) ;

			for(ulCmp = 0 ; ulCmp < sDevIOInhibition.ulNumber ; ulCmp++)
			{
				// on regarde si l'entité est dans la table, comme déja inhibable
				// il peut y avoir plusieurs enregistrement pour une même entité...
				if((sDevIOInhibition.psInhibition[ulCmp].ulDestinationObjectNumber == 
						sPassport.sId.ulObjectNumber ) &&
					(sDevIOInhibition.psInhibition[ulCmp].usDestinationObjectType == 
						sPassport.sId.usObjectType ) &&
					(sDevIOInhibition.psInhibition[ulCmp].ulOriginObjectNumber == 
						sPassportTrigger.sId.ulObjectNumber ) &&
					(sDevIOInhibition.psInhibition[ulCmp].usOriginObjectType == 
						sPassportTrigger.sId.usObjectType )) 					
				{
					sDevIOInhibition.psInhibition[ulCmp].ulOriginObjectNumber = DEVIO_UNSIGNIFIANT;
					// pour ne pas avoir d'erreur lors de la creation dans un espace libre
					sDevIOInhibition.psInhibition[ulCmp].ulDestinationObjectNumber = DEVIO_UNSIGNIFIANT;
				}
			}
		
			// on a mis l'entité sous contrôle d'inhibition.
			// on la place dans l'état initial INIBEE / ACTIVE.
			switch(usInitialState)
			{
			case DEVIO_INHIBITION_ON:
				DevIOSuspendInternal(NULL,sPassport.sId.hObjectHandle,psDevIOId,DEVIO_INHIBITION_ON);
				break;
			case DEVIO_INHIBITION_OFF:
				DevIOResumeInternal(NULL,sPassport.sId.hObjectHandle,psDevIOId,DEVIO_INHIBITION_OFF);
				break;
			default :
				break;
			}
		}

		//sauvegarder dans le fichier
		usErreur = DevIOUpDateInhibitionFile();

		DevIoDBUnLock("DevIOSuppressTriggerSuspendResume");

	}
return(usErreur);
}
// FONCTION : DevIOSetTrigger
//
// COMMENTAIRE		
//
//	Les E/S ou Variables peuvent servir au déclenchement d'action:
// 
//	- d'inhibition hierarchisées
//  - de déclenchement de scripts (émission d'un mails, d'un fichier...)
//  - (futur) d'événement pour un automate à états finis d'actions...
//  - (futur) d'émission d'un ensemble de consignes
//
// PARAMETRES:
//
// CODE DE RETOUR:
//

DEVIO_API USHORT DevIOSetTriggerInhibition(_PDEVIO_PASSPORT psPassport,
					 PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
					enum e_DEVIO_IOType usDevioObjectType,_DEVIO_VALUE sValue,
					_DEVIO_STATE usObjectState,
					_DEVIO_TIME  sTime, USHORT usTypeSuspend,USHORT usTypeResume)
{
USHORT usErreur = DEVIO_OK;
ULONG ulCmp;
_DEVIO_ID sDevIOId;
_DEVIO_OBJECT_HANDLE hHandleOut;

	usErreur = DevIoDBLock("DevIOSetTriggerInhibition");

	if(!usErreur)
	{

		for(ulCmp = 0 ; ulCmp < sDevIOInhibition.ulNumber ; ulCmp++)
		{
		// on regarde si l'entité est dans la table, comme déclencheur d'inhibition
		// il peut y avoir plusieurs enregistrement pour une même entité source...
		if((sDevIOInhibition.psInhibition[ulCmp].ulOriginObjectNumber == 
				psPassport->sId.ulObjectNumber ) &&
			(sDevIOInhibition.psInhibition[ulCmp].usOriginObjectType == 
				psPassport->sId.usObjectType ))
			{
				// obtenir le handle de la donnée à inhiber
				usErreur = DevIONumType2Handle(
							sDevIOInhibition.psInhibition[ulCmp].usDestinationObjectType,
							sDevIOInhibition.psInhibition[ulCmp].ulDestinationObjectNumber,
							&hHandleOut);

				if(!usErreur)
				{
					// Ok : on inhibe ou désinhibe l'entité cible
					if(sValue.b)
					{
						// inhibition
						DevIOSuspendInternal(NULL,hHandleOut,&sDevIOId,usTypeSuspend);
					}
					else
					{
						// désinhibition
						DevIOResumeInternal(NULL,hHandleOut,&sDevIOId,usTypeResume);

					}
				}
			}
		}

		DevIoDBUnLock("DevIOSetTriggerInhibition");

	}
return(usErreur);
}
