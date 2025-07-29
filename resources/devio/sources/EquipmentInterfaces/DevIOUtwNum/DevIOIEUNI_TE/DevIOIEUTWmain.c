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
/** FILE NAME: DEVIOIEDLLUTWmaster.c			V1.0						 **/	
/**																		     **/
/**   COMMENTS:															     **/
/**																		     **/
/**   Fichier couches application UNI-TE  
/**																			 **/
/**		Serveur DevIO 
/**		-------------------------------									     
/**		IE DevIO : DevIOIEUNI_TE.exe
/**		-------------------------------
/**		IEDLL :    DevIOIEDLLUtwMaster.dll ou DevIOIEDLLUtwSlave.dll
/**		-------------------------------
/**		IC DevIO : DevIOICRs232.exe ou DevIOICTapi.exe
/**																		     **/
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
#include <direct.h>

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
#include "tectracec.h"

//Taille d'un segment envoyé(Structure complete dans Devio)
INT		G_iSizeSeg;
//Numero du segment
ULONG	G_UlNumSeg;

HANDLE hSemRequest;

DEVIO_GLOBAL_INFOS sUTW;		// context global de fonctionnement

// Version de l'IE UTW
PSZ pszUTWVersion = "Technilog - UNIT-TE / UNITELWAY V5.09 - Pack051020";

// 051020 : correctif esclave DLE ENQ ADR  si coupure entre ENQ et ADR


// Table des requêtes STANDARD supportées ou non (cf page 22 doc UNI-TE TELEMECANIQUE)
// Les requêtes SERIE TSX 7 ne sont pas standard et sont incluses ! (cf page 73 doc UNI-TE TELEMECANIQUE)
UTWPDU UtwInfoPDU[UTW_MAX_CODE_REQUETE+1]={
	// fonction									Code		Adresses	R/W			Code 	Code	Long
	//											Requete,	DevIO					RepAck	RepNack	PDU Question
	{UTWLectureBitInterne,						0x00,		"BI",		UTW_REQ_BR,	0x30,	0xFD,	00},
	// mot interne
	{UTWLectureMot,								0x04,		"WI",		UTW_REQ_R,	0x34,	0xFD,	00},
	// mot constant
	{UTWLectureMot,								0x05,		"WCT",		UTW_REQ_R,	0x33,	0xFD,	00},
	// mot système
	{UTWLectureMot,								0x06,		"WSY",		UTW_REQ_R,	0x36,	0xFD,	00},
	// mot commun
	{UTWLectureMot,								0x07,		"WCM",		UTW_REQ_R,	0x37,	0xFD,	00},
	
	{UTWIdentification,							0x0F,		"IDENT",	UTW_REQ_BR,	0x3F,	0xFD,	00},
	
	{UTWEcritureBitInterne,						0x10,		"BI",		UTW_REQ_W,	0xFE,	0xFD,	00},
	{UTWEcritureMot,							0x14,		"WI",		UTW_REQ_W,	0xFE,	0xFD,	00},
	// ecriture mot système
	{UTWEcritureMot,							0x15,		"WSY",		UTW_REQ_W,	0xFE,	0xFD,	00},
	// ecriture mot commun
	{UTWEcritureMot,							0x16,		"WCM",		UTW_REQ_W,	0xFE,	0xFD,	00},

	{UTWReservation,							0x1D,		"RESERVE",	UTW_REQ_W,	0xFE,	0xFD,	00},
	{UTWLiberation,								0x1E,		"RELEASE",	UTW_REQ_W,	0xFE,	0xFD,	00},
	
	{UTWRun,									0x24,		"RUN",		UTW_REQ_W,	0xFE,	0xFD,	00},
	{UTWStop,									0x25,		"STOP",		UTW_REQ_W,	0xFE,	0xFD,	00},
	{UTWEntretien			,					0x2D,		"CRV",		UTW_REQ_W,	0xFE,	0xFD,	00},
	{UTWVersionProtocole,						0x30,		"VERSION",	UTW_REQ_BR,	0x60,	0xFD,	00},
	{UTWLectureStatus,							0x31,		"STATUS",	UTW_REQ_BR,	0x61,	0xFD,	00},
	{UTWAutoTest,								0x32,		"AUTOTEST",	UTW_REQ_BR,	0x62,	0xFD,	00},
	
	{UTWLectureObjetsStructures,				0x34,		"OS",		UTW_REQ_BR,	0x64,	0xFD,	00},
	{UTWEcritureObjetsStructures,				0x35,		"OS",		UTW_REQ_BW,	0xFE,	0xFD,	00},
	{UTWLectureGeneraleObjets,					0x36,		"OG",		UTW_REQ_BR,	0x66,	0xFD,	00},
	{UTWEcritureGeneraleObjets,					0x37,		"OG",		UTW_REQ_BW,	0xFE,	0xFD,	00},

	{UTWLectureObjetsNum,						0x36,		"%V",		UTW_REQ_BR,	0x66,	0xFD,	00},
	{UTWEcritureObjetsNum,						0x37,		"%V",		UTW_REQ_BW,	0x66,	0xFD,	00},
	{UTWLectureObjetsNum,						0x36,		"%M",		UTW_REQ_BR,	0x66,	0xFD,	00},
	{UTWEcritureObjetsNum,						0x37,		"%M",		UTW_REQ_BW,	0x66,	0xFD,	00},
	{UTWLectureObjetsNum,						0x36,		"%S",		UTW_REQ_BR,	0x66,	0xFD,	00},
	{UTWEcritureObjetsNum,						0x37,		"%S",		UTW_REQ_BW,	0x66,	0xFD,	00},
	{UTWLectureObjetsNum,						0x36,		"%R",		UTW_REQ_BR,	0x66,	0xFD,	00},
	{UTWEcritureObjetsNum,						0x37,		"%R",		UTW_REQ_BW,	0x66,	0xFD,	00},
	{UTWLectureObjetsNum,						0x36,		"%W",		UTW_REQ_BR,	0x66,	0xFD,	00},
	{UTWEcritureObjetsNum,						0x37,		"%W",		UTW_REQ_BW,	0x66,	0xFD,	00},
	{UTWLectureObjetsNum,						0x36,		"%I",		UTW_REQ_BR,	0x66,	0xFD,	00},
	{UTWEcritureObjetsNum,						0x37,		"%I",		UTW_REQ_BW,	0x66,	0xFD,	00},
	{UTWLectureObjetsNum,						0x36,		"%Q",		UTW_REQ_BR,	0x66,	0xFD,	00},
	{UTWEcritureObjetsNum,						0x37,		"%Q",		UTW_REQ_BW,	0x66,	0xFD,	00},
	

	{UTWInitSeqChargement,						0x3A,		"",			UTW_REQ_F,	0x6A,	0xFD,	00},
	{UTWEcritureSeqChargement,					0x3B,		"",			UTW_REQ_F,	0x6B,	0xFD,	00},
	{UTWTerminaisonSeqChargement,				0x3C,		"",			UTW_REQ_F,	0x6C,	0xFD,	00},
	{UTWInitSeqDechargement,					0x3D,		"",			UTW_REQ_F,	0x6D,	0xFD,	00},
	{UTWEcritureSeqDechargement,				0x3E,		"",			UTW_REQ_F,	0x6E,	0xFD,	00},
	{UTWTerminaisonSeqDechargement,				0x3F,		"",			UTW_REQ_F,	0x6F,	0xFD,	00},
												
	{UTWLectureCompteursErreurs,				0xA2,		"CPERR",	UTW_REQ_BR,	0xD2,	0xFD,	00},
	{UTWLectureEtatStation,						0xA3,		"STATE",	UTW_REQ_BR,	0xD3,	0xFD,	00},
	{UTWRemiseAZeroCompteursErreurs,			0xA4,		"RCERR",	UTW_REQ_W,	0xFE,	0xFD,	00},
	{UTWDeleteProgMemNum,						0xF5,		"DEL",		UTW_REQ_F,	0xF5,	0xF5,	00},
	{UTWMirrorTestCommunication,				0xFA,		"MIRROR",	UTW_REQ_BW,	0xFB,	0xF5,	126},
	{UTWDonneesNonSollicitees,					0xFC,		"DNS",		UTW_REQ_BW,	0x00,	0x00,	00},



	//{UTWLectureEcritureRequeteLibre,			0x00,		"Free",		UTW_REQ_BR,	0x00,	0x00,	00},
	//{UTWLectureEcritureRequeteLibre,			0x00,		"Free",		UTW_REQ_BW,	0x00,	0x00,	00},

	//{UTWLectureBitSysteme,					0x01,		"BS",		UTW_REQ_BR,	0x31,	0xFD,	00},
	//{UTWLectureImageModuleES,					0x02,		"IMIO",		UTW_REQ_R,	0x32,	0xFD,	00},
	//{UTWLectureDirecteModuleES,				0x03,		"DMIO",		UTW_REQ_R,	0x33,	0xFD,	00},
	//{UTWLectureTemporisateur,					0x09,		"T",		UTW_REQ_R,	0x39,	0xFD,	00},
	//{UTWLectureMonoStable,					0x0A,		"MS",		UTW_REQ_R,	0x3A,	0xFD,	00},
	//{UTWLectureCompteur,						0x0B,		"C",		UTW_REQ_R,	0x3B,	0xFD,	00},
	//{UTWLecturePasCourantProgrammateur,		0x0C,		"PCP",		UTW_REQ_R,	0x3C,	0xFD,	00},
	//{UTWLecturePasQuelconqueProgrammateur,	0x0D,		"PQP",		UTW_REQ_R,	0x3D,	0xFD,	00},
	//{UTWLectureRegistre,						0x0E,		"R",		UTW_REQ_R,	0x3E,	0xFD,	00},
	//{UTWEcritureBitSysteme,					0x11,		"BS",		UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWEcritureImageBitModuleES,				0x12,		"IBMIO",	UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWEcritureDirecteModuleES,				0x13,		"DMIO",		UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWEcriturePreselectionTemporisateur,	0x17,		"PT",		UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWEcriturePreselectionMonostable,		0x18,		"PM",		UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWEcriturePreselectionCompteur,			0x19,		"PC",		UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWEcritureMotEntreeRegistre,			0x1A,		"WIR",		UTW_REQ_W,	0xFE,	0xFD,	00},
	
	//{UTWForcageBitInterne,					0x1B,		"FBI",		UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWForcageBitES,							0x1C,		"FBIO",		UTW_REQ_W,	0xFE,	0xFD,	00},
	
	//{UTWRestartSurPointArret,					0x1F,		"RBP",		UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWArretProgrammateur,					0x26,		"PRG",		UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWPassagePasSuivantProgrammateur,		0x27,		"GPRG",		UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWMarcheProgrammateur,					0x28,		"PRG",		UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWPreselectionProgrammateur,			0x29,		"SPRG",		UTW_REQ_W,	0xFE,	0xFD,	00},
	
	//{UTWLectureEtapeGraphcet,					0x2A,		"GS",		UTW_REQ_R,	0xFE,	0xFD,	00},
	//{UTWArretGraphcet,						0x2B,		"G",		UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWDemarrageGraphcet,					0x2C,		"G",		UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWEcritureFichierRequetes,				0x20,		"FR",		UTW_REQ_F,	0xFE,	0xFD,	00},
	//{UTWLectureFichierRequetes,				0x21,		"FR",		UTW_REQ_F,	0xFE,	0xFD,	00},
	//{UTWExecutionFichierRequetes,				0x22,		"RFR",		UTW_REQ_F,	0xFE,	0xFD,	00},
	//{UTWDestructionFichierRequetes,			0x23,		"DFR",		UTW_REQ_F,	0xFE,	0xFD,	00},
	//{UTWInitStation,							0x33,		"SETUP",	UTW_REQ_BW,	0x63,	0xFD,	00},
	//{UTWLectureDoubleMot,						0x40,		"DW",		UTW_REQ_R,	0xFE,	0xFD,	00},
	//{UTWLectureDoubleMotConstant,				0x41,		"DWCT",		UTW_REQ_R,	0xFE,	0xFD,	00},
	//{UTWLectureImageRegistreModuleNumerique,	0x42,		"IRMN",		UTW_REQ_R,	0xFE,	0xFD,	00},
	// attention douon volontaire NUM et TSX 7
	//{UTWNUMSuppressionProgramme,				0x46,		"DF",		UTW_REQ_F,	0x76,	0xFD,	00},
	
	//{UTWEcritureDoubleMots,					0x46,		"DW",		UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWNUMLecturePlaceDispoMem,				0x47,		"MEM",		UTW_REQ_R,	0x77,	0xFD,	00},
	//{UTWEcritureImageRegistreModuleNumerique,	0x47,		"IRMN",		UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWNUMOuvertureListeProgrammes,			0x48,		"OLF",		UTW_REQ_F,	0x78,	0xFD,	00},
	//{UTWNUMLectureListeProgrammes,			0x49,		"RLF",		UTW_REQ_F,	0x79,	0xFD,	00},
	//{UTWNUMFermetureListeProgrammes,			0x4A,		"CLF",		UTW_REQ_F,	0x7A,	0xFD,	00},
	// attention doublon volontaire NUM et TSX 7
	//{UTWNUMEcritureMessageNumerote,			0x4B,		"MN",		UTW_REQ_W,	0xFE,	0xFD,	00},
	//{UTWlectureEtape,							0x4B,		"E",		UTW_REQ_R,	0x7B,	0xFD,	00},
	//{UTWEcritureEtape,						0x63,		"E",		UTW_REQ_W,	0x7B,	0xFD,	00},
	//{UTWChampsReqSpecifiqueAetS,				0xF0,		"AS",		UTW_REQ_R,	0xF0,	0xF0,	00},
	//{UTWChampsReqSpecifiqueDiv1,				0xF1,		"DIV1",		UTW_REQ_R,	0xF1,	0xF1,	00},
	//{UTWChampsReqSpecifiqueDiv2,				0xF2,		"DIV2",		UTW_REQ_R,	0xF2,	0xF2,	00},
	//{UTWChampsReqSpecifiqueDiv3,				0xF3,		"DIV3",		UTW_REQ_R,	0xF3,	0xF3,	00},
	//{UTWChampsReqSpecifiqueDiv4,				0xF4,		"DIV4",		UTW_REQ_R,	0xF4,	0xF4,	00},

	{NULL}
	};

USHORT DevIOExtractParameterInt(PSZ pszAllParameters,PSZ pszParameterLookfor,
								INT iDefaut,PINT piParameter)
{
PSZ pszParameterInt ;
CHAR  pszAllParametersSave[MAX_PATH];
USHORT usErreur = DEVIO_NOT_FOUND;

	// pa rdéafut une valeur
	*piParameter = iDefaut;

	strcpy(pszAllParametersSave,pszAllParameters);

	// rechercher la clé associé au paramètre, de type -XXXX
	if(pszParameterInt = strstr(pszAllParametersSave , pszParameterLookfor) )
	{
		// se placer derrière la chaine (-XXXX)
		pszParameterInt = pszParameterInt + strlen(pszParameterLookfor) + 1 ;

		// extraire la valeur INT
		*piParameter = atoi(pszParameterInt);
		usErreur = DEVIO_OK;
	}

return(usErreur);
}

// Initialisation de l'interface provenant du serveuur DevIO.
// mémorisation des informations générales de fonctionnement (RETRY, TIMEOUT par défaut)

USHORT	DevIOSetup(USHORT usRid, PDEVIO_SRV_INIT_INTERFACE_EQ psSetup)
{
USHORT usErreur = DEVIO_OK;
UCHAR  pszDllPathFile[MAX_PATH+1];	
UCHAR  pszPrefixeDll[MAX_PATH+1];	
PSZ		pszPrefixe;
DEVIOIEDLLINIT sDllLayerInit;
PCHAR pucEspace;

	// mémoriser le chemin pour les afichages des  "descriptions" en mode trace
	DevIOSetDataBasePath(psSetup->pszDataBase);

	// mémoriser 
	//strcpy(sUTW.aucInternalName,psSetup->sEquipmentInterface.sHeader.aucName);
	sUTW.hIEHandle = psSetup->sEquipmentInterface.sHeader.hHandle;
	sUTW.ulDefaultTimeOut = psSetup->sEquipmentInterface.ulTimeOut;
	sUTW.usDefaultMaxRetry = psSetup->sEquipmentInterface.usMaxRetry;
	sUTW.bScreen = psSetup->sEquipmentInterface.bScreen ;

	if ( strstr(psSetup->sEquipmentInterface.aucArguments, DEVIO_PREFIXE_LOG) )
	{
		DevIOScreenMsgLog(TRUE, sUTW.aucInternalName, DEVIO_DEFAULT_LOG_SIZE);
	}
	else
	{
		DevIOScreenMsgLog(FALSE, sUTW.aucInternalName, DEVIO_DEFAULT_LOG_SIZE);
	}

	// normalement, dans les arguments, on doit trouver -DLL <xxxx> avec xxxx précisant la couche
	// UNITEL WAY (maître, esclave, réseau) inférieure
	// par défaut c'est le maître.
	strcpy(pszPrefixeDll,UTW_PREFIXE_DLL_MASTER);

	if(pszPrefixe = 
		strstr(psSetup->sEquipmentInterface.aucArguments,UTW_PREFIXE_TYPE_LIAISON_RESEAU) )
	{
		if((pszPrefixe + strlen(UTW_PREFIXE_TYPE_LIAISON_RESEAU)+ 10) < 
			psSetup->sEquipmentInterface.aucArguments + sizeof(psSetup->sEquipmentInterface.aucArguments) )
		{
			pszPrefixe += strlen(UTW_PREFIXE_TYPE_LIAISON_RESEAU);
		
			// on passe les espaces éventuels
			while((*pszPrefixe != 0) && (*pszPrefixe == ' ' ))
				 pszPrefixe++ ;

			if(pszPrefixe)
			{
				// trouver l'espace derrière le paramètre..
				pucEspace = strchr(pszPrefixe,' ');
	
				if(pucEspace)
					*pucEspace = 0 ;

				strcpy(pszPrefixeDll,pszPrefixe);

				// remettre l'espace derrière le paramètre..
				if(pucEspace)
					*pucEspace = ' ' ;
			}
		}
	}

	// on charge dynamiquement la dll liaison réseau
	// par défaut en erreur...
	psSetup->sHeader.sStatus.usEquipmentInterface	= DEVIO_ERROR_LOAD;	

	sprintf(pszDllPathFile,"%s%s.dll",UTW_PREFIXE_DLL,pszPrefixeDll);
	strcpy(sUTW.pszPrefixeLayerDll, pszPrefixeDll);


	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n UTW layer	:  <%s> ", pszDllPathFile);

	sUTW.hDllLiaisonReseauUTW = LoadLibrary( pszDllPathFile);  

	if(sUTW.hDllLiaisonReseauUTW != NULL)
	{
		// rechercher les points d'entrées sur les fonction d'init, d'émission...
		sUTW.UTWInit = 
				(CALLBACKDEVIOIEDLLINIT)GetProcAddress(
							sUTW.hDllLiaisonReseauUTW,    // handle to DLL module
							"DevIOIEDLLInitialisation");	   // function name

		if(sUTW.UTWInit)
		{
			sUTW.UTWCnxDcnx = 
				(CALLBACKDEVIOIEDLLCNX)GetProcAddress(
							sUTW.hDllLiaisonReseauUTW,    // handle to DLL module
							"DevIOIEDLLEquipmentConnectionDeconnexion");  // function name

			if(sUTW.UTWCnxDcnx)
			{
				sUTW.UTWSend = 
					(CALLBACKDEVIOIEDLLSEND)GetProcAddress(
						sUTW.hDllLiaisonReseauUTW,    // handle to DLL module
						"DevIOIEDLLSend");  // function name

				if(sUTW.UTWSend)
				{
					sUTW.UTWIoCtrl = 
						(CALLBACKDEVIOIEDLLIOCTRL)GetProcAddress(
							sUTW.hDllLiaisonReseauUTW,    // handle to DLL module
							"DevIOIEDLLIoCtrl");  // function name
					
					if(sUTW.UTWIoCtrl)
					{
						// Bingo ! on a tout, on initialise la couche UTW maître ou
						//	Esclave inférieure
						// 
						strcpy(sDllLayerInit.aucInternalName,sUTW.aucInternalName);
						strcpy(sDllLayerInit.aucServerName,sUTW.aucServerName);
						sDllLayerInit.CallBackReceive = UTWPDUReceive;
						sDllLayerInit.psInitialisation = psSetup;

						psSetup->sHeader.sStatus.usEquipmentInterface = 
													sUTW.UTWInit(&sDllLayerInit );

						_mkdir(UTW_PATH_SIMUL_NUM);
					}
					else
					{
						DevIOScreenMsg(DEVIO_SCR_RED,": IOCTRL layer not found !! " );
					}
				}
				else
				{
						DevIOScreenMsg(DEVIO_SCR_RED,": SEND layer not found !! " );
				}
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED,": CNX-DCNX layer not found !! " );
			}
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED,": INIT layer not found !! " );
		}
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,": UTW layer not found !! " );
	}

	// initialisation des statuts en retour
	psSetup->sHeader.sStatus.usBoard				= DEVIO_OK;
	psSetup->sHeader.sStatus.usChannelInterface		= DEVIO_OK;


return(usErreur);
}

USHORT DevIOReqCnxDcnx(USHORT usRid, USHORT usLength, USHORT usPriority,
					   PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment)
{
USHORT usErreur ;
DEVIOIEDLLCNX sDllLayerCnx;

	// transmettre la demande de connexion / déconnexion à la couche inféreure
	//
	memset( &sDllLayerCnx, 0, sizeof sDllLayerCnx );
	sDllLayerCnx.psEqCnx = psReqEquipment;

	switch(psReqEquipment->sIoCtrl.usClass)
	{
	case DEVIO_CNX:
		usErreur = sUTW.UTWCnxDcnx(DEVIO_CNX,&sDllLayerCnx);
		break;
	case DEVIO_DISCNX:
		usErreur = sUTW.UTWCnxDcnx(DEVIO_DISCNX,&sDllLayerCnx);
		break;
	}

return(usErreur);
}


USHORT DevIOReadWriteDateTime(USHORT usRid,PDEVIO_SRV_TIME pReadWriteTime)
{
USHORT usErreur = DEVIO_ILLEGAL ;
time_t ulTimeT = 0;
	// simuler l'horloge équipement avec la lecture du PC
	time(&ulTimeT);
	pReadWriteTime->sDayTime.sTime.ulTimeT = (ULONG)ulTimeT;
	//  MilliSecondes.
	pReadWriteTime->sDayTime.sTime.usMs = 0 ;
	// datation de la lecture de l'horloge équipement : seconde depuis le 1/1/1980
	time(&ulTimeT);
	pReadWriteTime->sTime.ulTimeT = (ULONG)ulTimeT;

return(usErreur);
}

USHORT DevIOReadData(USHORT usRid, USHORT usLength, USHORT usPriority,
					 PDEVIO_SRV_READ pReadData)
{
USHORT usErreur = DEVIO_OK;

	// appeler le service UNI-TE en demande de lecture (requêtes de type UTW_REQ_R) dans la 
	// table des requêtes (cf DevIOmain.c)
	usErreur = UTWDevIoReadData( usRid, usLength,usPriority,pReadData) ;
	
return(usErreur);
}

USHORT DevIOWriteData(USHORT usRid, USHORT usLength, USHORT usPriority,
					  PDEVIO_SRV_WRITE pWriteData)
{
USHORT usErreur = DEVIO_OK;

	// initialisation des statuts en retour
	pWriteData->sHeader.sStatus.usBoard = DEVIO_OK;
	pWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	usErreur = UTWDevIoWriteData( usRid, usLength,usPriority,pWriteData) ;

return(usErreur);
}



USHORT DevIOReadWriteFile(USHORT usRid,USHORT usLength, USHORT usPriority,
						  PDEVIO_SRV_FILE pReqFile)
{
USHORT usErreur = DEVIO_OK;

	// initialisation des statuts en retour
	pReqFile->sHeader.sStatus.usBoard = DEVIO_OK;
	pReqFile->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	UTWDevIoFile(usRid, usLength, usPriority, pReqFile) ;

return(usErreur);
}

USHORT DevIOIOControl(USHORT usRid,PDEVIO_SRV_IOCTRL pReqIoCtrl)
{
USHORT usErreur=DEVIO_OK;

	// initialisation des statuts en retour
	pReqIoCtrl->sHeader.sStatus.usEquipment = DEVIO_ILLEGAL; 
	pReqIoCtrl->usState = DEVIO_ILLEGAL ;

	pReqIoCtrl->sHeader.sStatus.usBoard = DEVIO_OK;
	pReqIoCtrl->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

return(usErreur);
}


USHORT DevIOReadWriteHistoricalData(USHORT usRid,PDEVIO_SRV_HISTORICAL pReqHisto)
{
USHORT usErreur = DEVIO_OK;
time_t ulTimeT = 0;
	// initialisation des statuts en retour
	pReqHisto->sHeader.sStatus.usBoard = DEVIO_OK;
	pReqHisto->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	
	// simuler l'horloge équipement avec la lecture du PC
	time(&ulTimeT);
	pReqHisto->sTime.ulTimeT = (ULONG)ulTimeT;
	//  MilliSecondes.
	pReqHisto->sTime.usMs = 0 ;

	pReqHisto->usState = DEVIO_ILLEGAL ;
	pReqHisto->sHeader.sStatus.usEquipment = DEVIO_ILLEGAL; 
	
return(usErreur);
}

//
// point d'entrée de l'interface UNI-TE / UNITELWAY
//

VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT usCmp =0 ;
		USHORT usError = DEVIO_BAD_PARAMETERS;		// par défaut : simul pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		USHORT usLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PVOID  pRequest;						// pointeur sur les requêtes reçues.

		TECH_PROFILE_MAIN_FUNC_BEGIN("DEVIOIEUNI_TE.EXE");

		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
		// client (qui est généralement le serveur OPC/DDE).

		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		// par défaut on est vu comme un "superviseur => application externe
		sUTW.byCategorie = CATEGORIE_APPLICATION_EXTERNE ;

		while(usCmp < Argc)
		{
			if(_stricmp(Argv[usCmp],"-SERVER")==0)
			{
				// les interfaces reçoivent en argument le nom du serveur
				// Ce nom doit être mémorisé.
				strcpy(sUTW.aucServerName,Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-NAME")==0)
			{
				// les interfaces reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(sUTW.aucInternalName,Argv[usCmp+1]);

				// il faut s'enregistre dans DEVIO.
				usError = DevIOOpen(sUTW.aucInternalName,sUTW.aucServerName);

				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-HANDLE")==0)
			{
				// les interfaces reçoivent en argument leur handle, pour information
				// Mémorisation facultative
				sUTW.hIEHandle = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],"-NUMBER")==0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type 
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],UTW_PREFIXE_CONF_CATEGORIE)==0)
			{
				// spécification de la catégorie des requêtes au sens UNI-TE
				sUTW.byCategorie = (BYTE)atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(_stricmp(Argv[usCmp],PARAMETER_REALTIME)==0)
			{
				// processus "temps réel"
				SetPriorityClass(GetCurrentProcess (),        // handle to process
								HIGH_PRIORITY_CLASS);   // priority class
			}

		usCmp += 1 ;	
		}

			//  version 
		DevIOScreenMsg(DEVIO_SCR_RED,"(c) TECHNILOG 1999-2004 UNI-TE %s",pszUTWVersion);
 		DevIOScreenMsg(DEVIO_SCR_RED,"\n <%s> - H(%lu) Server DevIO Connection %s \n",
							sUTW.aucInternalName,
							sUTW.hIEHandle,DevIOStatus2Text(usError));
		if(!usError)
		{

			do{
				// on est déclaré dans le système DEVIO
				// on se place à l'écoute de demandes issues du serveur
				usError = DevIOReqWait(sUTW.aucInternalName,
										pszSource,&usRid,&usLength,&usPriority,&ulId,
										DEVIO_REQUEST_WAIT);
				if(usError == DEVIO_OK)
				{
					// on alloue la taille
					pRequest = DevIOMemAlloc((ULONG)usLength);

					if(pRequest)
					{
						// une requête reçue: on la lit
						usError = DevIOReqReceiveId(sUTW.aucInternalName,
															pszSource,&usRid,pRequest,
															&usLength,&usPriority,ulId);

						if(!usError)
						{
							// dump de la demande du serveur
							DevIOScreenReq(DEVIO_REQUEST, usRid,pRequest);

							// on traite la demande.
							switch(usRid)
							{
							case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
								// initialisation de l'interface equipement
								DevIOSetup(usRid,pRequest);
								// l'initialisation est séquentielle : on émet le compte rendu
								DevIOReqSend(sUTW.aucServerName,usRid,pRequest,
												usLength,usPriority);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);
								// à partir de la, on tient compte de la demande de trace ou non

								DevIOScreenSet(sUTW.bScreen); // à l'init on force l'affichage
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
									break;
							case DEVIO_RID_EQUIPMENT:	// commande de connexion logique équipement
								DevIOReqCnxDcnx(usRid,usLength,usPriority,pRequest);
								// On émet le compte rendu en retournant la requête complète							
								// les connexion et déconnexions sont "synchrones"
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

								DevIOReqSend(sUTW.aucServerName,usRid,pRequest,
												usLength,usPriority);
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break;
							case DEVIO_RID_READ :
								// les lectures sont asynchrones, la réponse viendra plus tard
								DevIOReadData(usRid,usLength,usPriority,pRequest);
								break ;
							case DEVIO_RID_WRITE :
								// les écritures sont asynchrones, la réponse viendra plus tard
								DevIOWriteData(usRid,usLength,usPriority,pRequest);
								break ;
							case DEVIO_RID_READ_DAYTIME:		
							case DEVIO_RID_WRITE_DAYTIME:		
								DevIOReadWriteDateTime(usRid,pRequest);
								// On émet le compte rendu en retournant la requête complète							

								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

								DevIOReqSend(sUTW.aucServerName,usRid,pRequest,
												usLength,usPriority);
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);

								break ;
							case DEVIO_RID_FILE:			
								DevIOReadWriteFile(usRid,usLength,usPriority,pRequest);

								break ;
							case DEVIO_RID_HISTORICAL:		
								DevIOReadWriteHistoricalData(usRid,pRequest);
								// On émet le compte rendu en retournant la requête complète
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

								DevIOReqSend(sUTW.aucServerName,usRid,pRequest,
												usLength,usPriority);
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);

								break ;

							case DEVIO_RID_IOCTRL :
								DevIOIOControl(usRid,pRequest);						
								break ;
							
							case DEVIO_RID_STOP :
								// arret de l'interface
								usError = DEVIO_WAIT_INIT; 
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);

								TECH_PROFILE_MAIN_FUNC_END;

								DevIOReqSend(sUTW.aucServerName,usRid,pRequest,
												usLength,usPriority);
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								// le temps de lire à l'écran !!
								Sleep(2000);
								break;

							default :
								// la demande est inconnue : on signale l'erreur dans le statut
								break;
							}
						}
					}
				}
			}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));

			if(usError != DEVIO_WAIT_INIT)
			{
				DevIOScreenMsg(DEVIO_SCR_RED,"(c) Exit code %s",DevIOStatus2Text(usError));
				Sleep(5000);
			}

			// on se désenregistre de DEVIO.
			DevIOClose();
		}
		else
		{
			// en erreur de lancement !!
			Sleep(5000);
			Beep(1000,1000);
		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
