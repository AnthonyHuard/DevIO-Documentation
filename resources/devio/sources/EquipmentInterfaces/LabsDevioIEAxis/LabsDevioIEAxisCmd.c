//**************************************************************************//
//																			//
// LabsDevioIEAxis.exe														//
//																			//	
//**************************************************************************//
//																			//
// NOM DU FICHIER: LabsDevioIEAxisCmd.c										//
//																			//	
//**************************************************************************//								
//																			//
// COMMENTAIRES:															//
//																			//
// Fichier interfaces API AXIS sous requetes HTTP.							//
//																			//
// Fonction commandes URL par HTTP											//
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

extern VOID DevioAxisAddUrlToList(PSZ pszURL,PDEVIO_SRV_WRITE pWriteData);
//
// Converti le retour Http en retour pour DEVIO
//
USHORT	ConvertHttpRetourToDevio(ULONG ulErreur)
{

/*
200 OK The request has succeeded, but an application error can still occur, which will be returned as an application error code. 
204 No Content The server has fulfilled the request, but there is no new information to send back. 
302 Moved Temporarily The server redirects the request to the URI given in the Location header. 
400 Bad Request The request had bad syntax or was impossible to fulfill. 
401 Unauthorized The request requires user authentication or the authorization has been refused. 
404 Not Found The server has not found anything matching the request. 
409 Conflict The request could not be completed due to a conflict with the current state of the resource. 
500 Internal Error The server encountered an unexpected condition that prevented it from fulfilling the request. 
503 Service Unavailable The server is unable to handle the request due to temporary overload. 
*/
	USHORT usErreur;
	switch(ulErreur)
	{
		case 204:
			usErreur = DEVIO_OK;
		break;
		case 200:
			DevIOScreenMsg(DEVIO_SCR_GREEN,"\nHTTP return:[%d]\n OK The request has succeeded,\n but an application error can still occur,\n which will be returned as an application error code ",ulErreur);
			usErreur = DEVIO_OK;
		break;
		case 12029:
			DevIOScreenMsg(DEVIO_SCR_RED,"\nHTTP return:[%d]",ulErreur);
			usErreur = DEVIO_EQUIPMENT_DISCONNECTION;
		break;
		case 404:
			DevIOScreenMsg(DEVIO_SCR_RED,"\nHTTP return:[%d]\n Not Found The server has not found anything matching the request",ulErreur);
			usErreur = DEVIO_NOT_AVAILABLE;
		break;
		case 302:
			DevIOScreenMsg(DEVIO_SCR_RED,"\nHTTP return:[%d]\n Moved Temporarily The server redirects the request to the URI given in the Location header ",ulErreur);
			usErreur = DEVIO_BUSY;
		break;
		case 400:
			DevIOScreenMsg(DEVIO_SCR_RED,"\nHTTP return:[%d]\nBad Request The request had bad syntax or was impossible to fulfill",ulErreur);
			usErreur = DEVIO_BAD_OBJECT;
		break;
		case 401:
			DevIOScreenMsg(DEVIO_SCR_RED,"\nHTTP return:[%d]\nUnauthorized The request requires user authentication \n or the authorization has been refused",ulErreur);
			usErreur = DEVIO_AUTHENTICATION_FAILURE;
		break;
		case 409:
			DevIOScreenMsg(DEVIO_SCR_RED,"\nHTTP return:[%d]\nConflict The request could not be completed due to a conflict with\n  the current state of the resource",ulErreur);
			usErreur = DEVIO_NOT_READY;
		break;
		case 500:
			DevIOScreenMsg(DEVIO_SCR_RED,"\nHTTP return:[%d]\nInternal Error The server encountered an unexpected condition\n that prevented it from fulfilling the request.",ulErreur);
			usErreur = DEVIO_HARDWARE_FAILURE;
		break;
		case 503:
			DevIOScreenMsg(DEVIO_SCR_RED,"\nHTTP return:[%d]\nService Unavailable The server is unable to handle the request due to temporary overload",ulErreur);
			usErreur = DEVIO_LINE_BUSY;
		break;
		default:
			DevIOScreenMsg(DEVIO_SCR_RED,"\nHTTP return:[%d]",ulErreur);
			usErreur = DEVIO_NO_OK;
		break;
	}
	return(usErreur);
}
//
// RETROUVE LES PARAMETRES EQUIPEMENT
//
VOID DevIoApiFoundParameter(PSZ pszEquipmentParameters,PDEVIO_CPP_HTTP pCtxCppHttp)
{
	PSZ pszString;
	USHORT usNumCam;
	PCHAR pcEspace;
	
	//parametre: -USER
	if(pszString = strstr(pszEquipmentParameters , "-USER ") )
	{
		pcEspace = strchr( &pszString[strlen("-USER ")],' ');
		if(pcEspace)//cas ou ce n'est pas le dernier parametre
		{
			// mettre une fin de chaine
			pcEspace[0] = 0 ;
		}
		// se placer derrière la chaine -USER
		sprintf(pCtxCppHttp->aucUser,"%s",&pszString[strlen("-USER ")]);
		if(pcEspace)
			pcEspace[0] = ' ';
	}
	else
	{
		sprintf(pCtxCppHttp->aucUser,"%s","Anonymous");
	}
	//parametre: -PWD
	if(pszString = strstr(pszEquipmentParameters , "-PWD ") )
	{
		pcEspace = strchr( &pszString[strlen("-PWD ")],' ');
		if(pcEspace)//cas ou ce n'est pas le dernier parametre
		{
			// mettre une fin de chaine
			pcEspace[0] = 0 ;
		}
		// se placer derrière la chaine -USER
		sprintf(pCtxCppHttp->aucPwd,"%s",&pszString[strlen("-PWD ")]);
		if(pcEspace)
			pcEspace[0] = ' ';
	}
	else
	{
		pCtxCppHttp->aucUser[0]=0;
	}
	//parametre: -CAMERA
	if(pszString = strstr(pszEquipmentParameters , "-CAMERA ") )
	{
		usNumCam = atoi(&pszString[strlen("-CAMERA ")]);
		if(usNumCam < 1)
		{
			pCtxCppHttp->aucCamera[0] =0;
			pCtxCppHttp->usNumCam = 0;
		}
		else if( usNumCam > 5)
		{
			pCtxCppHttp->aucCamera[0] =0;
			pCtxCppHttp->usNumCam = 0;
		}
		else
		{
			sprintf(pCtxCppHttp->aucCamera,"&camera=%d",usNumCam);
			pCtxCppHttp->usNumCam = usNumCam;
		}
	}
	else
	{
		pCtxCppHttp->aucCamera[0]=0;
		pCtxCppHttp->usNumCam = 0;
	}
	//parametre: -PORT
	if(pszString = strstr(pszEquipmentParameters , "-PORT") )
	{
		pCtxCppHttp->usPort = atoi(&pszString[strlen("-PORT")+1]);
	}
	else
	{
		pCtxCppHttp->usPort=INTERNET_DEFAULT_HTTP_PORT;
	}

	//parametre: -ACCESS
	if(pszString = strstr(pszEquipmentParameters , "-ACCESS VIEWER") )
	{
		sprintf(pCtxCppHttp->aucParamAccess,"view");
	}
	else if(pszString = strstr(pszEquipmentParameters , "-ACCESS OPERATOR") )
	{
		sprintf(pCtxCppHttp->aucParamAccess,"operator");
	}
	else if(pszString = strstr(pszEquipmentParameters , "-ACCESS ADMINISTRATOR") )
	{
		sprintf(pCtxCppHttp->aucParamAccess,"admin");
	}
	else
	{
		sprintf(pCtxCppHttp->aucParamAccess,"operator");
	}

}


// Cmd Move Down
USHORT DevIoAxisHTTPcmdMoveDown(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;


	if(pWriteData->sObject[0].sValue.b != 0)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		sprintf(aucUrl,"%s%s","axis-cgi/com/ptz.cgi?move=down",ctxCppHttp.aucCamera);

		//Envoi de la requete HTTP	
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);
		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_OK;
	}

	return(usErreur);
}
// Cmd Move Up
USHORT DevIoAxisHTTPcmdMoveUp(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	if(pWriteData->sObject[0].sValue.b != 0)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		sprintf(aucUrl,"%s%s","axis-cgi/com/ptz.cgi?move=up",ctxCppHttp.aucCamera);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_OK;
	}

	return(usErreur);
}
// Cmd Move Left
USHORT DevIoAxisHTTPcmdMoveLeft(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	if(pWriteData->sObject[0].sValue.b != 0)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		sprintf(aucUrl,"%s%s","axis-cgi/com/ptz.cgi?move=left",ctxCppHttp.aucCamera);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_OK;
	}

	return(usErreur);
}
// Cmd Move Right
USHORT DevIoAxisHTTPcmdMoveRight(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	if(pWriteData->sObject[0].sValue.b != 0)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		sprintf(aucUrl,"%s%s","axis-cgi/com/ptz.cgi?move=right",ctxCppHttp.aucCamera);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_OK;
	}

	return(usErreur);
}
// Cmd Move UpLeft
USHORT DevIoAxisHTTPcmdMoveUpLeft(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	if(pWriteData->sObject[0].sValue.b != 0)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		sprintf(aucUrl,"%s%s","axis-cgi/com/ptz.cgi?move=upleft",ctxCppHttp.aucCamera);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_OK;
	}

	return(usErreur);
}
// Cmd Move UpRight
USHORT DevIoAxisHTTPcmdMoveUpRight(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	if(pWriteData->sObject[0].sValue.b != 0)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		sprintf(aucUrl,"%s%s","axis-cgi/com/ptz.cgi?move=upright",ctxCppHttp.aucCamera);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_OK;
	}

	return(usErreur);
}
// Cmd Move DownLeft
USHORT DevIoAxisHTTPcmdMoveDownLeft(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	if(pWriteData->sObject[0].sValue.b != 0)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		sprintf(aucUrl,"%s%s","axis-cgi/com/ptz.cgi?move=downleft",ctxCppHttp.aucCamera);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_OK;
	}

	return(usErreur);
}
// Cmd Move DownRight
USHORT DevIoAxisHTTPcmdMoveDownRight(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;


	if(pWriteData->sObject[0].sValue.b != 0)
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		sprintf(aucUrl,"%s%s","axis-cgi/com/ptz.cgi?move=downright",ctxCppHttp.aucCamera);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_OK;
	}

	return(usErreur);
}
// Cmd Move AZ, EL et ZOOM par rapport à la position de la camera
USHORT DevIoAxisHTTPcmdMoveRel(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	USHORT usCmp;
	UCHAR  aucString[50];
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	sprintf(aucUrl,"%s","axis-cgi/com/ptz.cgi");
	for(usCmp = 0;usCmp < pWriteData->usNumberOfData;usCmp++)
	{
		if((strcmp(pWriteData->sObject[usCmp].aucAddress,"MOVE_REL_PAN")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_FLOAT)				)
		{
			if( (pWriteData->sObject[usCmp].sValue.f >= -360)&&
				(pWriteData->sObject[usCmp].sValue.f <= 360)	)
			{
				if(bFirst)
					sprintf(aucString,"?rpan=%.1f",pWriteData->sObject[usCmp].sValue.f);
				else
					sprintf(aucString,"&rpan=%.1f",pWriteData->sObject[usCmp].sValue.f);
				strcat(aucUrl,aucString);
				bFirst = FALSE;
			}
			else
				pWriteData->sObject[usCmp].usState = DEVIO_BAD_PARAMETERS;

		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"MOVE_REL_TILT")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_FLOAT)			)
		{
			if( (pWriteData->sObject[usCmp].sValue.f >= -360)&&
				(pWriteData->sObject[usCmp].sValue.f <= 360)	)
			{
				if(bFirst)
					sprintf(aucString,"?rtilt=%.1f",pWriteData->sObject[usCmp].sValue.f);
				else
					sprintf(aucString,"&rtilt=%.1f",pWriteData->sObject[usCmp].sValue.f);
				strcat(aucUrl,aucString);
				bFirst = FALSE;
			}
			else
				pWriteData->sObject[usCmp].usState = DEVIO_BAD_PARAMETERS;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"MOVE_REL_ZOOM")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_INT)			)
		{
			if( (pWriteData->sObject[usCmp].sValue.i >= -9999)&&
				(pWriteData->sObject[usCmp].sValue.i <= 9999)	)
			{
				if(bFirst)
					sprintf(aucString,"?rzoom=%d",pWriteData->sObject[usCmp].sValue.i);
				else
					sprintf(aucString,"&rzoom=%d",pWriteData->sObject[usCmp].sValue.i);
				strcat(aucUrl,aucString);		
				bFirst = FALSE;
			}
			else
				pWriteData->sObject[usCmp].usState = DEVIO_BAD_PARAMETERS;
		}
		else if(strcmp(pWriteData->sObject[usCmp].aucAddress,"ROUTE")==0)
		{
			pWriteData->sObject[usCmp].usState = DEVIO_OK;
		}
		else 
		{
			pWriteData->sObject[usCmp].usState = DEVIO_BAD_OBJECT;			
		}

	}
	strcat(aucUrl,ctxCppHttp.aucCamera);

	if(!bFirst)
	{
		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									0,
									&uiLenghtResp,
									0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	

	return(usErreur);
}

// Cmd Move AZ, EL et ZOOM par rapport à la position (0,0)
USHORT DevIoAxisHTTPcmdMovePos(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	USHORT usCmp;
	UCHAR  aucString[50];
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	sprintf(aucUrl,"%s","axis-cgi/com/ptz.cgi");
	for(usCmp = 0;usCmp < pWriteData->usNumberOfData;usCmp++)
	{
		if((strcmp(pWriteData->sObject[usCmp].aucAddress,"MOVE_POS_PAN")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_FLOAT)				)
		{
			if( (pWriteData->sObject[usCmp].sValue.f >= -180)&&
				(pWriteData->sObject[usCmp].sValue.f <= 180)	)
			{
				if(bFirst)
					sprintf(aucString,"?pan=%.1f",pWriteData->sObject[usCmp].sValue.f);
				else
					sprintf(aucString,"&pan=%.1f",pWriteData->sObject[usCmp].sValue.f);
				strcat(aucUrl,aucString);
				bFirst = FALSE;
			}
			else
				pWriteData->sObject[usCmp].usState = DEVIO_BAD_PARAMETERS;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"MOVE_POS_TILT")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_FLOAT)			)
		{
			if( (pWriteData->sObject[usCmp].sValue.f >= -180)&&
				(pWriteData->sObject[usCmp].sValue.f <= 180)	)
			{
				if(bFirst)
					sprintf(aucString,"?tilt=%.1f",pWriteData->sObject[usCmp].sValue.f);
				else
					sprintf(aucString,"&tilt=%.1f",pWriteData->sObject[usCmp].sValue.f);
				strcat(aucUrl,aucString);
				bFirst = FALSE;
			}
			else
				pWriteData->sObject[usCmp].usState = DEVIO_BAD_PARAMETERS;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"MOVE_POS_ZOOM")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_INT)			)
		{
			if( (pWriteData->sObject[usCmp].sValue.i >= 1)&&
				(pWriteData->sObject[usCmp].sValue.i <= 9999)	)
			{
				if(bFirst)
					sprintf(aucString,"?zoom=%d",pWriteData->sObject[usCmp].sValue.i);
				else
					sprintf(aucString,"&zoom=%d",pWriteData->sObject[usCmp].sValue.i);
				strcat(aucUrl,aucString);		
				bFirst = FALSE;
			}
			else
				pWriteData->sObject[usCmp].usState = DEVIO_BAD_PARAMETERS;

		}
		else if(strcmp(pWriteData->sObject[usCmp].aucAddress,"ROUTE")==0)
		{
			pWriteData->sObject[usCmp].usState = DEVIO_OK;
		}
		else 
		{
			pWriteData->sObject[usCmp].usState = DEVIO_BAD_OBJECT;			
		}

	}
	strcat(aucUrl,ctxCppHttp.aucCamera);

	if(!bFirst)
	{
		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									0,
									&uiLenghtResp,
									0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	

	return(usErreur);
}

// Cmd Focus
USHORT DevIoAxisHTTPcmdFocus(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UCHAR  aucString[50];
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	
	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)				
	{	
		if( (pWriteData->sObject[0].sValue.i >= 1)&&
			(pWriteData->sObject[0].sValue.i <= 9999)	)
		{
			sprintf(aucUrl,"%s","axis-cgi/com/ptz.cgi?focus=");
			sprintf(aucString,"%d",pWriteData->sObject[0].sValue.i);
			
			strcat(aucUrl,aucString);
			strcat(aucUrl,ctxCppHttp.aucCamera);
			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);



			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}

	return(usErreur);
}
// Cmd Iris
USHORT DevIoAxisHTTPcmdIris(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UCHAR  aucString[50];
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	
	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)				
	{	
		if( (pWriteData->sObject[0].sValue.i >= 1)&&
			(pWriteData->sObject[0].sValue.i <= 9999)	)
		{
			sprintf(aucUrl,"%s","axis-cgi/com/ptz.cgi?iris=");
			sprintf(aucString,"%d",pWriteData->sObject[0].sValue.i);
			
			strcat(aucUrl,aucString);
			strcat(aucUrl,ctxCppHttp.aucCamera);
			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}

	return(usErreur);
}
// Cmd rFocus
USHORT DevIoAxisHTTPcmdRelFocus(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UCHAR  aucString[50];
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	
	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)				
	{	
		if(	(pWriteData->sObject[0].sValue.i >= -9999)&&
			(pWriteData->sObject[0].sValue.i <= 9999)	)
		{
			sprintf(aucUrl,"%s","axis-cgi/com/ptz.cgi?rfocus=");
			sprintf(aucString,"%d",pWriteData->sObject[0].sValue.i);
			
			strcat(aucUrl,aucString);
			strcat(aucUrl,ctxCppHttp.aucCamera);
			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}

	return(usErreur);
}
// Cmd rIris
USHORT DevIoAxisHTTPcmdRelIris(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UCHAR  aucString[50];
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	
	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)				
	{	
		if(	(pWriteData->sObject[0].sValue.i >= -9999)&&
			(pWriteData->sObject[0].sValue.i <= 9999)	)
		{
			sprintf(aucUrl,"%s","axis-cgi/com/ptz.cgi?riris=");
			sprintf(aucString,"%d",pWriteData->sObject[0].sValue.i);
			
			strcat(aucUrl,aucString);
			strcat(aucUrl,ctxCppHttp.aucCamera);
			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}

	return(usErreur);
}
// Cmd Auto Focus
USHORT DevIoAxisHTTPcmdAutoFocus(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	
	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)				
	{	

		if(pWriteData->sObject[0].sValue.b == FALSE)
			sprintf(aucUrl,"%s","axis-cgi/com/ptz.cgi?autofocus=off");
		else
			sprintf(aucUrl,"%s","axis-cgi/com/ptz.cgi?autofocus=on");
		strcat(aucUrl,ctxCppHttp.aucCamera);
		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									0,
									&uiLenghtResp,
									0);
		
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);

	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}

	return(usErreur);
}
// Cmd Auto Iris
USHORT DevIoAxisHTTPcmdAutoIris(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	
	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)				
	{	

		if(pWriteData->sObject[0].sValue.b == FALSE)
			sprintf(aucUrl,"%s","axis-cgi/com/ptz.cgi?autoiris=off");
		else
			sprintf(aucUrl,"%s","axis-cgi/com/ptz.cgi?autoiris=on");
		strcat(aucUrl,ctxCppHttp.aucCamera);
		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									0,
									&uiLenghtResp,
									0);
	

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}

	return(usErreur);
}

// Cmd Mouvement continu sur axe Az et EL
USHORT DevIoAxisHTTPcmdContinousPanTilt(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	USHORT usCmp;
	UCHAR  aucAZ[50];
	UCHAR  aucEL[50];
	UINT   uiLenghtResp;

	BOOL bFirst = TRUE;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	sprintf(aucAZ,"%d","0");
	sprintf(aucEL,"%d","0");

	sprintf(aucUrl,"%s%s,%s","axis-cgi/com/ptz.cgi?continuouspantiltmove=");
	for(usCmp = 0;usCmp < pWriteData->usNumberOfData;usCmp++)
	{
		if((strcmp(pWriteData->sObject[usCmp].aucAddress,"PAN")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_INT)				)
		{	
			if(	(pWriteData->sObject[usCmp].sValue.i >= -100)&&
				(pWriteData->sObject[usCmp].sValue.i <= 100)	)
				sprintf(aucAZ,"%d",pWriteData->sObject[usCmp].sValue.i);
			else
				pWriteData->sObject[usCmp].usState = DEVIO_BAD_PARAMETERS;
		}		
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"TILT")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_INT)			)
		{
			if(	(pWriteData->sObject[usCmp].sValue.i >= -100)&&
				(pWriteData->sObject[usCmp].sValue.i <= 100)	)
				sprintf(aucEL,"%d",pWriteData->sObject[usCmp].sValue.i);
			else
				pWriteData->sObject[usCmp].usState = DEVIO_BAD_PARAMETERS;
		}
		else if(strcmp(pWriteData->sObject[usCmp].aucAddress,"ROUTE")==0)
		{
			pWriteData->sObject[usCmp].usState = DEVIO_OK;
		}
		else
		{
			pWriteData->sObject[usCmp].usState = DEVIO_BAD_OBJECT;
		}
		
	}
	sprintf(aucUrl,"%s%s,%s","axis-cgi/com/ptz.cgi?continuouspantiltmove=",
								aucAZ,
								aucEL);		
	strcat(aucUrl,ctxCppHttp.aucCamera);
	//Envoi de la requete HTTP
	ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									0,
									&uiLenghtResp,
									0);

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
	//convertion en code DEVIO
	usErreur = ConvertHttpRetourToDevio(ulErreur);
	if(!usErreur)
		DevioAxisAddUrlToList(aucUrl,pWriteData);

	return(usErreur);
}

// Cmd setserverpresetno
USHORT DevIoAxisHTTPcmdSavPosNum(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	
	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)				
	{			
		sprintf(aucUrl,"axis-cgi/com/ptz.cgi?setserverpresetno=%d",
								pWriteData->sObject[0].sValue.i);
		
		strcat(aucUrl,ctxCppHttp.aucCamera);
		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									0,
									&uiLenghtResp,
									0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}

	return(usErreur);
}
// Cmd removeserverpresetno
USHORT DevIoAxisHTTPcmdRazPosNum(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	
	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)				
	{			
		sprintf(aucUrl,"axis-cgi/com/ptz.cgi?removeserverpresetno=%d",
								pWriteData->sObject[0].sValue.i);
		
		strcat(aucUrl,ctxCppHttp.aucCamera);
		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									0,
									&uiLenghtResp,
									0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}

	return(usErreur);
}
// Cmd gotoserverpresetno
USHORT DevIoAxisHTTPcmdGoToPosNum(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	
	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)				
	{			
		sprintf(aucUrl,"axis-cgi/com/ptz.cgi?gotoserverpresetno=%d",
								pWriteData->sObject[0].sValue.i);
		
		strcat(aucUrl,ctxCppHttp.aucCamera);
		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									0,
									&uiLenghtResp,
									0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}

	return(usErreur);
}

// Cmd speed
USHORT DevIoAxisHTTPcmdSpeed(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	
	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)				
	{
		
		if(	(pWriteData->sObject[0].sValue.i >= 1)&&
			(pWriteData->sObject[0].sValue.i <= 100)	)
		{
			sprintf(aucUrl,"axis-cgi/com/ptz.cgi?speed=%d",
									pWriteData->sObject[0].sValue.i);
			
			strcat(aucUrl,ctxCppHttp.aucCamera);
			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}

	return(usErreur);
}

//
//	helpers pour l'affectation du resultat de la lecture de la vitesse.
//
VOID DevioFoundValueSpeed(PDEVIO_SRV_READ pReadData,PSZ pszResponse,UINT uiLenght)
{
	PSZ pszString;

	if(pReadData->sObject[0].usType == DEVIO_DATA_INT)
	{
		pszString = strstr(pszResponse,"speed=");
		if(pszString)
		{
			pReadData->sObject[0].sValue.i = atoi(&pszString[strlen("speed=")]);
			pReadData->sObject[0].usState = DEVIO_OK;
		}
		else
		{
			pReadData->sObject[0].usState = DEVIO_NO_DATA;
		}
	}
	else
	{
		pReadData->sObject[0].usState = DEVIO_BAD_CONFIG;
	}
}
// Read speed
USHORT DevIoAxisHTTPReadSpeed(PDEVIO_SRV_READ pReadData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	BOOL bFirst = TRUE;
	INT  iNumberofData=0;
	UCHAR aucResp[1024];
	UINT  uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pReadData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pReadData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pReadData->aucEquipmentParameters,&ctxCppHttp);

	sprintf(aucUrl,"axis-cgi/com/ptz.cgi?query=speed%s",ctxCppHttp.aucCamera);

	//Envoi de la requete HTTP
	ulErreur = AxisSendHTTPRequest(pReadData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									aucResp,
									&uiLenghtResp,
									1024);

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
	//convertion en code DEVIO
	usErreur = ConvertHttpRetourToDevio(ulErreur);
	if(usErreur  == DEVIO_OK)
	{
		//DevioFoundValueIO(pReadData,aucResp,uiLenghtResp);
		DevioFoundValueSpeed(pReadData,aucResp,uiLenghtResp);
	}

	return(usErreur);
}
VOID DevioFoundValueParamList(PDEVIO_SRV_READ pReadData,PSZ pszResponse,UINT uiLenght,DEVIO_CPP_HTTP ctxCppHttp)
{
	PSZ pszdiese,pszFound,pszfin,pszValue;
	USHORT usCmp;
	UCHAR			aucAddress[DEVIO_LEN_ADDRESS+1];
	USHORT usNbChar;
	USHORT usNbCharMax;
	USHORT ausValue[200];


	for(usCmp=0;usCmp<pReadData->usNumberOfData;usCmp++)
	{
		
		sprintf(aucAddress,"%s=",pReadData->sObject[usCmp].aucAddress);
		pszdiese = strchr(aucAddress,'#');
		if(pszdiese)
			pszdiese[0] = 0x30+	ctxCppHttp.usNumCam;

		pszFound = strstr(pszResponse,aucAddress) ;
		if(pszFound)
		{
			pszfin = strchr(pszFound,0x0A);
			if(pszfin)
				pszfin[0]=0;

			pszValue = &pszFound[strlen(aucAddress)];
			//par default valeur OK
			pReadData->sObject[usCmp].usState = DEVIO_OK;
			switch(pReadData->sObject[usCmp].usType)
			{
				case DEVIO_DATA_STRING:
					memset(ausValue,0,200);
					usNbCharMax = (USHORT) min((pReadData->sObject[usCmp].sValue.sBuffer.usLengthMax / 2),(USHORT) strlen(pszValue));
					for(usNbChar=0; usNbChar < usNbCharMax;usNbChar++)
					{
						ausValue[usNbChar] = (USHORT) pszValue[usNbChar];
					}
					pReadData->sObject[usCmp].sValue.sBuffer.usLength = usNbCharMax*2;
					memcpy(pReadData->sObject[usCmp].sValue.sBuffer.pvData,ausValue,pReadData->sObject[usCmp].sValue.sBuffer.usLength);
				break;
				case DEVIO_DATA_INT:
					pReadData->sObject[usCmp].sValue.i = atoi(pszValue);
					
				break;
				case DEVIO_DATA_BOOL:

					if((strcmp(pszValue,"yes")==0)||
					   (strcmp(pszValue,"on")==0)	)
					{
						pReadData->sObject[usCmp].sValue.b = TRUE;
					}
					else if((strcmp(pszValue,"no")==0)||
							(strcmp(pszValue,"off")==0)	)
					{
						pReadData->sObject[usCmp].sValue.b = FALSE;
					}
					else
					{
						pReadData->sObject[usCmp].usState = DEVIO_BAD_OBJECT;
					}

				break;
				default:
					pReadData->sObject[usCmp].usState = DEVIO_BAD_CONFIG;
				break;
			}
			if(pszfin)
				pszfin[0]=0x0A;
		}
		else
		{
			pReadData->sObject[usCmp].usState = DEVIO_NOT_FOUND;

		}
	
	}
}
// Read parameter list
USHORT DevIOAxisHTTPReadParamList(PDEVIO_SRV_READ pReadData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	BOOL bFirst = TRUE;
	INT  iNumberofData=0;
	UCHAR aucResp[64000];
	UINT  uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pReadData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pReadData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pReadData->aucEquipmentParameters,&ctxCppHttp);

	if(pReadData->usNumberOfData)
	{
		sprintf(aucUrl,"axis-cgi/%s/param.cgi?action=list",ctxCppHttp.aucParamAccess);
		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pReadData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										aucResp,
										&uiLenghtResp,
										64000);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(usErreur  == DEVIO_OK)
		{
			DevioFoundValueParamList(pReadData,aucResp,uiLenghtResp,ctxCppHttp);		
		}
	}

	
	return(usErreur);
}
//
//	helpers pour l'affectation du resultat de la lecture de la position de la camera.
//
VOID DevioFoundValuePosition(PDEVIO_SRV_READ pReadData,PSZ pszResponse,UINT uiLenght)
{
	USHORT usCmp;
	PSZ pszString;
	
	for(usCmp = 0;usCmp < pReadData->usNumberOfData;usCmp++)
	{
		if(	(pReadData->sObject[usCmp].usType == DEVIO_DATA_FLOAT )&&
		    (strcmp(pReadData->sObject[usCmp].aucAddress,"PAN")==0)	)
		{
			pszString = strstr(pszResponse,"pan=");
			if(pszString)
			{
				pReadData->sObject[usCmp].sValue.f = (FLOAT) atof(&pszString[strlen("pan=")]);
				pReadData->sObject[usCmp].usState = DEVIO_OK;
			}
			else
			{
				pReadData->sObject[usCmp].usState = DEVIO_NO_DATA;
			}
		}
		else if((pReadData->sObject[usCmp].usType == DEVIO_DATA_FLOAT)&&
				(strcmp(pReadData->sObject[usCmp].aucAddress,"TILT")==0)	)
		{
			pszString = strstr(pszResponse,"tilt=");
			if(pszString)
			{
				pReadData->sObject[usCmp].sValue.f = (FLOAT) atof(&pszString[strlen("tilt=")]);
				pReadData->sObject[usCmp].usState = DEVIO_OK;
			}
			else
			{
				pReadData->sObject[usCmp].usState = DEVIO_NO_DATA;
			}
		}
		else if((pReadData->sObject[usCmp].usType == DEVIO_DATA_INT)&&
				(strcmp(pReadData->sObject[usCmp].aucAddress,"ZOOM")==0)	)
		{
			pszString = strstr(pszResponse,"zoom=");
			if(pszString)
			{
				pReadData->sObject[usCmp].sValue.i = atoi(&pszString[strlen("zoom=")]);
				pReadData->sObject[usCmp].usState = DEVIO_OK;
			}
			else
			{
				pReadData->sObject[usCmp].usState = DEVIO_NO_DATA;
			}
		}
		else if((pReadData->sObject[usCmp].usType == DEVIO_DATA_INT)&&
				(strcmp(pReadData->sObject[usCmp].aucAddress,"IRIS")==0)	)
		{
			pszString = strstr(pszResponse,"iris=");
			if(pszString)
			{
				pReadData->sObject[usCmp].sValue.i = atoi(&pszString[strlen("iris=")]);
				pReadData->sObject[usCmp].usState = DEVIO_OK;
			}
			else
			{
				pReadData->sObject[usCmp].usState = DEVIO_NO_DATA;
			}
		}
		else if((pReadData->sObject[usCmp].usType == DEVIO_DATA_BOOL)&&
				(strcmp(pReadData->sObject[usCmp].aucAddress,"AUTOFOCUS")==0)	)
		{
			pszString = strstr(pszResponse,"autofocus=");
			if(pszString)
			{
				if( pszString[strlen("autofocus=")]== 'o')
					pReadData->sObject[usCmp].sValue.b = TRUE;
				else
					pReadData->sObject[usCmp].sValue.b = FALSE;
				pReadData->sObject[usCmp].usState = DEVIO_OK;
			}
			else
			{
				pReadData->sObject[usCmp].usState = DEVIO_NO_DATA;
			}
		}
		else if((pReadData->sObject[usCmp].usType == DEVIO_DATA_BOOL)&&
				(strcmp(pReadData->sObject[usCmp].aucAddress,"AUTOIRIS")==0)	)
		{
			pszString = strstr(pszResponse,"autoiris=");
			if(pszString)
			{
				if( pszString[strlen("autoiris=")]== 'o')
					pReadData->sObject[usCmp].sValue.b = TRUE;
				else
					pReadData->sObject[usCmp].sValue.b = FALSE;
				pReadData->sObject[usCmp].usState = DEVIO_OK;
			}
			else
			{
				pReadData->sObject[usCmp].usState = DEVIO_NO_DATA;
			}
		}
		else
		{
			pReadData->sObject[0].usState = DEVIO_BAD_OBJECT;
		}
	}
}
// Read Position
USHORT DevIoAxisHTTPReadPosition(PDEVIO_SRV_READ pReadData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	BOOL bFirst = TRUE;
	INT  iNumberofData=0;
	UCHAR aucResp[1024];
	UINT  uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pReadData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pReadData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pReadData->aucEquipmentParameters,&ctxCppHttp);

	sprintf(aucUrl,"axis-cgi/com/ptz.cgi?query=position%s",ctxCppHttp.aucCamera);
	//Envoi de la requete HTTP
	ulErreur = AxisSendHTTPRequest(pReadData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									aucResp,
									&uiLenghtResp,
									1024);

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
	//convertion en code DEVIO
	usErreur = ConvertHttpRetourToDevio(ulErreur);
	if(usErreur  == DEVIO_OK)
	{
		DevioFoundValuePosition(pReadData,aucResp,uiLenghtResp);		
	}

	return(usErreur);
}
// Read Presetposcam
USHORT DevIoAxisHTTPReadPresetposcam(PDEVIO_SRV_READ pReadData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	BOOL bFirst = TRUE;
	INT  iNumberofData=0;
	UCHAR aucResp[1024];
	UINT  uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pReadData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pReadData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pReadData->aucEquipmentParameters,&ctxCppHttp);

	sprintf(aucUrl,"axis-cgi/com/ptzadmin.cgi?query=presetposcam%s",ctxCppHttp.aucCamera);
	//Envoi de la requete HTTP
	ulErreur = AxisSendHTTPRequest(pReadData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									aucResp,
									&uiLenghtResp,
									1024);

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
	//convertion en code DEVIO
	usErreur = ConvertHttpRetourToDevio(ulErreur);
	if(usErreur  = DEVIO_OK)
	{
		//DevioFoundValueIO(pReadData,aucResp,uiLenghtResp);		
	}
	return(usErreur);
}

// Cmd setserverpresetname
USHORT DevIoAxisHTTPcmdSavPosName(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UCHAR  aucName[31];
	USHORT ausName[31];
	USHORT usNbChar;	
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	
	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
	    memset(aucName,'\0',31);
		
		memcpy(	ausName,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
			    pWriteData->sObject[0].sValue.sBuffer.usLength);

		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucName[usNbChar] = (CHAR) ausName[usNbChar];							 
		}

		sprintf(aucUrl,"axis-cgi/com/ptz.cgi?setserverpresetname=%s",
								aucName);
		
		strcat(aucUrl,ctxCppHttp.aucCamera);
		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									0,
									&uiLenghtResp,
									0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}
	return(usErreur);
}
// Cmd removeserverpresetname
USHORT DevIoAxisHTTPcmdRazPosName(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UCHAR  aucName[31];
	USHORT ausName[31];
	USHORT usNbChar;	
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	
	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
	    memset(aucName,'\0',31);
		
		memcpy(	ausName,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
			    pWriteData->sObject[0].sValue.sBuffer.usLength);

		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucName[usNbChar] = (CHAR) ausName[usNbChar];							 
		}

		sprintf(aucUrl,"axis-cgi/com/ptz.cgi?removeserverpresetname=%s",
								aucName);
		
		strcat(aucUrl,ctxCppHttp.aucCamera);
		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									0,
									&uiLenghtResp,
									0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}

	return(usErreur);
}
// Cmd gotoserverpresetname
USHORT DevIoAxisHTTPcmdGoToPosName(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UCHAR  aucName[31];
	USHORT ausName[31];
	USHORT usNbChar;	
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	
	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
	    memset(aucName,'\0',31);
		
		memcpy(	ausName,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
			    pWriteData->sObject[0].sValue.sBuffer.usLength);

		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucName[usNbChar] = (CHAR) ausName[usNbChar];							 
		}

		sprintf(aucUrl,"axis-cgi/com/ptz.cgi?gotoserverpresetname=%s",
								aucName);
		
		strcat(aucUrl,ctxCppHttp.aucCamera);
		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									0,
									&uiLenghtResp,
									0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}

	return(usErreur);
}

// ParamBandwith
USHORT DevioAxisHTTPparamBandwith(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		sprintf(aucUrl,"%s%s","axis-cgi/operator/param.cgi?action=update&Bandwidth.Limit=",aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}

// DevioAxisHTTPparamImageColorEnable
USHORT DevioAxisHTTPparamImageColorEnable(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"yes");
		else
			sprintf(aucParam,"no");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Appearance.ColorEnabled=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageCompression
USHORT DevioAxisHTTPparamImageCompression(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		if( (pWriteData->sObject[0].sValue.i >= 0)&&
				(pWriteData->sObject[0].sValue.i <= 100)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Appearance.Compression=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
				
		}
		else
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}

// DevioAxisHTTPparamImageResolution
USHORT DevioAxisHTTPparamImageResolution(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Appearance.Resolution=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageRotation
USHORT DevioAxisHTTPparamImageRotation(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		if( (strcmp(aucParam,"0")==0)||
			(strcmp(aucParam,"90")==0)||
			(strcmp(aucParam,"180")==0)||
			(strcmp(aucParam,"270")==0)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Appearance.Rotation=%s",ctxCppHttp.usNumCam,aucParam);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}

// DevioAxisHTTPparamImageSquarePixelEnabled
USHORT DevioAxisHTTPparamImageSquarePixelEnabled(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"yes");
		else
			sprintf(aucParam,"no");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Appearance.SquarePixelEnabled=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}

// DevioAxisHTTPparamImageMPEGProfileLevel
USHORT DevioAxisHTTPparamImageMPEGProfileLevel(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		if( (pWriteData->sObject[0].sValue.i >= 1)&&
				(pWriteData->sObject[0].sValue.i <= 253)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.MPEG.ProfileLevel=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
				
		}
		else
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageMPEGVideoObjectType
USHORT DevioAxisHTTPparamImageMPEGVideoObjectType(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		if( (strcmp(aucParam,"advanced_simple")==0)||
			(strcmp(aucParam,"simple")==0)||
			(strcmp(aucParam,"core")==0)||
			(strcmp(aucParam,"main")==0)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.MPEG.VideoObjectType=%s",ctxCppHttp.usNumCam,aucParam);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageMPEGConfigHeaderInterval
USHORT DevioAxisHTTPparamImageMPEGConfigHeaderInterval(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.MPEG.ConfigHeaderInterval=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
				
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}
	return(usErreur);

}
// DevioAxisHTTPparamImageMPEGICount
USHORT DevioAxisHTTPparamImageMPEGICount(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);
		if(pWriteData->sObject[0].sValue.i >= 1)
		{
			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.MPEG.ICount=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}
	return(usErreur);

}
// DevioAxisHTTPparamImageMPEGPCount
USHORT DevioAxisHTTPparamImageMPEGPCount(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);
		if(pWriteData->sObject[0].sValue.i >= 0)
		{
			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.MPEG.PCount=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}
	return(usErreur);

}
// DevioAxisHTTPparamImageMPEGBCount
USHORT DevioAxisHTTPparamImageMPEGBCount(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);
		if((pWriteData->sObject[0].sValue.i >= 0)&&
		   (pWriteData->sObject[0].sValue.i <= 10)	)
		{
			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.MPEG.BCount=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}
	return(usErreur);

}
// DevioAxisHTTPparamImageMPEGResyncMarkerEnabled
USHORT DevioAxisHTTPparamImageMPEGResyncMarkerEnabled(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"yes");
		else
			sprintf(aucParam,"no");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.MPEG.ResyncMarkerEnabled=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}


// DevioAxisHTTPparamImageMPEGUserDataEnabled
USHORT DevioAxisHTTPparamImageMPEGUserDataEnabled(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"yes");
		else
			sprintf(aucParam,"no");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.MPEG.UserDataEnabled=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}

// DevioAxisHTTPparamImageMPEGCyclicIblockRefresh
USHORT DevioAxisHTTPparamImageMPEGCyclicIblockRefresh(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"yes");
		else
			sprintf(aucParam,"no");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.MPEG.CyclicIBlockRefresh=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}

// DevioAxisHTTPparamImageOverlayEnabled
USHORT DevioAxisHTTPparamImageOverlayEnabled(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"yes");
		else
			sprintf(aucParam,"no");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Overlay.Enabled=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageOverlayXPOS
USHORT DevioAxisHTTPparamImageOverlayXPOS(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);
		if(pWriteData->sObject[0].sValue.i >= 0)
		{
			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Overlay.XPos=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}
	return(usErreur);
}
// DevioAxisHTTPparamImageOverlayYPOS
USHORT DevioAxisHTTPparamImageOverlayYPOS(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);
		if(pWriteData->sObject[0].sValue.i >= 0)
		{
			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Overlay.YPos=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}
	return(usErreur);
}

// DevioAxisHTTPparamImageRateControlMode
USHORT DevioAxisHTTPparamImageRateControlMode(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		if( (strcmp(aucParam,"vbr")==0)||
			(strcmp(aucParam,"cbr")==0)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.RateControl.Mode=%s",ctxCppHttp.usNumCam,aucParam);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageRateControlPriority
USHORT DevioAxisHTTPparamImageRateControlPriority(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		if( (strcmp(aucParam,"none")==0)||
			(strcmp(aucParam,"framerate")==0)||
			(strcmp(aucParam,"quality")==0)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.RateControl.Priority=%s",ctxCppHttp.usNumCam,aucParam);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageRateControlTargetBitRate
USHORT DevioAxisHTTPparamImageRateControlTargetBitRate(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		if( (pWriteData->sObject[0].sValue.i >= 0)&&
				(pWriteData->sObject[0].sValue.i <= 10000)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.RateControl.TargetBitrate=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
				
		}
		else
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageRateControlMaxFPS
USHORT DevioAxisHTTPparamImageRateControlMaxFPS(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		if( (pWriteData->sObject[0].sValue.i >= 1)&&
				(pWriteData->sObject[0].sValue.i <= 240)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.RateControl.MaxFPS=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
				
		}
		else
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}

// DevioAxisHTTPparamImageRateControlMinFPS
USHORT DevioAxisHTTPparamImageRateControlMinFPS(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		if( (pWriteData->sObject[0].sValue.i >= 1)&&
				(pWriteData->sObject[0].sValue.i <= 240)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.RateControl.MinFPS=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
				
		}
		else
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageRateControlMaxCompression
USHORT DevioAxisHTTPparamImageRateControlMaxCompression(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		if( (pWriteData->sObject[0].sValue.i >= 0)&&
				(pWriteData->sObject[0].sValue.i <= 100)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.RateControl.MaxCompression=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
				
		}
		else
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageRateControlMinCompression
USHORT DevioAxisHTTPparamImageRateControlMinCompression(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		if( (pWriteData->sObject[0].sValue.i >= 0)&&
				(pWriteData->sObject[0].sValue.i <= 100)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.RateControl.MinCompression=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
				
		}
		else
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageRateControlMaxBitrate
USHORT DevioAxisHTTPparamImageRateControlMaxBitrate(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		if( (pWriteData->sObject[0].sValue.i >= 0)&&
				(pWriteData->sObject[0].sValue.i <= 10000)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.RateControl.MaxBitrate=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
				
		}
		else
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}

// DevioAxisHTTPparamImageStreamDuration
USHORT DevioAxisHTTPparamImageStreamDuration(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		if(pWriteData->sObject[0].sValue.i >= 0)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Stream.duration=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
				
		}
		else
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageStreamFPS
USHORT DevioAxisHTTPparamImageStreamFPS(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		if(pWriteData->sObject[0].sValue.i >= 0)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Stream.FPS=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
				
		}
		else
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageStreamNbrOfFrames
USHORT DevioAxisHTTPparamImageStreamNbrOfFrames(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		if(pWriteData->sObject[0].sValue.i >= 0)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Stream.NbrOfFrames=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
				
		}
		else
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageTextBGColor
USHORT DevioAxisHTTPparamImageTextBGColor(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		if( (strcmp(aucParam,"white")==0)||
			(strcmp(aucParam,"black")==0)||
			(strcmp(aucParam,"semitransparent")==0)||
			(strcmp(aucParam,"transparent")==0)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Text.BGColor=%s",ctxCppHttp.usNumCam,aucParam);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageTextClockEnabled
USHORT DevioAxisHTTPparamImageTextClockEnabled(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"yes");
		else
			sprintf(aucParam,"no");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Text.ClockEnabled=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageTextDateEnabled
USHORT DevioAxisHTTPparamImageTextDateEnabled(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"yes");
		else
			sprintf(aucParam,"no");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Text.DateEnabled=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageTextEnabled
USHORT DevioAxisHTTPparamImageTextEnabled(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"yes");
		else
			sprintf(aucParam,"no");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Text.TextEnabled=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageTextColor
USHORT DevioAxisHTTPparamImageTextColor(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		if( (strcmp(aucParam,"white")==0)||
			(strcmp(aucParam,"black")==0)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Text.Color=%s",ctxCppHttp.usNumCam,aucParam);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageTextPosition
USHORT DevioAxisHTTPparamImageTextPosition(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		if( (strcmp(aucParam,"top")==0)||
			(strcmp(aucParam,"bottom")==0)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Text.Position=%s",ctxCppHttp.usNumCam,aucParam);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageTextString
USHORT DevioAxisHTTPparamImageTextString(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.Text.String=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageTriggerDataUserTriggers
USHORT DevioAxisHTTPparamImageTriggerDataUserTriggers(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.TriggerData.UserTriggers=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
	
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageTriggerDataIOEnabled
USHORT DevioAxisHTTPparamImageTriggerDataIOEnabled(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"yes");
		else
			sprintf(aucParam,"no");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.TriggerData.IOEnabled=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageTriggerDataMotionDetectionEnabled
USHORT DevioAxisHTTPparamImageTriggerDataMotionDetectionEnabled(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"yes");
		else
			sprintf(aucParam,"no");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.TriggerData.MotionDetectionEnabled=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageTriggerDataMotionLevelEnabled
USHORT DevioAxisHTTPparamImageTriggerDataMotionLevelEnabled(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"yes");
		else
			sprintf(aucParam,"no");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.TriggerData.MotionLevelEnabled=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageTriggerDataVideoLossEnabled
USHORT DevioAxisHTTPparamImageTriggerDataVideoLossEnabled(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"yes");
		else
			sprintf(aucParam,"no");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&Image.I%d.TriggerData.VideoLossEnabled=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}


// DevioAxisHTTPparamImageSourceName
USHORT DevioAxisHTTPparamImageSourceName(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Name=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}

// DevioAxisHTTPparamImageSourceDayNight
USHORT DevioAxisHTTPparamImageSourceDayNight(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		if( (strcmp(aucParam,"yes")==0)||
			(strcmp(aucParam,"no")==0)||
			(strcmp(aucParam,"auto")==0)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.DayNight=%s",ctxCppHttp.usNumCam,aucParam);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}

// DevioAxisHTTPparamImageSourceDCIris
USHORT DevioAxisHTTPparamImageSourceDCIris(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"yes");
		else
			sprintf(aucParam,"no");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.DCIris.Enabled=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageSensorAFlowSensitivity
USHORT DevioAxisHTTPparamImageSensorAFlowSensitivity(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"on");
		else
			sprintf(aucParam,"off");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.AFlowSensitivity=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageSensorAutoSlowShutter
USHORT DevioAxisHTTPparamImageSensorAutoSlowShutter(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"on");
		else
			sprintf(aucParam,"off");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.AutoSlowShutter=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageSensorBackLight
USHORT DevioAxisHTTPparamImageSensorBackLight(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"on");
		else
			sprintf(aucParam,"off");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.BackLight=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageSensorBackLightCompensation
USHORT DevioAxisHTTPparamImageSensorBackLightCompensation(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"yes");
		else
			sprintf(aucParam,"no");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.BacklightCompensasion=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageSensorBrightness
USHORT DevioAxisHTTPparamImageSensorBrightness(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);
		if((pWriteData->sObject[0].sValue.i >= 0)&&
		   (pWriteData->sObject[0].sValue.i <= 100)	)
		{
			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.Brightness=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}
	return(usErreur);

}
// DevioAxisHTTPparamImageSensorColorLevel
USHORT DevioAxisHTTPparamImageSensorColorLevel(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);
		if((pWriteData->sObject[0].sValue.i >= 0)&&
		   (pWriteData->sObject[0].sValue.i <= 100)	)
		{
			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.ColorLevel=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}
	return(usErreur);

}
// DevioAxisHTTPparamImageSensorContrast
USHORT DevioAxisHTTPparamImageSensorContrast(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);
		if((pWriteData->sObject[0].sValue.i >= 0)&&
		   (pWriteData->sObject[0].sValue.i <= 100)	)
		{
			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.Contrast=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}
	return(usErreur);

}
// DevioAxisHTTPparamImageSensorExposure
USHORT DevioAxisHTTPparamImageSensorExposure(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		if( (strcmp(aucParam,"flickerfree60")==0)||
			(strcmp(aucParam,"flickerfree50")==0)||
			(strcmp(aucParam,"hold")==0)||
			(strcmp(aucParam,"auto")==0)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.Exposure=%s",ctxCppHttp.usNumCam,aucParam);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageSensorExposurePriority
USHORT DevioAxisHTTPparamImageSensorExposurePriority(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		if( (strcmp(aucParam,"50")==0)||
			(strcmp(aucParam,"100")==0)||
			(strcmp(aucParam,"0")==0)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.ExposurePriority=%s",ctxCppHttp.usNumCam,aucParam);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageSensorExposureWindow
USHORT DevioAxisHTTPparamImageSensorExposureWindow(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		if( (strcmp(aucParam,"full")==0)||
			(strcmp(aucParam,"center")==0)||
			(strcmp(aucParam,"upper")==0)||
			(strcmp(aucParam,"lower")==0)||
			(strcmp(aucParam,"left")==0)||
			(strcmp(aucParam,"right")==0)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.ExposureWindow=%s",ctxCppHttp.usNumCam,aucParam);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}

// DevioAxisHTTPparamImageSensorGainThreshold
USHORT DevioAxisHTTPparamImageSensorGainThreshold(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);
		if((pWriteData->sObject[0].sValue.i >= 0)&&
		   (pWriteData->sObject[0].sValue.i <= 100)	)
		{
			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.GainThreshold=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}
	return(usErreur);

}
// DevioAxisHTTPparamImageSensorMaxGain
USHORT DevioAxisHTTPparamImageSensorMaxGain(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);
		if((pWriteData->sObject[0].sValue.i >= 0)&&
		   (pWriteData->sObject[0].sValue.i <= 100)	)
		{
			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.MaxGain=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}
	return(usErreur);

}
// DevioAxisHTTPparamImageSensorMaxExposureTime
USHORT DevioAxisHTTPparamImageSensorMaxExposureTime(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);
		if((pWriteData->sObject[0].sValue.i >= -60)&&
		   (pWriteData->sObject[0].sValue.i <= 2000000)	)
		{
			
			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.MaxExposureTime=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}
	return(usErreur);

}

// DevioAxisHTTPparamImageSensorNightVision
USHORT DevioAxisHTTPparamImageSensorNightVision(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		if( (strcmp(aucParam,"auto")==0)||
			(strcmp(aucParam,"on")==0)||
			(strcmp(aucParam,"off")==0)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.NightVision=%s",ctxCppHttp.usNumCam,aucParam);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageSensorNoiseReduction
USHORT DevioAxisHTTPparamImageSensorNoiseReduction(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		if( (strcmp(aucParam,"off")==0)||
			(strcmp(aucParam,"low")==0)||
			(strcmp(aucParam,"high")==0)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.NoiseREduction=%s",ctxCppHttp.usNumCam,aucParam);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}

// DevioAxisHTTPparamImageSensorSharpness
USHORT DevioAxisHTTPparamImageSensorSharpness(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);
			
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.Sharpness=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}
	return(usErreur);

}

// DevioAxisHTTPparamImageSensorShutter
USHORT DevioAxisHTTPparamImageSensorShutter(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_INT)	
	{		
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);
			
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.Shutter=%d",ctxCppHttp.usNumCam,pWriteData->sObject[0].sValue.i);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}
	return(usErreur);

}
// DevioAxisHTTPparamImageSensorStabilizer
USHORT DevioAxisHTTPparamImageSensorStabilizer(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	UCHAR  aucParam[20];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_BOOL)	
	{		
		if(pWriteData->sObject[0].sValue.b != 0)
			sprintf(aucParam,"on");
		else
			sprintf(aucParam,"off");

		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		
		sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.Stabilizer=%s",ctxCppHttp.usNumCam,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
										aucUrl,
										ctxCppHttp.aucPwd,
										ctxCppHttp.aucUser,
										ctxCppHttp.usPort,
										0,
										&uiLenghtResp,
										0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
// DevioAxisHTTPparamImageSensorWhiteBalance
USHORT DevioAxisHTTPparamImageSensorWhiteBalance(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		if( (strcmp(aucParam,"auto")==0)||
			(strcmp(aucParam,"hold")==0)||
			(strcmp(aucParam,"fixed_outdoor")==0)||
			(strcmp(aucParam,"fixed_outdoor1")==0)||
			(strcmp(aucParam,"fixed_outdoor2")==0)||
			(strcmp(aucParam,"fixed_indoor")==0)||
			(strcmp(aucParam,"fixed_fluor")==0)||
			(strcmp(aucParam,"fixed_fluor1")==0)||
			(strcmp(aucParam,"fixed_fluor2")==0)	)
		{
			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

			sprintf(aucUrl,"axis-cgi/operator/param.cgi?action=update&ImageSource.I%d.Sensor.WhiteBalance=%s",ctxCppHttp.usNumCam,aucParam);

			//Envoi de la requete HTTP
			ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

			//convertion en code DEVIO
			usErreur = ConvertHttpRetourToDevio(ulErreur);
			if(!usErreur)
				DevioAxisAddUrlToList(aucUrl,pWriteData);
		}
		else
		{
			pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
		}
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}

// DevioAxisHTTPFreeParam
USHORT DevioAxisHTTPFreeParam(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];
	PSZ pszdiese;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	if(pWriteData->sObject[0].usType == DEVIO_DATA_STRING)	
	{		
		
		memset(aucParam,'\0',500);
	
		memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
		for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
		{
			aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
		}
		
		//retrouve les parametres et les formate pour l'envoi de l'URL
		DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

		//si on trouve un diese c un parametre ki s'applique à un flux vidéo on choisi le flux
		pszdiese = strchr(aucParam,'#');
		if(pszdiese)
			pszdiese[0] = 0x30+	ctxCppHttp.usNumCam;


		sprintf(aucUrl,"axis-cgi/%s/param.cgi?action=update&%s",ctxCppHttp.aucParamAccess,aucParam);

		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);
	
	}
	else
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;
	}


	return(usErreur);
}
BOOL	DevioAxisHTTPIsInMinMax(INT iValue,PSZ pszParameter)
{
	BOOL bRet=FALSE;
	INT iMin,iMax;
	BOOL bMinOK=FALSE;
	BOOL bMaxOK=FALSE;
	PSZ pszString;

	if(pszString = strstr(pszParameter , "MIN ") )
	{
		iMin = atoi(&pszString[strlen("MIN ")]);
		if(iValue >= iMin)
			bMinOK = TRUE;

	}
	else
	{
		bMinOK = TRUE;
	}
	
	if(pszString = strstr(pszParameter , "MAX ") )
	{
		iMax = atoi(&pszString[strlen("MAX ")]);
		if(iValue <= iMax)
			bMaxOK = TRUE;
	}
	else
	{
		bMaxOK = TRUE;
	}

	if((bMinOK)&&(bMaxOK))
		bRet = TRUE;

	return bRet;
}


// DevioAxisHTTPFreeParamValue
USHORT DevioAxisHTTPFreeParamValue(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[500];
	UINT   uiLenghtResp;
	USHORT usNbChar;
	UCHAR  aucParam[500];
	USHORT ausParam[500];
	UCHAR			aucAddress[DEVIO_LEN_ADDRESS+1];
	PSZ pszdiese;
	PSZ pszParamBOOL;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);


	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	sprintf(aucAddress,"%s=",pWriteData->sObject[0].aucAddress);
	//si on trouve un diese c un parametre ki s'applique à un flux vidéo on choisi le flux
	pszdiese = strchr(aucAddress,'#');
	if(pszdiese)
		pszdiese[0] = 0x30+	ctxCppHttp.usNumCam;

	sprintf(aucUrl,"axis-cgi/%s/param.cgi?action=update&%s",ctxCppHttp.aucParamAccess,aucAddress);

	switch(pWriteData->sObject[0].usType)
	{
		case DEVIO_DATA_STRING:
			memset(aucParam,'\0',500);
	
			memcpy(	ausParam,
				pWriteData->sObject[0].sValue.sBuffer.pvData,
				pWriteData->sObject[0].sValue.sBuffer.usLength);
			for(usNbChar = 0; usNbChar < (pWriteData->sObject[0].sValue.sBuffer.usLength/2);usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
			}

		break;
		case DEVIO_DATA_INT:
			if(DevioAxisHTTPIsInMinMax(pWriteData->sObject[0].sValue.i,pWriteData->sObject[0].aucParameters))
			{
				sprintf(aucParam,"%d",pWriteData->sObject[0].sValue.i);
			}
			else
			{
				pWriteData->sObject[0].usState = DEVIO_BAD_PARAMETERS;
				usErreur=DEVIO_BAD_PARAMETERS;
			}
		break;
		case DEVIO_DATA_BOOL:
			if(pszParamBOOL = strstr(pWriteData->sObject[0].aucParameters , "ON/OFF"))
			{
				if(pWriteData->sObject[0].sValue.b != 0)
					sprintf(aucParam,"on");
				else
					sprintf(aucParam,"off");
			}
			else if(pszParamBOOL = strstr(pWriteData->sObject[0].aucParameters , "YES/NO"))
			{
				if(pWriteData->sObject[0].sValue.b != 0)
					sprintf(aucParam,"yes");
				else
					sprintf(aucParam,"no");
			}
			else
				sprintf(aucParam,"%d",pWriteData->sObject[0].sValue.b);	
		break;
		default:
			pWriteData->sObject[0].usState = DEVIO_BAD_CONFIG;
			usErreur=DEVIO_BAD_CONFIG;
		break;
	}

	if(!usErreur)
	{
		strcat(aucUrl,aucParam);
		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequest(pWriteData->aucEquipmentAddress,
											aucUrl,
											ctxCppHttp.aucPwd,
											ctxCppHttp.aucUser,
											ctxCppHttp.usPort,
											0,
											&uiLenghtResp,
											0);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	Requete HTTP retourne:[%d] ",ulErreur);

		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
		if(!usErreur)
			DevioAxisAddUrlToList(aucUrl,pWriteData);

	}

	return(usErreur);
}