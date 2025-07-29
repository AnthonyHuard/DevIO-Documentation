
/******************************************************************************\
*       This is a part of the Microsoft Source Code Samples.
*       Copyright (C) 1993-1997 Microsoft Corporation.
*       All rights reserved.
*       This source code is only intended as a supplement to
*       Microsoft Development Tools and/or WinHelp documentation.
*       See these sources for detailed information regarding the
*       Microsoft samples programs.
\******************************************************************************/

#ifndef _DEVIOSERVDDE_H
	#define _DEVIOSERVDDE_H


#include <windows.h>
#include <ddeml.h>
#include <tchar.h>
#define _INTERFSERVDDE_
#include <DevioDDEserver.h>


#define MESS_WRITESERVDDE 0x5555
#define MAX_TOPIC       20
#define MAX_COMMENT     40
#define MAX_EXEC        40
#define CCHARS          80
#define CLINES          40

#define UM_CHGDATA      (WM_USER + 435)

#define CSYSTEMITEMS 4
#define CTESTITEMS  5
#define CTOPICS     2

/*
typedef enum
{
	TYPE_ETOR,	//possède la valeur 0;
	TYPE_EANA8,   
	TYPE_EANA16,   
	TYPE_EANA32,   
	TYPE_EREEL,
	TYPE_EMSG,
	TYPE_STOR,
	TYPE_SANA8,   
	TYPE_SANA16,
	TYPE_SANA32,
	TYPE_SREEL,
	TYPE_SMSG
} TYPE_E_S;    
*/
#include "dialog.h"

/****** Structrues ******/

// predefined format list item

typedef struct _Message{
	CHAR    achData[MAX_PATH+1];
	USHORT  usTaille;
	}VAR_MSG,*PVAR_MSG;

typedef union _VALEUR{				// union sur les valeurs d'une entité
   double	d;
   VAR_MSG		Msg;
} VALEUR, *PVALEUR;

typedef struct {
    ATOM atom;
    PTSTR sz;
} FORMATINFO;
#define CFORMATS 3

extern FORMATINFO aFormats[];

typedef struct _XFERINFO {
    UINT wType;
    UINT wFmt;
    HCONV hConv;
    HSZ hszTopic;
    HSZ hszItem;
    HDDEDATA hData;
    DWORD lData1;
    DWORD lData2;
	UINT  wIndVar;	// @@ Ajout BG
} XFERINFO;
typedef XFERINFO *PXFERINFO;

typedef struct _ITEMLIST {
    HSZ hszItem;
    HDDEDATA (*npfnCallback)(PXFERINFO, WORD);
    //PTSTR pszItem;
	CHAR	pszItem[DDEDEVIO_LEN_OBJECT_NAME]; //@@@ voir taille
	//double dValeur; // @@ Ajout BG
	USHORT	usType;
	//VALEUR  Valeur;
	_DDEDEVIO_VALUE Valeur;
	ULONG  ulHandle; // ID du prog appelant
} ITEMLIST;

typedef struct _TOPICLIST {
    HSZ hszTopic;
    ITEMLIST *pItemList;
    UINT cItems;
    //PTSTR pszTopic;
	CHAR pszTopic[255]; //@@@ voir taille
} TOPICLIST;

typedef struct {    // used to passinfo to/from TextDataEntryDlgProc and
    HDDEDATA hDdeData;
    UINT wFmt;
    HSZ hszItem;
} XACT;



// Vars GLOBALS
extern DWORD idInst;
extern CONVCONTEXT CCFilter;
extern HANDLE hInst;
extern HWND hwndServer;
extern RECT rcRand;
extern RECT rcCount;
extern RECT rcComment;
extern RECT rcExec;
extern RECT rcConnCount;
extern RECT rcRndrDelay;
extern RECT rcRunaway;
extern RECT rcAllBlock;
extern RECT rcNextAction;
extern RECT rcHugeSize;
extern RECT rcAppowned;
extern BOOL fAllBlocked;
extern BOOL fAllEnabled;
extern BOOL fEnableOneCB;
extern BOOL fBlockNextCB;
extern BOOL fTermNextCB;
extern BOOL fAppowned;
extern WORD cRunaway;
extern WORD RenderDelay;
extern DWORD count;
extern HSZ hszAppName;
extern TCHAR szClass[];
extern TCHAR szTopic[MAX_TOPIC];
extern TCHAR szServer[MAX_TOPIC];
extern TCHAR szComment[MAX_COMMENT];
extern TCHAR szExec[MAX_EXEC];
extern TCHAR *pszComment;
extern WORD seed;
extern WORD cyText;
extern WORD cServers;
extern HDDEDATA hDataHelp[CFORMATS];
extern HDDEDATA hDataCount[CFORMATS];
extern HDDEDATA hDataRand[CFORMATS];
extern HDDEDATA hDataHuge[CFORMATS];
extern DWORD cbHuge;

extern TCHAR szDdeHelp[];
extern FORMATINFO aFormats[CFORMATS];
extern ITEMLIST SystemTopicItemList[CSYSTEMITEMS];
//@@@ extern ITEMLIST TestTopicItemList[CTESTITEMS];
extern ITEMLIST * pTopicItemList;
extern TOPICLIST topicList[CTOPICS];
extern DDEINIT stInit;


// Proto FUNCTIONS
BOOL InitApplication(HANDLE);
BOOL InitInstance(HANDLE, INT);
INT FAR DoDialog(LPTSTR lpTemplateName, DLGPROC lpDlgProc, LPARAM param, BOOL fRememberFocus);
LONG  APIENTRY MainWndProc(HWND, UINT, WPARAM, LONG);
BOOL  APIENTRY About(HWND, UINT, WPARAM, LONG);
BOOL  APIENTRY RenderDelayDlgProc(HWND, UINT, WPARAM, LONG);
BOOL  APIENTRY SetTopicDlgProc(HWND, UINT, WPARAM, LONG);
BOOL  APIENTRY SetServerDlgProc(HWND, UINT, WPARAM, LONG);
BOOL  APIENTRY ContextDlgProc(HWND, UINT, WPARAM, LONG);
VOID PaintServer(HWND hwnd);
VOID DrawTextLine(HDC hdc, RECT *prcClip, RECT *prcText, PTSTR psz);
HDDEDATA CALLBACK DdeCallback(UINT wType, UINT wFmt, HCONV hConv, HSZ hszTopic,
        HSZ hszItem, HDDEDATA hData, DWORD lData1, DWORD lData2);
HDDEDATA TopicListXfer(PXFERINFO pXferInfo, WORD iFmt);
HDDEDATA ItemListXfer(PXFERINFO pXferInfo, WORD iFmt);
HDDEDATA sysFormatsXfer(PXFERINFO pXferInfo, WORD iFmt);
HDDEDATA TestRandomXfer(PXFERINFO pXferInfo, WORD iFmt);
HDDEDATA TestCountXfer(PXFERINFO pXferInfo, WORD iFmt);
HDDEDATA TestHugeXfer(PXFERINFO pXferInfo, WORD iFmt);
HDDEDATA HelpXfer(PXFERINFO pXferInfo, WORD iFmt);
VOID Hszize(VOID);
VOID UnHszize(VOID);
VOID Delay(DWORD delay, BOOL fModal);

#endif // _DEVIOSERVDDE_H