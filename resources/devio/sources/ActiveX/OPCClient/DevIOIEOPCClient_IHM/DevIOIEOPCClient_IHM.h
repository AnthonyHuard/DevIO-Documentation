/*
#ifndef _OPCClient_IHM_H
	#define _OPCClient_IHM_H
*/
#if !defined(_OPCClient_IHM_)
	#ifdef _OPCClient_IHM_DLL
		#define OPCClient_IHM
	#else
		#define OPCClient_IHM __declspec(dllimport) // Fonctions importées
	#endif
#else
    #define OPCClient_IHM __declspec(dllexport) // Fonctions exportées
#endif


#define MAX_NAME 1000



/****************************************************************************
 *																			*
 *	Struture C VB															*
 *																			*
 ****************************************************************************/

typedef struct s_SERVER_OPC
{
	BSTR	acRemoteAdr;				//ADr de la machine distante
	long	ulServerVersion;					//version du srv pour recherche (envoi)
	BSTR	acNameServer2Connect;		//Nom du srv a connecter (envoi)
	long	ulTimeRefresh;						//tmps du rafraichissement (envoi)
	BSTR	acNameGroup;				//Nom du group 
} S_SERVER_OPC, *PS_SERVER_OPC;

typedef struct s_BROWSE_OPC
{
	BSTR	achPath;
	BSTR	achName;
	long	lParam;
} S_BROWSE_OPC, *PS_BROWSE_OPC;



typedef struct s_BROWSE
{
	USHORT	usNumber;
	PCHAR	pszName[MAX_NAME];
} S_BROWSE, *PS_BROWSE;

typedef struct s_ITEM_TYPE
{
	USHORT	usType[MAX_NAME];
	//USHORT	usLengthMax[MAX_NAME];
	USHORT	usTypeIO[MAX_NAME];
} S_ITEM_TYPE, *PS_ITEM_TYPE;


extern OPCClient_IHM USHORT OPCClientInitIHMC ();
extern OPCClient_IHM BOOL OPCClientServerIsConnectIHMC (PSZ pszServerName);
extern OPCClient_IHM USHORT OPCClientConnectIHMC (OPCSERVER sOpcServer);
extern OPCClient_IHM BOOL OPCClientDisconnectIHMC ();
extern OPCClient_IHM USHORT OPCClientBrowseItemIHMC (PCHAR pacNameOpcGroups[], PCHAR pacNameOpcItems[]);

//#endif