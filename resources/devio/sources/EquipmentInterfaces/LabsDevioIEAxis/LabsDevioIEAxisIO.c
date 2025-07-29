//**************************************************************************//
//																			//
// LabsDevioIEAxis.exe														//
//																			//	
//**************************************************************************//
//																			//
// NOM DU FICHIER: LabsDevioIEAxisIO.c										//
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

#include "devio.h"
#include "DevIoKit.h"

#include "DevIOIEAxis.h"

//fonction importée 
__declspec(dllimport) ULONG AxisSendHTTPRequest(LPCSTR strIP, LPCSTR strUrl, LPCSTR strPwd, LPCSTR strUser,USHORT usPort, PSZ pszResp,PUINT puiLenghtResp,UINT uiLenghtMax );


// HELPERS
extern USHORT	ConvertHttpRetourToDevio(ULONG ulErreur);
extern VOID		DevIoApiFoundParameter(PSZ pszEquipmentParameters,PDEVIO_CPP_HTTP pCtxCppHttp);
extern VOID DevioAxisAddUrlToList(PSZ pszURL,PDEVIO_SRV_WRITE pWriteData);


//
//	helpers pour l'affectation du resulta de la lecture sur les IO.
//
VOID DevioFoundValueIO(PDEVIO_SRV_READ pReadData,PSZ pszResponse,UINT uiLenght)
{
	INT  iAdrIO;
	USHORT usCmp;
	PSZ pszString;
	PSZ pszEgal;
	UCHAR aucInfile[100];

	for(usCmp = 0;usCmp < pReadData->usNumberOfData;usCmp++)
	{
		if(strncmp(pReadData->sObject[usCmp].aucAddress,"INPUT_STATE",strlen("INPUT_STATE"))==0)
		{
			iAdrIO = atoi(&pReadData->sObject[usCmp].aucAddress[strlen("INPUT_STATE")]);
			if(iAdrIO != 0)
			{
				sprintf(aucInfile,"input%d",iAdrIO);
				pszString = strstr(pszResponse,aucInfile);
				if(pszString)
				{
					pszEgal = strchr(pszString,'=');
					if(pszEgal)
					{
						if(strncmp(&pszEgal[1],"active",strlen("active"))==0)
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
					pReadData->sObject[usCmp].usState = DEVIO_NO_DATA;
				}

			}
			else 
			{
				pReadData->sObject[usCmp].usState = DEVIO_BAD_CONFIG;
			}

		}
		else if(strncmp(pReadData->sObject[usCmp].aucAddress,"INPUT_VAL",strlen("INPUT_VAL"))==0)
		{
			iAdrIO = atoi(&pReadData->sObject[usCmp].aucAddress[strlen("INPUT_VAL")]);
			if(iAdrIO != 0)
			{
				sprintf(aucInfile,"input%d",iAdrIO);
				pszString = strstr(pszResponse,aucInfile);
				if(pszString)
				{
					pszEgal = strchr(pszString,'=');
					if(pszEgal)
					{
						if(strncmp(&pszEgal[1],"1",strlen("1"))==0)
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
					pReadData->sObject[usCmp].usState = DEVIO_NO_DATA;
				}

			}
			else 
			{
				pReadData->sObject[usCmp].usState = DEVIO_BAD_CONFIG;
			}

		}
		else if(strncmp(pReadData->sObject[usCmp].aucAddress,"OUTPUT_STATE",strlen("OUTPUT_STATE"))==0)
		{
			iAdrIO = atoi(&pReadData->sObject[usCmp].aucAddress[strlen("OUTPUT_STATE")]);
			if(iAdrIO != 0)
			{
				sprintf(aucInfile,"output%d",iAdrIO);
				pszString = strstr(pszResponse,aucInfile);
				if(pszString)
				{
					pszEgal = strchr(pszString,'=');
					if(pszEgal)
					{
						if(strncmp(&pszEgal[1],"active",strlen("active"))==0)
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
					pReadData->sObject[usCmp].usState = DEVIO_NO_DATA;
				}

			}
			else 
			{
				pReadData->sObject[usCmp].usState = DEVIO_BAD_CONFIG;
			}

		}
		else if(strncmp(pReadData->sObject[usCmp].aucAddress,"OUTPUT_VAL",strlen("OUTPUT_VAL"))==0)
		{
			iAdrIO = atoi(&pReadData->sObject[usCmp].aucAddress[strlen("OUTPUT_VAL")]);
			if(iAdrIO != 0)
			{
				sprintf(aucInfile,"output%d",iAdrIO);
				pszString = strstr(pszResponse,aucInfile);
				if(pszString)
				{
					pszEgal = strchr(pszString,'=');
					if(pszEgal)
					{
						if(strncmp(&pszEgal[1],"1",strlen("1"))==0)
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
					pReadData->sObject[usCmp].usState = DEVIO_NO_DATA;
				}

			}
			else 
			{
				pReadData->sObject[usCmp].usState = DEVIO_BAD_CONFIG;
			}

		}

	}
}

USHORT DevioAxisHTTPCmdOutput(PDEVIO_SRV_WRITE pWriteData)
{
USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	UINT   uiLenghtResp;
	INT  iAdrIO;

	
	if(	  pWriteData->sObject[0].usType == DEVIO_DATA_BOOL )
	{

		iAdrIO = atoi(&pWriteData->sObject[0].aucAddress[strlen("OUTPUT_VAL")]);
		if(iAdrIO != 0)
		{
			
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pWriteData->aucEquipmentAddress);
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pWriteData->aucEquipmentParameters);

			//retrouve les parametres et les formate pour l'envoi de l'URL
			DevIoApiFoundParameter(pWriteData->aucEquipmentParameters,&ctxCppHttp);
			
			if(pWriteData->sObject[0].sValue.b != 0)
			{
				//TRUE
				sprintf(aucUrl,"axis-cgi/io/output.cgi?action=%d:/",	iAdrIO);
			}
			else
			{	//FALSE
				sprintf(aucUrl,"axis-cgi/io/output.cgi?action=%d:%c" ,	iAdrIO,0x5c);
			}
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
			pWriteData->sObject[0].usState = DEVIO_BAD_CONFIG;
		}
			
	}
	else 
	{
		pWriteData->sObject[0].usState = DEVIO_BAD_OBJECT;			
	}
		
	return(usErreur);
}

USHORT DevioAxisHTTPFreeOutput(PDEVIO_SRV_WRITE pWriteData)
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



		sprintf(aucUrl,"axis-cgi/io/output.cgi?action=%s",aucParam);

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
// Cmd checkactive sur les input
USHORT DevIoAxisHTTPIO(PDEVIO_SRV_READ pReadData,PSZ pszIO,PSZ pszCmdIO)
{
	USHORT usErreur=DEVIO_OK;
	ULONG  ulErreur;
	DEVIO_CPP_HTTP ctxCppHttp;
	UCHAR  aucUrl[200];
	USHORT usCmp;
	UCHAR  aucString[50];
	BOOL bFirst = TRUE;
	INT  iAdrIO;
	INT  iNumberofData=0;
	INT	 iLenghtAdr;
	UCHAR aucResp[1024];
	UINT  uiLenghtResp;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n	Connexion au serveur HTTP <%s>...",pReadData->aucEquipmentAddress);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n	..avec les parametres <%s>",pReadData->aucEquipmentParameters);

	//retrouve les parametres et les formate pour l'envoi de l'URL
	DevIoApiFoundParameter(pReadData->aucEquipmentParameters,&ctxCppHttp);

	sprintf(aucUrl,"axis-cgi/io/%s.cgi",pszIO);
	for(usCmp = 0;usCmp < pReadData->usNumberOfData;usCmp++)
	{
		iLenghtAdr = strlen(pReadData->sObject[usCmp].aucAddress)-1;

		if(	(	(strncmp(pReadData->sObject[usCmp].aucAddress,"INPUT_STATE",strlen("INPUT_STATE"))==0)||
				(strncmp(pReadData->sObject[usCmp].aucAddress,"OUTPUT_STATE",strlen("OUTPUT_STATE"))==0)||
				(strncmp(pReadData->sObject[usCmp].aucAddress,"INPUT_VAL",strlen("INPUT_VAL"))==0)||
				(strncmp(pReadData->sObject[usCmp].aucAddress,"OUTPUT_VAL",strlen("OUTPUT_VAL"))==0)     )&&
			(pReadData->sObject[usCmp].usType == DEVIO_DATA_BOOL                   )	)
		{

			iAdrIO = atoi(&pReadData->sObject[usCmp].aucAddress[iLenghtAdr]);
			if(iAdrIO != 0)
			{
				if(bFirst)
					sprintf(aucString,"?%s=%d",pszCmdIO,iAdrIO);
				else
					sprintf(aucString,",%d",iAdrIO);
				strcat(aucUrl,aucString);
				bFirst = FALSE;
				iNumberofData++;
			}
			else 
			{
				pReadData->sObject[usCmp].usState = DEVIO_BAD_CONFIG;
			}
			
		}
		else 
		{
			pReadData->sObject[usCmp].usState = DEVIO_BAD_OBJECT;			
		}

	}
	strcat(aucUrl,ctxCppHttp.aucCamera);

	if(!bFirst)
	{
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
			DevioFoundValueIO(pReadData,aucResp,uiLenghtResp);		
		}
	}

	
	return(usErreur);
}
