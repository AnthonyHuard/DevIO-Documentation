//----------------------------------------------------------------------------
//    NOM DU FICHIER :
//       DDEMLSV.C
//
//    DESCRIPTION :
//       Serveur DDE sous forme de DLL
//
//    FONCTIONS   :
//       
//    REFERENCES  :
//       Technilog Gif-sur-Yvette.
//          B.Greco - 10/09/2001 Rcéation.
//----------------------------------------------------------------------------



#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <tchar.h>
#include <process.h>
#include "DevIOCreateThread.h"
#include "server.h"                 
#include "huge.h"

DWORD idInst = 0;
CONVCONTEXT CCFilter = { sizeof(CONVCONTEXT), 0, 0, 0, 0L, 0L,
    {
        sizeof(SECURITY_QUALITY_OF_SERVICE),
        SecurityImpersonation,
        SECURITY_STATIC_TRACKING,
        TRUE
    }
};
HANDLE hInst;                       
HWND hwndServer;
RECT rcRand;
RECT rcCount;
RECT rcComment;
RECT rcExec;
RECT rcConnCount;
RECT rcRndrDelay;
RECT rcRunaway;
RECT rcAllBlock;
RECT rcNextAction;
RECT rcHugeSize;
RECT rcAppowned;
BOOL fAllBlocked = FALSE;
BOOL fAllEnabled = TRUE;
BOOL fEnableOneCB = FALSE;
BOOL fBlockNextCB = FALSE;
BOOL fTermNextCB = FALSE;
BOOL fAppowned = FALSE;
WORD cRunaway = 0;
WORD RenderDelay = 0;
DWORD count = 0;
//@@@ WORD seed = 0;
HSZ hszAppName = 0;
TCHAR szClass[] = TEXT("ServerWClass");
//@@@ TCHAR szTopic[MAX_TOPIC] = TEXT("Test");
//@@@ TCHAR szServer[MAX_TOPIC] = TEXT("Server");
TCHAR szTopic[MAX_TOPIC] ;
TCHAR szServer[MAX_TOPIC] ;

TCHAR szComment[MAX_COMMENT] = TEXT("");
TCHAR szExec[MAX_EXEC] = TEXT("");
TCHAR *pszComment = szComment;
WORD cyText;
WORD cServers = 0;
HDDEDATA hDataHelp[CFORMATS] = {0};
HDDEDATA hDataCount[CFORMATS] = {0};
HDDEDATA hDataRand[CFORMATS] = {0};
HDDEDATA hDataHuge[CFORMATS] = {0};
DWORD cbHuge = 0;


FORMATINFO aFormats[CFORMATS] = {
#ifdef UNICODE
    { 0, TEXT("CF_UNICODETEXT") },       
#else
    { 0, TEXT("CF_TEXT") },       
#endif
    { 0, TEXT("Dummy1")  },
    { 0, TEXT("Dummy2")  },
};

VOID Delay(
DWORD delay,
BOOL fModal)
{
    MSG msg;
    delay = GetCurrentTime() + delay;
    while (GetCurrentTime() < delay) {
        if (fModal && PeekMessage(&msg, 0, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
}

TCHAR szDdeHelp[] = TEXT("DDEML test server help:\r\n\n")\
    TEXT("The 'Server'(service) and 'Test'(topic) names may change.\r\n\n")\
    TEXT("Items supported under the 'Test' topic are:\r\n")\
    TEXT("\tCount:\tThis value increments on each data change.\r\n")\
    TEXT("\tRand:\tThis value is randomly generated each data change.\r\n")\
    TEXT("\tHuge:\tThis is randomlly generated text data >64k that the\r\n")\
    TEXT("\t\tDDEML test client can verify.\r\n")\
    TEXT("The above items change after any request if in Runaway mode and \r\n")\
    TEXT("can bo POKEed in order to change their values.  POKEed Huge data \r\n")\
    TEXT("must be in a special format to verify the correctness of the data \r\n")\
    TEXT("or it will not be accepted.\r\n")\
    TEXT("If the server is set to use app owned data handles, all data sent \r\n")\
    TEXT("uses HDATA_APPOWNED data handles.")\
    ;

ITEMLIST * pTopicItemList;
USHORT G_usNbItem;
BOOL G_bPremierPassage = TRUE;
BOOL G_bFinThread = FALSE;
ULONG	G_ulRetourThread = 0;
HANDLE hThrd ;
PULONG IDThread;

ITEMLIST SystemTopicItemList[CSYSTEMITEMS] = {

    { 0, TopicListXfer,  SZDDESYS_ITEM_TOPICS   },
    { 0, ItemListXfer,   SZDDESYS_ITEM_SYSITEMS },
    { 0, sysFormatsXfer, SZDDESYS_ITEM_FORMATS  },
    { 0, HelpXfer,       SZDDESYS_ITEM_HELP},
  };

TOPICLIST topicList[CTOPICS];

DDEINIT stInit;

//----------------------------------------------------------------------------
//    FONCTION :
//       LectureMessageDDE()
//
//    DESCRIPTION :
//       Thread permetant d'activer la lecture des message DDE
//
//    PARAMETRES:
//       
//
//    CODE DE RETOUR :
//       
//
//  Technilog Gif-sur-Yvette : B.GRECO.
//----------------------------------------------------------------------------
DWORD WINAPI LectureMessageDDE(VOID * pt)
{
	MSG msg;  
	INT i;
	BOOL bRetour;

#ifdef UNICODE
    aFormats[0].atom = CF_UNICODETEXT; // exception - predefined.
#else
    aFormats[0].atom = CF_TEXT; // exception - predefined.
#endif
    for (i = 1; i < CFORMATS; i++) {
        aFormats[i].atom = RegisterClipboardFormat(aFormats[i].sz);
    }


    CCFilter.iCodePage = CP_WINANSI;   // initial default codepage
    if (!DdeInitialize(&idInst, (PFNCALLBACK)((FARPROC)DdeCallback), APPCMD_FILTERINITS, 0)) {
        Hszize();
        DdeNameService(idInst, hszAppName, 0, DNS_REGISTER);

		// permet d'activer le cannal DDE
		while (GetMessage(&msg,     // message structure                      
				0,                  // handle of window receiving the message 
				0,                  // lowest message to examine              
				0))                 // highest message to examine             
		{
			// pour pouvoir ecrire une var non sollicitee par le client DDE
			if (msg.message  == MESS_WRITESERVDDE)
			{
				bRetour = DdePostAdvise(idInst , topicList[1].hszTopic,
							topicList[1].pItemList[msg.wParam].hszItem);
			}
			TranslateMessage(&msg);    // Translates virtual key codes           
			DispatchMessage(&msg);     // Dispatches message to window           
		}

    }
	else
	{
	}
	_endthread();

	return 0;
}

//----------------------------------------------------------------------------
//    FONCTION :
//       DDEInitServer()
//
//    DESCRIPTION :
//		Initialisation du Serveur DDE
//
//    PARAMETRES:
//		DDEINIT : structure d'init 
//
//    CODE DE RETOUR :
//       INT :  Code Retour 
//
//  Technilog Gif-sur-Yvette : B.Greco.
//----------------------------------------------------------------------------
INTERFSERVDDE USHORT DDEInitServer(DDEINIT sInit)
{
	USHORT usRetour = DDE_OK;

	if ((strcmp(sInit.achNomServeur, CHAINE_VIDE)==0) || (sInit.achNomServeur[0] == 0) ||
		(strlen(sInit.achNomServeur) > MAX_PATH))
	{
		usRetour = DDE_ERR_NOMSERVEUR;
	}
	if ((strcmp(sInit.achTopic, CHAINE_VIDE)==0) || (sInit.achTopic[0] == 0) ||
		(strlen(sInit.achTopic) > MAX_PATH))
	{
		usRetour = DDE_ERR_VERSION;
	}
	if (usRetour == DDE_OK)
	{
		// Sauvegarde de la structure d'init
		memcpy(&stInit, &sInit, sizeof(stInit));
	}
	return usRetour;
}

//----------------------------------------------------------------------------
//    FONCTION :
//       DDECreateVar()
//
//    DESCRIPTION :
//       Creation des variables DDE (ITEM)
//
//    PARAMETRES:
//		DDEINFOVAR  : Structure de renseignement de la var
//		PULONG : pulIndDDE Indice du serveur DDE fourni au prog appelant
//       
//
//    CODE DE RETOUR : 
//       USHORT : Code retour
//       
//  Technilog Gif-sur-Yvette : B.GRECO.
//----------------------------------------------------------------------------
INTERFSERVDDE USHORT DDECreateVar(DDEINFOVAR stInfoDDE, PULONG pulIndDDE)
{
	USHORT usRetour = DDE_OK;

    //register ITEMLIST *pItemList;

	// si premier Item
	if (G_usNbItem == 0) 
	{
		// allocation de base 
		pTopicItemList = malloc (10 * sizeof (ITEMLIST));
	}

	// si allocation possible
	if (pTopicItemList)
	{
		// si c'est plus de dix var (modulo)
		if (((G_usNbItem % 10) == 0) && (G_usNbItem>0))
		{
			// Réallouer de la memoire
			pTopicItemList = realloc(pTopicItemList, 
				((G_usNbItem +10)*sizeof(ITEMLIST)));
		}
		// si allocation possible
		if (pTopicItemList )
		{
			pTopicItemList[G_usNbItem].usType = stInfoDDE.iFormat ;

			// suivant le type 
			// on initialise les valeurs
			switch(pTopicItemList[G_usNbItem].usType)
			{
			case DDEDEVIO_DATA_BOOL:
				pTopicItemList[G_usNbItem].Valeur.b = stInfoDDE.Valeur.b;
				break;
			case DDEDEVIO_DATA_CHAR:
				pTopicItemList[G_usNbItem].Valeur.c = stInfoDDE.Valeur.c;
				break;
			case DDEDEVIO_DATA_BYTE:
				pTopicItemList[G_usNbItem].Valeur.by = stInfoDDE.Valeur.by;
				break;
			case DDEDEVIO_DATA_SHORT:
				pTopicItemList[G_usNbItem].Valeur.s = stInfoDDE.Valeur.s;
				break;
			case DDEDEVIO_DATA_USHORT:
				pTopicItemList[G_usNbItem].Valeur.us = stInfoDDE.Valeur.us;
				break;
			case DDEDEVIO_DATA_INT:
				pTopicItemList[G_usNbItem].Valeur.i = stInfoDDE.Valeur.i;
				break;
			case DDEDEVIO_DATA_UINT:
				pTopicItemList[G_usNbItem].Valeur.ui = stInfoDDE.Valeur.ui;
				break;
			case DDEDEVIO_DATA_LONG:
				pTopicItemList[G_usNbItem].Valeur.l = stInfoDDE.Valeur.l;
				break;
			case DDEDEVIO_DATA_ULONG:
				pTopicItemList[G_usNbItem].Valeur.ul = stInfoDDE.Valeur.ul;
				break;
			case DDEDEVIO_DATA_FLOAT:
				pTopicItemList[G_usNbItem].Valeur.f = stInfoDDE.Valeur.f;
				break;
			case DDEDEVIO_DATA_DOUBLE:
				pTopicItemList[G_usNbItem].Valeur.d = stInfoDDE.Valeur.d;
				break;
			case DDEDEVIO_DATA_STRING:
				strcpy(pTopicItemList[G_usNbItem].Valeur.ch, stInfoDDE.Valeur.ch);
				break;
			default:
				// Erreur de format
				usRetour = DDE_ERR_FORMAT;
				break;

			}
			// si pas d'erreur 
			if (usRetour == DDE_OK)
			{
				pTopicItemList[G_usNbItem].hszItem = 0;
				pTopicItemList[G_usNbItem].npfnCallback = TestRandomXfer;
				// sauvegarde le nom de l'item
				strcpy(pTopicItemList[G_usNbItem].pszItem, stInfoDDE.aucNomVar );
				// sauvegarder l'ID du prog appelant
				pTopicItemList[G_usNbItem].ulHandle = stInfoDDE.ulHandle;
				// affectation de l'ID serv DDE
				*pulIndDDE = G_usNbItem;
				// increment le nbr d'item
				G_usNbItem++;
			}
		}
		else
		{
			usRetour = DDE_ERR_MEM;
		}

	}
	else
	{
		usRetour = DDE_ERR_MEM;
	}

	return usRetour;
}

//----------------------------------------------------------------------------
//    FONCTION :
//       DDEStartServer()
//
//    DESCRIPTION :
//       Initialisation du serveur DDE
//
//    PARAMETRES:
//		PCHAR : Nom du serveur DDE
//		PCHAR : Nom du Topic
//
//    CODE DE RETOUR : 
//       USHORT : Code retour
//       
//  Technilog Gif-sur-Yvette : B.GRECO.
//----------------------------------------------------------------------------
INTERFSERVDDE USHORT DDEStartServer(DWORD *pIdThread)
{
	USHORT usRetour = DDE_OK;

	strcpy(szTopic, stInit.achTopic);
	strcpy(szServer, stInit.achNomServeur );
	
	// initialise la struct topic
	topicList[0].hszTopic = 0;
	topicList[0].pItemList = SystemTopicItemList;
	topicList[0].cItems = CSYSTEMITEMS;
	strcpy(topicList[0].pszTopic , SZDDESYS_TOPIC);

	topicList[1].hszTopic = 0;
	topicList[1].pItemList = pTopicItemList;
	topicList[1].cItems = G_usNbItem; //@@ nbr d'item
	strcpy(topicList[1].pszTopic , szTopic);

	//Cretion du thread de gestion clavier
	CloseHandle(DevIOCreateThread(NULL, 0, LectureMessageDDE, NULL, 0, pIdThread));

	return usRetour;
}
//----------------------------------------------------------------------------
//    FONCTION :
//       DDEWriteVar()
//
//    DESCRIPTION :
//       Ecriture d'une variablr DDE
//
//    PARAMETRES:
//		DDEINFOVAR  : Structure de renseignement de la var
//		ULONG : Indice du serveur DDE fourni au prog appelant
//
//    CODE DE RETOUR : 
//       USHORT : Code retour
//       
//  Technilog Gif-sur-Yvette : B.GRECO.
//----------------------------------------------------------------------------
INTERFSERVDDE USHORT DDEWriteVar(DDEINFOVAR stInfoDDE, ULONG ulIndice, DWORD IdThread)
{
	USHORT usRetour = DDE_OK;
	BOOL bRetour;

	// si l'id fourni par le prog appelant est < G_usNbItem
	if (ulIndice < G_usNbItem)
	{
		// suivant le type de variable
		switch(pTopicItemList[ulIndice].usType)
		{
		case DDEDEVIO_DATA_BOOL:
			pTopicItemList[ulIndice].Valeur.b = stInfoDDE.Valeur.b;
			break;
		case DDEDEVIO_DATA_CHAR:
			pTopicItemList[ulIndice].Valeur.c = stInfoDDE.Valeur.c;
			break;
		case DDEDEVIO_DATA_BYTE:
			pTopicItemList[ulIndice].Valeur.by = stInfoDDE.Valeur.by;
			break;
		case DDEDEVIO_DATA_SHORT:
			pTopicItemList[ulIndice].Valeur.s = stInfoDDE.Valeur.s;
			break;
		case DDEDEVIO_DATA_USHORT:
			pTopicItemList[ulIndice].Valeur.us = stInfoDDE.Valeur.us;
			break;
		case DDEDEVIO_DATA_INT:
			pTopicItemList[ulIndice].Valeur.i = stInfoDDE.Valeur.i;
			break;
		case DDEDEVIO_DATA_UINT:
			pTopicItemList[ulIndice].Valeur.ui = stInfoDDE.Valeur.ui;
			break;
		case DDEDEVIO_DATA_LONG:
			pTopicItemList[ulIndice].Valeur.l = stInfoDDE.Valeur.l;
			break;
		case DDEDEVIO_DATA_ULONG:
			pTopicItemList[ulIndice].Valeur.ul = stInfoDDE.Valeur.ul;
			break;
		case DDEDEVIO_DATA_FLOAT:
			pTopicItemList[ulIndice].Valeur.f = stInfoDDE.Valeur.f;
			break;
		case DDEDEVIO_DATA_DOUBLE:
			pTopicItemList[ulIndice].Valeur.d = stInfoDDE.Valeur.d;
			break;
		case DDEDEVIO_DATA_STRING:
			strcpy(pTopicItemList[ulIndice].Valeur.ch, stInfoDDE.Valeur.ch);
			break;
		default:
			// Erreur de format
			usRetour = DDE_ERR_FORMAT;
			break;
		}

		// si pas d'erreur 
		if (usRetour == DDE_OK)
		{

            //bRetour = PostMessage(idInst, MESS_MOI, 1, 0);  // rand
			bRetour = PostThreadMessage(IdThread, // thread identifier
										MESS_WRITESERVDDE,       // message
										 ulIndice,  // first message parameter
										  0			// second message parameter
										);
			if (bRetour == 0)
			{
				usRetour = DDE_ERR_WRITEVAR;
			}
		}
	}
	else
	{
		usRetour = DDE_ERR_VAR_NON_CONFIG;
	}
	return usRetour;
}

//----------------------------------------------------------------------------
//    FONCTION :
//       DDEReadVar()
//
//    DESCRIPTION :
//        Lecture d'une variable DDE
//
//    PARAMETRES:
//		PDDEINFOVAR  : pointeur sur la structure de renseignement de la var
//		ULONG : Indice du serveur DDE fourni au prog appelant
//
//    CODE DE RETOUR : 
//       USHORT : Code retour
//       
//  Technilog Gif-sur-Yvette : B.GRECO.
//----------------------------------------------------------------------------
INTERFSERVDDE USHORT DDEReadVar(PDDEINFOVAR pstInfoDDE, ULONG ulIndice)
{
	USHORT usRetour = DDE_OK;

	// si l'id fourni par le prog appelant est < G_usNbItem
	if (ulIndice < G_usNbItem)
	{
		// retourner l'ID du prog appelant
		pstInfoDDE->ulHandle = pTopicItemList[ulIndice].ulHandle;

		// suivant le type de variable
		switch(pTopicItemList[ulIndice].usType)
		{
		case DDEDEVIO_DATA_BOOL:
			pstInfoDDE->Valeur.b = pTopicItemList[ulIndice].Valeur.b ;
			break;
		case DDEDEVIO_DATA_CHAR:
			pstInfoDDE->Valeur.c = pTopicItemList[ulIndice].Valeur.c ;
			break;
		case DDEDEVIO_DATA_BYTE:
			pstInfoDDE->Valeur.by = pTopicItemList[ulIndice].Valeur.by ;
			break;
		case DDEDEVIO_DATA_SHORT:
			pstInfoDDE->Valeur.s = pTopicItemList[ulIndice].Valeur.s ;
			break;
		case DDEDEVIO_DATA_USHORT:
			pstInfoDDE->Valeur.us = pTopicItemList[ulIndice].Valeur.us ;
			break;
		case DDEDEVIO_DATA_INT:
			pstInfoDDE->Valeur.i = pTopicItemList[ulIndice].Valeur.i ;
			break;
		case DDEDEVIO_DATA_UINT:
			pstInfoDDE->Valeur.ui = pTopicItemList[ulIndice].Valeur.ui ;
			break;
		case DDEDEVIO_DATA_LONG:
			pstInfoDDE->Valeur.l = pTopicItemList[ulIndice].Valeur.l ;
			break;
		case DDEDEVIO_DATA_ULONG:
			pstInfoDDE->Valeur.ul = pTopicItemList[ulIndice].Valeur.ul;
			break;
		case DDEDEVIO_DATA_FLOAT:
			pstInfoDDE->Valeur.f = pTopicItemList[ulIndice].Valeur.f ;
			break;
		case DDEDEVIO_DATA_DOUBLE:
			pstInfoDDE->Valeur.d = pTopicItemList[ulIndice].Valeur.d ;
			break;
		case DDEDEVIO_DATA_STRING:
			// verif que la lng n'est pas sup au MAX_CAR_STRING
			if (strlen(pTopicItemList[ulIndice].Valeur.ch) < MAX_CAR_STRING)
			{
				strcpy(pstInfoDDE->Valeur.ch, pTopicItemList[ulIndice].Valeur.ch);
			}
			else
			{
				usRetour = DDE_ERR_LNGSTRING;
			}
			break;
		default:
			// Erreur de format
			usRetour = DDE_ERR_FORMAT;
			break;
		}
	}
	else
	{
		usRetour = DDE_ERR_VAR_NON_CONFIG;
	}
	return usRetour;
}
