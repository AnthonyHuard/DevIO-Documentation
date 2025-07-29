//**************************************************************************//
//																			//
// LabsDevioIEAxis.exe														//
//																			//	
//**************************************************************************//
//																			//
// NOM DU FICHIER: LabsDevioIEAxisImage.c										//
//																			//	
//**************************************************************************//								
//																			//
// COMMENTAIRES:															//
//																			//
// Fichier interfaces API AXIS sous requetes HTTP.							//
//																			//
// Fonction commandes E/S par URL par HTTP											//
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
#include <sys/timeb.h>

#include "devio.h"
#include "DevIoKit.h"

#include "DevIOIEAxis.h"

//fonction importée 
__declspec(dllimport) ULONG AxisSendHTTPRequestFile(LPCSTR strIP, LPCSTR strUrl, LPCSTR strPwd, LPCSTR strUser,USHORT usPort, PSZ pszResp,PUINT puiLenghtResp,UINT uiLenghtMax,PSZ pszFile);


// HELPERS
extern USHORT	ConvertHttpRetourToDevio(ULONG ulErreur);
extern VOID		DevIoApiFoundParameter(PSZ pszEquipmentParameters,PDEVIO_CPP_HTTP pCtxCppHttp);

// Cmd SNAPSHOT
USHORT DevIoAxisHTTPcmdSnapShot(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[500];
	USHORT usCmp;
	UCHAR  aucString[50];
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;
	UCHAR  aucParam[500];
	USHORT ausParam[500];
	UCHAR aucEquipementName[DEVIO_LEN_OBJECT_NAME+1];
	UCHAR  aucRepertory[800];
	struct _timeb timebuffer;
	struct tm *newtime;

	BOOL	bFound = FALSE;



	USHORT usNbChar;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	sprintf(aucUrl,"%s","axis-cgi/jpg/image.cgi");

	for(usCmp = 0;usCmp < pWriteData->usNumberOfData;usCmp++)
	{

		if((strcmp(pWriteData->sObject[usCmp].aucAddress,"REPERTORY")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)				)
		{
			
			memset(aucParam,'\0',500);
			memset(aucEquipementName,'\0',DEVIO_LEN_OBJECT_NAME);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < (pWriteData->sObject[usCmp].sValue.sBuffer.usLength/2);usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
			}
			_ftime( &timebuffer );
			newtime	= localtime( &( timebuffer.time ) ); /* Convert to local time. */

			sprintf(aucRepertory,"%s %d %d %d %d %d %d %d.jpg",
					aucParam,
					(newtime->tm_year+1900),
					(newtime->tm_mon+1),
					(newtime->tm_mday),
					(newtime->tm_hour),
					(newtime->tm_min),
					(newtime->tm_sec),
					timebuffer.millitm	);

			bFound = TRUE;
	
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"RESOLUTION")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)				)
		{
			
			memset(aucParam,'\0',500);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					2*pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < pWriteData->sObject[usCmp].sValue.sBuffer.usLength;usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];							 
			}
			if(	aucParam[0]==0)
				sprintf(aucParam,"320x240");

			if(bFirst)
				sprintf(aucString,"?resolution=%s",aucParam);
			else
				sprintf(aucString,"&resolution=%s",aucParam);
			strcat(aucUrl,aucString);
			bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"COMPRESSION")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_INT)			)
		{
			if( (pWriteData->sObject[usCmp].sValue.i >= 0)&&
				(pWriteData->sObject[usCmp].sValue.i <= 100)	)
			{
				if(bFirst)
					sprintf(aucString,"?compression=%d",pWriteData->sObject[usCmp].sValue.i);
				else
					sprintf(aucString,"&compression=%d",pWriteData->sObject[usCmp].sValue.i);
				strcat(aucUrl,aucString);		
				bFirst = FALSE;
			}
			else
				pWriteData->sObject[usCmp].usState = DEVIO_BAD_PARAMETERS;

		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"COLORLEVEL")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_INT)			)
		{
			if( (pWriteData->sObject[usCmp].sValue.i >= 0)&&
				(pWriteData->sObject[usCmp].sValue.i <= 100)	)
			{
				if(bFirst)
					sprintf(aucString,"?colorlevel=%d",pWriteData->sObject[usCmp].sValue.i);
				else
					sprintf(aucString,"&colorlevel=%d",pWriteData->sObject[usCmp].sValue.i);
				strcat(aucUrl,aucString);		
				bFirst = FALSE;
			}
			else
				pWriteData->sObject[usCmp].usState = DEVIO_BAD_PARAMETERS;

		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"COLOR")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_BOOL)			)
		{
			if(pWriteData->sObject[usCmp].sValue.b == FALSE)	
			{
				if(bFirst)
					sprintf(aucString,"?color=0");
				else
					sprintf(aucString,"&color=0");
			}
			else
			{
				if(bFirst)
					sprintf(aucString,"?color=1");
				else
					sprintf(aucString,"&color=1");
			}
			strcat(aucUrl,aucString);		
				bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"CLOCK")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_BOOL)			)
		{
			if(pWriteData->sObject[usCmp].sValue.b == FALSE)	
			{
				if(bFirst)
					sprintf(aucString,"?clock=0");
				else
					sprintf(aucString,"&clock=0");
			}
			else
			{
				if(bFirst)
					sprintf(aucString,"?clock=1");
				else
					sprintf(aucString,"&clock=1");
			}
			strcat(aucUrl,aucString);		
				bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"DATE")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_BOOL)			)
		{
			if(pWriteData->sObject[usCmp].sValue.b == FALSE)	
			{
				if(bFirst)
					sprintf(aucString,"?date=0");
				else
					sprintf(aucString,"&date=0");
			}
			else
			{
				if(bFirst)
					sprintf(aucString,"?date=1");
				else
					sprintf(aucString,"&date=1");
			}
			strcat(aucUrl,aucString);		
				bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"TEXT")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_BOOL)			)
		{
			if(pWriteData->sObject[usCmp].sValue.b == FALSE)	
			{
				if(bFirst)
					sprintf(aucString,"?text=0");
				else
					sprintf(aucString,"&text=0");
			}
			else
			{
				if(bFirst)
					sprintf(aucString,"?text=1");
				else
					sprintf(aucString,"&text=1");
			}
			strcat(aucUrl,aucString);		
				bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"TEXTSTRING")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)				)
		{
			
			memset(aucParam,'\0',500);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					2*pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < pWriteData->sObject[usCmp].sValue.sBuffer.usLength;usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];							 
			}
			if(aucParam[0]==0)
				sprintf(aucParam,"SNAPSHOT");
			if(bFirst)
				sprintf(aucString,"?textstring=%s",aucParam);
			else
				sprintf(aucString,"&textstring=%s",aucParam);
			strcat(aucUrl,aucString);
			bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"TEXTCOLOR")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)				)
		{
			
			memset(aucParam,'\0',500);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					2*pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < pWriteData->sObject[usCmp].sValue.sBuffer.usLength;usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];							 
			}
			if(aucParam[0]==0)
				sprintf(aucParam,"white");
			if(bFirst)
				sprintf(aucString,"?textcolor=%s",aucParam);
			else
				sprintf(aucString,"&textcolor=%s",aucParam);
			strcat(aucUrl,aucString);
			bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"TEXTBACKGROUNDCOLOR")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)				)
		{
			
			memset(aucParam,'\0',500);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					2*pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < pWriteData->sObject[usCmp].sValue.sBuffer.usLength;usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];							 
			}
			if(aucParam[0]==0)
				sprintf(aucParam,"black");
			if(bFirst)
				sprintf(aucString,"?textbackgroundcolor=%s",aucParam);
			else
				sprintf(aucString,"&textbackgroundcolor=%s",aucParam);
			strcat(aucUrl,aucString);
			bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"ROTATION")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)				)
		{
			
			memset(aucParam,'\0',500);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					2*pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < pWriteData->sObject[usCmp].sValue.sBuffer.usLength;usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];							 
			}
			if(aucParam[0]==0)
				sprintf(aucParam,"0");
			if(bFirst)
				sprintf(aucString,"?rotation=%s",aucParam);
			else
				sprintf(aucString,"&rotation=%s",aucParam);
			strcat(aucUrl,aucString);
			bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"TEXTPOS")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)				)
		{
			
			memset(aucParam,'\0',500);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					2*pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < pWriteData->sObject[usCmp].sValue.sBuffer.usLength;usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];							 
			}
			if(aucParam[0]==0)
				sprintf(aucParam,"top");
			if(bFirst)
				sprintf(aucString,"?textpos=%s",aucParam);
			else
				sprintf(aucString,"&textpos=%s",aucParam);
			strcat(aucUrl,aucString);
			bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"OVERLAYIMAGE")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_BOOL)			)
		{
			if(pWriteData->sObject[usCmp].sValue.b == FALSE)	
			{
				if(bFirst)
					sprintf(aucString,"?overlayimage=0");
				else
					sprintf(aucString,"&overlayimage=0");
			}
			else
			{
				if(bFirst)
					sprintf(aucString,"?overlayimage=1");
				else
					sprintf(aucString,"&overlayimage=1");
			}
			strcat(aucUrl,aucString);		
				bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"OVERLAYPOS")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)			)
		{
			memset(aucParam,'\0',500);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					2*pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < pWriteData->sObject[usCmp].sValue.sBuffer.usLength;usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];							 
			}
			if(aucParam[0]==0)
				sprintf(aucParam,"0x0");
			
			if(bFirst)
				sprintf(aucString,"?overlaypos=%s",aucParam);
			else
				sprintf(aucString,"&overlaypos=%s",aucParam);
			strcat(aucUrl,aucString);
			bFirst = FALSE;

		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"SQUAREPIXEL")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_BOOL)			)
		{
			if(pWriteData->sObject[usCmp].sValue.b == FALSE)	
			{
				if(bFirst)
					sprintf(aucString,"?squarepixel=0");
				else
					sprintf(aucString,"&squarepixel=0");
			}
			else
			{
				if(bFirst)
					sprintf(aucString,"?squarepixel=1");
				else
					sprintf(aucString,"&squarepixel=1");
			}
			strcat(aucUrl,aucString);		
				bFirst = FALSE;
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
	if(bFirst)
	{
		if(ctxCppHttp.aucCamera[0]== '&')
			ctxCppHttp.aucCamera[0]='?';	
	}
	strcat(aucUrl,ctxCppHttp.aucCamera);


	if(bFound)
	{
		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequestFile(pWriteData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									0,
									&uiLenghtResp,
									0,
									aucRepertory);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
	}
	

	return(usErreur);
}

// Cmd VIDEO_MJPEG
USHORT DevIoAxisHTTPcmdVideoMjpg(PDEVIO_SRV_WRITE pWriteData)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[500];
	USHORT usCmp;
	UCHAR  aucString[50];
	BOOL bFirst = TRUE;
	UINT   uiLenghtResp;
	UCHAR  aucParam[500];
	USHORT ausParam[500];
	UCHAR aucEquipementName[DEVIO_LEN_OBJECT_NAME+1];
	UCHAR  aucRepertory[800];
	struct _timeb timebuffer;
	struct tm *newtime;

	BOOL	bFound = FALSE;



	USHORT usNbChar;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);

	sprintf(aucUrl,"%s","axis-cgi/jpg/image.cgi");

	for(usCmp = 0;usCmp < pWriteData->usNumberOfData;usCmp++)
	{

		if((strcmp(pWriteData->sObject[usCmp].aucAddress,"REPERTORY")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)				)
		{
			
			memset(aucParam,'\0',500);
			memset(aucEquipementName,'\0',DEVIO_LEN_OBJECT_NAME);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < (pWriteData->sObject[usCmp].sValue.sBuffer.usLength/2);usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];		
			}
			_ftime( &timebuffer );
			newtime	= localtime( &( timebuffer.time ) ); /* Convert to local time. */

			sprintf(aucRepertory,"%s %d %d %d %d %d %d %d.mjpg",
					aucParam,
					(newtime->tm_year+1900),
					(newtime->tm_mon+1),
					(newtime->tm_mday),
					(newtime->tm_hour),
					(newtime->tm_min),
					(newtime->tm_sec),
					timebuffer.millitm	);

			bFound = TRUE;
	
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"RESOLUTION")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)				)
		{
			
			memset(aucParam,'\0',500);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					2*pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < pWriteData->sObject[usCmp].sValue.sBuffer.usLength;usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];							 
			}
			if(	aucParam[0]==0)
				sprintf(aucParam,"320x240");

			if(bFirst)
				sprintf(aucString,"?resolution=%s",aucParam);
			else
				sprintf(aucString,"&resolution=%s",aucParam);
			strcat(aucUrl,aucString);
			bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"COMPRESSION")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_INT)			)
		{
			if( (pWriteData->sObject[usCmp].sValue.i >= 0)&&
				(pWriteData->sObject[usCmp].sValue.i <= 100)	)
			{
				if(bFirst)
					sprintf(aucString,"?compression=%d",pWriteData->sObject[usCmp].sValue.i);
				else
					sprintf(aucString,"&compression=%d",pWriteData->sObject[usCmp].sValue.i);
				strcat(aucUrl,aucString);		
				bFirst = FALSE;
			}
			else
				pWriteData->sObject[usCmp].usState = DEVIO_BAD_PARAMETERS;

		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"COLORLEVEL")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_INT)			)
		{
			if( (pWriteData->sObject[usCmp].sValue.i >= 0)&&
				(pWriteData->sObject[usCmp].sValue.i <= 100)	)
			{
				if(bFirst)
					sprintf(aucString,"?colorlevel=%d",pWriteData->sObject[usCmp].sValue.i);
				else
					sprintf(aucString,"&colorlevel=%d",pWriteData->sObject[usCmp].sValue.i);
				strcat(aucUrl,aucString);		
				bFirst = FALSE;
			}
			else
				pWriteData->sObject[usCmp].usState = DEVIO_BAD_PARAMETERS;

		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"COLOR")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_BOOL)			)
		{
			if(pWriteData->sObject[usCmp].sValue.b == FALSE)	
			{
				if(bFirst)
					sprintf(aucString,"?color=0");
				else
					sprintf(aucString,"&color=0");
			}
			else
			{
				if(bFirst)
					sprintf(aucString,"?color=1");
				else
					sprintf(aucString,"&color=1");
			}
			strcat(aucUrl,aucString);		
				bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"CLOCK")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_BOOL)			)
		{
			if(pWriteData->sObject[usCmp].sValue.b == FALSE)	
			{
				if(bFirst)
					sprintf(aucString,"?clock=0");
				else
					sprintf(aucString,"&clock=0");
			}
			else
			{
				if(bFirst)
					sprintf(aucString,"?clock=1");
				else
					sprintf(aucString,"&clock=1");
			}
			strcat(aucUrl,aucString);		
				bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"DATE")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_BOOL)			)
		{
			if(pWriteData->sObject[usCmp].sValue.b == FALSE)	
			{
				if(bFirst)
					sprintf(aucString,"?date=0");
				else
					sprintf(aucString,"&date=0");
			}
			else
			{
				if(bFirst)
					sprintf(aucString,"?date=1");
				else
					sprintf(aucString,"&date=1");
			}
			strcat(aucUrl,aucString);		
				bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"TEXT")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_BOOL)			)
		{
			if(pWriteData->sObject[usCmp].sValue.b == FALSE)	
			{
				if(bFirst)
					sprintf(aucString,"?text=0");
				else
					sprintf(aucString,"&text=0");
			}
			else
			{
				if(bFirst)
					sprintf(aucString,"?text=1");
				else
					sprintf(aucString,"&text=1");
			}
			strcat(aucUrl,aucString);		
				bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"TEXTSTRING")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)				)
		{
			
			memset(aucParam,'\0',500);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					2*pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < pWriteData->sObject[usCmp].sValue.sBuffer.usLength;usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];							 
			}
			if(aucParam[0]==0)
				sprintf(aucParam,"SNAPSHOT");
			if(bFirst)
				sprintf(aucString,"?textstring=%s",aucParam);
			else
				sprintf(aucString,"&textstring=%s",aucParam);
			strcat(aucUrl,aucString);
			bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"TEXTCOLOR")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)				)
		{
			
			memset(aucParam,'\0',500);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					2*pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < pWriteData->sObject[usCmp].sValue.sBuffer.usLength;usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];							 
			}
			if(aucParam[0]==0)
				sprintf(aucParam,"white");
			if(bFirst)
				sprintf(aucString,"?textcolor=%s",aucParam);
			else
				sprintf(aucString,"&textcolor=%s",aucParam);
			strcat(aucUrl,aucString);
			bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"TEXTBACKGROUNDCOLOR")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)				)
		{
			
			memset(aucParam,'\0',500);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					2*pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < pWriteData->sObject[usCmp].sValue.sBuffer.usLength;usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];							 
			}
			if(aucParam[0]==0)
				sprintf(aucParam,"black");
			if(bFirst)
				sprintf(aucString,"?textbackgroundcolor=%s",aucParam);
			else
				sprintf(aucString,"&textbackgroundcolor=%s",aucParam);
			strcat(aucUrl,aucString);
			bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"ROTATION")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)				)
		{
			
			memset(aucParam,'\0',500);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					2*pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < pWriteData->sObject[usCmp].sValue.sBuffer.usLength;usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];							 
			}
			if(aucParam[0]==0)
				sprintf(aucParam,"0");
			if(bFirst)
				sprintf(aucString,"?rotation=%s",aucParam);
			else
				sprintf(aucString,"&rotation=%s",aucParam);
			strcat(aucUrl,aucString);
			bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"TEXTPOS")==0)&&
		   (pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)				)
		{
			
			memset(aucParam,'\0',500);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					2*pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < pWriteData->sObject[usCmp].sValue.sBuffer.usLength;usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];							 
			}
			if(aucParam[0]==0)
				sprintf(aucParam,"top");
			if(bFirst)
				sprintf(aucString,"?textpos=%s",aucParam);
			else
				sprintf(aucString,"&textpos=%s",aucParam);
			strcat(aucUrl,aucString);
			bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"OVERLAYIMAGE")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_BOOL)			)
		{
			if(pWriteData->sObject[usCmp].sValue.b == FALSE)	
			{
				if(bFirst)
					sprintf(aucString,"?overlayimage=0");
				else
					sprintf(aucString,"&overlayimage=0");
			}
			else
			{
				if(bFirst)
					sprintf(aucString,"?overlayimage=1");
				else
					sprintf(aucString,"&overlayimage=1");
			}
			strcat(aucUrl,aucString);		
				bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"OVERLAYPOS")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_STRING)			)
		{
			memset(aucParam,'\0',500);
		
			memcpy(	ausParam,
					pWriteData->sObject[usCmp].sValue.sBuffer.pvData,
					2*pWriteData->sObject[usCmp].sValue.sBuffer.usLength);

			for(usNbChar = 0; usNbChar < pWriteData->sObject[usCmp].sValue.sBuffer.usLength;usNbChar++)
			{
				aucParam[usNbChar] = (CHAR) ausParam[usNbChar];							 
			}
			if(aucParam[0]==0)
				sprintf(aucParam,"0x0");
			
			if(bFirst)
				sprintf(aucString,"?overlaypos=%s",aucParam);
			else
				sprintf(aucString,"&overlaypos=%s",aucParam);
			strcat(aucUrl,aucString);
			bFirst = FALSE;

		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"SQUAREPIXEL")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_BOOL)			)
		{
			if(pWriteData->sObject[usCmp].sValue.b == FALSE)	
			{
				if(bFirst)
					sprintf(aucString,"?squarepixel=0");
				else
					sprintf(aucString,"&squarepixel=0");
			}
			else
			{
				if(bFirst)
					sprintf(aucString,"?squarepixel=1");
				else
					sprintf(aucString,"&squarepixel=1");
			}
			strcat(aucUrl,aucString);		
				bFirst = FALSE;
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"DURATION")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_INT)			)
		{			
			if(bFirst)
				sprintf(aucString,"?duration=%d",pWriteData->sObject[usCmp].sValue.i);
			else
				sprintf(aucString,"&duration=%d",pWriteData->sObject[usCmp].sValue.i);
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"NBOFFRAMES")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_INT)			)
		{			
			if(bFirst)
				sprintf(aucString,"?nbrofframes=%d",pWriteData->sObject[usCmp].sValue.i);
			else
				sprintf(aucString,"&nbrofframes=%d",pWriteData->sObject[usCmp].sValue.i);
		}
		else if((strcmp(pWriteData->sObject[usCmp].aucAddress,"FPS")==0)&&
				(pWriteData->sObject[usCmp].usType == DEVIO_DATA_INT)			)
		{			
			if(bFirst)
				sprintf(aucString,"?fps=%d",pWriteData->sObject[usCmp].sValue.i);
			else
				sprintf(aucString,"&fps=%d",pWriteData->sObject[usCmp].sValue.i);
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
	if(bFirst)
	{
		if(ctxCppHttp.aucCamera[0]== '&')
			ctxCppHttp.aucCamera[0]='?';	
	}
	strcat(aucUrl,ctxCppHttp.aucCamera);


	if(bFound)
	{
		//Envoi de la requete HTTP
		ulErreur = AxisSendHTTPRequestFile(pWriteData->aucEquipmentAddress,
									aucUrl,
									ctxCppHttp.aucPwd,
									ctxCppHttp.aucUser,
									ctxCppHttp.usPort,
									0,
									&uiLenghtResp,
									0,
									aucRepertory);

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n  Requete HTTP retourne:[%d] ",ulErreur);
		//convertion en code DEVIO
		usErreur = ConvertHttpRetourToDevio(ulErreur);
	}
	

	return(usErreur);
}