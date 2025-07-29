/******************************************************************************/
//
// NOM DU FICHIER: archive.c
//								
//   COMMENTAIRES:				
//
//   Fichier des fonctions d'archivage des données dans des fichiers TEXTE
//   de type tabulés EXCEL, avec durée de vie.
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			29/07/2002
//	Produit déposé APP
//
/******************************************************************************/

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4250 4091 )
#endif

#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	       // déclarations OS2
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#ifdef __cplusplus
extern "C" {
#endif
#include "servren.h"
#include "serv.h"

#include "lnk.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"

#include "DevioArchives.h"
#ifdef __cplusplus
}
#endif

#include <string>
#include <map>


bool operator>=(  const _DEVIO_TIME &lhs,const _DEVIO_TIME &rhs)
{
	if(lhs.ulTimeT > rhs.ulTimeT) return true;
	if(lhs.ulTimeT < rhs.ulTimeT) return false;

	if(lhs.usMs >= rhs.usMs) return true;
	
	return false;
}




extern "C" {
	VOID DevIOPushHisto( PDEVIO_SRV_HISTORICAL_RECORD histo, ULONG size, BOOL alarm );
	USHORT DevIOSetCnxToArchives2( PVOID pvData, USHORT usRid, PSZ pszSource );
	PSZ DevIORid2Text(USHORT usRid);
	USHORT DevIOCnxLogMsg( USHORT usEntity, PSZ pszEquipment, PSZ pszFormat, ... );
}

typedef struct _DevioArchiveCnxHisto {
	_DevioArchiveCnxHisto()
		: ulHandle(0)
		, usCnxTypeRecord(0)
		, usDcnxTypeRecord(0)
		, usCnxStatus(0)
		, usDcnxStatus(0)
		, usCnxRid(0)
		, usDcnxRid(0)
		, bIn(false)
		, bArchiveCnx(false)
		, bArchiveDcnx(false)
	{
		sCnxTime.ulTimeT = 0;
		sCnxTime.usMs = 0;

		sDcnxTime.ulTimeT = 0;
		sDcnxTime.usMs = 0;
	}

	std::string	Channel;
	std::string IE;
	std::string CallAddress;
	std::string EquipmentName;
	std::string EquipmentAddress;
	ULONG	ulHandle;
	_DEVIO_TIME	sCnxTime;
	_DEVIO_TIME	sDcnxTime;
	USHORT usCnxTypeRecord;
	USHORT usDcnxTypeRecord;
	USHORT usCnxStatus;
	USHORT usDcnxStatus;
	USHORT usCnxRid;
	USHORT usDcnxRid;
	bool	bIn;
	bool    bArchiveCnx;
	bool    bArchiveDcnx;

} _DEVIO_ARCH_CNX_HISTO, *_PDEVIO_ARCH_CNX_HISTO;

typedef std::map<std::string,_PDEVIO_ARCH_CNX_HISTO> ARCHIVE_CNX_MAP;
ARCHIVE_CNX_MAP cnxMap;


VOID ArchivesStatusReq(_PDEVIO_ARCH_CNX_HISTO psCnxhisto ,std::string name)
{
	if(psCnxhisto->Channel.empty())
		psCnxhisto->Channel = name;
	DevIOGetTime( &psCnxhisto->sCnxTime);
	psCnxhisto->bIn = true;
	//DDM6425
	psCnxhisto->usCnxStatus = DEVIO_RING_INDICATION; 
	psCnxhisto->usCnxRid = DEVIO_RID_STATUS; 
	psCnxhisto->usCnxTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN;
	psCnxhisto->usDcnxTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN;
}
VOID  ArchivesEqReq(_PDEVIO_ARCH_CNX_HISTO psCnxhisto,PDEVIO_SRV_IOCTRL_EQUIPMENT psReqIOCtrlEquipment)
{
	if(psCnxhisto->Channel.empty())
		psCnxhisto->Channel = std::string((PSZ)psReqIOCtrlEquipment->sEquipment[0].aucAddress);
	if(psCnxhisto->IE.empty())
		psCnxhisto->IE = std::string((PSZ)psReqIOCtrlEquipment->sHeader.sPassport.psEquipmentInterface);
	if(psCnxhisto->EquipmentName.empty())
		psCnxhisto->EquipmentName = std::string((PSZ)psReqIOCtrlEquipment->sHeader.sPassport.sId.aucName);
	if(psCnxhisto->EquipmentAddress.empty())
		psCnxhisto->EquipmentAddress = std::string((PSZ)psReqIOCtrlEquipment->sEquipment[0].aucAddress);

	switch(psReqIOCtrlEquipment->sIoCtrl.usFunction)
	{
		case DEVIO_CNX_UNSOLLICITED:
			psCnxhisto->bIn = true;	
			psCnxhisto->usCnxTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_CNX;
			psCnxhisto->usCnxRid = DEVIO_RID_UNSOLLICITED_CONNECTION;
			if(psReqIOCtrlEquipment->sEquipment[0].sStatus.usEquipment == DEVIO_EQUIPMENT_CONNECTION)
				psCnxhisto->usCnxStatus = DEVIO_CONNECTION;
			else
				psCnxhisto->usCnxStatus = DEVIO_PROCEEDING;
			if( psCnxhisto->sCnxTime.ulTimeT == 0 )
			{
				DevIOGetTime( &psCnxhisto->sCnxTime );
			}
			if(psCnxhisto->usCnxStatus != DEVIO_CONNECTION)
			{
				psCnxhisto->usDcnxTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_DCNX;
				psCnxhisto->usDcnxRid = DEVIO_RID_DISCONNECTION;
				psCnxhisto->usDcnxStatus = DEVIO_DISCONNECTION;
				if( psCnxhisto->sDcnxTime.ulTimeT == 0 )
					DevIOGetTime( &psCnxhisto->sDcnxTime );
			}
			break;
		case DEVIO_CNX :
			psCnxhisto->usCnxTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_CNX;
			psCnxhisto->usCnxRid = DEVIO_RID_CONNECTION;
			if(psReqIOCtrlEquipment->sEquipment[0].sStatus.usEquipment == DEVIO_EQUIPMENT_CONNECTION)
				psCnxhisto->usCnxStatus = DEVIO_CONNECTION;
			else
				psCnxhisto->usCnxStatus = DEVIO_PROCEEDING;
			if( psCnxhisto->sCnxTime.ulTimeT == 0 )
			{
				DevIOGetTime( &psCnxhisto->sCnxTime );
			}
			if(psCnxhisto->usCnxStatus != DEVIO_CONNECTION)
			{
				psCnxhisto->usDcnxTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_DCNX;
				psCnxhisto->usDcnxRid = DEVIO_RID_DISCONNECTION;
				psCnxhisto->usDcnxStatus = DEVIO_DISCONNECTION;
				if( psCnxhisto->sDcnxTime.ulTimeT == 0 )
					DevIOGetTime( &psCnxhisto->sDcnxTime );
			}
			break;
		case DEVIO_DCNX_UNSOLLICITED :
			
			psCnxhisto->usDcnxRid = DEVIO_RID_UNSOLLICITED_DISCONNECTION;
		case DEVIO_DISCNX :
			if(!psCnxhisto->usDcnxRid)
				psCnxhisto->usDcnxRid = DEVIO_RID_DISCONNECTION;
			psCnxhisto->usDcnxTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_DCNX;
			psCnxhisto->usDcnxStatus = DEVIO_DISCONNECTION;
			if( psCnxhisto->sDcnxTime.ulTimeT == 0 )
				DevIOGetTime( &psCnxhisto->sDcnxTime );
			break;
	}		
}

VOID  ArchivesCnxReqWithoutChannel(_PDEVIO_ARCH_CNX_HISTO psCnxhisto, PDEVIO_SRV_CNX psCnx, USHORT usRid )
{
	bool identification=true;
	if(psCnxhisto->Channel.empty())
		psCnxhisto->Channel = std::string((PSZ)psCnx->aucEquipmentAddress);
	if(psCnxhisto->IE.empty())
		psCnxhisto->IE = std::string((PSZ)psCnx->aucEquipmentInterfaceName);
	if(strlen((PSZ)psCnx->aucEquipmentName))
	{
		if(psCnxhisto->EquipmentName.empty())
		{
			psCnxhisto->EquipmentName = std::string((PSZ)psCnx->aucEquipmentName);
			psCnxhisto->ulHandle = psCnx->sHeader.sPassport.sId.hObjectHandle;
		}
	}
	if(strlen((PSZ)psCnx->aucEquipmentAddress))
	{
	if(psCnxhisto->EquipmentAddress.empty())
			psCnxhisto->EquipmentAddress = std::string((PSZ)psCnx->aucEquipmentAddress);
	}
	if(psCnxhisto->EquipmentName.empty() || psCnxhisto->EquipmentAddress.empty())
		identification=false;

	if(identification)
	{
		switch( usRid )
		{
			case DEVIO_RID_INCOMING_FAIL_IDENT:
			case DEVIO_RID_UNSOLLICITED_CONNECTION:
				psCnxhisto->bIn = true;
				psCnxhisto->usCnxRid = DEVIO_RID_UNSOLLICITED_CONNECTION;
				psCnxhisto->usCnxStatus = psCnx->sHeader.sStatus.usEquipment;
				psCnxhisto->usCnxTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_CNX;
				if( psCnxhisto->sCnxTime.ulTimeT == 0 )
				{
					DevIOGetTime( &psCnxhisto->sCnxTime );
					psCnxhisto->sDcnxTime.ulTimeT = 0;
					psCnxhisto->sDcnxTime.usMs = 0;
				}
				break;
			case DEVIO_RID_UNSOLLICITED_DISCONNECTION:
				psCnxhisto->usDcnxRid = DEVIO_RID_UNSOLLICITED_DISCONNECTION;
				psCnxhisto->usDcnxStatus = psCnx->sHeader.sStatus.usChannel;
				psCnxhisto->usDcnxTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_DCNX;
				if( psCnxhisto->sDcnxTime.ulTimeT == 0 )
					DevIOGetTime( &psCnxhisto->sDcnxTime );
				break;
		}

	}
	else
	{
		psCnxhisto->bIn = true;
		psCnxhisto->usCnxTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN;
		psCnxhisto->usDcnxTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN;
		psCnxhisto->usCnxStatus = DEVIO_CONNECTION;
		psCnxhisto->usDcnxStatus = DEVIO_DISCONNECTION;
		DevIOGetTime( &psCnxhisto->sCnxTime );
		DevIOGetTime( &psCnxhisto->sDcnxTime );
	}
}


VOID ArchivesCnxReq(_PDEVIO_ARCH_CNX_HISTO psCnxhisto, PDEVIO_SRV_CNX psCnx, USHORT usRid )
{
	if(psCnxhisto->Channel.empty())
		psCnxhisto->Channel = std::string((PSZ)psCnx->sChannel.sHeader.aucName);
	if(psCnxhisto->IE.empty())
		psCnxhisto->IE = std::string((PSZ)psCnx->aucEquipmentInterfaceName);
	if(psCnxhisto->CallAddress.empty())
		psCnxhisto->CallAddress = std::string((PSZ)psCnx->aucEquipmentCallAddress);

	if(strlen((PSZ)psCnx->aucEquipmentName))
	{
		if(psCnxhisto->EquipmentName.empty())
		{
			psCnxhisto->EquipmentName = std::string((PSZ)psCnx->aucEquipmentName);
			psCnxhisto->ulHandle = psCnx->sHeader.sPassport.sId.hObjectHandle;
		}
	}
	if(strlen((PSZ)psCnx->aucEquipmentAddress))
	{
		if(psCnxhisto->EquipmentAddress.empty())
			psCnxhisto->EquipmentAddress = std::string((PSZ)psCnx->aucEquipmentAddress);
	}

	if(psCnxhisto->EquipmentName.empty() || psCnxhisto->EquipmentAddress.empty())
	{
		psCnxhisto->usCnxTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN;
		psCnxhisto->usDcnxTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN;
	}
	else
	{
		psCnxhisto->usCnxTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_CNX;
		psCnxhisto->usDcnxTypeRecord = HISTO_RECORD_TYPE_EQUIPMENT_DCNX;
	}

	switch( usRid )
	{
	    case DEVIO_RID_INCOMING_FAIL_IDENT:
		case DEVIO_RID_UNSOLLICITED_CONNECTION:
			psCnxhisto->bIn = true;
			psCnxhisto->usCnxRid = DEVIO_RID_UNSOLLICITED_CONNECTION;
			psCnxhisto->usCnxStatus = psCnx->sHeader.sStatus.usChannel;
			if( psCnxhisto->sCnxTime.ulTimeT == 0 )
			{
				DevIOGetTime( &psCnxhisto->sCnxTime );
				psCnxhisto->sDcnxTime.ulTimeT = 0;
				psCnxhisto->sDcnxTime.usMs = 0;
			}
			break;
		case DEVIO_RID_CONNECTION:
			
			if(	(psCnx->sHeader.sStatus.usChannel == DEVIO_CONNECTION)||
				(psCnx->sHeader.sStatus.usChannel == DEVIO_PROCEEDING)	)
			{
				psCnxhisto->usCnxRid = DEVIO_RID_CONNECTION;			
				psCnxhisto->usCnxStatus = psCnx->sHeader.sStatus.usChannel;
				if( psCnxhisto->sCnxTime.ulTimeT == 0 )
				{
					DevIOGetTime( &psCnxhisto->sCnxTime );
					psCnxhisto->sDcnxTime.ulTimeT = 0;
					psCnxhisto->sDcnxTime.usMs = 0;
				}
			}
			else
			{
				psCnxhisto->usDcnxRid = DEVIO_RID_DISCONNECTION;
				psCnxhisto->usDcnxStatus = psCnx->sHeader.sStatus.usChannel;
				DevIOGetTime( &psCnxhisto->sDcnxTime );
			}
			break;
		case DEVIO_RID_UNSOLLICITED_DISCONNECTION:
			psCnxhisto->usDcnxRid = DEVIO_RID_UNSOLLICITED_DISCONNECTION;
		case DEVIO_RID_DISCONNECTION:
			if(!psCnxhisto->usDcnxRid)
				psCnxhisto->usDcnxRid = DEVIO_RID_DISCONNECTION;
			if(psCnx->sHeader.sStatus.usChannel == DEVIO_CONNECTION) //cas du channel IP connecté sur d'autre equipement
				psCnxhisto->usDcnxStatus = DEVIO_DISCONNECTION;
			else
				psCnxhisto->usDcnxStatus = psCnx->sHeader.sStatus.usChannel;
			if( psCnxhisto->sDcnxTime.ulTimeT == 0 )
				DevIOGetTime( &psCnxhisto->sDcnxTime );
			break;
	}
}

VOID WriteCnxArchive(_PDEVIO_ARCH_CNX_HISTO psCnxhisto)
{
	PDEVIO_SRV_HISTORICAL_RECORD psRecord;
	psRecord = (PDEVIO_SRV_HISTORICAL_RECORD)MemAlloc( sizeof( DEVIO_SRV_HISTORICAL_RECORD ));
	memset( psRecord, 0, sizeof( DEVIO_SRV_HISTORICAL_RECORD ));

	psRecord->sHistoricalRequest.sHeader.usClientRid = psCnxhisto->usCnxRid;
	psRecord->usNumberOfRecords = 1;

	psCnxhisto->CallAddress.copy((PSZ)psRecord->sHistoricalRequest.aucEquipmentCallAddress,
		min(psCnxhisto->CallAddress.length(),DEVIO_LEN_CALL_ADDRESS) );

	// canal
	std::string canal;
	if(psCnxhisto->Channel != psCnxhisto->EquipmentAddress)
		canal = std::string(sDevIOInitialisation.achComputerName) + std::string("|") + psCnxhisto->Channel;
	else
		canal = std::string(sDevIOInitialisation.achComputerName) + std::string("|NO_CHANNEL");
	canal.copy((PSZ)psRecord->sHistoricalRequest.sHeader.aucChannelInterface,
		min(canal.length(),DEVIO_NAME_LAYER) );
	

	// IE (retirer le nom du serveur de l'IE)
	std::string serveur = std::string((PSZ)pszDevIONameServeur);
	size_t found = psCnxhisto->IE.find(serveur);
	if (found != std::string::npos)
		psCnxhisto->IE.replace(found,serveur.length(),"");

	psCnxhisto->IE.copy((PSZ)psRecord->sHistoricalRequest.aucEquipmentInterface,
		min(psCnxhisto->IE.length(),DEVIO_NAME_LAYER) );

	// passe le nom de l'équipement dans l'adresse (si inconnu, c'est deja son adresse )
	// si c'est son nom, c'est un nom court donc strcpy suffit
	if(!psCnxhisto->EquipmentName.empty())
		psCnxhisto->EquipmentName.copy((PSZ)psRecord->sHistoricalRequest.aucEquipmentAddress,
		min(psCnxhisto->EquipmentName.length(),DEVIO_LEN_ADDRESS_EQUIPMENT) );
	else
		psCnxhisto->EquipmentAddress.copy((PSZ)psRecord->sHistoricalRequest.aucEquipmentAddress,
		min(psCnxhisto->EquipmentAddress.length(),DEVIO_LEN_ADDRESS_EQUIPMENT) );

	// handle equipement
	psRecord->sHistoricalRequest.hEquipmentHandle = psCnxhisto->ulHandle;

	// type d'enregistrement
	psRecord->sRecord[0].usRecordType = psCnxhisto->usCnxTypeRecord;

	// horodatage
	memcpy( &psRecord->sRecord[0].sTime, &psCnxhisto->sCnxTime, sizeof( _DEVIO_TIME ));

	// status connexion
    psRecord->sRecord[0].usState = psCnxhisto->usCnxStatus;

	// valeur IN/OUT
	psRecord->sRecord[0].usObjectType = DEVIO_DATA_BOOL;
	psRecord->sRecord[0].sValue.b = psCnxhisto->bIn;
	
	// push de l'histo
	DevIOPushHisto( psRecord, sizeof( DEVIO_SRV_HISTORICAL_RECORD ), FALSE );



}
VOID WriteDcnxArchive(_PDEVIO_ARCH_CNX_HISTO psCnxhisto)
{
	PDEVIO_SRV_HISTORICAL_RECORD psRecord;
	psRecord = (PDEVIO_SRV_HISTORICAL_RECORD)MemAlloc( sizeof( DEVIO_SRV_HISTORICAL_RECORD ));
	memset( psRecord, 0, sizeof( DEVIO_SRV_HISTORICAL_RECORD ));

	psRecord->sHistoricalRequest.sHeader.usClientRid = psCnxhisto->usDcnxRid;
	psRecord->usNumberOfRecords = 1;

	psCnxhisto->CallAddress.copy((PSZ)psRecord->sHistoricalRequest.aucEquipmentCallAddress,
		min(psCnxhisto->CallAddress.length(),DEVIO_LEN_CALL_ADDRESS) );

	// canal
	std::string canal;
	if(psCnxhisto->Channel != psCnxhisto->EquipmentAddress)
		canal = std::string(sDevIOInitialisation.achComputerName) + std::string("|") + psCnxhisto->Channel;
	else
		canal = std::string(sDevIOInitialisation.achComputerName) + std::string("|NO_CHANNEL");
	canal.copy((PSZ)psRecord->sHistoricalRequest.sHeader.aucChannelInterface,
		min(canal.length(),DEVIO_NAME_LAYER) );

	// IE (retirer le nom du serveur de l'IE)
	std::string serveur = std::string((PSZ)pszDevIONameServeur);
	size_t found = psCnxhisto->IE.find(serveur);
	if (found != std::string::npos)
		psCnxhisto->IE.replace(found,serveur.length(),"");

	psCnxhisto->IE.copy((PSZ)psRecord->sHistoricalRequest.aucEquipmentInterface,
		min(psCnxhisto->IE.length(),DEVIO_NAME_LAYER) );

	// passe le nom de l'équipement dans l'adresse (si inconnu, c'est deja son adresse )
	// si c'est son nom, c'est un nom court donc strcpy suffit
	if(!psCnxhisto->EquipmentName.empty())
		psCnxhisto->EquipmentName.copy((PSZ)psRecord->sHistoricalRequest.aucEquipmentAddress,
		min(psCnxhisto->EquipmentName.length(),DEVIO_LEN_ADDRESS_EQUIPMENT) );
	else
		psCnxhisto->EquipmentAddress.copy((PSZ)psRecord->sHistoricalRequest.aucEquipmentAddress,
		min(psCnxhisto->EquipmentAddress.length(),DEVIO_LEN_ADDRESS_EQUIPMENT) );

	// handle equipement
	psRecord->sHistoricalRequest.hEquipmentHandle = psCnxhisto->ulHandle;

	// type d'enregistrement
	psRecord->sRecord[0].usRecordType = psCnxhisto->usDcnxTypeRecord;

	// horodatage
	memcpy( &psRecord->sRecord[0].sTime, &psCnxhisto->sDcnxTime, sizeof( _DEVIO_TIME ));

	// status connexion
	if(psCnxhisto->usDcnxRid == DEVIO_RID_UNSOLLICITED_DISCONNECTION)
		psRecord->sRecord[0].usState = DEVIO_UNSOLICITED_DISCONNECTION;
	else
		psRecord->sRecord[0].usState = psCnxhisto->usDcnxStatus;

	// valeur IN/OUT
	psRecord->sRecord[0].usObjectType = DEVIO_DATA_BOOL;
	psRecord->sRecord[0].sValue.b = psCnxhisto->bIn;
	
	// push de l'histo
	DevIOPushHisto( psRecord, sizeof( DEVIO_SRV_HISTORICAL_RECORD ), FALSE );

}

VOID WriteArchive(_PDEVIO_ARCH_CNX_HISTO psCnxhisto)
{
	if(!psCnxhisto->bArchiveCnx)
	{
		if((psCnxhisto->sCnxTime.ulTimeT != 0))
		{
			if( psCnxhisto->sDcnxTime >= psCnxhisto->sCnxTime ) 
			{
				WriteCnxArchive(psCnxhisto);
				psCnxhisto->bArchiveCnx = true;
			}
			else if(!psCnxhisto->EquipmentName.empty() && !psCnxhisto->EquipmentAddress.empty() && !psCnxhisto->IE.empty() && ((psCnxhisto->usCnxStatus == DEVIO_CONNECTION)||(psCnxhisto->usCnxStatus == DEVIO_EQUIPMENT_CONNECTION)))
			{
				WriteCnxArchive(psCnxhisto);
				psCnxhisto->bArchiveCnx = true;
			}
		}
	}
	if(!psCnxhisto->bArchiveDcnx)
	{
		if((psCnxhisto->sCnxTime.ulTimeT != 0))
		{
			if( psCnxhisto->sDcnxTime >= psCnxhisto->sCnxTime ) 
			{
				WriteDcnxArchive(psCnxhisto);
				psCnxhisto->bArchiveDcnx = true;
			}

		}
	}
}
VOID TraceArchiveCnx(_PDEVIO_ARCH_CNX_HISTO psCnxhisto, USHORT usRid, PSZ pszSource)
{

	std::string RidCnx = std::string((PSZ) DevIORid2Text(psCnxhisto->usCnxRid) );
	std::string RidDcnx = std::string((PSZ) DevIORid2Text(psCnxhisto->usDcnxRid) );
	std::string CnxStatus = std::string((PSZ) DevIOStatus2Text((e_DEVIO_Status) psCnxhisto->usCnxStatus) );
	std::string DcnxStatus = std::string((PSZ) DevIOStatus2Text((e_DEVIO_Status) psCnxhisto->usDcnxStatus) );




	struct tm tmCnx;
	struct tm tmDcnx;
	time_t cnxTime = psCnxhisto->sCnxTime.ulTimeT;
	time_t dcnxTime = psCnxhisto->sDcnxTime.ulTimeT;

	tmCnx = *localtime(&cnxTime);
	tmDcnx = *localtime(&dcnxTime);
	UCHAR aucTimeCnx[128];
	UCHAR aucTimeDcnx[128];
	sprintf((PSZ)aucTimeCnx,"%4.4d/%2.2d/%2.2d %2.2d:%2.2d:%2.2d,%3.3d",
		tmCnx.tm_year + 1900, tmCnx.tm_mon + 1, tmCnx.tm_mday,
		tmCnx.tm_hour, tmCnx.tm_min, tmCnx.tm_sec ,psCnxhisto->sCnxTime.usMs );
	sprintf((PSZ)aucTimeDcnx,"%4.4d/%2.2d/%2.2d %2.2d:%2.2d:%2.2d,%3.3d",
		tmDcnx.tm_year + 1900, tmDcnx.tm_mon + 1, tmDcnx.tm_mday,
		tmDcnx.tm_hour, tmDcnx.tm_min, tmDcnx.tm_sec ,psCnxhisto->sDcnxTime.usMs );
	

	DevIOLogMsg( "DevIOSetCnxToArchives2", "[RID='%s' Src:'%s' Ch:'%s' Eq:'%s' Add:'%s' Call:'%s' IE:'%s'][%sCnx at:'%s' RID:'%s' State:'%s' RecType:'%u' %s][%sDcnx at:'%s' RID:'%s' State:'%s' RecType:'%u' %s]",
				 DevIORid2Text( usRid ),
				 pszSource,
				 psCnxhisto->Channel.c_str(),
				 psCnxhisto->EquipmentName.c_str(),
				 psCnxhisto->EquipmentAddress.c_str(),
				 psCnxhisto->CallAddress.c_str(),
				 psCnxhisto->IE.c_str(),
				 psCnxhisto->bIn? "In " : "",
				 psCnxhisto->sCnxTime.ulTimeT? (PSZ) aucTimeCnx:"",
				 psCnxhisto->usCnxRid? RidCnx.c_str():"unknown",
				 psCnxhisto->usCnxStatus? CnxStatus.c_str():"unknown",
				 psCnxhisto->usCnxTypeRecord,
				 psCnxhisto->bArchiveCnx?"ARCHIVED":"NOT ARCHIVED",
				 (psCnxhisto->usDcnxRid == DEVIO_RID_UNSOLLICITED_DISCONNECTION)?"Unsoll " : "",
				 psCnxhisto->sDcnxTime.ulTimeT? (PSZ) aucTimeDcnx:"",
				 psCnxhisto->usDcnxRid? RidDcnx.c_str():"unknown",
				 psCnxhisto->usDcnxStatus? DcnxStatus.c_str():"unknown",
				 psCnxhisto->usDcnxTypeRecord,
				 psCnxhisto->bArchiveDcnx ? "ARCHIVED" : "NOT ARCHIVED");

	DevIOCnxLogMsg( 0, "DevIOSetCnxToArchives2", "[RID='%s' Src:'%s' Ch:'%s' Eq:'%s' Add:'%s' Call:'%s' IE:'%s'][%sCnx at:'%s' RID:'%s' State:'%s' RecType:'%u' %s][%sDcnx at:'%s' RID:'%s' State:'%s' RecType:'%u' %s]",
				 DevIORid2Text( usRid ),
				 pszSource,
				 psCnxhisto->Channel.c_str(),
				 psCnxhisto->EquipmentName.c_str(),
				 psCnxhisto->EquipmentAddress.c_str(),
				 psCnxhisto->CallAddress.c_str(),
				 psCnxhisto->IE.c_str(),
				 psCnxhisto->bIn ? "In " : "",
				 psCnxhisto->sCnxTime.ulTimeT? (PSZ) aucTimeCnx : "",
				 psCnxhisto->usCnxRid ? RidCnx.c_str() : "unknown",
				 psCnxhisto->usCnxStatus ? CnxStatus.c_str() : "unknown",
				 psCnxhisto->usCnxTypeRecord,
				 psCnxhisto->bArchiveCnx ? "ARCHIVED" : "NOT ARCHIVED",
				 (psCnxhisto->usDcnxRid == DEVIO_RID_UNSOLLICITED_DISCONNECTION) ? "Unsoll " : "",
				 psCnxhisto->sDcnxTime.ulTimeT ? (PSZ) aucTimeDcnx : "",
				 psCnxhisto->usDcnxRid ? RidDcnx.c_str() : "unknown",
				 psCnxhisto->usDcnxStatus ? DcnxStatus.c_str() : "unknown",
				 psCnxhisto->usDcnxTypeRecord,
				 psCnxhisto->bArchiveDcnx ? "ARCHIVED" : "NOT ARCHIVED");
}

BOOL bSectionCritiqueArchives2 = FALSE;
CRITICAL_SECTION	sSectionArchives2;



class  DevIOCriticalSectionLock 
{
	public:
		DevIOCriticalSectionLock( CRITICAL_SECTION* pSectionCritique)
			: m_SectionCritique( pSectionCritique )
		{
			EnterCriticalSection(m_SectionCritique);
		}

		~DevIOCriticalSectionLock()
		{
			LeaveCriticalSection(m_SectionCritique);
		}

	private:
		CRITICAL_SECTION* m_SectionCritique;
};


USHORT DevIOSetCnxToArchives2( PVOID pvData, USHORT usRid, PSZ pszSource )
{
USHORT	usErreur = DEVIO_OK;
PDEVIO_SRV_CNX psCnx=NULL;
PDEVIO_SRV_STATUS psReqStatus=NULL;
PDEVIO_SRV_IOCTRL_EQUIPMENT psReqIOCtrlEquipment=NULL;
std::string channelName = "";
_DEVIO_ID sDevIOId;
_DEVIO_PASSPORT sPassportCnx;
bool bCnxWithoutChannel = false;

	switch(usRid)
	{
		case DEVIO_RID_CONNECTION:
		case DEVIO_RID_UNSOLLICITED_CONNECTION:
		case DEVIO_RID_DISCONNECTION:
		case DEVIO_RID_UNSOLLICITED_DISCONNECTION:
	    case DEVIO_RID_INCOMING_FAIL_IDENT:
			psCnx =  (PDEVIO_SRV_CNX) pvData;
			// recup de l'Id du canal
			usErreur = DevIOGetPassport( (PSZ)psCnx->sChannel.sHeader.aucName, DEVIO_NO_HANDLE, &sPassportCnx );
			if( usErreur != DEVIO_NOT_FOUND )
			{
				if ( sPassportCnx.sId.ulObjectNumber == ID_NULL_ENTITY )
				{
					bCnxWithoutChannel = true;
					channelName = std::string( (PSZ) psCnx->aucEquipmentAddress);
				}
				else
				{
					channelName =  std::string( (PSZ) psCnx->sChannel.sHeader.aucName);
					if(psCnx->sChannelInterface.usType == DEVIO_LNK_ETHERNET) 
						channelName += std::string( (PSZ) psCnx->aucEquipmentCallAddress ); 
				}
			}
			else
			{
				return usErreur;
			}
		break;
		case DEVIO_RID_STATUS:
			psReqStatus = (PDEVIO_SRV_STATUS) pvData;
			
			// retrouver le Handle dans le dico
			usErreur = DevIOGetIdentity(NULL,
										psReqStatus->sObjectId.hObjectHandle,&sDevIOId);
			if(!usErreur && sDevIOId.usObjectType == psReqStatus->sObjectId.usObjectType)
			{
				switch(psReqStatus->sObjectId.usObjectType)
				{
					case DEVIO_CHANNEL :
						if(psReqStatus->sStatus.usChannel == DEVIO_RING_INDICATION)
							channelName =  std::string( (PSZ) sDevIOId.aucName);
					break;
				}
			}
		break;
		case DEVIO_RID_EQUIPMENT:
			psReqIOCtrlEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) pvData;
			if((!strlen((PSZ)psReqIOCtrlEquipment->sHeader.aucChannelAddress))&&
			   (!strlen((PSZ)psReqIOCtrlEquipment->sHeader.aucChannelInterface))	)
				channelName = std::string( (PSZ) psReqIOCtrlEquipment->sEquipment[0].aucAddress); 
			break;
	};
	if(!channelName.empty())
	{
		if(!bSectionCritiqueArchives2)
		{
			InitializeCriticalSection(&sSectionArchives2);
			bSectionCritiqueArchives2 = TRUE;
		}
		DevIOCriticalSectionLock Lock = DevIOCriticalSectionLock(&sSectionArchives2);
	
		ARCHIVE_CNX_MAP::iterator ii = cnxMap.find(channelName);
		_PDEVIO_ARCH_CNX_HISTO psCnxhisto;

		if(ii != cnxMap.end())
		{
			psCnxhisto = ii->second;
			if( ((psCnxhisto->bArchiveCnx)&&(usRid == DEVIO_RID_CONNECTION)&&(psCnx->sHeader.sStatus.usChannel == DEVIO_PROCEEDING))||
				((psCnxhisto->bArchiveCnx)&&(usRid == DEVIO_RID_CONNECTION)&&(psCnx->sHeader.sStatus.usChannel == DEVIO_NOT_AVAILABLE))	)
				return DEVIO_OK;				
			
		}
		else
		{  
			if(strcmp(pszSource,pszDevIONameServeur)==0)
				psCnx->sHeader.sStatus.usChannel = DEVIO_PROCEEDING;

		    if(		(	(usRid == DEVIO_RID_CONNECTION)&&(psCnx->sHeader.sStatus.usChannel == DEVIO_CONNECTION))
				||  (	(usRid == DEVIO_RID_CONNECTION)&&(psCnx->sHeader.sStatus.usChannel == DEVIO_PROCEEDING))
				||	(usRid == DEVIO_RID_UNSOLLICITED_CONNECTION)
				||	(usRid == DEVIO_RID_STATUS)
				||	((usRid == DEVIO_RID_EQUIPMENT)&&(psReqIOCtrlEquipment->sIoCtrl.usClass == DEVIO_CNX))			 )
			{
				psCnxhisto = new _DEVIO_ARCH_CNX_HISTO;
			}
			else
				return DEVIO_NOT_FOUND;
		}
		if(psReqStatus)
		{
			ArchivesStatusReq(psCnxhisto,channelName);
		}
		else if(psCnx)
		{
			if(bCnxWithoutChannel)
				ArchivesCnxReqWithoutChannel(psCnxhisto,psCnx,usRid);
			else
				ArchivesCnxReq(psCnxhisto,psCnx,usRid);
		}
		else if(psReqIOCtrlEquipment)
		{
			ArchivesEqReq(psCnxhisto,psReqIOCtrlEquipment);
		}

		WriteArchive(psCnxhisto);
		TraceArchiveCnx(psCnxhisto,usRid,pszSource);

		if(ii != cnxMap.end())
		{
			if(psCnxhisto->bArchiveCnx && psCnxhisto->bArchiveDcnx)
			{
				cnxMap.erase(channelName);
				delete psCnxhisto;
			}
			else
			{
				cnxMap.erase(channelName);
				cnxMap.insert(std::pair<std::string,_PDEVIO_ARCH_CNX_HISTO>(channelName,psCnxhisto));
			}
		}
		else
		{
			if(!(psCnxhisto->bArchiveCnx && psCnxhisto->bArchiveDcnx))
				cnxMap.insert(std::pair<std::string,_PDEVIO_ARCH_CNX_HISTO>(channelName,psCnxhisto));
			else
				delete psCnxhisto;
		}	
		
	}
return( usErreur );	
}