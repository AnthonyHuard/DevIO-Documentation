#define _DEVIOIMPORTDVO_

#include <windows.h>
#include <stdio.h>

#include "DevIO.h"

#include "DevioDefineDB.h"
#include "DevioImportDvo.h"
#include "DevioInsertDB.h"


#import "..\..\Vendors\Microsoft\redist\ado\msado15.tlb" \
	no_namespace rename("EOF","ADOEOF")


extern S_DEVIO_DICO_MDB sDicoMDB;
extern S_DEVIO_DICO_TYPE sDicoType[DEVIO_MAX_OBJECTS];
extern S_DEVIO_ICPC sDevioICPC;


S_DEVIO_OBJECT_LINK_MDB sObjectLinkGroup;
S_DEVIO_OBJECT_LINK_MDB sObjectLinkContext;
S_DEVIO_OBJECT_LINK_MDB sObjectLinkAcquisition;
S_DEVIO_OBJECT_LINK_MDB sObjectLinkTrigger;
S_DEVIO_OBJECT_LINK_MDB sObjectLinkInhib;

ULONG ulIndexRouteData = 0;
ULONG ulIndexRouteFile = 0;
ULONG ulIndexRouteAna = 0;
ULONG ulIndexRouteLog = 0;

ULONG ulInternalDataID = 0;


S_DEVIO_EXPLOIT_OPTION sExploitOption[] =
{
	{ ARGID_NO_DDE,			"-NO_DDE",				TRUE,	FALSE,	0, "" },
	{ ARGID_NO_SNMP,		"-NO_SNMP",				TRUE,	FALSE,	0, "" },
	{ ARGID_NO_ARCHIVE,		"-NO_ARCHIVE",			TRUE,	FALSE,	0, "" },
	{ ARGID_NO_OPC,			"-NO_OPC",				TRUE,	FALSE,	0, "" },
	{ ARGID_NO_GROUP_OPC,	"-NO_GROUP_OPC",		TRUE,	FALSE,	0, "" },
	{ ARGID_OPCSH,			"-OPCSH",				TRUE,	FALSE,	0, "" },
	{ ARGID_LONGNAME,		"-LONGNAME",			TRUE,	FALSE,	0, "" },
	{ ARGID_SIMUL,			"-SIMUL",				TRUE,	FALSE,	0, "" },
	{ ARGID_WD,				"-WD",					TRUE,	FALSE,	2, "" },
	{ ARGID_IEFLUX,			"-IEFLUX",				TRUE,	FALSE,	0, "" },
	{ ARGID_DBSAVE,			"-DB_SAVE",				TRUE,	FALSE,	1, "" },
	{ ARGID_NO_PERIODIC,	"-NO_PERIODIC",			TRUE,	FALSE,	0, "" },
	{ ARGID_ALL_PERIODIC,	"-ALL_PERIODIC",  		TRUE,	FALSE,	1, "" },
	{ ARGID_SINGLEWRITE,	"-SINGLEWRITE",  		TRUE,	FALSE,	0, "" },
	{ ARGID_NO_INTERPRETER,	"-NO_INTERPRETER",  	TRUE,	FALSE,	0, "" },
	{ ARGID_NO_ITPALLMIN,	"-NO_ITPALLMIN",		FALSE,	TRUE,	0, "" },
	{ ARGID_NO_TOTMIN,		"-NO_TOTMIN",			FALSE,	TRUE,	0, "" },
	{ ARGID_CHRONO,			"-CHRONO_RESOLUTION",	TRUE,	FALSE,	1, "" },
	{ ARGID_CNXALL,			"-CNXALL",				TRUE,	FALSE,	0, "" },
	{ ARGIG_PORTCMD,		"-PORTCMD",				TRUE,	FALSE,	1, "" },
};



BOOL DevioMDBUpdateDictionnary( _DEVIO_OBJECT_HANDLE hHandle )
{
BOOL	bSuccess = FALSE;

DevIO::InsertRequest insertRequest( TABLE_DICO );

	insertRequest	<< DevIO::field( COL_MNEMO_DICO, sDicoMDB.psDicoDvo[hHandle].aucName )
					<< DevIO::field( COL_HANDLE_DICO, sDicoMDB.psDicoDvo[hHandle].hObjectHandle )
					<< DevIO::field( COL_TYPE_DICO, sDicoMDB.psDicoDvo[hHandle].usObjectType )
					<< DevIO::field( COL_NUMTYPE_DICO, sDicoMDB.psDicoDvo[hHandle].usObjectNumber )
					<< DevIO::field( COL_NUMEQ_DICO, sDicoMDB.psDicoLink[hHandle].usEquipment )
					<< DevIO::field( COL_NUMBLOC_DICO, sDicoMDB.psDicoLink[hHandle].usBloc )
					<< DevIO::field( COL_NUMTYPEINTERNE_DICO, sDicoMDB.psDicoLink[hHandle].ulInternalID )
					<< DevIO::field( COL_SNMP_DICO, sDicoMDB.psDicoLink[hHandle].bSNMP )
					<< DevIO::field( COL_DESCRIPTION_DICO, sDicoMDB.psDicoDescription[hHandle].achDescription );

	bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText );

return( bSuccess );
}


BOOL DevioMDBUpdateBoard( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_BOARD psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;

DevIO::InsertRequest insertRequest( TABLE_CARTES );

	// controles
	// aucun

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_ID_CARTES, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_CARTES, psEntity->sHeader.aucName )
						<< DevIO::field( COL_NUMPHYSI_CARTES, 0 )
						<< DevIO::field( COL_TYPE_CARTES, psEntity->usType )
						<< DevIO::field( COL_PARAMETER_CARTES, psEntity->aucParameters )
						<< DevIO::field( COL_ADRESSE_CARTES, psEntity->aucAddress )
						<< DevIO::field( COL_OPC_CARTES, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_CARTES, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_CARTES, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_CARTES, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_CARTES, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_INTERV_CARTES, 0 )
						<< DevIO::field( COL_DOC_CARTES, 0 )
						<< DevIO::field( COL_DESCRIPTION_CARTES, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_DEM_CARTES, 0 )
						<< DevIO::field( COL_DEMVALINIT_CARTES, 0 );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = 0;
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = 0;
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateIC( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_CHANNEL_INTERFACE psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;

DevIO::InsertRequest insertRequest( TABLE_INTERFCANAL );

	// controles
	// aucun

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_ID_INTERFCANAL, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_INTERFCANAL, psEntity->sHeader.aucName )
						<< DevIO::field( COL_FICHIER_INTERFCANAL, psEntity->aucDirFile )
						<< DevIO::field( COL_ARG_INTERFCANAL, psEntity->aucArguments )
						<< DevIO::field( COL_TYPE_INTERFCANAL, psEntity->usType + 1 )
						<< DevIO::field( COL_ECRAN_INTERFCANAL, psEntity->bScreen )
						<< DevIO::field( COL_OPC_INTERFCANAL, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_INTERFCANAL, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_INTERFCANAL, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_INTERFCANAL, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_INTERFCANAL, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_INTERV_INTERFCANAL, 0 )
						<< DevIO::field( COL_DOC_INTERFCANAL, 0 )
						<< DevIO::field( COL_DESCRIPTION_INTERFCANAL, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_DEM_INTERFCANAL, 0 )
						<< DevIO::field( COL_DEMVALINIT_INTERFCANAL, 0 );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = 0;
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = 0;
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdatePC( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_CHANNEL_PARAMETERS psEntity, PS_CLIENT_FLAGS psClientFlags)
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;

DevIO::InsertRequest insertRequest( TABLE_PARAMCANAL );

	// controles
	// aucun

	// cette fonction est appelee 2 fois car le lien IC PC n'existe pas en binaire,
	// et sera eventuellement connu qu'apres l'importation des canaux.
	// (les autres resteront au niveau de l'IC NULL)

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_ID_PARAMCANAL, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_PARAMCANAL, psEntity->sHeader.aucName )
						<< DevIO::field( COL_PARAM_PARAMCANAL, psEntity->aucParameters )
						<< DevIO::field( COL_VITESSE_PARAMCANAL, psEntity->ulSpeed )
						<< DevIO::field( COL_PARITE_PARAMCANAL, psEntity->usParity )
						<< DevIO::field( COL_STOPBIT_PARAMCANAL, psEntity->usStopBits )
						<< DevIO::field( COL_DATA_PARAMCANAL, psEntity->usData )
						<< DevIO::field( COL_INACTIVITE_PARAMCANAL, psEntity->ulInactivityDetectionDelay )
						<< DevIO::field( COL_TIMEOUT_PARAMCANAL, psEntity->ulTimeOutSession )
						<< DevIO::field( COL_RTSCONTROL_PARAMCANAL, psEntity->byRtsFlowControl )
						<< DevIO::field( COL_CTSFLOWCONTROL_PARAMCANAL, psEntity->bCtsFlowControl )
						<< DevIO::field( COL_DSRFLOWCONTROL_PARAMCANAL, psEntity->bDsrFlowControl )
						<< DevIO::field( COL_DTRFLOWCONTROL_PARAMCANAL, psEntity->byDtrFlowControl )
						<< DevIO::field( COL_DSRSENSITIVITY_PARAMCANAL, psEntity->bDsrSensitivity )
						<< DevIO::field( COL_TXCONTINUEONXOFF_PARAMCANAL, psEntity->TXContinueOnXoff )
						<< DevIO::field( COL_OUTXONXOFF_PARAMCANAL, psEntity->bOutXonXoff )
						<< DevIO::field( COL_INXONXOFF_PARAMCANAL, psEntity->bInXonXoff )
						<< DevIO::field( COL_ERRORCHAR_PARAMCANAL, psEntity->bErrorChar )
						<< DevIO::field( COL_NULL_PARAMCANAL, psEntity->bNull )
						<< DevIO::field( COL_XONLIMIT_PARAMCANAL, psEntity->usXonLimit )
						<< DevIO::field( COL_XOFFLIMIT_PARAMCANAL, psEntity->usXoffLimit )
						<< DevIO::field( COL_XONCHAR_PARAMCANAL, psEntity->byXonChar )
						<< DevIO::field( COL_XOFFCHAR_PARAMCANAL, psEntity->byXoffChar )
						<< DevIO::field( COL_VALERRORCHAR_PARAMCANAL, psEntity->byErrorChar )
						<< DevIO::field( COL_EOFCHAR_PARAMCANAL, psEntity->byEofChar )
						<< DevIO::field( COL_EVTCHAR_PARAMCANAL, psEntity->byEvtChar )
						<< DevIO::field( COL_INTERV_PARAMCANAL, 0 )
						<< DevIO::field( COL_DOC_PARAMCANAL, 0 )
						<< DevIO::field( COL_DESCRIPTION_PARAMCANAL, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_IDIC_PARAMCANAL, DevioIndexICPC( sDicoMDB.psDicoLink[hHandle].ulInternalID - 1 ));

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = 0;
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = 0;
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateChannel( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_CHANNEL psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;

DevIO::InsertRequest insertRequest( TABLE_CANAL );

	// controles
	if( (!DevioControlExistence( DEVIO_BOARD, psEntity->usBoardNumber, FALSE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL_PARAMETERS, psEntity->usChannelParametersNumber, FALSE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL_INTERFACE, psEntity->usChannelInterfaceNumber, FALSE ))
	||	(!DevioControlExistence( DEVIO_EQUIPMENT_INTERFACE, psEntity->ausEquipmentInterfaceNumber[0], TRUE ))
	||	(!DevioControlExistence( DEVIO_EQUIPMENT_INTERFACE, psEntity->ausEquipmentInterfaceNumber[1], TRUE ))
	||	(!DevioControlExistence( DEVIO_EQUIPMENT_INTERFACE, psEntity->ausEquipmentInterfaceNumber[2], TRUE ))
	||	(!DevioControlExistence( DEVIO_EQUIPMENT_INTERFACE, psEntity->ausEquipmentInterfaceNumber[3], TRUE ))
	||	(!DevioControlExistence( DEVIO_EQUIPMENT_INTERFACE, psEntity->ausEquipmentInterfaceNumber[4], TRUE ))
	||	(!DevioControlExistence( DEVIO_EQUIPMENT_INTERFACE, psEntity->ausEquipmentInterfaceNumber[5], TRUE ))
	||	(!DevioControlExistence( DEVIO_EQUIPMENT_INTERFACE, psEntity->ausEquipmentInterfaceNumber[6], TRUE ))
	||	(!DevioControlExistence( DEVIO_EQUIPMENT_INTERFACE, psEntity->ausEquipmentInterfaceNumber[7], TRUE )))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		INT i;
		for( i = 0; i < DEVIO_MAX_INCOMING_CALL_DESTINATION; i++ )
		{
			if( psEntity->ausEquipmentInterfaceNumber[i] != 0 )
				psEntity->ausEquipmentInterfaceNumber[i] = psEntity->ausEquipmentInterfaceNumber[i] + 1;
		}

		insertRequest	<< DevIO::field( COL_ID_CANAL, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_CANAL, psEntity->sHeader.aucName )
						<< DevIO::field( COL_EVTFAM_CANAL, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_ECRAN_CANAL, psEntity->bScreen )
						<< DevIO::field( COL_ARG_CANAL, psEntity->aucArguments )
						<< DevIO::field( COL_IDCARTE_CANAL, (USHORT)(psEntity->usBoardNumber + 1) )
						<< DevIO::field( COL_IDPARAMCANAL_CANAL, (USHORT)(psEntity->usChannelParametersNumber + 1) )
						<< DevIO::field( COL_PARAMETER_CANAL, psEntity->aucParameters )
						<< DevIO::field( COL_ADRESSE_CANAL, psEntity->aucAddress )
						<< DevIO::field( COL_IDINTERFCANAL_CANAL, psEntity->usChannelInterfaceNumber + 1)
						<< DevIO::field( COL_OPC_CANAL, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_CANAL, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_CANAL, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_CANAL, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_CANAL, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_INTERV_CANAL, 0 )
						<< DevIO::field( COL_DOC_CANAL, 0 )
						<< DevIO::field( COL_DESCRIPTION_CANAL, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_IDIE1_CANAL, (USHORT)(psEntity->ausEquipmentInterfaceNumber[0]) )
						<< DevIO::field( COL_IDIE2_CANAL, (USHORT)(psEntity->ausEquipmentInterfaceNumber[1]) )
						<< DevIO::field( COL_IDIE3_CANAL, (USHORT)(psEntity->ausEquipmentInterfaceNumber[2]) )
						<< DevIO::field( COL_IDIE4_CANAL, (USHORT)(psEntity->ausEquipmentInterfaceNumber[3]) )
						<< DevIO::field( COL_IDIE5_CANAL, (USHORT)(psEntity->ausEquipmentInterfaceNumber[4]) )
						<< DevIO::field( COL_IDIE6_CANAL, (USHORT)(psEntity->ausEquipmentInterfaceNumber[5]) )
						<< DevIO::field( COL_IDIE7_CANAL, (USHORT)(psEntity->ausEquipmentInterfaceNumber[6]) )
						<< DevIO::field( COL_IDIE8_CANAL, (USHORT)(psEntity->ausEquipmentInterfaceNumber[7]) )
						<< DevIO::field( COL_PARAMIE1_CANAL, psEntity->aucEquipmentInterfaceParameters[0] )
						<< DevIO::field( COL_PARAMIE2_CANAL, psEntity->aucEquipmentInterfaceParameters[1] )
						<< DevIO::field( COL_PARAMIE3_CANAL, psEntity->aucEquipmentInterfaceParameters[2] )
						<< DevIO::field( COL_PARAMIE4_CANAL, psEntity->aucEquipmentInterfaceParameters[3] )
						<< DevIO::field( COL_PARAMIE5_CANAL, psEntity->aucEquipmentInterfaceParameters[4] )
						<< DevIO::field( COL_PARAMIE6_CANAL, psEntity->aucEquipmentInterfaceParameters[5] )
						<< DevIO::field( COL_PARAMIE7_CANAL, psEntity->aucEquipmentInterfaceParameters[6] )
						<< DevIO::field( COL_PARAMIE8_CANAL, psEntity->aucEquipmentInterfaceParameters[7] )
						<< DevIO::field( COL_DEM_CANAL, 0 )
						<< DevIO::field( COL_DEMVALINIT_CANAL, 0 );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = 0;
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = 0;

			// n° IC en fonction du n° PC
			if( sDevioICPC.pusICIndexMDB )
				sDevioICPC.pusICIndexMDB[psEntity->usChannelParametersNumber] = (USHORT)(psEntity->usChannelInterfaceNumber + 1);
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateIE( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_EQUIPMENT_INTERFACE psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;

DevIO::InsertRequest insertRequest( TABLE_INTERFEQ );

	// controles
	if( !DevioControlExistence( DEVIO_BOARD, psEntity->usBoardNumber, FALSE ))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_ID_INTERFEQ, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_INTERFEQ, psEntity->sHeader.aucName )
						<< DevIO::field( COL_FICHIER_INTERFEQ, psEntity->aucDirFile )
						<< DevIO::field( COL_ECRAN_INTERFEQ, psEntity->bScreen )
						<< DevIO::field( COL_IDCARTES_INTERFEQ, (USHORT)(psEntity->usBoardNumber + 1) )
						<< DevIO::field( COL_ARG_INTERFEQ, psEntity->aucArguments )
						<< DevIO::field( COL_NBMAXSERVICE_INTERFEQ, psEntity->usNbMaxServices )
						<< DevIO::field( COL_ADRESSE_INTERFEQ, psEntity->aucSlaves )
						<< DevIO::field( COL_TIMEOUT_INTERFEQ, psEntity->ulTimeOut )
						<< DevIO::field( COL_NBMAXTENTATIVE_INTERFEQ, psEntity->usMaxRetry )
						<< DevIO::field( COL_OPC_INTERFEQ, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_INTERFEQ, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_INTERFEQ, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_INTERFEQ, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_INTERFEQ, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_INTERV_INTERFEQ, 0 )
						<< DevIO::field( COL_DOC_INTERFEQ, 0 )
						<< DevIO::field( COL_DESCRIPTION_INTERFEQ, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_DEM_INTERFEQ, 0 )
						<< DevIO::field( COL_DEMVALINIT_INTERFEQ, 0 );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = 0;
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = 0;
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateEquipment( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_EQUIPMENT psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;

DevIO::InsertRequest insertRequest( TABLE_EQ );

	// controles
	if( (!DevioControlExistence( DEVIO_EQUIPMENT_INTERFACE, psEntity->usEquipmentInterfaceNumber, FALSE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL, psEntity->ausChannelNumber[0], FALSE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL, psEntity->ausChannelNumber[1], TRUE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL, psEntity->ausChannelNumber[2], TRUE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL, psEntity->ausChannelNumber[3], TRUE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL, psEntity->ausChannelNumber[4], TRUE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL, psEntity->ausChannelNumber[5], TRUE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL, psEntity->ausChannelNumber[6], TRUE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL, psEntity->ausChannelNumber[7], TRUE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL_PARAMETERS, psEntity->ausChannelParametersNumber[0], FALSE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL_PARAMETERS, psEntity->ausChannelParametersNumber[1], TRUE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL_PARAMETERS, psEntity->ausChannelParametersNumber[2], TRUE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL_PARAMETERS, psEntity->ausChannelParametersNumber[3], TRUE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL_PARAMETERS, psEntity->ausChannelParametersNumber[4], TRUE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL_PARAMETERS, psEntity->ausChannelParametersNumber[5], TRUE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL_PARAMETERS, psEntity->ausChannelParametersNumber[6], TRUE ))
	||	(!DevioControlExistence( DEVIO_CHANNEL_PARAMETERS, psEntity->ausChannelParametersNumber[7], TRUE )))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		BOOL bPhysicalConnection = TRUE;
		// si CANAL NULL dons 1er canal (pas de canaux) => pas de connexion physique (en mdb)
		if( psEntity->ausChannelNumber[0] == ID_NULL_ENTITY_DVO )
			bPhysicalConnection = FALSE;

		insertRequest	<< DevIO::field( COL_ID_EQ, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_EQ, psEntity->sHeader.aucName )
						<< DevIO::field( COL_IDINTERFEQ_EQ, (USHORT)(psEntity->usEquipmentInterfaceNumber + 1))
						<< DevIO::field( COL_TYPELINK_EQ, psEntity->usLinkType )
						<< DevIO::field( COL_PARAMETER_EQ, psEntity->aucParameters )
						<< DevIO::field( COL_INACTIVITE_EQ, 0 )
						<< DevIO::field( COL_TIMEOUTSESSION_EQ, 0 )
						<< DevIO::field( COL_TIMEOUT_EQ, psEntity->ulTimeOut )
						<< DevIO::field( COL_MAXTENTATIVE_EQ, psEntity->usMaxRetry )
						<< DevIO::field( COL_ADRESSE_EQ, psEntity->aucAddress )
						<< DevIO::field( COL_CONNECTPHYSI_EQ, FALSE )
						<< DevIO::field( COL_IDCANAL1_EQ, (USHORT)(psEntity->ausChannelNumber[0] + 1) )
						<< DevIO::field( COL_IDCANAL2_EQ, (USHORT)(psEntity->ausChannelNumber[1] + 1) )
						<< DevIO::field( COL_IDCANAL3_EQ, (USHORT)(psEntity->ausChannelNumber[2] + 1) )
						<< DevIO::field( COL_IDCANAL4_EQ, (USHORT)(psEntity->ausChannelNumber[3] + 1) )
						<< DevIO::field( COL_IDCANAL5_EQ, (USHORT)(psEntity->ausChannelNumber[4] + 1) )
						<< DevIO::field( COL_IDCANAL6_EQ, (USHORT)(psEntity->ausChannelNumber[5] + 1) )
						<< DevIO::field( COL_IDCANAL7_EQ, (USHORT)(psEntity->ausChannelNumber[6] + 1) )
						<< DevIO::field( COL_IDCANAL8_EQ, (USHORT)(psEntity->ausChannelNumber[7] + 1) )
						<< DevIO::field( COL_IDPARAMCANAL1_EQ, (USHORT)(psEntity->ausChannelParametersNumber[0] + 1) )
						<< DevIO::field( COL_IDPARAMCANAL2_EQ, (USHORT)(psEntity->ausChannelParametersNumber[1] + 1) )
						<< DevIO::field( COL_IDPARAMCANAL3_EQ, (USHORT)(psEntity->ausChannelParametersNumber[2] + 1) )
						<< DevIO::field( COL_IDPARAMCANAL4_EQ, (USHORT)(psEntity->ausChannelParametersNumber[3] + 1) )
						<< DevIO::field( COL_IDPARAMCANAL5_EQ, (USHORT)(psEntity->ausChannelParametersNumber[4] + 1) )
						<< DevIO::field( COL_IDPARAMCANAL6_EQ, (USHORT)(psEntity->ausChannelParametersNumber[5] + 1) )
						<< DevIO::field( COL_IDPARAMCANAL7_EQ, (USHORT)(psEntity->ausChannelParametersNumber[6] + 1) )
						<< DevIO::field( COL_IDPARAMCANAL8_EQ, (USHORT)(psEntity->ausChannelParametersNumber[7] + 1) )
						<< DevIO::field( COL_CONNECTION1_EQ, psEntity->aucCallAddress[0] )
						<< DevIO::field( COL_CONNECTION2_EQ, psEntity->aucCallAddress[1] )
						<< DevIO::field( COL_CONNECTION3_EQ, psEntity->aucCallAddress[2] )
						<< DevIO::field( COL_CONNECTION4_EQ, psEntity->aucCallAddress[3] )
						<< DevIO::field( COL_CONNECTION5_EQ, psEntity->aucCallAddress[4] )
						<< DevIO::field( COL_CONNECTION6_EQ, psEntity->aucCallAddress[5] )
						<< DevIO::field( COL_CONNECTION7_EQ, psEntity->aucCallAddress[6] )
						<< DevIO::field( COL_CONNECTION8_EQ, psEntity->aucCallAddress[7] )
						<< DevIO::field( COL_OPC_EQ, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_EQ, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_EQ, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_EQ, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_EQ, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_INTERV_EQ, 0 )
						<< DevIO::field( COL_DOC_EQ, 0 )
						<< DevIO::field( COL_DESCRIPTION_EQ, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_MODELE_EQ, "" )
						<< DevIO::field( COL_DEM_EQ, 0 )
						<< DevIO::field( COL_DEMVALINIT_EQ, 0 );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = 0;
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = sDicoMDB.psDicoLink[hHandle].ulInternalID;
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateBloc( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_BLOC psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;

DevIO::InsertRequest insertRequest( TABLE_BLOCS );

	// controles
	if( !DevioControlExistence( DEVIO_EQUIPMENT, psEntity->sHeaderIO.usEquipmentNumber, FALSE ))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_ID_BLOCS, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_BLOCS, psEntity->sHeader.aucName )
						<< DevIO::field( COL_ADRESSE_BLOCS, psEntity->sHeaderIO.aucAddress )
						<< DevIO::field( COL_PARAMETER_BLOCS, psEntity->sHeaderIO.aucParameters )
						<< DevIO::field( COL_PERIODE_BLOCS, psEntity->sHeaderIO.ulPeriodicity )
						<< DevIO::field( COL_IDEQ_BLOCS, (USHORT)(psEntity->sHeaderIO.usEquipmentNumber + 1) )
						<< DevIO::field( COL_IOTYPE_BLOCS, psEntity->sHeaderIO.usIOType )
						<< DevIO::field( COL_OPC_BLOCS, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_BLOCS, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_BLOCS, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_BLOCS, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_BLOCS, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_INTERV_BLOCS, 0 )
						<< DevIO::field( COL_DOC_BLOCS, 0 )
						<< DevIO::field( COL_DESCRIPTION_BLOCS, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_DEM_BLOCS, 0 )
						<< DevIO::field( COL_DEMVALINIT_BLOCS, 0 );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = 0;
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = (USHORT)(psEntity->sHeaderIO.usEquipmentNumber + 1);
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateData( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_DATA psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;
USHORT	usNbElements = 1;
CHAR	achEquationIn[LEN_EQUATION + 1];
CHAR	achEquationOut[LEN_EQUATION + 1];
USHORT	usDevioDataType;
_DEVIO_OBJECT_HANDLE	hEquipment;
DOUBLE dDemValInit = 0; // strings et array n'en ont pas
DOUBLE dDelta = 0; // strings et array n'en ont pas
DevIO::InsertRequest insertRequest( TABLE_DONNEES );

	// controles
	if( (!DevioControlExistence( DEVIO_EQUIPMENT, psEntity->sHeaderIO.usEquipmentNumber, FALSE ))
	||	(!DevioControlExistence( DEVIO_BLOC, psEntity->sHeaderIO.usBlocNumber, TRUE )))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		usDevioDataType = sDicoMDB.psDicoDvo[hHandle].usObjectType;

		if( sDicoMDB.psDicoDvo[hHandle].usObjectType == DEVIO_DATA_STRING )
			usNbElements = psEntity->sElectricalValue.sBuffer.usLengthMax / sizeof( USHORT );
		else if( sDicoMDB.psDicoDvo[hHandle].usObjectType == DEVIO_DATA_ARRAY )
		{
			//c'est le type dans le tableau qui est stocke
			usDevioDataType = psEntity->sElectricalValue.sBuffer.usObjectType;

			switch( psEntity->sElectricalValue.sBuffer.usObjectType )
			{
			case DEVIO_DATA_BOOL:
				usNbElements = psEntity->sElectricalValue.sBuffer.usLengthMax / sizeof( BOOL );
				break;

			case DEVIO_DATA_BYTE:
			case DEVIO_DATA_UCHAR:
			case DEVIO_DATA_CHAR:
				usNbElements = psEntity->sElectricalValue.sBuffer.usLengthMax / sizeof( UCHAR );
				break;

			case DEVIO_DATA_USHORT:
			case DEVIO_DATA_SHORT:
				usNbElements = psEntity->sElectricalValue.sBuffer.usLengthMax / sizeof( USHORT );
				break;

			case DEVIO_DATA_UINT:
			case DEVIO_DATA_INT:
				usNbElements = psEntity->sElectricalValue.sBuffer.usLengthMax / sizeof( UINT );
				break;

			case DEVIO_DATA_ULONG:
			case DEVIO_DATA_LONG:
				usNbElements = psEntity->sElectricalValue.sBuffer.usLengthMax / sizeof( ULONG );
				break;

			case DEVIO_DATA_FLOAT:
				usNbElements = psEntity->sElectricalValue.sBuffer.usLengthMax / sizeof( FLOAT );
				break;

			case DEVIO_DATA_DOUBLE:
				usNbElements = psEntity->sElectricalValue.sBuffer.usLengthMax / sizeof( DOUBLE );
				break;

			default:
				usNbElements = 1;
				break;
			}
		}
		else
		{
			usNbElements = 1;
			dDemValInit = psEntity->sDefaultValue.d;
			dDelta = psEntity->sDefaultValue.d;
		}

		hEquipment = sDicoType[DEVIO_EQUIPMENT].pulHandle[psEntity->sHeaderIO.usEquipmentNumber];

		switch( psEntity->sHeaderIO.usIOType )
		{
		case DEVIO_INPUT:
			DevioReadPsdEquation( achEquationIn, sDicoMDB.psDicoDvo[hEquipment].aucName, psEntity->sHeader.aucName, "" );
			achEquationOut[0] = '\0';
			break;

		case DEVIO_OUTPUT:
			achEquationIn[0] = '\0';
			DevioReadPsdEquation( achEquationOut, sDicoMDB.psDicoDvo[hEquipment].aucName, psEntity->sHeader.aucName, "" );
			break;

		case DEVIO_INPUT_OUTPUT:
			DevioReadPsdEquation( achEquationIn, sDicoMDB.psDicoDvo[hEquipment].aucName, psEntity->sHeader.aucName, "_1" );
			DevioReadPsdEquation( achEquationOut, sDicoMDB.psDicoDvo[hEquipment].aucName, psEntity->sHeader.aucName, "_2" );
			break;

		default:
			achEquationIn[0] = '\0';
			achEquationOut[0] = '\0';
			break;
		}

		// forcage - tests
		if( psEntity->sHeaderIO.aucAddress[0] == '\0' )
			strcpy( (PCHAR)psEntity->sHeaderIO.aucAddress, "??" );

		insertRequest	<< DevIO::field( COL_ID_DONNEES, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_DONNEES, psEntity->sHeader.aucName )
						<< DevIO::field( COL_IDBLOC_DONNEES, (USHORT)(psEntity->sHeaderIO.usBlocNumber + 1) )
						<< DevIO::field( COL_ADRESSE_DONNEES, psEntity->sHeaderIO.aucAddress )
						<< DevIO::field( COL_PARAMETER_DONNEES, psEntity->sHeaderIO.aucParameters )
						<< DevIO::field( COL_DELTA_DONNEES, dDelta )
						<< DevIO::field( COL_IOTYPE_DONNEES, psEntity->sHeaderIO.usIOType )
						<< DevIO::field( COL_PERIODE_DONNEES, psEntity->sHeaderIO.ulPeriodicity )
						<< DevIO::field( COL_PRIORITE_DONNEES, 0 )
						<< DevIO::field( COL_TYPE_DONNEES, usDevioDataType )
						<< DevIO::field( COL_NBELT_DONNEES, usNbElements )
						<< DevIO::field( COL_IDEQ_DONNEES, (USHORT)(psEntity->sHeaderIO.usEquipmentNumber + 1) )
						<< DevIO::field( COL_OPC_DONNEES, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_DONNEES, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_DONNEES, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_DONNEES, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_DONNEES, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_DEM_DONNEES, psClientFlags->ucStartType )
						<< DevIO::field( COL_DEMVALINIT_DONNEES, dDemValInit )
						<< DevIO::field( COL_INTERV_DONNEES, 0 )
						<< DevIO::field( COL_DOC_DONNEES, 0 )
						<< DevIO::field( COL_DESCRIPTION_DONNEES, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_EQ_INPUT_DONNEES, achEquationIn )
						<< DevIO::field( COL_EQ_OUTPUT_DONNEES, achEquationOut )
						<< DevIO::field( COL_EVT_FAMILLE_DONNEES, 0 );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = (USHORT)(psEntity->sHeaderIO.usBlocNumber + 1);
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = (USHORT)(psEntity->sHeaderIO.usEquipmentNumber + 1);
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateDayTime( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_DAY_TIME_DATA psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;

DevIO::InsertRequest insertRequest( TABLE_DATATION );

	// controles
	if( (!DevioControlExistence( DEVIO_EQUIPMENT, psEntity->sHeaderIO.usEquipmentNumber, FALSE ))
	||	(!DevioControlExistence( DEVIO_BLOC, psEntity->sHeaderIO.usBlocNumber, TRUE )))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_ID_DATATION, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_DATATION, psEntity->sHeader.aucName )
						<< DevIO::field( COL_ADRJOUR_DATATION, psEntity->aucDayAddress )
						<< DevIO::field( COL_ADRMOIS_DATATION, psEntity->aucMonthAddress )
						<< DevIO::field( COL_ADRANNEE_DATATION, psEntity->aucYearAddress )
						<< DevIO::field( COL_ADRHEURE_DATATION, psEntity->aucHourAddress )
						<< DevIO::field( COL_ADRMINUTE_DATATION, psEntity->aucMinuteAddress )
						<< DevIO::field( COL_ADRSECONDE_DATATION, psEntity->aucSecondAddress )
						<< DevIO::field( COL_ADRNUMJOUR_DATATION, psEntity->aucNumDayInWeek )
						<< DevIO::field( COL_ADRNUMSEMAINE_DATATION, psEntity->aucNumWeekAddress )
						<< DevIO::field( COL_PARAMETER_DATATION, psEntity->sHeaderIO.aucParameters )
						<< DevIO::field( COL_IOTYPE_DATATION, psEntity->sHeaderIO.usIOType )
						<< DevIO::field( COL_IDEQ_DATATION, (USHORT)(psEntity->sHeaderIO.usEquipmentNumber + 1) )
						<< DevIO::field( COL_IDBLOC_DATATION, (USHORT)(psEntity->sHeaderIO.usBlocNumber + 1) )
						<< DevIO::field( COL_PERIODE_DATATION, psEntity->sHeaderIO.ulPeriodicity )
						<< DevIO::field( COL_PRIORITE_DATATION, 0 )
						<< DevIO::field( COL_OPC_DATATION, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_DATATION, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_DATATION, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_DATATION, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_DATATION, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_DEM_DATATION, psClientFlags->ucStartType )
						<< DevIO::field( COL_DEMVALINIT_DATATION, 0 )
						<< DevIO::field( COL_INTERV_DATATION, 0 )
						<< DevIO::field( COL_DOC_DATATION, 0 )
						<< DevIO::field( COL_DESCRIPTION_DATATION, sDicoMDB.psDicoDescription[hHandle].achDescription );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = (USHORT)(psEntity->sHeaderIO.usBlocNumber + 1);
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = (USHORT)(psEntity->sHeaderIO.usEquipmentNumber + 1);
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateFile( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_FILE_DATA psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;
DevIO::InsertRequest insertRequest( TABLE_FICHIERS );

	// controles
	if( (!DevioControlExistence( DEVIO_EQUIPMENT, psEntity->sHeaderIO.usEquipmentNumber, FALSE ))
	||	(!DevioControlExistence( DEVIO_BLOC, psEntity->sHeaderIO.usBlocNumber, TRUE )))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_ID_FICHIERS, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_FICHIERS, psEntity->sHeader.aucName )
						<< DevIO::field( COL_ADRESSE_FICHIERS, psEntity->sHeaderIO.aucAddress )
						<< DevIO::field( COL_PARAMETER_FICHIERS, psEntity->sHeaderIO.aucParameters )
						<< DevIO::field( COL_DIRSOURCE_FICHIERS, psEntity->sFileAttributs.aucDirFileSource )
						<< DevIO::field( COL_DIRDESTI_FICHIERS, psEntity->sFileAttributs.aucDirFileEquipment )
						<< DevIO::field( COL_IOTYPE_FICHIERS, psEntity->sHeaderIO.usIOType )
						<< DevIO::field( COL_IDEQ_FICHIERS, (USHORT)(psEntity->sHeaderIO.usEquipmentNumber + 1) )
						<< DevIO::field( COL_IDBLOC_FICHIERS, (USHORT)(psEntity->sHeaderIO.usBlocNumber + 1) )
						<< DevIO::field( COL_PERIODE_FICHIERS, psEntity->sHeaderIO.ulPeriodicity )
						<< DevIO::field( COL_PRIORITE_FICHIERS, 0 )
						<< DevIO::field( COL_OPC_FICHIERS, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_FICHIERS, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_FICHIERS, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_FICHIERS, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_FICHIERS, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_DEM_FICHIERS, psClientFlags->ucStartType )
						<< DevIO::field( COL_DEMVALINIT_FICHIERS, 0 )
						<< DevIO::field( COL_INTERV_FICHIERS, 0 )
						<< DevIO::field( COL_DOC_FICHIERS, 0 )
						<< DevIO::field( COL_DESCRIPTION_FICHIERS, sDicoMDB.psDicoDescription[hHandle].achDescription );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = (USHORT)(psEntity->sHeaderIO.usBlocNumber + 1);
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = (USHORT)(psEntity->sHeaderIO.usEquipmentNumber + 1);
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateHistorical( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_HISTORICAL_DATA psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;

DevIO::InsertRequest insertRequest( TABLE_HISTO );

	// controles
	if( !DevioControlExistence( DEVIO_EQUIPMENT, psEntity->sHeaderIO.usEquipmentNumber, FALSE ))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_ID_HISTO, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_HISTO, psEntity->sHeader.aucName )
						<< DevIO::field( COL_ADRESSE_HISTO, psEntity->sHeaderIO.aucAddress )
						<< DevIO::field( COL_PARAMETER_HISTO, psEntity->sHeaderIO.aucParameters )
						<< DevIO::field( COL_DIRFICHIER_HISTO, psEntity->sHistoAttributs.aucDirFileSource )
						<< DevIO::field( COL_IOTYPE_HISTO, psEntity->sHeaderIO.usIOType )
						<< DevIO::field( COL_IDEQ_HISTO, (USHORT)(psEntity->sHeaderIO.usEquipmentNumber + 1) )
						<< DevIO::field( COL_PERIODE_HISTO, psEntity->sHeaderIO.ulPeriodicity )
						<< DevIO::field( COL_PRIORITE_HISTO, 0 )
						<< DevIO::field( COL_HEUREFIXE_HISTO, 0 )
						<< DevIO::field( COL_OPC_HISTO, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_HISTO, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_HISTO, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_HISTO, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_HISTO, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_DEM_HISTO, psClientFlags->ucStartType )
						<< DevIO::field( COL_DEMVALINIT_HISTO, 0 )
						<< DevIO::field( COL_INTERV_HISTO, 0 )
						<< DevIO::field( COL_DOC_HISTO, 0 )
						<< DevIO::field( COL_DESCRIPTION_HISTO, sDicoMDB.psDicoDescription[hHandle].achDescription );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = 0;
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = (USHORT)(psEntity->sHeaderIO.usEquipmentNumber + 1);
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateHistoricalLink( ULONG ulIndexDvo, _PDEVIO_OBJECTHISTO_LINK psEntity )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;
_DEVIO_OBJECT_HANDLE	hHistorical;
_DEVIO_OBJECT_HANDLE	hData;

DevIO::InsertRequest insertRequest( TABLE_LNKHISTO );

	// controles
	if( (!DevioControlExistence( DEVIO_DATA_HISTORICAL, psEntity->usHistoNumber, TRUE ))
	||	(!DevioControlExistence( psEntity->usDataType, psEntity->usDataNumber, TRUE )))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		hHistorical = sDicoType[DEVIO_DATA_HISTORICAL].pulHandle[psEntity->usHistoNumber];
		hData = sDicoType[psEntity->usDataType].pulHandle[psEntity->usDataNumber];

		insertRequest	<< DevIO::field( COL_IDHISTO_LNKHISTO, (USHORT)(psEntity->usHistoNumber + 1) )
						<< DevIO::field( COL_IDDONNEE_LNKHISTO, sDicoMDB.psDicoLink[hData].ulInternalID )
						<< DevIO::field( COL_TYPEDONNEE_LNKHISTO, psEntity->usDataType )
						<< DevIO::field( COL_ADRBLOC_LNKHISTO, psEntity->aucBlocAddress )
						<< DevIO::field( COL_ADRDONNEE_LNKHISTO, psEntity->aucDataAddress )
						<< DevIO::field( COL_MNEMODONNEE_LNKHISTO, sDicoMDB.psDicoDvo[hData].aucName )
						<< DevIO::field( COL_MNEMOHISTO_LNKHISTO, sDicoMDB.psDicoDvo[hHistorical].aucName );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			// rien
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateVarAna( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_PHYSICAL_DATA psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;
CHAR	achEquation[LEN_EQUATION + 1];
_DEVIO_OBJECT_HANDLE	hEquipment;

DevIO::InsertRequest insertRequest( TABLE_VARPHYSI );

	// controles
	if( !DevioControlExistence( DEVIO_EQUIPMENT, psEntity->usEquipmentNumber, TRUE ))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		if( psEntity->usEquipmentNumber == DEVIO_UNSIGNIFIANT )
			bInsert = DevioReadPsdEquation( achEquation, "", psEntity->sHeader.aucName, "" );
		else
		{
			hEquipment = sDicoType[DEVIO_EQUIPMENT].pulHandle[psEntity->usEquipmentNumber];
			bInsert = DevioReadPsdEquation( achEquation, sDicoMDB.psDicoDvo[hEquipment].aucName, psEntity->sHeader.aucName, "" );
		}
	}

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_ID_VARPHYSI, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_VARPHYSI, psEntity->sHeader.aucName )
						<< DevIO::field( COL_EQUATION_VARPHYSI, achEquation )
						<< DevIO::field( COL_DELTA_VARPHYSI, psEntity->dDelta )
						<< DevIO::field( COL_IOTYPE_VARPHYSI, DEVIO_INPUT )
						<< DevIO::field( COL_OPC_VARPHYSI, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_VARPHYSI, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_VARPHYSI, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_VARPHYSI, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_VARPHYSI, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_DEM_VARPHYSI, psClientFlags->ucStartType )
						<< DevIO::field( COL_DEMVALINIT_VARPHYSI, psEntity->dDefaultValue )
						<< DevIO::field( COL_INTERV_VARPHYSI, 0 )
						<< DevIO::field( COL_DOC_VARPHYSI, 0 )
						<< DevIO::field( COL_DESCRIPTION_VARPHYSI, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_IDEQ_VARPHYSI, (USHORT)(psEntity->usEquipmentNumber + 1) );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = 0;
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = (USHORT)(psEntity->usEquipmentNumber + 1);
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateVarLog( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_LOGICAL_DATA psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;
CHAR	achEquation[LEN_EQUATION + 1];
_DEVIO_OBJECT_HANDLE	hEquipment;

DevIO::InsertRequest insertRequest( TABLE_VARLOG );

	// controles
	if( !DevioControlExistence( DEVIO_EQUIPMENT, psEntity->usEquipmentNumber, TRUE ))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		if( psEntity->usEquipmentNumber == DEVIO_UNSIGNIFIANT )
			bInsert = DevioReadPsdEquation( achEquation, "", psEntity->sHeader.aucName, "" );
		else
		{
			hEquipment = sDicoType[DEVIO_EQUIPMENT].pulHandle[psEntity->usEquipmentNumber];
			bInsert = DevioReadPsdEquation( achEquation, sDicoMDB.psDicoDvo[hEquipment].aucName, psEntity->sHeader.aucName, "" );
		}
	}

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_ID_VARLOG, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_VARLOG, psEntity->sHeader.aucName )
						<< DevIO::field( COL_EQUATION_VARLOG, achEquation )
						<< DevIO::field( COL_DELTA_VARLOG, 0 )
						<< DevIO::field( COL_IOTYPE_VARLOG, DEVIO_INPUT )
						<< DevIO::field( COL_OPC_VARLOG, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_VARLOG, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_VARLOG, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_VARLOG, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_VARLOG, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_DEM_VARLOG, psClientFlags->ucStartType )
						<< DevIO::field( COL_DEMVALINIT_VARLOG, psEntity->bDefaultValue )
						<< DevIO::field( COL_INTERV_VARLOG, 0 )
						<< DevIO::field( COL_DOC_VARLOG, 0 )
						<< DevIO::field( COL_DESCRIPTION_VARLOG, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_IDEQ_VARLOG, (USHORT)(psEntity->usEquipmentNumber + 1) );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = 0;
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = (USHORT)(psEntity->usEquipmentNumber + 1);
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateVarAlarm( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_ALARM_DATA psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;
CHAR	achEquation[LEN_EQUATION + 1];
_DEVIO_OBJECT_HANDLE	hEquipment, hSource, hMask;
DOUBLE dInferior, dSuperior;
SHORT shInferior, shSuperior;

DevIO::InsertRequest insertRequest( TABLE_VARALARM );

	// controles
	if( !DevioControlExistence( DEVIO_EQUIPMENT, psEntity->sLogical.usEquipmentNumber, TRUE ))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		// les flags d'équation ascii sont à TRUE car l'équation peut etre entièrement reconstruite
		if( psEntity->sLogical.usEquipmentNumber == DEVIO_UNSIGNIFIANT )
			bInsert = DevioReadPsdEquation( achEquation, "", psEntity->sLogical.sHeader.aucName, "" );
		else
		{
			hEquipment = sDicoType[DEVIO_EQUIPMENT].pulHandle[psEntity->sLogical.usEquipmentNumber];
			bInsert = DevioReadPsdEquation( achEquation, sDicoMDB.psDicoDvo[hEquipment].aucName, psEntity->sLogical.sHeader.aucName, "" );
		}
	}

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_ID_VARALARM, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_VARALARM, psEntity->sLogical.sHeader.aucName )
						<< DevIO::field( COL_EQUATION_VARALARM, achEquation )
						<< DevIO::field( COL_DELTA_VARALARM, 0 )
						<< DevIO::field( COL_IOTYPE_VARALARM, DEVIO_INPUT )
						<< DevIO::field( COL_OPC_VARALARM, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_VARALARM, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_VARALARM, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_VARALARM, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_VARALARM, psEntity->sLogical.sHeader.usEvenFamilly )
						<< DevIO::field( COL_DEM_VARALARM, psClientFlags->ucStartType )
						<< DevIO::field( COL_DEMVALINIT_VARALARM, psEntity->sLogical.bDefaultValue )
						<< DevIO::field( COL_INTERV_VARALARM, 0 )
						<< DevIO::field( COL_DOC_VARALARM, 0 )
						<< DevIO::field( COL_DESCRIPTION_VARALARM, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_IDEQ_VARALARM, (USHORT)(psEntity->sLogical.usEquipmentNumber + 1) );

						hSource = sDicoType[psEntity->usSourceType].pulHandle[psEntity->usSourceID];

						if( psEntity->sBoundInferior.hHandle != DEVIO_NO_HANDLE )
						{
							// ID stocké dans la valeur
							dInferior = sDicoMDB.psDicoLink[psEntity->sBoundInferior.hHandle].ulInternalID;
							shInferior = sDicoMDB.psDicoDvo[psEntity->sBoundInferior.hHandle].usObjectType;
						}
						else
						{
							// seuil constant
							dInferior = psEntity->sBoundInferior.dValue;
							shInferior = -1;
						}

						if( psEntity->sBoundSuperior.hHandle != DEVIO_NO_HANDLE )
						{
							// ID stocké dans la valeur
							dSuperior = sDicoMDB.psDicoLink[psEntity->sBoundSuperior.hHandle].ulInternalID;
							shSuperior = sDicoMDB.psDicoDvo[psEntity->sBoundSuperior.hHandle].usObjectType;
						}
						else
						{
							// seuil constant
							dSuperior = psEntity->sBoundSuperior.dValue;
							shSuperior = -1;
						}

		insertRequest	<< DevIO::field( COL_SOURCETYPE_VARALARM, psEntity->usSourceType )
						<< DevIO::field( COL_SOURCEID_VARALARM, sDicoMDB.psDicoLink[hSource].ulInternalID )
						<< DevIO::field( COL_ONSTATE_VARALARM, psEntity->shOnStateAlarm )
						<< DevIO::field( COL_PULSEFRONT_VARALARM, psEntity->bPulseFront )
						<< DevIO::field( COL_PULSEBACK_VARALARM, psEntity->bPulseBack )
						<< DevIO::field( COL_ACK_VARALARM, psEntity->shAcknowledgement )
						<< DevIO::field( COL_END_VARALARM, psEntity->shEndIntervention )
						<< DevIO::field( COL_SIGNINF_VARALARM, psEntity->sBoundInferior.shSignCompare )
						<< DevIO::field( COL_TYPEINF_VARALARM, shInferior )
						<< DevIO::field( COL_VALUEINF_VARALARM, dInferior )
						<< DevIO::field( COL_SIGNSUP_VARALARM, psEntity->sBoundSuperior.shSignCompare )
						<< DevIO::field( COL_TYPESUP_VARALARM, shSuperior )
						<< DevIO::field( COL_VALUESUP_VARALARM, dSuperior )
						<< DevIO::field( COL_OPERATOR_VARALARM, psEntity->usLogicalOperator )
						<< DevIO::field( COL_DELAYON_VARALARM, psEntity->ulDelayAlarmActivation )
						<< DevIO::field( COL_DELAYOFF_VARALARM, psEntity->ulDelayAlarmDeactivation )
						<< DevIO::field( COL_MESSAGEON_VARALARM, psEntity->achAlarmMessageActive )
						<< DevIO::field( COL_MESSAGEOFF_VARALARM, psEntity->achAlarmMessageUnactive );

		if(( psEntity->usMaskID != DEVIO_UNSIGNIFIANT ) && ( psEntity->usMaskType != 0 ))
		{
			hMask = sDicoType[psEntity->usMaskType].pulHandle[psEntity->usMaskID];

			insertRequest	<< DevIO::field( COL_MASKTYPE_VARALARM, psEntity->usMaskType )
							<< DevIO::field( COL_MASKID_VARALARM, sDicoMDB.psDicoLink[hMask].ulInternalID );
		}
		else
		{
			insertRequest	<< DevIO::field( COL_MASKTYPE_VARALARM, 0 )
							<< DevIO::field( COL_MASKID_VARALARM, 0 );
		}


		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sLogical.sHeader.hHandle].usBloc = 0;
			sDicoMDB.psDicoLink[psEntity->sLogical.sHeader.hHandle].usEquipment = (USHORT)(psEntity->sLogical.usEquipmentNumber + 1);
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateVarCpt( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_COUNTERS_DATA psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;
CHAR	achEquation[LEN_EQUATION + 1];
_DEVIO_OBJECT_HANDLE	hEquipment;

DevIO::InsertRequest insertRequest( TABLE_VARCOMPTEUR );

	// controles
	if( !DevioControlExistence( DEVIO_EQUIPMENT, psEntity->usEquipmentNumber, TRUE ))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		if( psEntity->usEquipmentNumber == DEVIO_UNSIGNIFIANT )
			bInsert = DevioReadPsdEquation( achEquation, "", psEntity->sHeader.aucName, "" );
		else
		{
			hEquipment = sDicoType[DEVIO_EQUIPMENT].pulHandle[psEntity->usEquipmentNumber];
			bInsert = DevioReadPsdEquation( achEquation, sDicoMDB.psDicoDvo[hEquipment].aucName, psEntity->sHeader.aucName, "" );
		}
	}

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_ID_VARCOMPTEUR, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_VARCOMPTEUR, psEntity->sHeader.aucName )
						<< DevIO::field( COL_EQUATION_VARCOMPTEUR, achEquation )
						<< DevIO::field( COL_DELTA_VARCOMPTEUR, psEntity->adDelta[0] )
						<< DevIO::field( COL_IOTYPE_VARCOMPTEUR, DEVIO_INPUT )
						<< DevIO::field( COL_OPC_VARCOMPTEUR, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_VARCOMPTEUR, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_VARCOMPTEUR, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_VARCOMPTEUR, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_VARCOMPTEUR, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_DEM_VARCOMPTEUR, psClientFlags->ucStartType )
						<< DevIO::field( COL_DEMVALINIT_VARCOMPTEUR, psEntity->adDefaultValue[0] )
						<< DevIO::field( COL_INTERV_VARCOMPTEUR, 0 )
						<< DevIO::field( COL_DOC_VARCOMPTEUR, 0 )
						<< DevIO::field( COL_DESCRIPTION_VARCOMPTEUR, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_IDEQ_VARCOMPTEUR, (USHORT)(psEntity->usEquipmentNumber + 1) );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = 0;
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = (USHORT)(psEntity->usEquipmentNumber + 1);
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateVarChr( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_CHRONOMETERS_DATA psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;
CHAR	achEquationStart[LEN_EQUATION + 1];
CHAR	achEquationStop[LEN_EQUATION + 1];
_DEVIO_OBJECT_HANDLE	hEquipment;

DevIO::InsertRequest insertRequest( TABLE_VARCHRONO );

	// controles
	if( !DevioControlExistence( DEVIO_EQUIPMENT, psEntity->usEquipmentNumber, TRUE ))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		if( psEntity->usEquipmentNumber == DEVIO_UNSIGNIFIANT )
		{
			bInsert = DevioReadPsdEquation( achEquationStart, "", psEntity->sHeader.aucName, "_1" );
			
			if( bInsert )
				bInsert = DevioReadPsdEquation( achEquationStop, "", psEntity->sHeader.aucName, "_2" );
		}
		else
		{
			hEquipment = sDicoType[DEVIO_EQUIPMENT].pulHandle[psEntity->usEquipmentNumber];
			bInsert = DevioReadPsdEquation( achEquationStart, sDicoMDB.psDicoDvo[hEquipment].aucName, psEntity->sHeader.aucName, "_1" );
			
			if( bInsert )
				bInsert = DevioReadPsdEquation( achEquationStop, sDicoMDB.psDicoDvo[hEquipment].aucName, psEntity->sHeader.aucName, "_2" );
		}
	}

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_ID_VARCHRONO, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_VARCHRONO, psEntity->sHeader.aucName )
						<< DevIO::field( COL_STARTEQUATION_VARCHRONO, achEquationStart )
						<< DevIO::field( COL_STOPEQUATION_VARCHRONO, achEquationStop )
						<< DevIO::field( COL_DELTA_VARCHRONO, psEntity->adDelta[0] )
						<< DevIO::field( COL_IOTYPE_VARCHRONO, DEVIO_INPUT )
						<< DevIO::field( COL_OPC_VARCHRONO, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_VARCHRONO, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_VARCHRONO, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_VARCHRONO, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_VARCHRONO, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_DEM_VARCHRONO, psClientFlags->ucStartType )
						<< DevIO::field( COL_DEMVALINIT_VARCHRONO, psEntity->adDefaultValue[0] )
						<< DevIO::field( COL_INTERV_VARCHRONO, 0 )
						<< DevIO::field( COL_DOC_VARCHRONO, 0 )
						<< DevIO::field( COL_DESCRIPTION_VARCHRONO, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_IDEQ_VARCHRONO, (USHORT)(psEntity->usEquipmentNumber + 1) );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = 0;
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = (USHORT)(psEntity->usEquipmentNumber + 1);
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateGroup( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_GROUP psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;

DevIO::InsertRequest insertRequest( TABLE_UF );

	// controles
	if( !DevioControlExistence( DEVIO_EQUIPMENT, psEntity->usEquipmentNumber, TRUE ))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_ID_UF, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_UF, psEntity->sHeader.aucName )
						<< DevIO::field( COL_OPC_UF, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_UF, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_UF, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_UF, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_UF, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_DEM_UF, 0 )
						<< DevIO::field( COL_DEMVALINIT_UF, 0 )
						<< DevIO::field( COL_INTERV_UF, 0 )
						<< DevIO::field( COL_DOC_UF, 0 )
						<< DevIO::field( COL_DESCRIPTION_UF, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_IDEQ_UF, (USHORT)(psEntity->usEquipmentNumber + 1) );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = 0;
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = (USHORT)(psEntity->usEquipmentNumber + 1);
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateContext( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_GROUP_CONTEXT psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;
_DEVIO_OBJECT_HANDLE	hTrigger;

DevIO::InsertRequest insertRequest( TABLE_CONTEXTE );

	// controles
	if( !DevioControlExistence( psEntity->usTriggerType, psEntity->usTriggerNumber, TRUE ))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		hTrigger = sDicoType[psEntity->usTriggerType].pulHandle[psEntity->usTriggerNumber];

		insertRequest	<< DevIO::field( COL_ID_CONTEXTE, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_CONTEXTE, psEntity->sHeader.aucName )
						<< DevIO::field( COL_OPC_CONTEXTE, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_CONTEXTE, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_CONTEXTE, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_CONTEXTE, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_CONTEXTE, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_DEM_CONTEXTE, 0 )
						<< DevIO::field( COL_DEMVALINIT_CONTEXTE, 0 )
						<< DevIO::field( COL_INTERV_CONTEXTE, 0 )
						<< DevIO::field( COL_DOC_CONTEXTE, 0 )
						<< DevIO::field( COL_DESCRIPTION_CONTEXTE, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_TPSAMONT_CONTEXTE, psEntity->ulTimeBefore )
						<< DevIO::field( COL_TPSAVAL_CONTEXTE, psEntity->ulTimeAfter )
						<< DevIO::field( COL_IDTRIGGER_CONTEXTE, sDicoMDB.psDicoLink[hTrigger].ulInternalID )
						<< DevIO::field( COL_TYPETRIGGER_CONTEXTE, psEntity->usTriggerType );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			// rien
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateTask( _DEVIO_OBJECT_HANDLE hHandle, _PDEVIO_TASK psEntity, PS_CLIENT_FLAGS psClientFlags )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;

DevIO::InsertRequest insertRequest( TABLE_TACHES );

	// controles
	// aucun

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_ID_TACHES, sDicoMDB.psDicoLink[hHandle].ulInternalID )
						<< DevIO::field( COL_MNEMO_TACHES, psEntity->sHeader.aucName )
						<< DevIO::field( COL_FICHIER_TACHES, psEntity->aucDirFile )
						<< DevIO::field( COL_ARG_TACHES, psEntity->aucArguments )
						<< DevIO::field( COL_CHEXE_TACHES, psEntity->aucWorkingPath )
						<< DevIO::field( COL_TYPE_TACHES, psEntity->usType )
						<< DevIO::field( COL_SYNCHRONE_TACHES, psEntity->bSynchrone )
						<< DevIO::field( COL_PERIODE_TACHES, psEntity->bPeriodic )
						<< DevIO::field( COL_OPC_TACHES, psClientFlags->bOPC )
						<< DevIO::field( COL_DDE_TACHES, psClientFlags->bDDE )
						<< DevIO::field( COL_ARCHIVE_TACHES, psClientFlags->bLOG )
						<< DevIO::field( COL_SNMP_TACHES, psClientFlags->bSNMP )
						<< DevIO::field( COL_EVT_TACHES, psEntity->sHeader.usEvenFamilly )
						<< DevIO::field( COL_DEM_TACHES, 0 )
						<< DevIO::field( COL_DEMVALINIT_TACHES, 0 )
						<< DevIO::field( COL_INTERV_TACHES, 0 )
						<< DevIO::field( COL_DOC_TACHES, 0 )
						<< DevIO::field( COL_ANNEEDEB_TACHES, psEntity->sDayTimeStart.usYear )
						<< DevIO::field( COL_ANNEEFIN_TACHES, psEntity->sDayTimeStop.usYear )
						<< DevIO::field( COL_MOISDEB_TACHES, psEntity->sDayTimeStart.usMonth )
						<< DevIO::field( COL_MOISFIN_TACHES, psEntity->sDayTimeStop.usMonth )
						<< DevIO::field( COL_JOURDEB_TACHES, psEntity->sDayTimeStart.usDay )
						<< DevIO::field( COL_JOURFIN_TACHES, psEntity->sDayTimeStop.usDay )
						<< DevIO::field( COL_HEUREDEB_TACHES, psEntity->sDayTimeStart.usHour )
						<< DevIO::field( COL_HEUREFIN_TACHES, psEntity->sDayTimeStop.usHour )
						<< DevIO::field( COL_MINUTEDEB_TACHES, psEntity->sDayTimeStart.usMinute )
						<< DevIO::field( COL_MINUTEFIN_TACHES, psEntity->sDayTimeStop.usMinute )
						<< DevIO::field( COL_SECONDEDEB_TACHES, psEntity->sDayTimeStart.usSecond )
						<< DevIO::field( COL_SECONDEFIN_TACHES, psEntity->sDayTimeStop.usSecond )
						<< DevIO::field( COL_JOURSEMDEB_TACHES, psEntity->sDayTimeStart.usNumDayInWeek )
						<< DevIO::field( COL_JOURSEMFIN_TACHES, psEntity->sDayTimeStop.usNumDayInWeek )
						<< DevIO::field( COL_DESCRIPTION_TACHES, sDicoMDB.psDicoDescription[hHandle].achDescription )
						<< DevIO::field( COL_IDENTITE_TACHES, 0 )
						<< DevIO::field( COL_TYPEENTITE_TACHES, 0 )
						<< DevIO::field( COL_IDENTITEEQ_TACHES, 0 )
						<< DevIO::field( COL_GMT_TACHES, psEntity->ucTimeZone );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usBloc = 0;
			sDicoMDB.psDicoLink[psEntity->sHeader.hHandle].usEquipment = 0;
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateConnection( ULONG ulIndexDvo, _PDEVIO_LINK_CONNECTION psEntity )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;
_DEVIO_OBJECT_HANDLE	hOrigin, hDestination;

DevIO::InsertRequest insertRequest( TABLE_CONNECTION );

	// controles
	if( (!DevioControlExistence( psEntity->sObjectLink.usOriginObjectType, psEntity->sObjectLink.usOriginObjectNumber, TRUE ))
	||	(!DevioControlExistence( psEntity->sObjectLink.usDestinationObjectType, psEntity->sObjectLink.usDestinationObjectNumber, TRUE )))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		hOrigin = sDicoType[psEntity->sObjectLink.usOriginObjectType].pulHandle[psEntity->sObjectLink.usOriginObjectNumber];
		hDestination = sDicoType[psEntity->sObjectLink.usDestinationObjectType].pulHandle[psEntity->sObjectLink.usDestinationObjectNumber];

		insertRequest	<< DevIO::field( COL_ID_CONNECTION, ulIndexDvo + 1 )
						<< DevIO::field( COL_IDSOURCE_CONNECTION, (USHORT)(psEntity->sObjectLink.usOriginObjectNumber + 1) )
						<< DevIO::field( COL_TYPESOURCE_CONNECTION, psEntity->sObjectLink.usOriginObjectType )
						<< DevIO::field( COL_MNEMOSOURCE_CONNECTION, sDicoMDB.psDicoDvo[hOrigin].aucName )
						<< DevIO::field( COL_IDDESTI_CONNECTION, (USHORT)(psEntity->sObjectLink.usDestinationObjectNumber + 1) )
						<< DevIO::field( COL_TYPEDESTI_CONNECTION, psEntity->sObjectLink.usDestinationObjectType )
						<< DevIO::field( COL_MNEMODESTI_CONNECTION, sDicoMDB.psDicoDvo[hDestination].aucName )
						<< DevIO::field( COL_TRY_CONNECTION, psEntity->usMaxRetry )
						<< DevIO::field( COL_INTERVAL_CONNECTION, psEntity->ulInterval / 1000 );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			// rien
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateObjectLink( ULONG ulIndexDvo, _PDEVIO_OBJECT_LINK psEntity, PS_DEVIO_OBJECT_LINK_MDB psObjectLink, PS_ENTITY_PARAMETERS psEntityParameters )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;
_DEVIO_OBJECT_HANDLE	hOrigin, hDestination;

DevIO::InsertRequest insertRequest( psEntityParameters->achTable );

	// controles
	if( (!DevioControlExistence( psEntity->usOriginObjectType, psEntity->usOriginObjectNumber, TRUE ))
	||	(!DevioControlExistence( psEntity->usDestinationObjectType, psEntity->usDestinationObjectNumber, TRUE )))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		if( strlen( psObjectLink->achTableID ))
			insertRequest << DevIO::field( psObjectLink->achTableID, ulIndexDvo + 1 );

		hOrigin = sDicoType[psEntity->usOriginObjectType].pulHandle[psEntity->usOriginObjectNumber];

		insertRequest << DevIO::field( psObjectLink->achSourceType, psEntity->usOriginObjectType );
		insertRequest << DevIO::field( psObjectLink->achSourceID, sDicoMDB.psDicoLink[hOrigin].ulInternalID );

		if( strlen( psObjectLink->achSourceMnemo ))
			insertRequest << DevIO::field( psObjectLink->achSourceMnemo, sDicoMDB.psDicoDvo[hOrigin].aucName );

		hDestination = sDicoType[psEntity->usDestinationObjectType].pulHandle[psEntity->usDestinationObjectNumber];
		
		insertRequest << DevIO::field( psObjectLink->achDestinationType, psEntity->usDestinationObjectType );
		insertRequest << DevIO::field( psObjectLink->achDestinationID, sDicoMDB.psDicoLink[hDestination].ulInternalID );

		if( strlen( psObjectLink->achDestinationMnemo ))
			insertRequest << DevIO::field( psObjectLink->achDestinationMnemo, sDicoMDB.psDicoDvo[hDestination].aucName );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			// rien
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateRoute( ULONG ulIndexDvo, _PDEVIO_OBJECT_LINK psEntity )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;
_DEVIO_OBJECT_HANDLE	hOrigin, hDestination;
CHAR	achTable[MAX_PATH + 1];
PULONG	pulIndex;

	// controles
	if( (!DevioControlExistence( psEntity->usOriginObjectType, psEntity->usOriginObjectNumber, TRUE ))
	||	(!DevioControlExistence( psEntity->usDestinationObjectType, psEntity->usDestinationObjectNumber, TRUE )))
	{
		bInsert = FALSE;
	}

	if( bInsert )
	{
		switch( psEntity->usOriginObjectType )
		{
		case DEVIO_DATA_FILE:
			sprintf( achTable, "%s", TABLE_ROUTFICHIERS );
			pulIndex = &ulIndexRouteFile;
			break;

		case DEVIO_DATA_PHYSICAL:
			sprintf( achTable, "%s", TABLE_ROUTVARPHY );
			pulIndex = &ulIndexRouteAna;
			break;

		case DEVIO_DATA_LOGICAL:
			sprintf( achTable, "%s", TABLE_ROUTVARLOG );
			pulIndex = &ulIndexRouteLog;
			break;

		case DEVIO_DATA_ALARM:
			sprintf( achTable, "%s", TABLE_ROUTVARALARM );
			pulIndex = &ulIndexRouteLog;
			break;

		default:
			// donnees
			sprintf( achTable, "%s", TABLE_ROUTDONNEES );
			pulIndex = &ulIndexRouteData;
			break;
		}


		DevIO::InsertRequest insertRequest( achTable );

		hOrigin = sDicoType[psEntity->usOriginObjectType].pulHandle[psEntity->usOriginObjectNumber];
		hDestination = sDicoType[psEntity->usDestinationObjectType].pulHandle[psEntity->usDestinationObjectNumber];

		insertRequest	<< DevIO::field( COL_ID_ROUTE, ++*pulIndex )
						<< DevIO::field( COL_IDSOURCE_ROUTE, sDicoMDB.psDicoLink[hOrigin].ulInternalID )
						<< DevIO::field( COL_IDDESTI_ROUTE, sDicoMDB.psDicoLink[hDestination].ulInternalID );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			// rien
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateEntity( PS_ENTITY_PARAMETERS psEntityParameters, ULONG ulIndex, _PDEVIO_PSTRUCT psEntity )
{
BOOL					bSuccess = TRUE;
BOOL					bDico = FALSE;
_DEVIO_OBJECT_HANDLE	hHandle;
S_CLIENT_FLAGS			sClientFlags;
ULONG					ulSearch;

	if( psEntityParameters->bDictionnary )
	{
		hHandle = DevioMDBCommonParameters( psEntityParameters->usType, ulIndex, psEntity, &sClientFlags );

		switch( hHandle )
		{
		case RESERVED_HANDLE_NULL_IC:
			if( psEntityParameters->usType != DEVIO_CHANNEL_INTERFACE )
				hHandle = DEVIO_NO_HANDLE;
			break;

		case RESERVED_HANDLE_NULL_PC:
			if( psEntityParameters->usType != DEVIO_CHANNEL_PARAMETERS )
				hHandle = DEVIO_NO_HANDLE;
			break;

		case RESERVED_HANDLE_NULL_BOARD:
			if( psEntityParameters->usType != DEVIO_BOARD )
				hHandle = DEVIO_NO_HANDLE;
			break;

		case RESERVED_HANDLE_NULL_IE:
			if( psEntityParameters->usType != DEVIO_EQUIPMENT_INTERFACE )
				hHandle = DEVIO_NO_HANDLE;
			break;

		case RESERVED_HANDLE_NULL_CHANNEL:
			if( psEntityParameters->usType != DEVIO_CHANNEL )
				hHandle = DEVIO_NO_HANDLE;
			break;

		default:
			break;
		}

		if( hHandle == DEVIO_NO_HANDLE )
		{
			// recherche par le dico !
			for( ulSearch = 0; ulSearch < sDicoMDB.ulNumRecords; ulSearch++ )
			{
				if( ( sDicoMDB.psDicoDvo[ulSearch].usObjectType == psEntityParameters->usType ) &&
					( sDicoMDB.psDicoDvo[ulSearch].usObjectNumber == ulIndex ))
				{
					if( strlen( (PCHAR)sDicoMDB.psDicoDvo[ulSearch].aucName ))
					{
						bSuccess = FALSE;
						if (psEntityParameters->usType == DEVIO_BLOC)
							hHandle = ulSearch; // forcer le passage
					}
					else
						hHandle = ulSearch;

					break;
				}
			}
		}

		if( hHandle != DEVIO_NO_HANDLE )
		{
			// les ID ACCESS debutent a 1
			// tous les types de donnees sont dans la meme table: gestion des ID en interne
			if(( psEntityParameters->usType >= DEVIO_DATA_BOOL ) && ( psEntityParameters->usType <= DEVIO_DATA_STRING ))
				sDicoMDB.psDicoLink[hHandle].ulInternalID = ++ulInternalDataID;
			else
				sDicoMDB.psDicoLink[hHandle].ulInternalID = ulIndex + 1;
			
			// si c'est pas un trou du dictionnaire
			if( strlen( (PCHAR)sDicoMDB.psDicoDvo[hHandle].aucName ))
			{
				// traitement des blocs à part car on a peut être forcé le passage
				if (psEntityParameters->usType == DEVIO_BLOC)
				{
					if (bSuccess)
						bDico = DevioMDBUpdateBloc( hHandle, (_PDEVIO_BLOC)psEntity, &sClientFlags );
					else
					{
						bDico = TRUE;
						strcpy( (PCHAR)sDicoMDB.psDicoDvo[hHandle].aucName, MNEMO_DEL_DICO );
						memset( sDicoMDB.psDicoDescription[hHandle].achDescription, 0, DEVIO_LEN_OBJECT_DESCRIPTION );
					}
				}
				else
				{
					switch( psEntityParameters->usType )
					{
					case DEVIO_BOARD:
						bDico = DevioMDBUpdateBoard( hHandle, &((_PDEVIO_BOARD)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_CHANNEL_INTERFACE:
						bDico = DevioMDBUpdateIC( hHandle, &((_PDEVIO_CHANNEL_INTERFACE)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_CHANNEL_PARAMETERS:
						bDico = DevioMDBUpdatePC( hHandle, &((_PDEVIO_CHANNEL_PARAMETERS)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_CHANNEL:
						bDico = DevioMDBUpdateChannel( hHandle, &((_PDEVIO_CHANNEL)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_EQUIPMENT_INTERFACE:
						bDico = DevioMDBUpdateIE( hHandle, &((_PDEVIO_EQUIPMENT_INTERFACE)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_EQUIPMENT:
						bDico = DevioMDBUpdateEquipment( hHandle, &((_PDEVIO_EQUIPMENT)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_BLOC:
						bDico = DevioMDBUpdateBloc( hHandle, (_PDEVIO_BLOC)psEntity, &sClientFlags );
						break;

					case DEVIO_DATA_BOOL:
					case DEVIO_DATA_BYTE:
					case DEVIO_DATA_UCHAR:
					case DEVIO_DATA_CHAR:
					case DEVIO_DATA_USHORT:
					case DEVIO_DATA_SHORT:       
					case DEVIO_DATA_UINT:
					case DEVIO_DATA_INT:
					case DEVIO_DATA_ULONG:
					case DEVIO_DATA_LONG:
					case DEVIO_DATA_FLOAT:
					case DEVIO_DATA_DOUBLE:
					case DEVIO_DATA_ARRAY:
					case DEVIO_DATA_STRING:
						bDico = DevioMDBUpdateData( hHandle, &((_PDEVIO_DATA)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_DATA_DAY_TIME:
						bDico = DevioMDBUpdateDayTime( hHandle, &((_PDEVIO_DAY_TIME_DATA)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_DATA_FILE:
						bDico = DevioMDBUpdateFile( hHandle, &((_PDEVIO_FILE_DATA)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_DATA_HISTORICAL:
						bDico = DevioMDBUpdateHistorical( hHandle, &((_PDEVIO_HISTORICAL_DATA)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_DATA_PHYSICAL:
						bDico = DevioMDBUpdateVarAna( hHandle, &((_PDEVIO_PHYSICAL_DATA)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_DATA_LOGICAL:
						bDico = DevioMDBUpdateVarLog( hHandle, &((_PDEVIO_LOGICAL_DATA)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_DATA_ALARM:
						bDico = DevioMDBUpdateVarAlarm( hHandle, &((_PDEVIO_ALARM_DATA)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_DATA_COUNTER:
						bDico = DevioMDBUpdateVarCpt( hHandle, &((_PDEVIO_COUNTERS_DATA)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_DATA_CHRONOMETER:
						bDico = DevioMDBUpdateVarChr( hHandle, &((_PDEVIO_CHRONOMETERS_DATA)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_GROUP:
						bDico = DevioMDBUpdateGroup( hHandle, &((_PDEVIO_GROUP)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_GROUP_CONTEXT:
						bDico = DevioMDBUpdateContext( hHandle, &((_PDEVIO_GROUP_CONTEXT)psEntity)[ulIndex], &sClientFlags );
						break;

					case DEVIO_TASK:
						bDico = DevioMDBUpdateTask( hHandle, &((_PDEVIO_TASK)psEntity)[ulIndex], &sClientFlags );
						break;

					default:
						bDico = FALSE;
						bSuccess = TRUE;
						break;
					}
				}
			}
			else
			{
				bDico = TRUE;
				strcpy( (PCHAR)sDicoMDB.psDicoDvo[hHandle].aucName, MNEMO_DEL_DICO );
				memset( sDicoMDB.psDicoDescription[hHandle].achDescription, 0, DEVIO_LEN_OBJECT_DESCRIPTION );
			}

			// cas du 2nd traitement des PC: le dico est deja ecrit
			if( psEntityParameters->usOrder == ORDER_PC_2 )
			{
				bSuccess = bDico;
				bDico = FALSE;
			}

			if( bDico )
			{
				sDicoMDB.psDicoLink[hHandle].bSNMP = sClientFlags.bSNMP;
				sDicoMDB.psDicoLink[hHandle].bDone = TRUE;

				sDicoType[psEntityParameters->usType].pulHandle[ulIndex] = hHandle;

				bSuccess = DevioMDBUpdateDictionnary( hHandle );
			}
			else
			{
				//bSuccess = TRUE;
			}
		}
		else
		{
			bSuccess = FALSE;
		}

	}
	else
	{
		// cas des entites non "dictionnarisees"
		switch( psEntityParameters->usOrder )
		{
		case ORDER_LINK_HISTORICAL:
			bSuccess = DevioMDBUpdateHistoricalLink( ulIndex, &((_PDEVIO_OBJECTHISTO_LINK)psEntity)[ulIndex] );
			break;

		case ORDER_LINK_GROUP:
			if( !strlen( sObjectLinkTrigger.achSourceID ))
				DevioObjectLinkParameters( psEntityParameters, &sObjectLinkGroup );

			// transformation pour s'adapter a la foncton commune
			_DEVIO_OBJECT_LINK sEntityAdapt;
			sEntityAdapt.usOriginObjectType = DEVIO_GROUP;
			sEntityAdapt.usOriginObjectNumber = ((_PDEVIO_OBJECTGROUP_LINK)psEntity)[ulIndex].usGroupNumber;
			sEntityAdapt.usDestinationObjectType = ((_PDEVIO_OBJECTGROUP_LINK)psEntity)[ulIndex].usObjectType;
			sEntityAdapt.usDestinationObjectNumber = ((_PDEVIO_OBJECTGROUP_LINK)psEntity)[ulIndex].usObjectNumber;

			bSuccess = DevioMDBUpdateObjectLink( ulIndex, &sEntityAdapt, &sObjectLinkGroup, psEntityParameters );

			break;

		case ORDER_LINK_CONTEXT:
			if( !strlen( sObjectLinkContext.achSourceID ))
				DevioObjectLinkParameters( psEntityParameters, &sObjectLinkContext );

			bSuccess = DevioMDBUpdateObjectLink( ulIndex, &((_PDEVIO_OBJECT_LINK)psEntity)[ulIndex], &sObjectLinkContext, psEntityParameters );
			break;

		case ORDER_CONNECTION:
			bSuccess = DevioMDBUpdateConnection( ulIndex, &((_PDEVIO_LINK_CONNECTION)psEntity)[ulIndex] );
			break;

		case ORDER_ACQUISITION:
			if( !strlen( sObjectLinkAcquisition.achSourceID ))
				DevioObjectLinkParameters( psEntityParameters, &sObjectLinkAcquisition );

			bSuccess = DevioMDBUpdateObjectLink( ulIndex, &((_PDEVIO_OBJECT_LINK)psEntity)[ulIndex], &sObjectLinkAcquisition, psEntityParameters );
			break;

		case ORDER_TRIGGER:
			if( !strlen( sObjectLinkTrigger.achSourceID ))
				DevioObjectLinkParameters( psEntityParameters, &sObjectLinkTrigger );

			bSuccess = DevioMDBUpdateObjectLink( ulIndex, &((_PDEVIO_OBJECT_LINK)psEntity)[ulIndex], &sObjectLinkTrigger, psEntityParameters );
			break;

		case ORDER_INHIB:
			if( !strlen( sObjectLinkInhib.achSourceID ))
				DevioObjectLinkParameters( psEntityParameters, &sObjectLinkInhib );

			bSuccess = DevioMDBUpdateObjectLink( ulIndex, &((_PDEVIO_OBJECT_LINK)psEntity)[ulIndex], &sObjectLinkInhib, psEntityParameters );
			break;

		case ORDER_ROUTE_DATA:
			bSuccess = DevioMDBUpdateRoute( ulIndex, &((_PDEVIO_OBJECT_LINK)psEntity)[ulIndex] );
			break;

		default:
			bSuccess = TRUE;
			break;
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateSnmp( ULONG ulIndexSnmp, PS_DEVIO_TABLE_SNMP psTableSnmp )
{
BOOL	bSuccess = FALSE;
ULONG	ulIndex;
ULONG	ulEquipment;
USHORT	usEquipment;
ULONG	ulNumType = DEVIO_UNSIGNIFIANT_L;

DevIO::InsertRequest insertRequest( TABLE_SNMP );

	// si sous entite d'un equipement
	if( psTableSnmp->psObjectSNMP[ulIndexSnmp].ulIndexEquipent != ulIndexSnmp )
	{
		ulEquipment = psTableSnmp->psObjectSNMP[ulIndexSnmp].ulIndexEquipent;

		// recherche de l'ID de l'equipement
		for( ulIndex = 0; ulIndex < sDicoMDB.ulNumRecords; ulIndex++)
		{
			if( !strcmp( psTableSnmp->psObjectSNMP[ulEquipment].achMnemo, (PCHAR)sDicoMDB.psDicoDvo[ulIndex].aucName ))
			{
				usEquipment = sDicoMDB.psDicoLink[ulIndex].usEquipment;
				break;
			}
		}

		if( ulIndex < sDicoMDB.ulNumRecords )
		{
			for( ulIndex = 0; ulIndex < sDicoMDB.ulNumRecords; ulIndex++ )
			{
				if( !strcmp( psTableSnmp->psObjectSNMP[ulIndexSnmp].achMnemo, (PCHAR)sDicoMDB.psDicoDvo[ulIndex].aucName ) &&
					(sDicoMDB.psDicoLink[ulIndex].usEquipment == usEquipment))
				{
					ulNumType = sDicoMDB.psDicoLink[ulIndex].ulInternalID;
					break;
				}
			}
		}
	}
	else
	{
		for( ulIndex = 0; ulIndex < sDicoMDB.ulNumRecords; ulIndex++)
		{
			if( !strcmp( psTableSnmp->psObjectSNMP[ulIndexSnmp].achMnemo, (PCHAR)sDicoMDB.psDicoDvo[ulIndex].aucName ))
			{
				ulNumType = sDicoMDB.psDicoLink[ulIndex].ulInternalID;
				break;
			}
		}
	}

	if( ulNumType != DEVIO_UNSIGNIFIANT_L )
	{
		insertRequest	<< DevIO::field( COL_NUMTYPE_SNMP, ulNumType )
						<< DevIO::field( COL_TYPE_SNMP, psTableSnmp->psObjectSNMP[ulIndexSnmp].usType )
						<< DevIO::field( COL_ADR_SNMP, psTableSnmp->psObjectSNMP[ulIndexSnmp].achAddress );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			// rien
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateExploitOption( eDevioArgID eArgID, PS_DEVIO_START_ARG psStartArg )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;
USHORT	usIndex;

DevIO::InsertRequest insertRequest( TDB_EXP_OPTION );

	for( usIndex = 0; usIndex < psStartArg->usRecords; usIndex++ )
	{
		if( !strcmp( sExploitOption[eArgID - ARGID_FIRST].achArg, psStartArg->psOption[usIndex].achArgument ))
		{
			sExploitOption[eArgID - ARGID_FIRST].bCheck = sExploitOption[eArgID - ARGID_FIRST].bLogic;
			psStartArg->psOption[usIndex].bUsed = TRUE;

			if( sExploitOption[eArgID - ARGID_FIRST].usParam )
			{
				if( (usIndex + sExploitOption[eArgID - ARGID_FIRST].usParam) < psStartArg->usRecords )
				{
					switch( eArgID )
					{
					case ARGID_WD:
						// 2 arg en plus
						strcpy( sExploitOption[eArgID - ARGID_FIRST].achValue, psStartArg->psOption[usIndex + 1].achArgument );
						psStartArg->psOption[usIndex + 1].bUsed = TRUE;
						strcat( sExploitOption[eArgID - ARGID_FIRST].achValue, SEP_ARGUMENT );
						strcat( sExploitOption[eArgID - ARGID_FIRST].achValue, psStartArg->psOption[usIndex + 2].achArgument );
						psStartArg->psOption[usIndex + 2].bUsed = TRUE;
						break;

					case ARGID_DBSAVE:
					case ARGID_ALL_PERIODIC:
					case ARGID_CHRONO:
					case ARGIG_PORTCMD:
						// 1 arg en plus
						strcpy( sExploitOption[eArgID - ARGID_FIRST].achValue, psStartArg->psOption[usIndex + 1].achArgument );
						psStartArg->psOption[usIndex + 1].bUsed = TRUE;
						break;

					default:
						bInsert = FALSE;
						break;
					}
				}
				else
					bInsert = FALSE;

			}

			break;
		}
	}

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_EXP_ID, sExploitOption[eArgID - ARGID_FIRST].usArgID )
						<< DevIO::field( COL_EXP_KEY, sExploitOption[eArgID - ARGID_FIRST].achArg )
						<< DevIO::field( COL_EXP_LOGIC, sExploitOption[eArgID - ARGID_FIRST].bLogic )
						<< DevIO::field( COL_EXP_CHECK, sExploitOption[eArgID - ARGID_FIRST].bCheck )
						<< DevIO::field( COL_EXP_PARAM, sExploitOption[eArgID - ARGID_FIRST].usParam )
						<< DevIO::field( COL_EXP_VALUE, sExploitOption[eArgID - ARGID_FIRST].achValue );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			// rien
		}
	}

return( bSuccess );
}


BOOL DevioMDBUpdateExploitServer( PS_DEVIO_EXPLOIT_SERVER psExploitServer )
{
BOOL	bSuccess = FALSE;
BOOL	bInsert = TRUE;

DevIO::InsertRequest insertRequest( TDB_EXP_SERVER );

	if( bInsert )
	{
		insertRequest	<< DevIO::field( COL_EXP_START, psExploitServer->usStart )
						<< DevIO::field( COL_EXP_ARG, psExploitServer->achArguments )
						<< DevIO::field( COL_EXP_SERVER, psExploitServer->achServer )
						<< DevIO::field( COL_EXP_SNMP, psExploitServer->achMibOID )
						<< DevIO::field( COL_EXP_COUNT_SNMP, psExploitServer->ulCountSnmp )
						<< DevIO::field( COL_EXP_SERVICE, psExploitServer->usService )
						<< DevIO::field( COL_EXP_IE, psExploitServer->achInterface );

		if( bSuccess = DevioDBExecute( (char *)insertRequest.str().c_str(), adCmdText ))
		{
			// rien
		}
	}

return( bSuccess );
}