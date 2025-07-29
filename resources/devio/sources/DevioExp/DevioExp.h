/***E0***********************************************************************
 *                                                                          *
 * TECHNILOG															    *
 *                                                                          *
 ****E1**********************************************************************
 *                                                                          *
 *   Nom du Module                 : DEVIOEXP								*
 *   Nom du Sous Module            : 									    *
 *   Nom du fichier                : DevIOEXP.h								*
 *   Numero de version             : 0.01                                   *
 *   Date de derniere modification : 29/09/04                               *
 *                                                                          *
 ****E2**********************************************************************
 *                                                                          *
 *   Description :														    *
 *                                                                          *
 ****E3**********************************************************************
 * | Date         | Ver.Rev | Auteur | Origine                            | *
 * |--------------|---------|--------|------------------------------------| *
 * | 29/09/04     |   V.00  |	BG 	 | Creation                           | *
 * |              |         |        |                                    | *
 ****E4**********************************************************************/

#ifndef _DEVIOEXP_H
	#define _DEVIOEXP_H

#if !defined(_DEVIOEXP_)
	#ifdef _DEVIOEXP_DLL
		#define DEVIOEXP
	#else
		#define DEVIOEXP __declspec(dllimport) /* Fonctions importées */
	#endif
#else
    #define 	DEVIOEXP __declspec(dllexport) /* Fonctions exportées */
#endif

#include <devio.h>
#include <DevioAlarms.h>

#define SEM_DEVIO_EXP_FILTRE "SemDevioExpFiltre"

// typedef des structures

typedef struct 
{
	CHAR   szMnemo[DEVIO_LEN_OBJECT_NAME+1];

}DEVIOEXPFILTREENTITE,*PDEVIOEXPFILTREENTITE;

typedef struct 
{
	BSTR pszNom ;
	BSTR pszFichier ;
	BSTR pszArguments ;
	long  lType;
	BOOL  bEcran;
	BOOL  bOpc;
	BOOL  bDDE;
	BOOL  bArchive;
	BOOL  bSNMP;
	int usEvt;
	long lHandle;
	BSTR pszDescription ;

}DEVIOEXPAVIRER;

typedef struct 
{
	BSTR pszRebBin;
	int iModeServer;

}DEVIOEXPINIT;

typedef struct 
{
	BSTR pszMessage;

}DEVIOEXPMESSAGEVB;

typedef struct 
{
	int iInitialisationType;
	BSTR	pszArg;
	BSTR	pszNomServeur;

}DEVIOEXPSTART;

typedef struct 
{
	BSTR pszMnemo;
	int iTypeAcces;
	int iType;
	int iNbElt;
	BSTR pszEtat;
	BSTR pszEtatCarte;
	BSTR pszEtatInterfCanal;
	BSTR pszEtatCanal;
	BSTR pszEtatInterfEq;
	BSTR pszEtatEq;
	long lTpsTraitement;
}DEVIOEXPREAD;

typedef struct 
{
	BSTR pszMnemo;
	long lPeriode;
	int	 iIoCrtl;
	BSTR pszEtat;

}DEVIOEXPREADPERIODIC;

typedef struct 
{
	BSTR pszMnemo;
	BSTR pszValeur;
	int iTypeAcces;
	int iType;
	int iNbElt;
	int iNbMaxElt;
	int iIndElt;
	BSTR pszEtat;
	BSTR pszEtatCarte;
	BSTR pszEtatInterfCanal;
	BSTR pszEtatCanal;
	BSTR pszEtatInterfEq;
	BSTR pszEtatEq;
	long lTpsTraitement;

	BOOL bEquation;

}DEVIOEXPWRITE;

typedef struct 
{
	BSTR pszValeur;
	BSTR pszHoroData;
	int iType;
	int iNbElt;
	int iIndElt;
	int iTypeAff;
	int iTypeAffTableau;

	BOOL bEquation;

}DEVIOEXPREADVALEUR;

typedef struct 
{
	BSTR pszMnemo;
	int iTypeAcces;
	int iDevIORetryNumber;
	long lDevIOSessionTime;
	long lDevIOInactivityDelay;
	BSTR pszEtatCarte;
	BSTR pszEtatInterfCanal;
	BSTR pszEtatCanal;
	BSTR pszEtatInterfEq;
	BSTR pszEtatEq;

}DEVIOEXPCONNECT;

typedef struct 
{
	BSTR pszMnemo;
	int iTypeAcces;
	BSTR pszEtatCarte;
	BSTR pszEtatInterfCanal;
	BSTR pszEtatCanal;
	BSTR pszEtatInterfEq;
	BSTR pszEtatEq;

}DEVIOEXPDISCONNECT;

typedef struct 
{
	BSTR pszMnemo;
	BSTR pszRepLocal;
	BSTR pszRepEq;
	int iTypeAcces;
	int iOperation;
	int iRefMem;
	BSTR pszEtat;
	BSTR pszEtatCarte;
	BSTR pszEtatInterfCanal;
	BSTR pszEtatCanal;
	BSTR pszEtatInterfEq;
	BSTR pszEtatEq;
	long lTpsTraitement;

}DEVIOEXPFILE;

typedef struct 
{
	BSTR pszMnemo;
	BSTR pszRepLocal;
	BSTR pszRepEq;
	int iTypeAcces;
	int iOperation;
	int iRefMem;
	BSTR pszEtat;
	BSTR pszEtatCarte;
	BSTR pszEtatInterfCanal;
	BSTR pszEtatCanal;
	BSTR pszEtatInterfEq;
	BSTR pszEtatEq;
	long lTpsTraitement;

}DEVIOEXPHISTO;

typedef struct 
{
	BSTR pszRepFicZip;
	BSTR pszFicCible;
	BSTR pszRepCible;

}DEVIOEXPUNZIP;

typedef struct 
{
	BSTR pszRepFicSource;
	BSTR pszRepFicZip;
	BSTR pszRepTmp;

}DEVIOEXPZIP;

typedef struct 
{
	BSTR pszMnemo;
	int iTypeAcces;
	int	iJour;
	int	iMois;
	int	iAnnee;
	int	iHeure;
	int	iMinute;
	int	iSeconde;
	int	iNumJour;
	int	iNumSemaine;
	BSTR pszEtat;
	BSTR pszEtatCarte;
	BSTR pszEtatInterfCanal;
	BSTR pszEtatCanal;
	BSTR pszEtatInterfEq;
	BSTR pszEtatEq;
	long lTpsTraitement;
}DEVIOEXPDATATION;

typedef struct 
{
	BSTR pszMnemo;
	int iEtatActivite;

}DEVIOEXPACTIVITENTITE;

enum	EnumModeServer
	{
	MODE_LOCAL,			
	MAX_MODE
	};

enum	EnumTypeAffichage
	{
	DEVIOEXP_DECIMAL,			
	DEVIOEXP_HEXA,
	DEVIOEXP_BINAIRE,
	DEVIOEXP_MEMORY,
	DEVIOEXP_CARACT,
	DEVIO_MAX_TYPE
	};

enum{
	DEVIOEXP_RID_EVT_CLIENT = 1 // message client
			//  on pourait inventer d'autre messages par suite...
};

#define CHAINE_VIDE ""
#define MAX_BUFFER_VALEUR 1024

#define MAX_CH_VAL_AFF 512
#define MAX_LNG_HORODATAGE 26
#define MAX_LNG_TYPE	   30

#define CH_ESPACE " "
#define CH_DEUX "2"

#define MAX_NB_ARG MAX_PATH

#define DEVIOEXP_BAL "EXPBLIHM"
#define OPTION_SERVER "-SERVER"

typedef struct _stTableauEvt
{
	CHAR	pszHorodatage[MAX_LNG_HORODATAGE+1];
	USHORT	usFamille;
	CHAR	pszMnemo[DEVIO_LEN_OBJECT_LONG_NAME+1];
	ULONG   ulHandle;
	CHAR	pszType[MAX_LNG_TYPE+1];
	CHAR	pszEtat[MAX_PATH+1];
	CHAR	pszValeur[MAX_PATH+1];
	USHORT	usType;
	ULONG	ulNumType;
}DEVIOEXPTABEVT,*PDEVIOEXPTABEVT;

typedef struct 
{
	CHAR	achMessage[sizeof(DEVIOEXPTABEVT)+1];
}DEVIOEXPMESSAGE,*PDEVIOEXPMESSAGE;

// proto des fct
USHORT DevIOEXPInit(DEVIOEXPINIT *stInit);
USHORT DevIOEXPStart(DEVIOEXPSTART *stStart);
USHORT DevIOEXPStop();
USHORT DevIOEXPRead(DEVIOEXPREAD *stRead);
USHORT DevIOEXPReadPeriodic(DEVIOEXPREADPERIODIC *stReadPeriodic);
USHORT DevIOEXPReadValeur(DEVIOEXPREADVALEUR *stReadValeur);
USHORT DevIOEXPWrite(DEVIOEXPWRITE *stWrite);
USHORT DevIOEXPConnect(DEVIOEXPCONNECT *stConnect);
USHORT DevIOEXPDisconnect(DEVIOEXPDISCONNECT *stDisconnect);
USHORT DevIOEXPFile(DEVIOEXPFILE *stFile);
USHORT DevIOEXPHisto(DEVIOEXPHISTO *stHisto);
BOOL DevIOEXPScruteMsgInfo(DEVIOEXPMESSAGEVB *stMsgInfo);
//BOOL DevIOEXPScruteMsgInfo(LPSTR MsgInfo);
BOOL DevIOEXPOemToChar(LPSTR pszChaineOri, LPSTR pszChaineAnsi);
USHORT DevIOEXPStartEvent(int iFamillyNumber);
USHORT DevIOEXPStopEvent(int iFamillyNumber);
USHORT DevIOEXPDebutMajFiltreEntite(BOOL bFiltreActive);
USHORT DevIOEXPMajFiltreEntite(LPSTR szMnemo, long lNbEntite);
USHORT DevIOEXPFinMajFiltreEntite();
USHORT DevIOEXPUnzip(DEVIOEXPUNZIP *stUnzip);
USHORT DevIOEXPZip(DEVIOEXPZIP *stZip);
USHORT DevIOEXPAffEvt(int iAffEvt);
USHORT DevIOEXPReadDatation(DEVIOEXPDATATION *stReadDatation);
USHORT DevIOEXPWriteDatation(DEVIOEXPDATATION *stWriteDatation);
VOID DevIOEXPLibereChaine(BSTR ChaineALiberer);
USHORT DevIOEXPGetEtatActivite(DEVIOEXPACTIVITENTITE *stActiviteEntite);
USHORT DevIOEXPSetEtatActivite(DEVIOEXPACTIVITENTITE *stActiviteEntite);

// prototypes des fct export en C
extern DEVIOEXP  USHORT DevIOEXPCInit(DEVIOEXPINIT *stInit);
extern DEVIOEXP  USHORT DevIOEXPCStart(DEVIOEXPSTART *stStart);
extern DEVIOEXP  USHORT DevIOEXPCStop();
extern DEVIOEXP  USHORT DevIOEXPCRead(DEVIOEXPREAD *stRead);
extern DEVIOEXP  USHORT DevIOEXPCReadPeriodic(DEVIOEXPREADPERIODIC *stReadPeriodic);
extern DEVIOEXP  USHORT DevIOEXPCReadValeur(DEVIOEXPREADVALEUR *stReadValeur);
extern DEVIOEXP  USHORT DevIOEXPCWrite(DEVIOEXPWRITE *stWrite);
extern DEVIOEXP  USHORT DevIOEXPCConnect(DEVIOEXPCONNECT *stConnect);
extern DEVIOEXP  USHORT DevIOEXPCDisonnect(DEVIOEXPDISCONNECT *stDisconnect);
extern DEVIOEXP  USHORT DevIOEXPCFile(DEVIOEXPFILE *stFile);
extern DEVIOEXP  USHORT DevIOEXPCHisto(DEVIOEXPHISTO *stHisto);
extern DEVIOEXP BOOL DevIOEXPCScruteMsgInfo(DEVIOEXPMESSAGEVB *stMsgInfo);
//extern DEVIOEXP BOOL DevIOEXPCScruteMsgInfo(LPSTR MsgInfo);
extern DEVIOEXP BOOL DevIOEXPCOemToChar(LPSTR pszChaineOri, LPSTR pszChaineAnsi);
extern DEVIOEXP  USHORT DevIOEXPCStartEvent(int iFamillyNumber);
extern DEVIOEXP  USHORT DevIOEXPCStopEvent(int iFamillyNumber);
extern DEVIOEXP USHORT DevIOEXPCDebutMajFiltreEntite(BOOL bFiltreActive);
extern DEVIOEXP USHORT DevIOEXPCFinMajFiltreEntite();
extern DEVIOEXP USHORT DevIOEXPCMajFiltreEntite(LPSTR szMnemo, long lNbEntite);
extern DEVIOEXP  USHORT DevIOEXPCUnzip(DEVIOEXPUNZIP *stUnzip);
extern DEVIOEXP  USHORT DevIOEXPCZip(DEVIOEXPZIP *stZip);
extern DEVIOEXP USHORT DevIOEXPCAffEvt(int iAffEvt);
extern DEVIOEXP  USHORT DevIOEXPCReadDatation(DEVIOEXPDATATION *stReadDatation);
extern DEVIOEXP  USHORT DevIOEXPCWriteDatation(DEVIOEXPDATATION *stWriteDatation);
extern DEVIOEXP  VOID DevIOEXPCLibereChaine(BSTR ChaineALiberer);
extern DEVIOEXP  USHORT DevIOEXPCGetEtatActivite(DEVIOEXPACTIVITENTITE *stActiviteEntite);
extern DEVIOEXP  USHORT DevIOEXPCSetEtatActivite(DEVIOEXPACTIVITENTITE *stActiviteEntite);

#endif // _DEVIOEXP_H