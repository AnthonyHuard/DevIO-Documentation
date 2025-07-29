//**************************************************************************//
//																			//
// LabsDevioIEAxis.exe														//
//																			//	
//**************************************************************************//
//																			//
// NOM DU FICHIER: LabsDevioIEAxisReplayCmd.c										//
//																			//	
//**************************************************************************//								
//																			//
// COMMENTAIRES:															//
//																			//
// Fichier interfaces API AXIS sous requetes HTTP.							//
//																			//
// Fonction commandes rejoue des séquences de commmandes URL par HTTP		//
//																			//
//**************************************************************************//
//																			//
// COMPILATION :															//
//																			//
// LIBRAIRIE   :	Standard Windows & LabsDevioICHttp.dll										//										
//																			//		
// REFERENCES  :															//
//																			//
//**************************************************************************//
//																			//
// (c) LABS Electronic S.A. - Le Roeuls -    			19/05/2005			//
//	Produit déposé LABS S.A													//
//																			//
// AUTEUR: J.RITOU	(technilog)												//
//																			//
//***************************************************************************//
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
//Modif CF 04/02/05 pb à la compilation
#include <Wininet.h>
//#include <Winhttp.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "devio.h"
#include "DevIoKit.h"

#include "DevIOIEAxis.h"

//fonction importée 
__declspec(dllimport) ULONG AxisSendHTTPRequest(LPCSTR strIP, LPCSTR strUrl, LPCSTR strPwd, LPCSTR strUser,USHORT usPort, PSZ pszResp,PUINT puiLenghtResp,UINT uiLenghtMax );


// HELPERS
extern USHORT	ConvertHttpRetourToDevio(ULONG ulErreur);
extern VOID		DevIoApiFoundParameter(PSZ pszEquipmentParameters,PDEVIO_CPP_HTTP pCtxCppHttp);


USHORT G_usNbCtxtReplay=0;
PDEVIO_REPLAY pCtxtDevioReplay;

// fonction appellé aprés chaque envoi d'URL qu'elle stocke dans le contexte URL
// de chaque equipement
VOID DevioAxisAddUrlToList(PSZ pszURL,PDEVIO_SRV_WRITE pWriteData)
{
	BOOL bFound=FALSE;
	USHORT usCmp;
	USHORT usNbUrl;
	if(G_usNbCtxtReplay)
	{
		if(pCtxtDevioReplay)
		{
			for(usCmp=0;usCmp < G_usNbCtxtReplay;usCmp++)
			{
				if(pWriteData->hEquipmentHandle == pCtxtDevioReplay[usCmp].hEquipmentHandle)
				{
					bFound=TRUE;
					break;
				}
			}
		}
	}
	if(bFound)
	{
		if(pCtxtDevioReplay[usCmp].bStart)
		{
			pCtxtDevioReplay[usCmp].usNumberURL++;
			usNbUrl = pCtxtDevioReplay[usCmp].usNumberURL-1;
			if(pCtxtDevioReplay[usCmp].usNumberURL <= pCtxtDevioReplay[usCmp].usNumberMaxURL)
			{
				sprintf(pCtxtDevioReplay[usCmp].pDevioUrl[usNbUrl].aucUrl,"%s",pszURL);
			}
		}
	}
}

// fct qui retourne le nombre d'URL à sauvegarder à partir du "START LIST"
USHORT DevIoApiFoundParameterList(PSZ pszEquipmentParameters)
{
	USHORT usNumberUrl;
	PSZ pszString;
	//parametre: -REPLAY_LIST
	if(pszString = strstr(pszEquipmentParameters , "-REPLAY_LIST ") )
	{
		usNumberUrl = atoi(&pszString[strlen("-REPLAY_LIST ")]);
	}
	else
	{
		usNumberUrl=10;	//valeur par defaut on stocke 10 URL
	}
	return(usNumberUrl);
}

//Start l'enregistrement des URL, ou restart remise à 0 de l'enregistrement
USHORT DevIoAxisHTTPStartListCmd(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	BOOL bFound=FALSE;
	USHORT usCmp;
	if(G_usNbCtxtReplay)
	{
		if(pCtxtDevioReplay)
		{
			for(usCmp=0;usCmp < G_usNbCtxtReplay;usCmp++)
			{
				if(pWriteData->hEquipmentHandle == pCtxtDevioReplay[usCmp].hEquipmentHandle)
				{
					bFound=TRUE;
					break;
				}
			}
		}
	}

	if(!bFound)
	{
		if(G_usNbCtxtReplay==0)
		{
			G_usNbCtxtReplay++;
			pCtxtDevioReplay = (PDEVIO_REPLAY) DevIOMemAlloc(sizeof(DEVIO_REPLAY));
		}
		else
		{
			G_usNbCtxtReplay++;
			pCtxtDevioReplay = (PDEVIO_REPLAY) DevIOMemReAlloc(pCtxtDevioReplay,sizeof(DEVIO_REPLAY)*G_usNbCtxtReplay);			
		}
		usCmp = G_usNbCtxtReplay-1;
		pCtxtDevioReplay[usCmp].usNumberMaxURL = DevIoApiFoundParameterList(pWriteData->aucEquipmentParameters);
		pCtxtDevioReplay[usCmp].pDevioUrl = (PDEVIO_URL) DevIOMemAlloc(sizeof(DEVIO_URL)*pCtxtDevioReplay[usCmp].usNumberMaxURL);

	}
	//remise à 0 de la liste si c un restart
	pCtxtDevioReplay[usCmp].usNumberURL = 0;
	pCtxtDevioReplay[usCmp].bStart = TRUE;



	return(usErreur);
}
//Stop l'enregistrement des URL
USHORT DevIoAxisHTTPStopListCmd(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_NOT_FOUND;
	USHORT usCmp=0;

	if((pCtxtDevioReplay) && (G_usNbCtxtReplay))
	{
		for(usCmp=0;usCmp < G_usNbCtxtReplay;usCmp++)
		{
			if(pWriteData->hEquipmentHandle == pCtxtDevioReplay[usCmp].hEquipmentHandle)
			{
				pCtxtDevioReplay[usCmp].bStart = FALSE;
				usErreur=DEVIO_OK;
				break;		
			}
		}
	}

	return(usErreur);
}
//Envoi des séquences d'URL enregistrer
USHORT DevIoAxisHTTPReplayListCmd(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	BOOL bFound=FALSE;
	USHORT usCmp;
	USHORT usNbUrl;
	DEVIO_CPP_HTTP ctxCppHttp;
	ULONG  ulErreur;
	UINT   uiLenghtResp;

	if(G_usNbCtxtReplay)
	{
		if(pCtxtDevioReplay)
		{
			for(usCmp=0;usCmp < G_usNbCtxtReplay;usCmp++)
			{
				if(pWriteData->hEquipmentHandle == pCtxtDevioReplay[usCmp].hEquipmentHandle)
				{
					bFound=TRUE;
					break;
				}
			}
		}
	}
	if(bFound=TRUE)
	{
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);
		for(usNbUrl=0;usNbUrl < pCtxtDevioReplay[usCmp].usNumberURL;usNbUrl++)
		{
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
									pCtxtDevioReplay[usCmp].pDevioUrl[usNbUrl].aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									0,
									&uiLenghtResp,
									0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);

			if(usErreur)
				break;
		}

	}
	return(usErreur);
}