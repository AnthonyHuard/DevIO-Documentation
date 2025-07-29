/******************************************************************************/
//
// NOM DU FICHIER: CltOpc.Cpp			
//								
//
//   COMMENTAIRES:				
//
//		liaison Opc cliente. Dll.
//	
//			
// (c) Technilog - Gif Sur Yvette -    
//
/******************************************************************************/

//\\pc_03\develop\devio\include

#include"stdafx.h"
//Modif CF ajout de CLTOPC_EXPORTS dans les settings du projet, rubrique preprocessor
//#define CLTOPC_EXPORTS

#include "DevIOKit.h"

#include "DevIOCreateThread.h"
#include <DevIO.h>
#include <DevIOOPCClient.h>


// Class de creation Objet
class Creator : public SODaCCreator
{
public:
	virtual SODaCItem* createItem(IN SODaCGroup *parent);
};


/* ** Class Objet **	*/
class Item : public SODaCItemDefault
{
public:
	Item();				// Objet
	SOCmnVariant Val;
	VARTYPE VarTyp;
	USHORT usError;		//Pour l'envoi de la CallBAck du Type D'erreur
	FILETIME FileTime;	// Struct Time		


protected:
	virtual void onSetReadValue(void);		// Call Back Opc Lecture, Ecriture
	virtual void onSetWriteValue(void);
	virtual void onSetReadTimeStamp(void);	// ""   ""   Opc Time
};

// Fonction Call back
POPCREADCALLBACK pfOPCCallBack;


// Objets  
SOCmnPointer<SODaCEntry>pEntry;

SOCmnPointer<SODaCServer>pServer;

SOCmnPointer<SODaCGroup>pGroup;

SOCmnPointer<Item> pItem;

#define SEM_BROWSE_ITEM "SEM_BROWSE_MUTEX"

#define SEPAR	"/."
#define LEN_ADR_REMOTE 50

//Variables
BOOL	G_BGetIDItem;
HANDLE G_hThreadGetIDItem;
HANDLE G_hMutexBrowseItem;
CHAR acAdrReseau[LEN_ADR_REMOTE + 1];
CHAR acAdrServer[LEN_ADR_REMOTE + 1];
BOOL bAdrReseau = FALSE;
BOOL bPremPassageRemote = FALSE;

BOOL bTraite = FALSE;

//Fcts
VOID RemoteServerLocalServer(PCHAR pcAdrEqui);

USHORT GetIDSrv(CHAR acServer2Connect[], CHAR acRemoteAdr[], LPCLSID ListClsid);//, PCHAR pcSrvID, PCHAR pcSrvDesc);

DWORD WINAPI GetIDItem(LPVOID unused);

VOID OPCfctCallBack(POPCINFOVAR psOPCInfoVar, SOCmnVariant Val, VARTYPE VarTyp);

USHORT TypeOpcIsTypeDevIO(VARTYPE, USHORT);

USHORT TypeDevIOIsTypeOpc(USHORT, VARTYPE);

/***F1***********************************************************************
 *                                                                          *
 *   																		*
 *   Nom Fonction           :	TypeOpcToTypeDevIO							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :	

 *																			*
 *																			*
 ****************************************************************************/
USHORT TypeOpcIsTypeDevIO(VARTYPE vt, USHORT usTypeDevIO)
{
USHORT usErreur = DEVIO_OK;

	switch(vt)
	{
	case VT_BSTR:
		if(usTypeDevIO != OPCDEVIO_DATA_STRING)
			usErreur = DEVIO_NO_OK;
		break;

	case VT_BOOL://BOOL
		if(usTypeDevIO != OPCDEVIO_DATA_BOOL)
			usErreur = DEVIO_NO_OK;
		break;

	case VT_UI1://BYTE
		if(usTypeDevIO != OPCDEVIO_DATA_BYTE)
			usErreur = DEVIO_NO_OK;
		break;

	case VT_I1://CHAR
		if(usTypeDevIO != OPCDEVIO_DATA_CHAR)
			usErreur = DEVIO_NO_OK;
		break;

	case VT_I2://SHORT
		if(usTypeDevIO != OPCDEVIO_DATA_SHORT)
			usErreur = DEVIO_NO_OK;
		break;

	case VT_UI2://USHORT
		if(usTypeDevIO != OPCDEVIO_DATA_USHORT)
			usErreur = DEVIO_NO_OK;
		break;

	case VT_INT://INT
		if(usTypeDevIO != OPCDEVIO_DATA_INT)
			usErreur = DEVIO_NO_OK;
		break;

	case VT_I4://LONG
		if(usTypeDevIO != OPCDEVIO_DATA_LONG)
			usErreur = DEVIO_NO_OK;
		break;

	case VT_UI4://ULONG
		if(usTypeDevIO != OPCDEVIO_DATA_ULONG)
			usErreur = DEVIO_NO_OK;
		break;

	case  VT_R4://FLOAT
		if(usTypeDevIO != OPCDEVIO_DATA_FLOAT)
			usErreur = DEVIO_NO_OK;
		break;

	case VT_R8://DOUBLE
		if(usTypeDevIO != OPCDEVIO_DATA_DOUBLE)
			usErreur = DEVIO_NO_OK;
		break;

	case VT_UINT://UINT		
		if(usTypeDevIO != OPCDEVIO_DATA_UINT)
			usErreur = DEVIO_NO_OK;
		break;

	default:
		if(usTypeDevIO != OPCDEVIO_DATA_NULL)
			usErreur = DEVIO_NO_OK;
		break;	
	}

return usErreur;
}

/***F1***********************************************************************
 *                                                                          *
 *   																		*
 *   Nom Fonction           :	TypeDevIOToTypeOpc							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :	

 *																			*
 *																			*
 ****************************************************************************/
USHORT TypeDevIOIsTypeOpc(USHORT usTypeDevIO, VARTYPE vt)
{
USHORT usErreur = DEVIO_OK;

	switch(usTypeDevIO)
	{
	case OPCDEVIO_DATA_STRING:
		if(vt != VT_BSTR)
			usErreur = DEVIO_NO_OK;
		break;

	case OPCDEVIO_DATA_BOOL://BOOL
		if(vt != VT_BOOL)
			usErreur = DEVIO_NO_OK;
		break;

	case OPCDEVIO_DATA_BYTE://BYTE
		if(vt != VT_UI1)
			usErreur = DEVIO_NO_OK;
		break;

	case OPCDEVIO_DATA_CHAR://CHAR
		if(vt != VT_I1)
			usErreur = DEVIO_NO_OK;
		break;

	case OPCDEVIO_DATA_SHORT://SHORT
		if(vt != VT_I2)
			usErreur = DEVIO_NO_OK;
		break;

	case OPCDEVIO_DATA_USHORT://USHORT
		if(vt != VT_UI2)
			usErreur = DEVIO_NO_OK;
		break;

	case OPCDEVIO_DATA_INT://INT
		if(vt != VT_INT)
			usErreur = DEVIO_NO_OK;
		break;

	case OPCDEVIO_DATA_LONG://LONG
		if(vt != VT_I4)
			usErreur = DEVIO_NO_OK;
		break;

	case OPCDEVIO_DATA_ULONG://ULONG
		if(vt != VT_UI4)
			usErreur = DEVIO_NO_OK;
		break;

	case  OPCDEVIO_DATA_FLOAT://FLOAT
		if(vt != VT_R4)
			usErreur = DEVIO_NO_OK;
		break;

	case OPCDEVIO_DATA_DOUBLE://DOUBLE
		if(vt != VT_R8)
			usErreur = DEVIO_NO_OK;
		break;

	case OPCDEVIO_DATA_UINT://UINT		
		if(vt != VT_UINT)
			usErreur = DEVIO_NO_OK;
		break;

	default:
		if(vt != OPCDEVIO_DATA_NULL)
			usErreur = DEVIO_NO_OK;
		break;
	}

	//DevIOScreenMsg( DEVIO_SCR_BLACK, "\nTypeDevIOIsTypeOpc OPC:%u DevIO:%u", vt, usTypeDevIO );

return usErreur;
}


/***F1***********************************************************************
 *                                                                          *
 *   																		*
 *   Nom Fonction           :	OPCClientInit								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :	Initialise la com
 *					Recoit la fct du .C pour etre appele en CallB

 *					- Retour USHORT erreur init								*
 *																			*
 ****************************************************************************/


INTERFCLTOPC USHORT OPCClientInit(POPCREADCALLBACK pfOPCClientCallBackRead)
{
	USHORT usError = OPC_OK;

	pfOPCCallBack = pfOPCClientCallBackRead;


	pEntry = getSODaCEntry();


	//Modif BG le 17/05/05 pour lancement OK avec IHM VB
	//if( !(pEntry->initialize(COINIT_MULTITHREADED)) )
	  if( ! pEntry->getCoInit() )
	  {
		 if( !(pEntry->initialize(COINIT_APARTMENTTHREADED)) )
	  		return usError = OPC_ERR_FCTINIT;
	  }

	SOCmnPointer<Creator> creator = new Creator;
	pEntry->setCreator(creator);

	CreateMutex( NULL, FALSE, SEM_BROWSE_ITEM);
	
	G_hMutexBrowseItem = OpenMutex(SYNCHRONIZE, FALSE, SEM_BROWSE_ITEM);
	
	if( G_hMutexBrowseItem == NULL )
	{
		//NOK
		return usError = OPC_ERR_FCTINIT;
	}

	return usError;
}



/***F1***********************************************************************
 *                                                                          *
 *   																		*
 *   Nom Fonction           :	OPCClientInitLabView						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :	Initialise la com
 *					Recoit la fct du .C pour etre appele en CallB

 *					- Retour USHORT erreur init								*
 *																			*
 ****************************************************************************/


INTERFCLTOPC USHORT OPCClientInitLabView(POPCREADCALLBACK pfOPCClientCallBackRead)
{
	USHORT usError = OPC_OK;

	pfOPCCallBack = pfOPCClientCallBackRead;

	pEntry = getSODaCEntry();

	//@@Eric_T le 27/10/2004 ne pas tester le retour
	//Avec LABVIEW (pupitres) il est possible après d'avoir une connection au serveur
/*
	  //COINIT_MULTITHREADED      = 0x0,      // OLE calls objects on any thread.
	  //COINIT_DISABLE_OLE1DDE    = 0x4,      // Don't use DDE for Ole1 support.
	  //COINIT_SPEED_OVER_MEMORY  = 0x8,      // Trade memory for speed.


	if( !(pEntry->initialize(COINIT_MULTITHREADED)) )
		return usError = OPC_ERR_FCTINIT;


*/

	SOCmnPointer<Creator> creator = new Creator;
	pEntry->setCreator(creator);


	return usError;
}

/***F2***********************************************************************
 *                                                                          *
 *   																		*
 *   Nom Fonction           :	OPCClientBrowseServer						*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :	Fourni une liste de serveurs en fonction				*
 *					da la version.											*
 *																			*
 *					-pacNameOPCServers : liste des srv	(retour)			*
 *					-pusNbrOPCServers : Nbr de srv	(retour)				*
 *																			*
 *					Retourne erreur de recherche							*
 *																			*
 ****************************************************************************/
INTERFCLTOPC USHORT OPCClientBrowseServer( OPCSERVER sOpcServer, PUSHORT pusNbrOPCServers, SAFEARRAY **ppsaServer )
{	
USHORT usError = OPC_OK;
SOCmnList<CLSID> ServClsidList;

SOCmnPointer<SOCltServerBrowser> pSrvBrowse = new SOCltServerBrowser();

	// cherche ts les serveurs en fonction de la version->>	SOCLT_BROWSE_SRV_ALL ; SOCLT_BROWSE_SRV_CAT_DA20

	//Si adr reseau
	if(strcmp(sOpcServer.acRemoteAdr,"")!=0)
		pSrvBrowse->setNodeName(sOpcServer.acRemoteAdr);
	
	//affecte la liste des servers (par rapport au type) a ServClsidList
	if( pSrvBrowse->browseServer(sOpcServer.ulServerVersion, ServClsidList) )
	{
		SOCmnListPosition pos;
		CLSID *pclsid = NULL;
		SOCmnString descr;
		SOCmnString progID;

		BSTR val;
		long lIndex;
		ULONG ulCount = ServClsidList.getCount();

		SAFEARRAYBOUND dim = { ulCount, 0 };

		SafeArrayRedim( *ppsaServer, &dim );

		//1° Srv trouve
		pos = ServClsidList.getStartPosition();

		(*pusNbrOPCServers) = (short)ulCount;

		for( lIndex = 0; lIndex < (long)ulCount; lIndex++ )
		{
			//affecte les attributs du srv et "position suivante" a pos
			pclsid = ServClsidList.getNext(pos);

			pSrvBrowse->getServerDescription(*pclsid, descr); // Nom du Server
			pSrvBrowse->getServerProgId(*pclsid, progID);	// ID du Server

			SafeArrayGetElement( *ppsaServer, &lIndex, &val );
			SysFreeString( val );
			val = SysAllocStringByteLen( progID, strlen( progID ));
			SafeArrayPutElement( *ppsaServer, &lIndex, val );

		}
	}
	else
		usError = OPC_ERR_BROWSE_SERVER;

	return usError;
}


/***F3***********************************************************************
 *                                                                          *
 *   																		*
 *   Nom Fonction   :	OPCClientServerIsConnect							*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :	Indique si le Server donne est connecte ou non			*
 *																			*
 *				-acServerIsConnect  : Nom du serveur (recoit)				*
 *																			*
 *																			*
 *				Retourne 1: Connecte										*
 *						 0: Non Connecte									*
 ****************************************************************************/


INTERFCLTOPC BOOL OPCClientServerIsConnect(CHAR acServerIsConnect[])
{
	BOOL bConnect = FALSE;
	USHORT usError = 0, usTestComp = 0;

	SOCmnPointer<SODaCServer>pServer_; 
	// * MODIF
	CLSID clsid;
/*
	PCHAR pcSrvID=NULL;
	PCHAR pcSrvDesc=NULL;
*/
	// * MODIF
	//Passage ds la fct pour recuperer l'ID du server a connecter
	usError = GetIDSrv(acServerIsConnect, "", &clsid);//, pcSrvID, pcSrvDesc);
	
	// crée un objet client attache au serveur par son ProgID
	pServer_ = pEntry->addServer(acAdrServer, acAdrReseau, clsid);


	pServer_ = pEntry->getServer(acServerIsConnect);
								
	// *

	if( pServer_.isNotNull() )
	{
		if( pServer_->isConnected() )
		{
			bConnect = TRUE;

		}	
		// Liberer pServer_
		//pServer_->release();
	}

return bConnect;
}


/***F4***********************************************************************
 *                                                                          *
 *   																		*
 *   Nom Fonction   :	OPCClientConnect									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :	Connexion au serveur selectionne						*
 *																			*
 *				-sOpcServer (acServer2Connect) : Nom du serveur (recoit)	*
 *							(uiTmpsRefresh) : Tmp de rafraichissement(recoit)*
 *																			 *									
 *				Retourne erreur de connexion								*
 *																			*
 ****************************************************************************/


INTERFCLTOPC USHORT OPCClientConnect(OPCSERVER sOpcServer)
{
	USHORT usError = OPC_ERR_CONNECT;
	USHORT usTestComp = 0;
	CLSID clsid;
	DWORD dwIDThreadGetIDItem;
	
/*	PCHAR pcSrvID=NULL;
	PCHAR pcSrvDesc=NULL; // Initialiser (malloc) avant de les passer dans la fct
*/

	//Passage ds la fct pour recuperer l'ID du server a connecter
	if( GetIDSrv( sOpcServer.acNameServer2Connect, sOpcServer.acRemoteAdr, &clsid ) == OPC_OK )
	{
		// crée un objet client attache au serveur par son ProgID
		pServer = pEntry->addServer(acAdrServer, acAdrReseau, clsid);
									
		//Obj Srv Ok
		if( pServer.isNotNull() )
		{
			// Nom du client
			pServer->setClientName("DevIOClt");	//*****Nom du client a remettre, sInit.acNameClient

			if(sOpcServer.ulTimeRefresh == 0)
				pGroup = pServer->addGroup(_T("DevIOGrp")); // Quand ulTimeRefresh==0, on a ulTimeRefresh = 1000 !!!!!!!!
			else
				//Creation d'un Objet "group"				// Tmp de rafraich 			
				pGroup = pServer->addGroup(_T("DevIOGrp"), sOpcServer.ulTimeRefresh);   

			if( pGroup.isNotNull() )
				usError = OPC_OK;
			else
				return usError = OPC_ERR_GROUP;
		}
		else
			return usError = OPC_ERR_SERVER;


			// Apres ttes les affectations connexion Start
		if( !(pEntry->start()) )
				return usError = OPC_ERR_START;

		if(!G_BGetIDItem)
		{
		  G_hThreadGetIDItem = DevIOCreateThread( (LPSECURITY_ATTRIBUTES)NULL, 0, 
										   GetIDItem,
										   NULL, 0, &dwIDThreadGetIDItem);
		  
		  if(G_hThreadGetIDItem == NULL)
			 usError = OPC_ERR_BROWSE_ITEM;

		  G_BGetIDItem = TRUE;
		}
		//usError = GetIDItem(); //Affectation de ts les items a un grp clt pour fct lec et eriture
	}

	return usError;
}


/***F5***********************************************************************
 *                                                                          *
 *   																		*
 *   Nom Fonction       : OPCClientBrowseItem								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :	Retourne deux listes contenant -le nom des groups		*
 *												   -le nom des items(Var)	*
 *																			*
 *					-pacNameOpcGroups : Liste des groups (retour)			*
 *					-pacNameOpcItems : Liste des items (retour)				*
 *																			*
 *					Retourne erreur de recherche							*
 *																			*
 ****************************************************************************/


INTERFCLTOPC USHORT OPCClientBrowseItem(PCHAR pacNameOpcGroups[], PCHAR pacNameOpcItems[],
										PUSHORT pusMaxSizeGroups, PUSHORT pusMaxSizeItems)
{
	USHORT i=0, j=0, usError = OPC_OK;
	SOCmnString path;
	BOOL bPremierPassage = FALSE, bExpandNext = FALSE;
	INT iSize;
	USHORT usMaxSizeItems = 0, usMaxSizeGroups = 0;
	
	//sauvegarde des tailles max
	usMaxSizeGroups = *pusMaxSizeGroups;
	usMaxSizeItems = *pusMaxSizeItems;


	*pusMaxSizeGroups = 0; 
	*pusMaxSizeItems = 0;

//	Sleep(30000);// Objet de type browse pour la recherche des Grps et Items
	SOCmnPointer<SODaCNameSpaceBrowser> pBrowseSrv;

	if( pServer->getNameSpaceBrowser() )
		pBrowseSrv = pServer->getNameSpaceBrowser();
	else
		return usError = OPC_ERR_BROWSE_ITEM;

	SOCmnList<SOCltBrowseObject> lBrowseObj;
	
	if( WaitForSingleObject(G_hMutexBrowseItem, INFINITE) != WAIT_FAILED )
	{
		// Recherche objet ds Srv et affectation dans une "liste" lBrowseObj
		if( pBrowseSrv->expand(SOCMNOBJECT_TYPE_NODE | SOCMNOBJECT_TYPE_TAG , lBrowseObj) )
		{//	
			//1° pos de la liste
			SOCmnListPosition pos = lBrowseObj.getStartPosition();
			
			//Liberation du Sem de protection
		   if(!ReleaseMutex(G_hMutexBrowseItem))
		   {
				//NOK
				usError = OPC_ERR_BROWSE_ITEM;
				return usError;
		   }

			//tant que Objet
			while(pos) 
			{	
				if( WaitForSingleObject(G_hMutexBrowseItem, INFINITE) != WAIT_FAILED )
				{
		/*			if(! bPremierPassage)
						bPremierPassage = TRUE;
					else
						bPremierPassage = FALSE;
		*/
					//Affectation a un *P des attributs de l'obj et position suivante a "pos"
					SOCltBrowseObject* pNext = lBrowseObj.getNext(pos);
					
					//Type objet
					switch(pNext->getObjectType())
					{
						case SOCMNOBJECT_TYPE_NODE : // Group

							if( i < usMaxSizeGroups )
							{
								//Affectation du nom cmplt du group pour retour(Tab Liste)
								iSize = (INT) strlen(pNext->getPath());
								pacNameOpcGroups[i] = (PCHAR)malloc( iSize + 1 );
								strcpy(pacNameOpcGroups[i++], pNext->getPath());
							}
							//Pour le retour du nombre reel de Group trouve
							(*pusMaxSizeGroups)++;
							break;

						case SOCMNOBJECT_TYPE_TAG :	// Item

							if( j < usMaxSizeItems )
							{
								//Affectation du nom cmpt de l'Item pour retour(Tab Liste)
								iSize = (INT) strlen(pNext->getPath());
								pacNameOpcItems[j] = (PCHAR)malloc( iSize + 1 );
								strcpy(pacNameOpcItems[j++], pNext->getPath());
							}
							//Pour le retour du nombre reel d'Item trouve
							(*pusMaxSizeItems)++;
							break;
					}
					if(pNext->isExpandable()) // "ss rep"
					{
						bExpandNext = TRUE;
						pNext->expand(SOCMNOBJECT_TYPE_NODE | SOCMNOBJECT_TYPE_TAG,lBrowseObj);
					}

					//Liberation du Sem de protection
	  			   if(!ReleaseMutex(G_hMutexBrowseItem))
	  			   {
						//NOK
						usError = OPC_ERR_BROWSE_ITEM;
						return usError;
				   }
				}
				else
				{
					//NOK
					usError = OPC_ERR_BROWSE_ITEM;
					return usError;
				}
			}
	/*
			if(bPremierPassage && bExpandNext)
			{
				i = 0;
				j = 0;

				pos = lBrowseObj.getStartPosition();
				while(pos)
				{	
					//Affectation a un *P des attributs de l'obj et position suivante a "pos"
					SOCltBrowseObject* pNext = lBrowseObj.getNext(pos);
					
					//Type objet
					switch(pNext->getObjectType())
					{
					
						case SOCMNOBJECT_TYPE_NODE : // Group
							//Affectation du nom cmplt du group pour retour(Tab Liste)
							pacNameOpcGroups[i] = (PCHAR)malloc( sizeof(pNext->getPath()) + 1 );
							strcpy(pacNameOpcGroups[i++], pNext->getPath());
							break;

						case SOCMNOBJECT_TYPE_TAG :	// Item
							//Affectation du nom cmpt de l'Item pour retour(Tab Liste)
							pacNameOpcItems[j] = (PCHAR)malloc( sizeof(pNext->getPath()) + 1 );
							strcpy(pacNameOpcItems[j++], pNext->getPath());

							break;
					}
					if(pNext->isExpandable()) // "ss rep"
					{
						pNext->expand(SOCMNOBJECT_TYPE_NODE | SOCMNOBJECT_TYPE_TAG,lBrowseObj);
					}
				}
			}
	*/
		}
		else
		{
			//Liberation du Sem de protection
		   if(!ReleaseMutex(G_hMutexBrowseItem))
		   {
				//NOK
				usError = OPC_ERR_BROWSE_ITEM;
				return usError;
		   }
			
		   usError = OPC_ERR_BROWSE_ITEM; //erreur de recherche	
		}
	}
	else
		usError = OPC_ERR_BROWSE_ITEM;
	
	return usError;
}	


/*//////////////////////////////////////////////////////////////////////////



////////////////////////////////////////////////////////////////////////// */

USHORT BrowseSrv( SOCltBrowseObject* pObj, PUSHORT pusMaxGrpsItems, PCHAR pcNameGroup,
				  SAFEARRAY  **ppsaPath, SAFEARRAY **ppsaName, SAFEARRAY **ppsaItem, SAFEARRAY **ppsaParam )
{
USHORT usError = OPC_OK;
long usIdTbl = 0;
INT iSize = 0;
BOOL bRenseigne = TRUE, bTrouvObj = FALSE;
SOCmnListPosition pos;
BSTR bstrVal;
long lParam;
	
	SOCmnList<SOCltBrowseObject> obj;
	
	if( WaitForSingleObject(G_hMutexBrowseItem, INFINITE) != WAIT_FAILED )
	{
		pObj->expand( SOCMNOBJECT_TYPE_NODE | SOCMNOBJECT_TYPE_TAG, obj);

		//Liberation du Sem de protection
	   if(!ReleaseMutex(G_hMutexBrowseItem))
	   {
			//NOK
			usError = OPC_ERR_BROWSE_ITEM;
			return usError;
	   }
	}
	else
	{
		//NOK
		usError = OPC_ERR_BROWSE_ITEM;
		return usError;
	}

	ULONG ulCount = obj.getCount();

	if( ulCount > 0 )
	{
		short shItem = 1;
		short shGroup = 0;
		SAFEARRAYBOUND dim = { ulCount, 0 };

		SafeArrayRedim( *ppsaPath, &dim );
		SafeArrayRedim( *ppsaName, &dim );
		SafeArrayRedim( *ppsaItem, &dim );
		SafeArrayRedim( *ppsaParam, &dim );

		*pusMaxGrpsItems = 0;

		if( WaitForSingleObject(G_hMutexBrowseItem, INFINITE) != WAIT_FAILED )
		{
			//1er position de l'objet enfant
			pos = obj.getStartPosition();

			//Liberation du Sem de protection
		   if(!ReleaseMutex(G_hMutexBrowseItem))
		   {
				//NOK
				usError = OPC_ERR_BROWSE_ITEM;
				return usError;
		   }
		}
		else
		{
			//NOK
			usError = OPC_ERR_BROWSE_ITEM;
			return usError;
		}

		while( pos && !bTrouvObj)
		{
			if( WaitForSingleObject(G_hMutexBrowseItem, INFINITE) != WAIT_FAILED )
			{
				//position courante a "pNext" et suivante a "pos"
				SOCltBrowseObject* pNext = obj.getNext(pos);

				pNext->addRef();

				//Nom et path de l'objet trouve
				SOCmnString strName = pNext->getDisplayName();
				SOCmnString strPath = pNext->getPath();

				//On doit trouver un group en particulie
				if(pcNameGroup != NULL)
				{
					if( strcmp(pcNameGroup,strName) == 0 )
					{
						//On a trouve l'objet cherche
						//On renseigne la str
						bRenseigne = TRUE;
						bTrouvObj = TRUE;
					}
					else
						bRenseigne = FALSE;
				}

				if(bRenseigne)
				{
					//Type de l'objet
					switch(pNext->getObjectType())
					{
						// Item
						case SOCMNOBJECT_TYPE_TAG :
							SafeArrayPutElement( *ppsaItem, &usIdTbl, &shItem );
							break;

						// Group
						case SOCMNOBJECT_TYPE_NODE :
						default:
							SafeArrayPutElement( *ppsaItem, &usIdTbl, &shGroup );
							break;

					}

					SafeArrayGetElement( *ppsaPath, &usIdTbl, &bstrVal );
					SysFreeString( bstrVal );
					bstrVal = SysAllocStringByteLen( strPath, strlen( strPath ));
					SafeArrayPutElement( *ppsaPath, &usIdTbl, bstrVal );

					SafeArrayGetElement( *ppsaName, &usIdTbl, &bstrVal );
					SysFreeString( bstrVal );
					bstrVal = SysAllocStringByteLen( strName, strlen( strName ));
					SafeArrayPutElement( *ppsaName, &usIdTbl, bstrVal );

					//Attribut de l'objet courant
					lParam = (LPARAM)pNext;
					SafeArrayPutElement( *ppsaParam, &usIdTbl, &lParam );

					(*pusMaxGrpsItems)++;
					usIdTbl++;
				}

				//Liberation du Sem de protection
	  		   if(!ReleaseMutex(G_hMutexBrowseItem))
	  		   {
					//NOK
					usError = OPC_ERR_BROWSE_ITEM;
					return usError;
			   }
			}
			else
			{
				//NOK
				usError = OPC_ERR_BROWSE_ITEM;
				return usError;
			}
		}
	}
	else
		usError = OPC_ERR_BROWSE_ITEM;

return usError;
}


/*//////////////////////////////////////////////////////////////////////////

  
	
////////////////////////////////////////////////////////////////////////////*/

INTERFCLTOPC USHORT OPCClientBrowse( P_OPC_BROWSE pstOpcBrowse, PUSHORT pusMaxGrpsItems, PCHAR pcSepar, 
					SAFEARRAY  **ppsaPath, SAFEARRAY **ppsaName, SAFEARRAY **ppsaItem, SAFEARRAY **ppsaParam )
{
USHORT  usError = OPC_OK;
CHAR acNameGroup[MAX_PATH + 1] = {0};
BOOL bTrouvGroup = FALSE;
long i = 0;


	SOCltBrowseObject* pObj;

	//On faire la recherche a partir d'un group precis
	if( strcmp( pstOpcBrowse->acNameToBrowse, "") !=0 )   
	{
	   //On a les parametres de l'objet parent
	   if( pstOpcBrowse->lParam )
	   {
		   pObj = (SOCltBrowseObject*)pstOpcBrowse->lParam;

		   //Browse des objets
		   usError = BrowseSrv( pObj, pusMaxGrpsItems, NULL, ppsaPath, ppsaName, ppsaItem, ppsaParam );
	   }
	   //Sortir
	   else
			usError = OPC_ERR_BROWSE_ITEM;
   }
	//Un chemin est specifie, plusieurs groups !
	//Recherche a partir du 1er group
	else if(strcmp( pstOpcBrowse->acPath, "") !=0 )
	{
		BSTR bstrVal;
		long lVal;
		short shVal;

	   if( pcSepar != NULL )
	   {
		PCHAR pcTok = NULL;
		PCHAR pcDesti = NULL;
		
		pcDesti = (PCHAR)malloc( sizeof( CHAR ) * ( strlen( pstOpcBrowse->acPath ) + 1 )); // !!!!!!!!! sizeof(CHAR) == ?
		strcpy( pcDesti, pstOpcBrowse->acPath );
		
		SOCmnPointer<SODaCNameSpaceBrowser> pBrowseSrv;

		if( pServer->getNameSpaceBrowser() )
		{
			// pour le browse a la racine
			pObj = pServer->getNameSpaceBrowser();

			//recuperer le 1er group
			pcTok = strtok( pcDesti, pcSepar);

			while(pcTok != NULL)
			{
				//init du bool. Indique si le group est trouvé
				bTrouvGroup = FALSE;
				strncpy( acNameGroup, pcTok, MAX_PATH );

				//recuperation de ts les groups
				usError = BrowseSrv( pObj, pusMaxGrpsItems, acNameGroup, ppsaPath, ppsaName, ppsaItem, ppsaParam );
				
				if(usError == OPC_OK)
				{
					for(i=0; i<*pusMaxGrpsItems ; i++)
					{
						SafeArrayGetElement( *ppsaName, &i, &bstrVal );
						if( strcmp( pcTok, (PCHAR)bstrVal ) == 0 )
						{
							 //On a les parametres de l'objet
							SafeArrayGetElement( *ppsaParam, &i, &lVal );
							if( lVal )
							{
								bTrouvGroup = TRUE;
								//Attributs du group, pour la recherche des ses enfants
								pObj = NULL;
								pObj = (SOCltBrowseObject*)lVal;
							}
							else
								return usError = OPC_ERR_BROWSE_ITEM;
							
							break;
						}
					}
					//Group suivant
					pcTok = strtok( NULL, pcSepar);
				
					//Pour la derniere recherche des objets si l'objet parent est un group
					SafeArrayGetElement( *ppsaItem, &i, &shVal );

					if(pcTok == NULL && !shVal )
					{
						//recuperation de ts les groups
						usError = BrowseSrv( pObj, pusMaxGrpsItems, NULL, ppsaPath, ppsaName, ppsaItem, ppsaParam );
						
						//Le dernier niveau est browse mais le group n'est pas trouvé
						if(!bTrouvGroup)
							usError = OPC_ERR_BROWSE_ITEM;
					}
				}
				else
					return usError;
			}
		}
		else
			usError = OPC_ERR_BROWSE_ITEM;

		if(pcDesti)
			free(pcDesti);
	   }
	   else
	       usError = OPC_ERR_BROWSE_ITEM;
	}
   //recherche a partir de la racine
   else
   {
		SOCmnPointer<SODaCNameSpaceBrowser> pBrowseSrv;

		if( pServer->getNameSpaceBrowser() )
		{
			pObj = pServer->getNameSpaceBrowser();

			//Browse des objets
			usError = BrowseSrv( pObj, pusMaxGrpsItems, NULL, ppsaPath, ppsaName, ppsaItem, ppsaParam );
		}
		else
			usError = OPC_ERR_BROWSE_ITEM;
   }

return usError;
}


/***F6***********************************************************************
 *                                                                          *
 *   																		*
 *   Nom Fonction      :	OPCClientRead									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :	Permet la lecture d'une variable liee au serveur		*
 *																			*
 *					-sOPCItem : recoit struct contenant les infos pour la 
								lecture. Nom Item,
					-sOPCInfoVar : Struct de retour contenant les infos de 
									le lecture : Nom, Val, Etat, type,
									,type d'Err lectutre..;

 *					retourne une erreur de lecture							*
 *																			*
 ****************************************************************************/
INTERFCLTOPC USHORT OPCClientRead(OPCITEM sOPCItem, POPCINFOVAR psOPCInfoVar)
{
	HRESULT Hr=0;
	USHORT usError = OPC_ERR_READ, usTestComp=0, usType = 0;

	SOCmnString strSrvH;// Chaine pour l'handle du Srv

	SOCmnPointer<Item> pItemRead;

	//Recupere les infos de l'item
	pItemRead = (Item*) pGroup->getItem(sOPCItem.acNameItem2ReadWrite);

	if(! pItemRead.isNotNull() )
	{
		pGroup->addItem(sOPCItem.acNameItem2ReadWrite);
		pItemRead = dynamic_cast<Item*>( pGroup->getItem(sOPCItem.acNameItem2ReadWrite) );
	}

	if(! pItemRead.isNotNull() )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nOPCClientRead BAD POINTER CAST" );
		return usError;
	}
	
	if(! pItemRead->isConnected())
	{
		pItemRead->connect();
	}

	if(! pItemRead->isStarted())
	{
		pItemRead->start();
		//strSrvH.Format(_T("0x%8.8X"), pItemRead->getServerHandle());//Srv Handle. !! Non utilise
		//pItemRead = (Item*) pGroup->getItem(sOPCItem.acNameItem2ReadWrite);
	}

	// si 1ere lecture faite (VarTyp renseigne)
	if( pItemRead->VarTyp != VT_EMPTY )
	{
		// Type d'acces de l'item ! Read, write 
		ULONG ulAccessRights = pItemRead->getAccessRights();

		if( ulAccessRights & OPC_READABLE )
		{	
			//Demande de lecture ;; Appel de la CallBack (OPC)
			//Hr=pItemRead->read( OPC_DS_CACHE ); //OPC_DS_CACHE	OPC_DS_DEVICE

			//affectation du nom
			strncpy( psOPCInfoVar->aucNomVar, sOPCItem.acNameItem2ReadWrite, MAX_PATH );

			//Demande de lecture ;; Appel de la CallBack (OPC)
			Hr=pItemRead->read( OPC_DS_CACHE  );

				//retour lecture
				switch(Hr)
				{
				case S_OK :
					
					usError = TypeDevIOIsTypeOpc(psOPCInfoVar->usFormat, pItemRead->VarTyp);

					if(usError == DEVIO_OK)
					{
						// Etat Ok
						psOPCInfoVar->usState = OPC_QUALITY_OK;	
						
						switch(pItemRead->VarTyp)
						{
						//String
						case VT_BSTR: 
							psOPCInfoVar->usFormat = OPCDEVIO_DATA_STRING;
							//psOPCInfoVar->sValueRead.sBuffer.usObjectType = OPCDEVIO_DATA_ARRAY;
							//JR c un ushort 
							psOPCInfoVar->sValueRead.sBuffer.usObjectType = OPCDEVIO_DATA_USHORT;
						
							psOPCInfoVar->sValueRead.sBuffer.usLength = (wcslen(pItemRead->Val.bstrVal)) * 2;
							psOPCInfoVar->sValueRead.sBuffer.pvData = (PUSHORT)malloc(psOPCInfoVar->sValueRead.sBuffer.usLength); //CHECK THIS !!!!!
							memset( ((PUSHORT)psOPCInfoVar->sValueRead.sBuffer.pvData), 0, psOPCInfoVar->sValueRead.sBuffer.usLength );
							//psOPCInfoVar->sValueRead.sBuffer.pvData = pItemRead->Val.bstrVal;
							memcpy( ((PUSHORT)psOPCInfoVar->sValueRead.sBuffer.pvData), (PUSHORT)pItemRead->Val.bstrVal, psOPCInfoVar->sValueRead.sBuffer.usLength );
							break;

						//BOOL
						case VT_BOOL: 
							psOPCInfoVar->usFormat = OPCDEVIO_DATA_BOOL;
							if(pItemRead->Val.boolVal == FALSE )
								psOPCInfoVar->sValueRead.b = FALSE;
							else
								psOPCInfoVar->sValueRead.b = TRUE;
							break;

						//BYTE
						case VT_UI1:
							psOPCInfoVar->usFormat = OPCDEVIO_DATA_BYTE;
							psOPCInfoVar->sValueRead.by = pItemRead->Val.bVal;
							break;
						
						//CHAR
						case VT_I1:
							psOPCInfoVar->usFormat = OPCDEVIO_DATA_CHAR;
							psOPCInfoVar->sValueRead.c = pItemRead->Val.cVal;
							break;

						//SHORT
						case VT_I2: 
							psOPCInfoVar->usFormat = OPCDEVIO_DATA_SHORT;
							psOPCInfoVar->sValueRead.s = pItemRead->Val.iVal;
							break;

						//USHORT
						case VT_UI2:
							psOPCInfoVar->usFormat = OPCDEVIO_DATA_USHORT;
							psOPCInfoVar->sValueRead.us = pItemRead->Val.uiVal;
							break;

						//INT
						case VT_INT: 
							psOPCInfoVar->usFormat = OPCDEVIO_DATA_INT;
							psOPCInfoVar->sValueRead.i = pItemRead->Val.intVal;
							break;

						//UINT
						case VT_UINT:
							psOPCInfoVar->usFormat = OPCDEVIO_DATA_UINT;
							psOPCInfoVar->sValueRead.ui = pItemRead->Val.uintVal;
							break;

						//LONG
						case VT_I4: 
							psOPCInfoVar->usFormat = OPCDEVIO_DATA_LONG;
							psOPCInfoVar->sValueRead.l = pItemRead->Val.lVal;
							break;

						//ULONG
						case VT_UI4: 
							psOPCInfoVar->usFormat = OPCDEVIO_DATA_ULONG;
							psOPCInfoVar->sValueRead.ul = pItemRead->Val.ulVal;
							break;

						//FLOAT
						case VT_R4:
							psOPCInfoVar->usFormat = OPCDEVIO_DATA_FLOAT;
							psOPCInfoVar->sValueRead.f = pItemRead->Val.fltVal;
							break;

						//DOUBLE
						case VT_R8:
							psOPCInfoVar->usFormat = OPCDEVIO_DATA_DOUBLE;
							psOPCInfoVar->sValueRead.d = pItemRead->Val.dblVal;
							break;

						/*//DATE TIME
						case VT_DATE:
							break;
						
						case VT_BSTR | VT_ARRAY:
							break;// pItemRead->Val.parray

						case VT_BOOL | VT_ARRAY:
							break;

						case VT_UI1 | VT_ARRAY:
							break;

						case VT_I2 | VT_ARRAY:
							break;

						case VT_UI2 | VT_ARRAY:
							break;

						case VT_INT | VT_ARRAY:
							break;

						case VT_UINT | VT_ARRAY:
							break;

						case VT_I4 | VT_ARRAY:
							break;

						case VT_UI4 | VT_ARRAY:
							break;

						case VT_R4 | VT_ARRAY:
							break;

						case VT_R8 | VT_ARRAY:
							break;

						case VT_DATE | VT_ARRAY:
							break;*/

						default:
							DevIOScreenMsg( DEVIO_SCR_RED, "\nOPCClientRead format %u (h:%x) not supported for %s", pItemRead->VarTyp, sOPCItem.acNameItem2ReadWrite );
							psOPCInfoVar->usFormat = OPCDEVIO_DATA_NULL;
							break;
						}

						usError = OPC_OK;
						break;
					}
					else
					{
						DevIOScreenMsg( DEVIO_SCR_RED, "\nOPCClientRead format %u  requested: %u(h:%x) for %s", psOPCInfoVar->usFormat, pItemRead->VarTyp, pItemRead->VarTyp, sOPCItem.acNameItem2ReadWrite );
						usError = OPC_ERR_TYPEIO;
						psOPCInfoVar->usState = OPC_QUALITY_ERR_OCCURRED;
					}

				case E_FAIL :
					psOPCInfoVar->usState = OPC_QUALITY_ERR_OCCURRED;
									//Error occured when readed the item 				
					break;

				case E_INVALIDARG :
					psOPCInfoVar->usState = OPC_QUALITY_PARAM_INVALID;
									//One parameter is invalid				
					break;

				case E_OUTOFMEMORY :
					psOPCInfoVar->usState = OPC_QUALITY_MEMORY;
									//There is not sufficient memory				
					break;

				case E_NOINTERFACE :
					psOPCInfoVar->usState = OPC_QUALITY_ITEM_NOTCONNECT;
									//The item object is not connected to the OPC server				
					break; 

				case CONNECT_E_NOCONNECTION :	
					psOPCInfoVar->usState = OPC_QUALITY_BAD_CONNECTION;
									//A notification connection between 
										//the server and the client is absent				
					break;					
				}

				if( Hr != S_OK )
					DevIOScreenMsg( DEVIO_SCR_RED, "\nOPCClientRead error read %u for %s", Hr, sOPCItem.acNameItem2ReadWrite );

		}
		else
		{
			DevIOScreenMsg( DEVIO_SCR_RED, "\nOPCClientRead error AccessRights %u for %s", ulAccessRights, sOPCItem.acNameItem2ReadWrite );
			usError = OPC_ERR_TYPEIO;
		}

	}
	else
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nOPCClientRead wait start data read for %s", sOPCItem.acNameItem2ReadWrite );
		usError = OPC_ERR_STARTDATA;
		psOPCInfoVar->usState = OPC_QUALITY_ITEM_NOTCONNECT;
	}

	pItemRead->usError = usError;
	pItemRead->getReadTimeStamp(&psOPCInfoVar->fTime);
	

	return usError;
}


/***F7***********************************************************************
 *                                                                          *
 *   																		*
 *   Nom Fonction      :	OPCfctCallBack									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :	Fct appele par la CallBack Opc. Recupere les Val de 
 *					l'Item Pour retour dans la Call Back "Fichier.c"		
					
					- psOPCInfoVar : Struct Opc recevant les info pour retour
					- Val : Struct OPC Contenant les info de l'Items
					- VarType : Type de l'Item

 ****************************************************************************/


VOID OPCfctCallBack(POPCINFOVAR psOPCInfoVar, SOCmnVariant Val, VARTYPE VarTyp)
{		
	
	switch(VarTyp)
		{
	//String
		case VT_BSTR: 
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_STRING;
			psOPCInfoVar->sValueRead.sBuffer.pvData = Val.bstrVal;
			
			//psOPCInfoVar->sValueRead.sBuffer.usObjectType = OPCDEVIO_DATA_ARRAY;
			//JR c un ushort 
			psOPCInfoVar->sValueRead.sBuffer.usObjectType = OPCDEVIO_DATA_USHORT;
			psOPCInfoVar->sValueRead.sBuffer.usLength = wcslen(Val.bstrVal);
			break;

		//BOOL
		case VT_BOOL: 
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_BOOL; // Type
			psOPCInfoVar->sValueRead.b = Val.boolVal;	 // Val de L'item
			break;

		//BYTE
		case VT_UI1:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_BYTE;
			psOPCInfoVar->sValueRead.by = Val.bVal;
			break;
		
		//CHAR
		case VT_I1:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_CHAR;
			psOPCInfoVar->sValueRead.c = Val.cVal;
			break;

		//SHORT
		case VT_I2: 
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_SHORT;
			psOPCInfoVar->sValueRead.s = Val.iVal;
			break;

		//USHORT
		case VT_UI2:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_USHORT;
			psOPCInfoVar->sValueRead.us = Val.uiVal;
			break;

		//INT
		case VT_INT: 
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_INT;
			psOPCInfoVar->sValueRead.i = Val.intVal;
			break;

		//UINT
		case VT_UINT:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_UINT;
			psOPCInfoVar->sValueRead.ui = Val.uintVal;
			break;

		//LONG
		case VT_I4: 
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_LONG;
			psOPCInfoVar->sValueRead.l = Val.lVal;
			break;

		//ULONG
		case VT_UI4: 
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_ULONG;
			psOPCInfoVar->sValueRead.ul = Val.ulVal;
			break;

		//FLOAT
		case VT_R4:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_FLOAT;
			psOPCInfoVar->sValueRead.f = Val.fltVal;
			break;

		//DOUBLE
		case VT_R8:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_DOUBLE;
			psOPCInfoVar->sValueRead.d = Val.dblVal;
			break;
		
		case VT_BSTR | VT_ARRAY:
			break;// Val.parray

		case VT_BOOL | VT_ARRAY:
			break;

		case VT_UI1 | VT_ARRAY:
			break;

		case VT_I2 | VT_ARRAY:
			break;

		case VT_UI2 | VT_ARRAY:
			break;

		case VT_INT | VT_ARRAY:
			break;

		case VT_UINT | VT_ARRAY:
			break;

		case VT_I4 | VT_ARRAY:
			break;

		case VT_UI4 | VT_ARRAY:
			break;

		case VT_R4 | VT_ARRAY:
			break;

		case VT_R8 | VT_ARRAY:
			break;

		case VT_DATE | VT_ARRAY:
			break;

		default:
			psOPCInfoVar->usFormat = OPCDEVIO_DATA_NULL;
			break;
		}
}


INTERFCLTOPC USHORT OPCClientGetIdentity (OPCITEM sOPCItem, POPCINFOVAR psOPCInfoVar)
{	
	USHORT usError = OPC_OK;
	VARTYPE vt;
	SOCmnString strSrvH;

	SOCmnPointer<SODaCItem>pItemWrite;


	//affectation de l'item choisit pour l'ecriture
	pItemWrite = pGroup->getItem(sOPCItem.acNameItem2ReadWrite);

	if(! pItemWrite.isNotNull() )
	{
		pGroup->addItem(sOPCItem.acNameItem2ReadWrite);
		pItemWrite = pGroup->getItem(sOPCItem.acNameItem2ReadWrite);
	}

	if(! pItemWrite.isNotNull() )
		return usError = OPC_ERR_FCTINIT;

	if(! pItemWrite->isConnected() )
	{
		pItemWrite->connect();
	}

	if(! pItemWrite->isStarted() )
	{
		pItemWrite->start();
		//Sleep(800);
		//strSrvH.Format(_T("0x%8.8X"), pItemWrite->getServerHandle());
		//pItemWrite = (Item*)pGroup->getItem(sOPCItem.acNameItem2ReadWrite);
	}

	// Type d'acces de l'Item
	ULONG ulAccessRights = pItemWrite->getAccessRights();
	if( ulAccessRights & OPC_READABLE ) // si Read au moins
	{
		if( ulAccessRights & OPC_WRITEABLE ) // si Write en plus
			psOPCInfoVar->usTypeES = DEVIO_INPUT_OUTPUT;
		else
			psOPCInfoVar->usTypeES = DEVIO_INPUT;
	}
	else if( ulAccessRights & OPC_WRITEABLE ) // si que Write
		psOPCInfoVar->usTypeES = DEVIO_OUTPUT;
	else
		psOPCInfoVar->usTypeES = DEVIO_MAX_IOTYPE;

	// Type de l'item pour ecriture
	vt = pItemWrite->getNativeDatatype();

	switch(vt)
	{
	case VT_BSTR:
		psOPCInfoVar->usFormat = OPCDEVIO_DATA_STRING;
		break;

	case VT_BOOL://BOOL
		psOPCInfoVar->usFormat = OPCDEVIO_DATA_BOOL;
		break;

	case VT_UI1://BYTE
		psOPCInfoVar->usFormat = OPCDEVIO_DATA_BYTE;
		break;

	case VT_I1://CHAR
		psOPCInfoVar->usFormat = OPCDEVIO_DATA_CHAR;
		break;

	case VT_I2://SHORT
		psOPCInfoVar->usFormat = OPCDEVIO_DATA_SHORT;
		break;

	case VT_UI2://USHORT
		psOPCInfoVar->usFormat = OPCDEVIO_DATA_USHORT;
		break;

	case VT_INT://INT
		psOPCInfoVar->usFormat = OPCDEVIO_DATA_INT;
		break;

	case VT_I4://LONG
		psOPCInfoVar->usFormat = OPCDEVIO_DATA_LONG;
		break;

	case VT_UI4://ULONG
		psOPCInfoVar->usFormat = OPCDEVIO_DATA_ULONG;
		break;

	case  VT_R4://FLOAT
		psOPCInfoVar->usFormat = OPCDEVIO_DATA_FLOAT;
		break;

	case VT_R8://DOUBLE
		psOPCInfoVar->usFormat = OPCDEVIO_DATA_DOUBLE;
		break;

	case VT_UINT://UINT		
		psOPCInfoVar->usFormat = OPCDEVIO_DATA_UINT;
		break;

	default:
		psOPCInfoVar->usFormat = OPCDEVIO_DATA_NULL;
		break;
	}


	return usError;
}




/***F8***********************************************************************
 *                                                                          *
 *   																		*
 *   Nom Fonction     :	OPCClientWrite 										*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :	Permet l'ecriture d'une variable						*
 *																			*
					- sOPCItem : Struct Reçu Contenant les infos pour
								l'ecriture: Nom Item, Val a Ecrire ..
					- psOPCInfoVar : REtourne une Structure Contenant Les
									infos de l'ecriture: Nom Item, Etat,
									,type d'Err Ecriture
 *					retourne une erreur d'ecriture							*
 *																			*
 ****************************************************************************/


INTERFCLTOPC USHORT OPCClientWrite(OPCITEM sOPCItem, POPCINFOVAR psOPCInfoVar)
{	
	HRESULT Hr=0;
	USHORT usError = OPC_ERR_WRITE, usTestComp=0;
	BOOL bFlagType = FALSE;
	PCHAR pcValStr = NULL;
	VARTYPE vt;
	SOCmnString strSrvH;
	SYSTEMTIME SysTimeTime;
	   
	SOCmnPointer<Item> pItemWrite;

	//affectation de l'item choisit pour l'ecriture
	pItemWrite = (Item*)pGroup->getItem(sOPCItem.acNameItem2ReadWrite);

	if(! pItemWrite.isNotNull() )
	{
		pGroup->addItem(sOPCItem.acNameItem2ReadWrite);
		pItemWrite = (Item*)pGroup->getItem(sOPCItem.acNameItem2ReadWrite);
	}

	if(! pItemWrite.isNotNull() )
		return usError;

	if(! pItemWrite->isConnected() )
	{
		pItemWrite->connect();
	}

	if(! pItemWrite->isStarted() )
	{
		pItemWrite->start();
		
		Sleep(800);
		
		strSrvH.Format(_T("0x%8.8X"), pItemWrite->getServerHandle());
		//pItemWrite = (Item*)pGroup->getItem(sOPCItem.acNameItem2ReadWrite);
	}

	// Type d'acces de l'Item
	ULONG ulAccessRights = pItemWrite->getAccessRights();
	if( ulAccessRights & OPC_WRITEABLE )
	{
			// Type de l'item pour ecriture
		//vt = pItemWrite->getNativeDatatype();
			

			SOCmnVariant value;
			BYTE *stg ;
			USES_CONVERSION;

			// Type de l'item pour ecriture
			vt = pItemWrite->getNativeDatatype();			

			usError = TypeDevIOIsTypeOpc(psOPCInfoVar->usFormat, vt);

			if( usError == DEVIO_OK)
			{
				switch(vt)
				{
				case VT_BSTR:
				   	value.vt = VT_BSTR;
					bFlagType = TRUE;
					
					 stg = (BYTE *)malloc(sOPCItem.sValue2Write.sBuffer.usLength+2);
					 memset(stg,0,sOPCItem.sValue2Write.sBuffer.usLength+2);
					memcpy(stg, (PCHAR)sOPCItem.sValue2Write.sBuffer.pvData, sOPCItem.sValue2Write.sBuffer.usLength);
	
					 value.bstrVal = ::SysAllocString((PUSHORT)stg);//A2W((LPTSTR)

					if(! pItemWrite->setWriteValue((LPCVARIANT)value) )
						return usError;	
					pItemWrite->write();
					break;

				case VT_BOOL://BOOL
					bFlagType = TRUE;
					value = sOPCItem.sValue2Write.b;
					if(! pItemWrite->setWriteValue((LPVARIANT)value ) )//Init de la valeur a ecrire
						return usError;
					psOPCInfoVar->sValueRead.b = sOPCItem.sValue2Write.b;
					break;

				case VT_UI1://BYTE
					bFlagType = TRUE;
					value = sOPCItem.sValue2Write.by;
					if(! pItemWrite->setWriteValue((LPVARIANT)value) )
						return usError;
					psOPCInfoVar->sValueRead.by = sOPCItem.sValue2Write.by;
					break;

				case VT_I1://CHAR
					bFlagType = TRUE;
					value = sOPCItem.sValue2Write.c;
					if(! pItemWrite->setWriteValue((LPVARIANT)value) )
						return usError;
					psOPCInfoVar->sValueRead.c = sOPCItem.sValue2Write.c;
					break;

				case VT_I2://SHORT
					bFlagType = TRUE;
					value = sOPCItem.sValue2Write.s;
					if(! pItemWrite->setWriteValue((LPVARIANT)value) )
						return usError;
					psOPCInfoVar->sValueRead.s = sOPCItem.sValue2Write.s;
					break;

				case VT_UI2://USHORT
					bFlagType = TRUE;
					value = sOPCItem.sValue2Write.us;
					if(! pItemWrite->setWriteValue((LPVARIANT)value) )
						return usError;
					psOPCInfoVar->sValueRead.us = sOPCItem.sValue2Write.us;
					break;

				case VT_INT://INT
					bFlagType = TRUE;
					value = sOPCItem.sValue2Write.i;
					if(! pItemWrite->setWriteValue((LPVARIANT)value) )
						return usError;
					psOPCInfoVar->sValueRead.i = sOPCItem.sValue2Write.i;
					break;

				case VT_I4://LONG
					bFlagType = TRUE;
					value = sOPCItem.sValue2Write.l;
					if(! pItemWrite->setWriteValue((LPVARIANT)value) )
						return usError;
					psOPCInfoVar->sValueRead.l = sOPCItem.sValue2Write.l;
					break;

				case VT_UI4://ULONG
					bFlagType = TRUE;
					value = sOPCItem.sValue2Write.ul;
					if(! pItemWrite->setWriteValue((LPVARIANT)value) )
						return usError;
					psOPCInfoVar->sValueRead.ul = sOPCItem.sValue2Write.ul;
					break;

				case  VT_R4://FLOAT
					bFlagType = TRUE;
					value = sOPCItem.sValue2Write.f;
					if(! pItemWrite->setWriteValue((LPVARIANT)value) )
						return usError;
					psOPCInfoVar->sValueRead.f = sOPCItem.sValue2Write.f;
					break;

				case VT_R8://DOUBLE
					bFlagType = TRUE;
					value = sOPCItem.sValue2Write.d;
					if(! pItemWrite->setWriteValue((LPVARIANT)value) )
						return usError;
					psOPCInfoVar->sValueRead.d = sOPCItem.sValue2Write.d;
					break;

				case VT_UINT://UINT		
					bFlagType = TRUE;

					//Socmnvariant value n'accepte pas le Type UINT
					value = (BYTE) sOPCItem.sValue2Write.ui;
					if(! pItemWrite->setWriteValue((LPVARIANT)value) )
						return usError;
					psOPCInfoVar->sValueRead.ui = sOPCItem.sValue2Write.ui;
					break;
				}	

				if(bFlagType)
				{
					//Ecriture
					Hr=pItemWrite->write();

					//Retour ecriture
					switch(Hr)
					{
					case S_OK :
						psOPCInfoVar->usState = OPC_QUALITY_OK;
						usError = OPC_OK;	//Ok
						break;
						
					case E_FAIL :
						psOPCInfoVar->usState = OPC_QUALITY_ERR_OCCURRED;
										//Error occured when writed the item 
						break;
						
					case E_INVALIDARG :
						psOPCInfoVar->usState = OPC_QUALITY_PARAM_INVALID;
										//One parameter is invalid
						break;
						
					case E_OUTOFMEMORY :
						psOPCInfoVar->usState = OPC_QUALITY_MEMORY;
										//There is not sufficient memory				
						break;

					case E_NOINTERFACE :
						psOPCInfoVar->usState = OPC_QUALITY_ITEM_NOTCONNECT;
										//The item object is not connected to the OPC server				
						break; 

					case CONNECT_E_NOCONNECTION :	
						psOPCInfoVar->usState = OPC_QUALITY_BAD_CONNECTION;
										//A notification connection between 
											//the server and the client is absent				
						break;					
					}
				}
				else
					psOPCInfoVar->usState = OPC_QUALITY_PARAM_INVALID;
			}
			else
			{
				usError = OPC_ERR_TYPEIO;
				psOPCInfoVar->usState = OPC_QUALITY_ERR_OCCURRED;
			}

		}
		else
			usError = OPC_ERR_TYPEIO;

	pItemWrite->usError = usError;

	//pItemWrite->getReadTimeStamp(&psOPCInfoVar->fTime);
	
	GetSystemTime(&SysTimeTime);

	SystemTimeToFileTime(&SysTimeTime, &psOPCInfoVar->fTime);
	
	//psOPCInfoVar->fTime = pItemWrite->FileTime;

	return usError;
}


/***F1**********************************************************************
 *                                                                          *
 *   																		*
 *   Nom Fonction    :REseau ou pas											*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :	Indique si la connexion a un server et en local 
 *					ou en reseau											*
 *																			*
 ****************************************************************************/

VOID RemoteServerLocalServer(CHAR acAdrEqui[])
{
	PCHAR pServer = NULL;
	PCHAR pcAdrDistant = NULL;

	USHORT usNbrCar = 0;
	USHORT usNbrScan = 0;
	
	if(!bPremPassageRemote)
		bPremPassageRemote = TRUE;

	// Recherche "\\"
	if(strstr(acAdrEqui,"\\\\"))
	{
		usNbrCar = strlen(acAdrEqui);
		//Recherche '\' a partir de la fin e la chaine
		pServer = strrchr(acAdrEqui,'\\');
		usNbrScan = strlen(pServer);

		//Copie du debut de la chaine jusqu'au dernier '\'
		pcAdrDistant = (PCHAR)malloc(sizeof(CHAR) * (usNbrCar - usNbrScan + 1));
		memset(pcAdrDistant, 0, (usNbrCar - usNbrScan + 1));
		strncpy(pcAdrDistant, acAdrEqui, usNbrCar - usNbrScan);
		
		//Adr de la machine sans les "\\" du debut de chaine
		strncpy(acAdrReseau, pcAdrDistant+2,usNbrCar - usNbrScan-2);

		//Adr du Server sans "\"
		strncpy( acAdrServer, pServer + 1, LEN_ADR_REMOTE );
		
		bAdrReseau = TRUE;

		if(pcAdrDistant)
		   free(pcAdrDistant);
	}
	else
	{
		strncpy( acAdrServer, acAdrEqui, LEN_ADR_REMOTE );
		bAdrReseau = FALSE;
	}
	
}


/***F9***********************************************************************
 *                                                                          *
 *   																		*
 *   Nom Fonction    :	OPCClientDisconnect									*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :	Permet la deconnexion du serveur et la destruction  	*
 *					des objets lies au server.								*
 *																			*
 *																			*
 ****************************************************************************/


INTERFCLTOPC VOID OPCClientDisconnect()
{
	// deconnexion etc.
	pEntry->disconnect();

	G_BGetIDItem = FALSE;
}

INTERFCLTOPC VOID OPCClientClose()
{
	G_BGetIDItem = FALSE;
	pEntry->disconnect();
	pEntry->terminate();
	pEntry.release();
}			
						/* ******************* */
			
/***F10**********************************************************************
 *                                                                          *
 *   																		*
 *   Nom Fonction    :	GetIDSrv (fct interne)								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :	Retourne Les ID du sever pour sa connexion 
 *																			*
 *																			*
 ****************************************************************************/


USHORT GetIDSrv(CHAR acServer2Connect[], CHAR acRemoteAdr[], LPCLSID ListClsid)//, PCHAR pcSrvID, PCHAR pcSrvDesc)
{
	USHORT i = 0, usTestComp = 0;
	USHORT usError = OPC_ERR_BROWSE_SERVER;

	SOCmnList<CLSID> ServClsidList;

	SOCmnPointer<SOCltServerBrowser>  pSrvBrowse = new SOCltServerBrowser();


	//Une adr reseau est renseigne dans le champ remote
	if( strcmp(acRemoteAdr, "" ) != 0 )
	{
		bAdrReseau = TRUE;
		strncpy( acAdrServer, acServer2Connect, LEN_ADR_REMOTE );
		strncpy( acAdrReseau, acRemoteAdr, LEN_ADR_REMOTE );
	}
	else
	{
		RemoteServerLocalServer(acServer2Connect);
	}

	if(bAdrReseau)
	{
		//bFlagReseauBrowse = TRUE;
		pSrvBrowse->setNodeName(acAdrReseau);
	}

	// cherche les serveurs->>SOCLT_BROWSE_SRV_ALL
	//affecte la liste des servers (ts types) a ServClsidList
	if( pSrvBrowse->browseServer(SOCLT_BROWSE_SERVER_LOCAL_REMOTE_ALL, ServClsidList) )
	{	
		SOCmnListPosition pos;
		CLSID *pclsid = NULL;
		SOCmnString descr;
		SOCmnString progID;
		
		//1° Srv trouve
		pos = ServClsidList.getStartPosition();

		//tant que pos
		while(pos)
		{	
			//affecte les attributs du srv et "position suivante" a pos
			pclsid = ServClsidList.getNext(pos);

			pSrvBrowse->getServerDescription(*pclsid, descr);
			//pcSrvDesc = (PCHAR)malloc(MAX_PATH);
			//strcpy(pcSrvDesc, descr);

			pSrvBrowse->getServerProgId(*pclsid, progID);
			//pcSrvID = (PCHAR)malloc(MAX_PATH);
			//strcpy(pcSrvID, progID);

			if( (usTestComp = strcmp(acAdrServer, progID) ==0) || (usTestComp = strcmp(acAdrServer, descr) ==0) )
			{
				/*pcSrvDesc = (PCHAR)malloc(sizeof(descr));
				strcpy(pcSrvDesc, descr);

				pcSrvID = (PCHAR)malloc(sizeof(progID));
				strcpy(pcSrvID, progID);
				*/
				//affectation des attributs du Srv pour la connexion.
				ListClsid->Data1 = pclsid->Data1;
				ListClsid->Data2 = pclsid->Data2;
				ListClsid->Data3 = pclsid->Data3;
			
				for(USHORT i=0; i<8; i++)
				{
					ListClsid->Data4[i] = pclsid->Data4[i];
				}
				
				return( OPC_OK );//break;//
			}
		}
	}
	else
		usError = OPC_ERR_BROWSE_SERVER;

	return usError;
}


/***F11**********************************************************************
 *                                                                          *
 *   																		*
 *   Nom Fonction    :	GetIDItem (fct interne)								*
 *                                                                          *
 ****************************************************************************
 *                                                                          *
 *   Description  :	Affecte Tous les items A un Group pour une connexion
					Future( fct Read ou Fct Write)
 *																			*
 *																			*
 ****************************************************************************/


DWORD WINAPI GetIDItem(LPVOID unused)
{
	USHORT usError = OPC_OK, i = 0;

	SOCmnString acListString[MAX_PATH];

	//%MODIF 27/06/05
	SOCmnPointer<Item> pItem;

	// Objet de type browse pour la recherche des Grps et Items
	SOCmnPointer<SODaCNameSpaceBrowser> pBrowseSrv;

	if( pServer->getNameSpaceBrowser() )
		pBrowseSrv = pServer->getNameSpaceBrowser();
	else
		return usError = OPC_ERR_BROWSE_ITEM;

	SOCmnList<SOCltBrowseObject> lBrowseObj;

	if( WaitForSingleObject(G_hMutexBrowseItem, INFINITE) != WAIT_FAILED )
	{
		// Recherche objet ds Srv et affectation dans une liste lBrowseObj
		if( pBrowseSrv->expand(SOCMNOBJECT_TYPE_NODE | SOCMNOBJECT_TYPE_TAG, lBrowseObj) )
		{	
			//1° pos de la liste
			SOCmnListPosition pos = lBrowseObj.getStartPosition();
			
			//Liberation du Sem de protection
		   if(!ReleaseMutex(G_hMutexBrowseItem))
		   {
				//NOK
				usError = OPC_ERR_BROWSE_ITEM;
				return usError;
		   }

			//tant que Objet
			while(pos)
			{	
				if( WaitForSingleObject(G_hMutexBrowseItem, INFINITE) != WAIT_FAILED )
				{
					//Affectation a un P des attributs de l'obj et pos suivante a pos
					SOCltBrowseObject* pNext = lBrowseObj.getNext(pos);
					
					//Type Item
					switch(pNext->getObjectType())
					{
						case SOCMNOBJECT_TYPE_TAG:	// Item

							//Affectation a l'objet Grp de ts les Items
							pGroup->addItem((LPCTSTR)pNext->getPath());
								
							pItem = (Item*) pGroup->getItem((LPCTSTR)pNext->getPath());

							//%MODIF 27/06/05
							if(! pItem.isNotNull() )
								return usError;
							
							if(! pItem->isConnected())
							{
								pItem->connect();
							}

							if(! pItem->isStarted())
							{
								pItem->start();
							}

							break;
					}

					if(pNext->isExpandable()) // "ss rep"
						pNext->expand(SOCMNOBJECT_TYPE_NODE | SOCMNOBJECT_TYPE_TAG,lBrowseObj);

					//Liberation du Sem de protection
	  			   if(!ReleaseMutex(G_hMutexBrowseItem))
	  			   {
						//NOK
						usError = OPC_ERR_BROWSE_ITEM;
						return usError;
				   }
				}
				else
				{
					//NOK
					usError = OPC_ERR_BROWSE_ITEM;
					return usError;
				}
			}
			
		}
		else
		{
			//Liberation du Sem de protection
		   if(!ReleaseMutex(G_hMutexBrowseItem))
		   {
				//NOK
				usError = OPC_ERR_BROWSE_ITEM;
				return usError;
		   }
		
		   usError = OPC_ERR_BROWSE_ITEM; //erreur de recherche	
		}
	}
	else
		usError = OPC_ERR_BROWSE_ITEM; //erreur de recherche	

	return usError;
}

							/* ******************** */
				/* ***************** Item ********************* */

SODaCItem* Creator::createItem(IN SODaCGroup *parent)
{ 
	return new Item(); 
}


Item::Item(void)
{
VarTyp = VT_EMPTY;
usError = OPC_ERR_STARTDATA;
}


//CALLBACK (Acces a l'item)
void Item::onSetReadValue(void) 
{
	OPCINFOVAR sOPCInfoVar;
	FILETIME FileTime;

	memset( &sOPCInfoVar, 0, sizeof( OPCINFOVAR ));

	// Pour indiquer qu'un traitement est en cours !!
	bTraite = TRUE;

	getReadTimeStamp(&FileTime);
		//Time en FILETIME
	sOPCInfoVar.fTime = FileTime;

	//Type d'acces. OPC_READABLE, OPC_WRITEABLE, OPC_READABLE | OPC_WRITEABLE
	sOPCInfoVar.usTypeES = (USHORT)getAccessRights();

	//Affecte la valeur a var
	Val = m_readValue;
	
	VarTyp = getNativeDatatype(); //BOOL, INT etc.	// Type 

	OPCfctCallBack(&sOPCInfoVar, Val, VarTyp);

	strncpy( sOPCInfoVar.aucNomVar, getItemID(), MAX_PATH );

	usError = OPC_OK;

	//Fct pour retour CallBack
	pfOPCCallBack(sOPCInfoVar);

	bTraite = FALSE;
}


void Item::onSetReadTimeStamp(void)
{
	// Time en FILETIME 
	FileTime = m_readTimeStamp;
}

void Item::onSetWriteValue(void)
{
	  getReadTimeStamp(&FileTime);
}


