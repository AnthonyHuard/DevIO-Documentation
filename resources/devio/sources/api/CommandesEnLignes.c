/******************************************************************************/
//
// NOM DU FICHIER: init.C			
//								
//   COMMENTAIRES:				
//
//   Fichier de gestion des commandes en lignes (sur OPC DA, par appels d'API ou sur TCP/IP)
//	
////   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			27/11/2001
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	       // déclarations OS2
#include "nsecure.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "DevIOCreateThread.h"
#include "servren.h"
#include "serv.h"

#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIO_srv.h"

#include "DevIODBmanagement.h"


#include "DevIOlangage.h"

#include "DevIOOPCServer.h"
#include "DevIODDEServer.h"
//JR 08/09/2004
#include "CommandesEnLignes.h"

#define TCPIP_SOCKETVERSION_H	1  // Version H.L attendue des  DLL socket NT.
#define TCPIP_SOCKETVERSION_L	1
#define NO_FLAGS_SET			0  // pas d'option particulière (recv)

#define STRING_UNKNOWN_COMMAND "unknown command"

USHORT usDevioApiTcpipClient;		// chaque connexion à un numéro de client

_DEVIO_CMD_RESPONSE_LIGNE sDevIOCmdLineOPC;	// pour commandes et réponse en ligne via OPC DA.

HANDLE  hThreadlistenAcceptCmdInLine;		// Handle du thread d'écoute accept des client de commandes
HANDLE  hThreadClientCmdInLine;		// Handle du thread client de commandes
HANDLE  hMutexThreadClientCmdInLine = NULL;

VOID DevIOKillApiricProcess(PSZ pszMnemo);
VOID DevIOWatchDogRefresh();
VOID DevIOSendInitIncomingCall( DEVIO_OBJECT_NUMBER usNumChannel, DEVIO_OBJECT_NUMBER usNumEqInterface );

// chainage des EVENT sur TCPIP
typedef struct s_DEVIO_EVENT_APITCPIP{
	PVOID	pNext;					// Next abonnement
	SOCKET	sSocket;				// socket d'abonnement
	_DEVIO_OBJECT_HANDLE hDevIoObjectHandle;	// objet abonné
	_DEVIO_CMD_RESPONSE_LIGNE_OPTIONS sOptions;
}DEVIO_EVENT_APITCPIP, *PDEVIO_EVENT_APITCPIP;

PDEVIO_EVENT_APITCPIP pEventApiTcpipList;

BOOL DevIoFormatStartResponseInLine(USHORT usMaxLenResponse, PSIZE_T pusLenResponse,
								PSZ pszResponse,PSZ pszCommand, USHORT usErreur,
							    _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
BOOL bError = FALSE ;
UCHAR	temp[DEVIO_LEN_CMD_RESP_LIGNE+1];
INT len = 0;
	
	// la réponse commence par l'ID Commande , suivi de l'erreur
	// d'exécution de la fonction API
	if (psOptions->FlagErrorText)
		len = sprintf(temp,"%s %s ", pszCommand,DevIOStatus2Text(usErreur));
	else
		len = sprintf(temp,"%s %u ", pszCommand,usErreur);

	if(*pusLenResponse + len > usMaxLenResponse)
	{
		bError = TRUE ;
	}
	else
	{
		strcat(pszResponse, temp);
		*pusLenResponse += len;
	}

return(bError);
}

BOOL DevIoFormatEndResponseInLine(USHORT usMaxLenResponse, PSIZE_T pusLenResponse,
								PSZ pszResponse)						
{
BOOL bError = FALSE ;
UCHAR	temp[DEVIO_LEN_CMD_RESP_LIGNE+1];
INT len = 0;
	
	// la réponse commance par le prefixe de commande suivi de l'ID Commande , suivi de l'erreur
	// d'exécution de la fonction API
	len = sprintf(temp,"\r\n" );

	if(*pusLenResponse + len > usMaxLenResponse)
	{
		bError = TRUE ;
		if (len < usMaxLenResponse)
		{
			sprintf(&pszResponse[usMaxLenResponse - len], "%s", temp);
			*pusLenResponse = usMaxLenResponse;
		}
	}
	else
	{
		strcat(pszResponse, temp);
		*pusLenResponse += len;
	}

return(bError);
}


BOOL DevIoFormatStatusInLine(USHORT usMaxLenResponse, PSIZE_T pusLenResponse,
							 PSZ pszResponse,_DEVIO_STATUS sStatus,
							 _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
BOOL bError = FALSE ;
UCHAR	temp[DEVIO_LEN_CMD_RESP_LIGNE+1];
INT len = 0;
	

	if(psOptions->FlagStatus)
	{
		if(!psOptions->FlagModeText)
		{
			// les status de communication en numérique
			len = sprintf(temp,"[%u %u %u %u %u %lu] ",
					sStatus.usBoard,
					sStatus.usChannelInterface,	sStatus.usEquipmentInterface,
					sStatus.usChannel, sStatus.usEquipment,sStatus.iFreeCodification);
		}
		else
		{
			// les status de communication en numérique
			len = sprintf(temp,"[%s %s %s %s %s %lu] ",
					DevIOStatus2Text(sStatus.usBoard),
					DevIOStatus2Text(sStatus.usChannelInterface),
					DevIOStatus2Text(sStatus.usEquipmentInterface),
					DevIOStatus2Text(sStatus.usChannel),
					DevIOStatus2Text(sStatus.usEquipment),
					sStatus.iFreeCodification);
		}

		if(*pusLenResponse + len > usMaxLenResponse)
		{
			bError = TRUE ;
		}
		else
		{
			strcat(pszResponse, temp);
			*pusLenResponse += len;
		}
	}

return(bError);
}

BOOL DevIoFormatTimeInLine(USHORT usMaxLenResponse,SIZE_T* pusLenResponse,
						   PSZ pszResponse, _DEVIO_TIME sTime,
						   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
BOOL bError = FALSE ;
struct tm*  pstTime;
UCHAR	temp[DEVIO_LEN_CMD_RESP_LIGNE+1];
SIZE_T len = 0;

	if(psOptions->FlagTime)
	{
		if(!psOptions->FlagModeText)
		{
			len = sprintf(temp,"[%llu %u] ",
							sTime.ulTimeT,sTime.usMs);
		}
		else
		{
			time_t ullTime = sTime.ulTimeT;
			pstTime = localtime(&(ullTime));

			if(pstTime)
			{
				len = sprintf(temp,"[%02d/%02d/%d %02d:%02d:%02d:%04d] ",
											pstTime->tm_mday,
											pstTime->tm_mon+1,
											pstTime->tm_year+1900,
											pstTime->tm_hour,
											pstTime->tm_min,
											pstTime->tm_sec,
											sTime.usMs);
			}
			else
			{
				strcpy(temp, "[]");
				len = strlen(temp);
			}
		}

		if(*pusLenResponse + len > usMaxLenResponse)
		{
			bError = TRUE ;
		}
		else
		{
			strcat(pszResponse, temp);
			*pusLenResponse += len;
		}
	}

return(bError);
}

BOOL DevIoFormatObjectIDInLine(USHORT usMaxLenResponse, PSIZE_T pusLenResponse,
								PSZ pszResponse, _DEVIO_ID sDevIOId,
								_PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
BOOL bError = FALSE ;
UCHAR	temp[DEVIO_LEN_CMD_RESP_LIGNE+1];
INT len = 0;

	if(psOptions->FlagId)
	{
		if(!psOptions->FlagModeText)
		{
			len = sprintf(temp,"[%s] [%lu %u] ",
									sDevIOId.aucName,sDevIOId.hObjectHandle,
									sDevIOId.usObjectType);
		}
		else
		{
			len = sprintf(temp,"[%s] [%lu %s] ",
									sDevIOId.aucName,sDevIOId.hObjectHandle,
									DevIOObjectType2Text(sDevIOId.usObjectType) );
		}

		if(*pusLenResponse + len > usMaxLenResponse)
		{
			bError = TRUE ;
		}
		else
		{
			strcat(pszResponse, temp);
			*pusLenResponse += len;
		}
	}

return(bError);
}

BOOL DevIoFormatStringInLine(USHORT usMaxLenResponse, PSIZE_T pusLenResponse,
							 PSZ pszResponse,PSZ pszString)
{
BOOL bError = FALSE ;
UCHAR	temp[DEVIO_LEN_CMD_RESP_LIGNE+1];
INT len = 0;

	len = sprintf(temp,"[%s] ",	pszString);

	if(*pusLenResponse + len > usMaxLenResponse)
	{
		bError = TRUE ;
	}
	else
	{
		strcat(pszResponse, temp);
		*pusLenResponse += len;
	}

return(bError);
}

BOOL DevIoFormatObjectValueInLine(USHORT usMaxLenResponse, PSIZE_T pusLenResponse,
							 PSZ pszResponse,
							 enum e_DEVIO_Objects usObjectType,
							 _DEVIO_VALUE sValue,
							_PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
BOOL bError = FALSE ;
UCHAR	temp[DEVIO_LEN_CMD_RESP_LIGNE+1];
INT len = 0;

	// les valeurs  en numérique
	len = sprintf(temp,"[%s] ", DevIOValue2Text(usObjectType,sValue));

	if(*pusLenResponse + len > usMaxLenResponse)
	{
		bError = TRUE ;
	}
	else
	{
		strcat(pszResponse, temp);
		*pusLenResponse += len;
	}

return(bError);
}


BOOL DevIoFormatObjectStateInLine(USHORT usMaxLenResponse, PSIZE_T pusLenResponse,
							 PSZ pszResponse,USHORT usObjectState,
							_PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
BOOL bError = FALSE ;
UCHAR	temp[DEVIO_LEN_CMD_RESP_LIGNE+1];
INT len = 0;

	if(!psOptions->FlagModeText)
	{
		// les états en numérique
		len = sprintf(temp,"[%u] ",usObjectState);
	}
	else
	{
		// les status de communication en texte
		len = sprintf(temp,"[%s] ", DevIOStatus2Text(usObjectState));
	}

	if(*pusLenResponse + len > usMaxLenResponse)
	{
		bError = TRUE ;
	}
	else
	{
		strcat(pszResponse, temp);
		*pusLenResponse += len;
	}

return(bError);
}

// passage au paramètre suivant
PSZ CmdInLineNextParam(PCHAR pcActualParam)
{
BOOL bFin = FALSE ;
PSZ pszEspace;

	while(!bFin)
	{
		// on passe le paramètre, tant que la chaine n'est pas finie et que l'on n'est pas
		// sur un espace. Si l'on trouve un seul caractère de fin et que derrière c'est un espace, ce n'est
		// pas la fin de chaîne mais la fin du paramètre. la fin de chaîne est matérialisée par deux 
		// caractères 0 successifs.
		if( (*pcActualParam == 0) )
		{
			// fin du paramètre actuel que l'on passe
			// on passe le 0
			pcActualParam++ ;
			// on recherche le début du paramètre suivant
			while( (*pcActualParam == ' ') &&  (*pcActualParam != 0) )
				pcActualParam++;
			
			if(*pcActualParam == 0)
			{
				// fin de chaîne : elle se terminait par des espaces....
				pcActualParam = NULL ;
			}
			else
			{
				// ok autre chose
				pszEspace = strchr(pcActualParam,' ');
				// délimiter le paramètre
				if(pszEspace)
					*pszEspace = 0 ;
			}

			bFin = TRUE ;
		}
		else if( (*pcActualParam == ' ') )
		{
			// fin du paramètre actuel que l'on passe
			// on recherche le début du paramètre suivant
			while( (*pcActualParam == ' ') &&  (*pcActualParam != 0) )
				pcActualParam++;			

			if(*pcActualParam == 0)
			{
				// fin de chaîne : elle se terminée par des espaces....
				pcActualParam = NULL ;
			}
			else
			{
				// ok autre chose
				pszEspace = strchr(pcActualParam,' ');
				// délimiter le paramètre
				if(pszEspace)
					*pszEspace = 0 ;
			}

			bFin = TRUE ;
		}
		else if( (*pcActualParam == 0) && (*(pcActualParam+1) == 0))
		{
			// fin de chaîne : plus de paramètre  ;
			pcActualParam = NULL ;
			bFin = TRUE ;
			break;
		}
		else 
		{
			pcActualParam+= 1 ;
		}
	}
	
return(pcActualParam);
}

PSZ DevIOCmdInLineExtractCommand(PSZ pszCommand)
{
	INT i=0, start;
	while (i<(int)strlen(pszCommand) && pszCommand[i] == ' ') 
		i++;
    start = i;

	while (i<(int)strlen(pszCommand) && pszCommand[i] != ' ' && pszCommand[i] != 0)
		i++;
	pszCommand[i] = 0;

	return &pszCommand[start];
}

USHORT DevIOCmdInLineExtractNameAndHandle(PSZ pszCommand, PSZ *ppszName, PSZ    *ppszHandle,
										  _PDEVIO_OBJECT_HANDLE phDevIOHandle)
{
USHORT usErreur = DEVIO_OK;

	*ppszName = *ppszHandle = NULL;
	*phDevIOHandle = DEVIO_NO_HANDLE;

	// optenir le nom ou le handle : paramètres obligatoires !!
	*ppszName = 	CmdInLineNextParam(pszCommand);

	if(*ppszName)
	{
		// le nom de l'équipement : si "?", c'est qu'il y a le HANDLE
		if(strcmp(*ppszName,DEVIO_CMD_IN_LINE_OPTIONNAL_PARAMETER) == 0 )
		{
			*ppszHandle = CmdInLineNextParam(*ppszName);
			*ppszName = NULL ;

			if(! (*ppszHandle) )
			{
				// il faut le HANDLE car pas de nom...
				usErreur = DEVIO_BAD_PARAMETERS;
			}
			else
			{
				// le HANDLE
				*phDevIOHandle = atoi(*ppszHandle);
			}
		}
		else
		{
			// le HAndle n'est pas indispensable car on a le nom.. c'est rien ou "?"
			*ppszHandle = CmdInLineNextParam(*ppszName);
			*phDevIOHandle = DEVIO_NO_HANDLE;
		}
	}
	else
	{
		// il faut le nom ou "?";
		usErreur = DEVIO_BAD_PARAMETERS;
		*phDevIOHandle = DEVIO_NO_HANDLE;
	}

return(usErreur);
}

USHORT DevIOConnectionInLine(PSZ pszCommandInLine,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_STATUS sStatus;
USHORT usObjectState;
_DEVIO_TIME sTime;
 _DEVIO_ID sDevIOId;
CHAR acConnectionName[DEVIO_LEN_OBJECT_LONG_NAME+1]; // nom du cannal utilisé pour la connexion
_DEVIO_OBJECT_HANDLE	hDevIOHandle = DEVIO_NO_HANDLE; // par défaut pas de handle
enum e_DEVIO_Acces usAcces = DEVIO_SYNCHRONE;	// par défaut : synchrone
USHORT usDevIORetryNumber = 0;					// par défaut, dans la configuration
ULONG ulDevIOSessionTime = 0;					// par défaut, dans la configuration
ULONG  ulDevIOInactivityDelay = 0;				// par défaut, dans la configuration
PSZ pszCommand,pszNextParam,pszName,pszHandle, pszAcces, pszDevIORetryNumber,pszDevIOSessionTime,pszDevIOInactivityDelay;
BOOL bError = FALSE ;

	pszCommand = pszNextParam = pszName = pszHandle = pszAcces = pszDevIORetryNumber = 
		pszDevIOSessionTime =pszDevIOInactivityDelay = NULL ;
	memset(&sDevIOId, 0, sizeof(sDevIOId));
	memset(acConnectionName,0,DEVIO_LEN_OBJECT_LONG_NAME+1);

	// décoder la commande
	// CNX<IdCmd><EquipmentName>[<EquipmentHandle><Acces><RetryNumber><SessionTime><InactivityDelay>]
	pszCommand = pszCommandInLine ; // on est calé sur le prefixe et l'ID CMD

	usErreur = DevIOCmdInLineExtractNameAndHandle(pszCommand,&pszName,&pszHandle, &hDevIOHandle);

	// paramtres optionnels ou à ? si d'autres paramètres derrières
	// optenir le type d'accès
	if(pszHandle)
	{
		pszAcces = 	CmdInLineNextParam(pszHandle);

		if(pszAcces)
		{
			if(strcmp(pszAcces,DEVIO_CMD_IN_LINE_OPTIONNAL_PARAMETER) != 0 )
			{
				// le type d'acces est précisé
				usAcces = atoi(pszAcces);
			}

			pszDevIORetryNumber = 	CmdInLineNextParam(pszAcces);

			if(pszDevIORetryNumber)
			{
				if(strcmp(pszDevIORetryNumber,DEVIO_CMD_IN_LINE_OPTIONNAL_PARAMETER) != 0 )
				{
					// le nombre de reprises est précisé
					usDevIORetryNumber = (USHORT)atoi(pszDevIORetryNumber);
				}

				pszDevIOSessionTime = 	CmdInLineNextParam(pszDevIORetryNumber);

				if(pszDevIOSessionTime)
				{
					if(strcmp(pszDevIOSessionTime,DEVIO_CMD_IN_LINE_OPTIONNAL_PARAMETER) != 0 )
					{
						// le temps de session est précisé
						ulDevIOSessionTime = atoi(pszDevIOSessionTime);
					}

					pszDevIOInactivityDelay = 	CmdInLineNextParam(pszDevIOSessionTime);

					if(pszDevIOInactivityDelay)
					{
						if(strcmp(pszDevIOInactivityDelay,DEVIO_CMD_IN_LINE_OPTIONNAL_PARAMETER) != 0 )
						{
							// le temps de session est précisé
							ulDevIOInactivityDelay = atoi(pszDevIOInactivityDelay);
						}
					}
				}
			}
		}
	}

	if(!usErreur)
	{
		// passer la commande.
		usErreur = DevIOConnect2(pszName,hDevIOHandle,usAcces,
								usDevIORetryNumber,ulDevIOSessionTime,
								ulDevIOInactivityDelay,
								&sStatus, &usObjectState,
								&sTime, &sDevIOId,acConnectionName);

		// rappeler la commande, l'ID commande et l'erreur
		bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,usErreur,psOptions);

		if(!bError)
		{
			bError = DevIoFormatObjectIDInLine(usMaxLenResponse,pusLenResponse,pszResponse,
														sDevIOId,psOptions);
			if(!bError)
			{
				bError = DevIoFormatObjectStateInLine(usMaxLenResponse,pusLenResponse,pszResponse,usObjectState,psOptions);

				if(!bError)
				{
					bError = DevIoFormatTimeInLine(usMaxLenResponse,pusLenResponse,pszResponse,sTime,psOptions);

					if(!bError)
					{
						bError = DevIoFormatStatusInLine(usMaxLenResponse,pusLenResponse,pszResponse,sStatus,psOptions);

						if(!bError)
						{
							bError = DevIoFormatStringInLine(usMaxLenResponse,pusLenResponse,pszResponse,
															acConnectionName);
						}
					}
				}
			}
		}

		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}
	else
	{
		DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,usErreur,psOptions);
		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}

	if(bError)
	{
		usErreur = DEVIO_TOO_SMALL ;
	}

return(usErreur);
}


USHORT DevIODisconnectionInLine(PSZ pszCommandInLine,USHORT usMaxLenResponse,
								PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
 
{
USHORT usErreur = DEVIO_OK;
_DEVIO_STATUS sStatus;
USHORT usObjectState;
_DEVIO_TIME sTime;
 _DEVIO_ID sDevIOId;
CHAR acConnectionName[DEVIO_LEN_OBJECT_LONG_NAME+1]; // nom du cannal utilisé pour la connexion
_DEVIO_OBJECT_HANDLE	hDevIOHandle = DEVIO_NO_HANDLE; // par défaut pas de handle
enum e_DEVIO_Acces usAcces = DEVIO_SYNCHRONE;	// par défaut : synchrone
PSZ pszCommand,pszNextParam,pszName,pszHandle, pszAcces;
BOOL bError = FALSE ;

	pszCommand = pszNextParam = pszName = pszHandle = pszAcces = NULL ;
	memset(&sDevIOId, 0, sizeof(sDevIOId));

	memset(acConnectionName,0,DEVIO_LEN_OBJECT_LONG_NAME+1);

	// décoder la commande
	// CNX<IdCmd><EquipmentName>[<EquipmentHandle><Acces><RetryNumber><SessionTime><InactivityDelay>]
	pszCommand = pszCommandInLine ; // on est calé sur le prefixe et l'ID CMD


	usErreur = DevIOCmdInLineExtractNameAndHandle(pszCommand,&pszName,&pszHandle, &hDevIOHandle);	
	
	// paramètres optionnels ou à ? si d'autres paramètres derrières
	// optenir le type d'accès
	if(pszHandle)
	{
		pszAcces = 	CmdInLineNextParam(pszHandle);

		if(pszAcces)
		{
			if(strcmp(pszAcces,DEVIO_CMD_IN_LINE_OPTIONNAL_PARAMETER) != 0 )
			{
				// le type d'acces est précisé
				usAcces = atoi(pszAcces);
			}
		}
	}

	if(!usErreur)
	{
		// passer la commande.
		usErreur = DevIODisconnect2(pszName,hDevIOHandle,usAcces,
								&sStatus, &usObjectState,
								&sTime, &sDevIOId,acConnectionName);

		// rappeler la commande, l'ID commande et l'erreur
		bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,usErreur,psOptions);

		if(!bError)
		{
			bError = DevIoFormatObjectIDInLine(usMaxLenResponse,pusLenResponse,pszResponse,
														sDevIOId,psOptions);
			if(!bError)
			{
				bError = DevIoFormatObjectStateInLine(usMaxLenResponse,pusLenResponse,pszResponse,usObjectState,psOptions);

				if(!bError)
				{
					bError = DevIoFormatTimeInLine(usMaxLenResponse,pusLenResponse,pszResponse,sTime,psOptions);

					if(!bError)
					{
						bError = DevIoFormatStatusInLine(usMaxLenResponse,pusLenResponse,pszResponse,sStatus,psOptions);
					}
				}
			}
		}
		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}
	else
	{
		DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,usErreur,psOptions);
		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}

	if(bError)
	{
		usErreur = DEVIO_TOO_SMALL ;
	}

return(usErreur);
}

USHORT DevIOOptionsOnOffInLine(PSZ pszParam, PBOOL pbOnOff)
{
USHORT usErreur = DEVIO_OK;

	// test si la chaine ON ou OFF est dans la commande d'option (une option à la fois)
	if(!_stricmp(pszParam,DEVIO_CMD_IN_LINE_OPTION_ON ))
	{
		*pbOnOff = TRUE ;
	}
	else if(!_stricmp(pszParam,DEVIO_CMD_IN_LINE_OPTION_OFF ))
	{
		*pbOnOff = FALSE ;
	}
	else
	{
		usErreur = DEVIO_BAD_PARAMETERS ;
	}

return(usErreur);
}

USHORT DevIOOptionsInLine(PSZ pszCommandInLine,USHORT usMaxLenResponse,
							PSIZE_T pusLenResponse, PSZ pszResponse,
							_PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_OK ;
BOOL   bError, bOnOff;
PSZ pszParam;

	pszParam = pszCommandInLine;

	while (pszParam && !usErreur)
		if (pszParam = 	CmdInLineNextParam(pszParam))
			if (!_stricmp(pszParam,DEVIO_CMD_IN_LINE_OPTION_TEXT))
			{
				if (pszParam = CmdInLineNextParam(pszParam))
				{
					if (!(usErreur = DevIOOptionsOnOffInLine(pszParam, &bOnOff)))	
						psOptions->FlagModeText = bOnOff;
				}
				else
					usErreur = DEVIO_BAD_PARAMETERS;
			}
			else if (!_stricmp(pszParam,DEVIO_CMD_IN_LINE_OPTION_STATUS))
			{
				if (pszParam = CmdInLineNextParam(pszParam))
				{
					if (!(usErreur = DevIOOptionsOnOffInLine(pszParam, &bOnOff)))	
						psOptions->FlagStatus = bOnOff;
				}
				else
					usErreur = DEVIO_BAD_PARAMETERS;
			}
			else if (!_stricmp(pszParam,DEVIO_CMD_IN_LINE_OPTION_DTIME))
			{
				if (pszParam = CmdInLineNextParam(pszParam))
				{
					if (!(usErreur = DevIOOptionsOnOffInLine(pszParam, &bOnOff)))	
						psOptions->FlagTime = bOnOff;
				}
			}
			else if (!_stricmp(pszParam,DEVIO_CMD_IN_LINE_OPTION_IDENT))
			{
				if (pszParam = CmdInLineNextParam(pszParam))
				{
					if (!(usErreur = DevIOOptionsOnOffInLine(pszParam, &bOnOff)))	
						psOptions->FlagId = bOnOff;
				}
				else
					usErreur = DEVIO_BAD_PARAMETERS;
			}
			else if (!_stricmp(pszParam,DEVIO_CMD_IN_LINE_OPTION_ETEXT))
			{
				if (pszParam = CmdInLineNextParam(pszParam))
				{
					if (!(usErreur = DevIOOptionsOnOffInLine(pszParam, &bOnOff)))	
						psOptions->FlagErrorText = bOnOff;
				}
				else
					usErreur = DEVIO_BAD_PARAMETERS;
			}
			else
				usErreur = DEVIO_BAD_PARAMETERS;

	
	// rappeler la commande, l'ID commande et l'erreur
	bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommandInLine,
											usErreur,psOptions);
	DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);		

return(usErreur);
}

USHORT DevIODebugInLine(PSZ pszCommand,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
BOOL   bError;

	// rappeler la commande, l'ID commande et l'erreur
	bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,
											usErreur,psOptions);

	DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);		

return(usErreur);
}

USHORT DevIOReadDayTimeInLine(PSZ pszCommand,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_OK ;
_DEVIO_STATUS sStatus;
USHORT usObjectState;
_DEVIO_TIME sTime;
_DEVIO_ID sDevIOId;
_DEVIO_DAY_TIME_VALUE sDayTimeValue;
enum e_DEVIO_Acces usAcces = DEVIO_SYNCHRONE;	// par défaut : synchrone
_DEVIO_OBJECT_HANDLE	hDevIOHandle = DEVIO_NO_HANDLE; 
PSZ pszName,pszHandle, pszAcces;
BOOL   bError;

	pszName = pszHandle = pszAcces =  NULL ;
	memset(&sDevIOId, 0, sizeof(sDevIOId));

	usErreur = DevIOCmdInLineExtractNameAndHandle(pszCommand,&pszName,&pszHandle, &hDevIOHandle);

	// paramtres optionnels ou à ? si d'autres paramètres derrières
	// optenir le type d'accès
	if(pszHandle)
	{
		// le HANDLE est précisé ou à ?, donc peut-être des paramètres derrière...
		pszAcces = 	CmdInLineNextParam(pszHandle);

		if(pszAcces)
		{
			if(strcmp(pszAcces,DEVIO_CMD_IN_LINE_OPTIONNAL_PARAMETER) != 0 )
			{
				// le type d'acces est précisé
				usAcces = atoi(pszAcces);
			}
		}
	}

	if(!usErreur)
	{
		usErreur = DevIOReadDayTime2(pszName,hDevIOHandle, usAcces, &sDayTimeValue,
						          &sStatus, &usObjectState, &sTime, &sDevIOId);

		// rappeler la commande, l'ID commande et l'erreur
		bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,
									pszResponse,pszCommand,	usErreur,psOptions);

		if(!bError)
		{
			bError = DevIoFormatObjectIDInLine(usMaxLenResponse,pusLenResponse,pszResponse,
														sDevIOId,psOptions);
			if(!bError)
			{
				_DEVIO_CMD_RESPONSE_LIGNE_OPTIONS sOptionDayTime;
				sOptionDayTime.FlagTime = TRUE;
				sOptionDayTime.FlagModeText = TRUE;

				bError = DevIoFormatTimeInLine(usMaxLenResponse,pusLenResponse,pszResponse,
															sDayTimeValue.sTime, &sOptionDayTime);

				if(!bError)
				{
					bError = DevIoFormatObjectStateInLine(usMaxLenResponse,pusLenResponse,
																pszResponse,usObjectState,psOptions);

					if(!bError)
					{
						bError = DevIoFormatTimeInLine(usMaxLenResponse,pusLenResponse,pszResponse,
															sTime,psOptions);

						if(!bError)
						{
							bError = DevIoFormatStatusInLine(usMaxLenResponse,pusLenResponse,pszResponse,
															sStatus,psOptions);
						}
					}
				}
			}
		}

		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}
	else
	{
		DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,usErreur,psOptions);
		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}

return(usErreur);
}

USHORT DevIOWriteDayTimeInLine(PSZ pszCommand,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
BOOL   bError;

	// rappeler la commande, l'ID commande et l'erreur
	bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,
											usErreur,psOptions);

	DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);		

return(usErreur);
}

USHORT DevIOReadPeriodicInLine(PSZ pszCommand,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_OK ;
BOOL   bError;
PSZ pszName,pszHandle,pszPeriodicity,pszStartStop;
_DEVIO_OBJECT_HANDLE hDevIOHandle;
USHORT usStartStop;
ULONG ulPeriodicity;
_DEVIO_ID sDevIOId;
BOOL bOnOff;

	pszName = pszHandle = pszPeriodicity = pszStartStop = NULL;
	memset(&sDevIOId, 0, sizeof(sDevIOId));

	// PERIOD_READxx (name | ?) ( Handle | ? ) (ON | OFF) (periodicity)

	usErreur = DevIOCmdInLineExtractNameAndHandle(pszCommand,&pszName,&pszHandle, &hDevIOHandle);	
	
	if(pszHandle)
	{
		pszStartStop = CmdInLineNextParam(pszHandle);

		if(pszStartStop)
		{
			// on ou of du cycle...
			usErreur = DevIOOptionsOnOffInLine(pszStartStop, &bOnOff);

			if(!usErreur)
			{
				usStartStop = (bOnOff == TRUE) ? DEVIO_START: DEVIO_STOP ;

				pszPeriodicity = CmdInLineNextParam(pszStartStop);

				if(pszPeriodicity)
				{
					ulPeriodicity = atol(pszPeriodicity);
				}
				else
				{
					if (usStartStop == DEVIO_START)
						usErreur = DEVIO_BAD_PARAMETERS ;
					else
						// Dans le cas d'un arrêt, la prériodicité n'est pas nécessaire
						ulPeriodicity = 0;
				}
			}
		}
		else
			usErreur = DEVIO_BAD_PARAMETERS ;
	}
	else
		usErreur = DEVIO_BAD_PARAMETERS ;

	if(!usErreur)
	{
		usErreur = DevIOReadPeriodic2(pszName,	hDevIOHandle,   usStartStop,
											 ulPeriodicity,&sDevIOId);

		// rappeler la commande, l'ID commande et l'erreur
		bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,
												usErreur,psOptions);
		if(!bError)
		{
			bError = DevIoFormatStringInLine(usMaxLenResponse,pusLenResponse,pszResponse,
																pszStartStop);
			if(!bError)
			{
				bError = DevIoFormatObjectIDInLine(usMaxLenResponse,pusLenResponse,pszResponse,sDevIOId,
													psOptions);
			}
		}
		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}
	else
	{
		DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,usErreur,psOptions);
		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}

return(usErreur);
}

USHORT DevIOReadInLine(PSZ pszCommand,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_STATUS sStatus;
USHORT usObjectState;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
 _DEVIO_ID sDevIOId;
_DEVIO_OBJECT_HANDLE	hDevIOHandle = DEVIO_NO_HANDLE; // par défaut pas de handle
enum e_DEVIO_Acces usAcces = DEVIO_SYNCHRONE;	// par défaut : synchrone
PSZ pszName,pszHandle, pszAcces;
BOOL bError = FALSE ;
_DEVIO_DB_INFOS sDevIOInfos;
PVOID pvData = NULL ;

	pszName = pszHandle = pszAcces =  NULL ;
	memset(&sValue, 0, sizeof(sValue));
	memset(&sDevIOId, 0, sizeof(sDevIOId));


	usErreur = DevIOCmdInLineExtractNameAndHandle(pszCommand,&pszName,&pszHandle, &hDevIOHandle);

	// paramtres optionnels ou à ? si d'autres paramètres derrières
	// optenir le type d'accès
	if(pszHandle)
	{
		// le HANDLE est précisé ou à ?, donc peut-être des paramètres derrière...
		pszAcces = 	CmdInLineNextParam(pszHandle);

		if(pszAcces)
		{
			if(strcmp(pszAcces,DEVIO_CMD_IN_LINE_OPTIONNAL_PARAMETER) != 0 )
			{
				// le type d'acces est précisé
				usAcces = atoi(pszAcces);
			}
		}
	}

	if(!usErreur)
	{
		// obtenir la taille maximale des ARRAY...
		DevIoDBGetGeneralInfos(&sDevIOInfos);

		sValue.sBuffer.usLengthMax = sDevIOInfos.usMaxSizeArray ;

		if(sValue.sBuffer.usLengthMax)
		{
			// dynamique...
			pvData = sValue.sBuffer.pvData = MemAlloc(sValue.sBuffer.usLengthMax);
		}
		
		usErreur = DevIORead2( pszName,	hDevIOHandle, usAcces,
								&sValue, &sStatus,&usObjectState,&sTime,
								&sDevIOId);

		// rappeler la commande, l'ID commande et l'erreur
		bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,
									pszResponse,pszCommand,	usErreur,psOptions);

		if(!bError)
		{
			bError = DevIoFormatObjectIDInLine(usMaxLenResponse,pusLenResponse,pszResponse,
														sDevIOId,psOptions);
			if(!bError)
			{
				
				bError = DevIoFormatObjectValueInLine(usMaxLenResponse,pusLenResponse,
																pszResponse,
																sDevIOId.usObjectType,
																sValue,psOptions);

				if(!bError)
				{
					bError = DevIoFormatObjectStateInLine(usMaxLenResponse,pusLenResponse,
																pszResponse,usObjectState,psOptions);

					if(!bError)
					{
						bError = DevIoFormatTimeInLine(usMaxLenResponse,pusLenResponse,pszResponse,
															sTime,psOptions);

						if(!bError)
						{
							bError = DevIoFormatStatusInLine(usMaxLenResponse,pusLenResponse,pszResponse,
															sStatus,psOptions);
						}
					}
				}
			}
		}

		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}	
	else
	{
		// rappeler la commande, l'ID commande et l'erreur
		DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,
									pszResponse,pszCommand,	usErreur,psOptions);

		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}

	if (pvData)
		MemFree (pvData);

return(usErreur);
}

USHORT DevIOCmdInLineText2Bin  (USHORT usDevIOType, PSZ pszParam, PVOID pvData)
{
	USHORT usErreur = DEVIO_OK;

	switch (usDevIOType)
	{
	case DEVIO_DATA_CHAR :
		*(PCHAR)pvData = pszParam[0];
		break;
	case DEVIO_DATA_UCHAR :
		*(PUCHAR)pvData = pszParam[0];
		break;

	case DEVIO_DATA_BOOL:
		if (!_stricmp(pszParam, "TRUE") || !_stricmp(pszParam, "1"))
			*(PBOOL)pvData = TRUE;
		else if (!_stricmp(pszParam, "FALSE") || !_stricmp(pszParam, "0"))
			*(PBOOL)pvData = FALSE;
		else
			usErreur = DEVIO_BAD_PARAMETERS;
		break;

	case DEVIO_DATA_BYTE :
		*(PBYTE)pvData = (BYTE)atof(pszParam);
		break;

	case DEVIO_DATA_SHORT :
		*(PSHORT)pvData = (SHORT)atof(pszParam);
		break;

	case DEVIO_DATA_USHORT :
		*(PUSHORT)pvData = (USHORT)atof(pszParam);
		break;

	case DEVIO_DATA_INT :
		*(PINT)pvData = (INT)atof(pszParam);
		break;

	case DEVIO_DATA_UINT :
		*(PUINT)pvData = (UINT)atof(pszParam);
		break;

	case DEVIO_DATA_LONG :
		*(PLONG)pvData = (LONG)atof(pszParam);
		break;

	case DEVIO_DATA_ULONG :
		*(PULONG)pvData = (ULONG)atof(pszParam);
		break;

	case DEVIO_DATA_FLOAT :
		*(PFLOAT)pvData = (FLOAT)atof(pszParam);
		break;

	case DEVIO_DATA_DOUBLE :
		*(PDOUBLE)pvData = (DOUBLE)atof(pszParam);
		break;

	default:
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

	return usErreur;
}

USHORT DevIOCmdInLineText2Value (USHORT usDevIOType, PSZ pszParam, _PDEVIO_VALUE psValue)
{
	USHORT usErreur = DEVIO_OK;

	switch (usDevIOType)
	{
	case DEVIO_DATA_CHAR :
		psValue->c = pszParam[0];
		break;
	case DEVIO_DATA_UCHAR :
		psValue->uc = pszParam[0];
		break;

	case DEVIO_DATA_BOOL:
		if (!_stricmp(pszParam, "TRUE") || !_stricmp(pszParam, "1"))
			psValue->b = TRUE;
		else if (!_stricmp(pszParam, "FALSE") || !_stricmp(pszParam, "0"))
			psValue->b = FALSE;
		else
			usErreur = DEVIO_BAD_PARAMETERS;
		break;

	case DEVIO_DATA_BYTE :
	case DEVIO_DATA_SHORT :
	case DEVIO_DATA_USHORT :
	case DEVIO_DATA_INT :
	case DEVIO_DATA_UINT :
	case DEVIO_DATA_LONG :
	case DEVIO_DATA_ULONG :
	case DEVIO_DATA_FLOAT :
	case DEVIO_DATA_DOUBLE :
		usErreur = DevIoDouble2Value(usDevIOType, atof(pszParam), psValue);
		break;

	default:
		usErreur = DEVIO_NOT_SUPPORTED;
		break;
	}

	return usErreur;
}

USHORT DevIOWriteInLine(PSZ pszCommand,USHORT usMaxLenResponse,
						   PSIZE_T pusLenResponse, PSZ pszResponse,
						   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_OK ;
BOOL   bError;
PSZ pszNextParam,pszName,pszHandle, pszAcces, pszValeur;
_DEVIO_OBJECT_HANDLE hDevIOHandle = DEVIO_NO_HANDLE; // par défaut pas de handle
enum e_DEVIO_Acces usAcces = DEVIO_ASYNCHRONE;	// par défaut : asynchrone
_DEVIO_ID sDevIOId;
_DEVIO_VALUE sValue;
_DEVIO_STATUS sStatus;
USHORT usObjectState;
_DEVIO_TIME sTime;
PVOID pvBuffer = NULL;


	pszNextParam = pszName = pszHandle = pszAcces =  NULL ;
	memset(&sValue, 0, sizeof(sValue));
	memset(&sDevIOId, 0, sizeof(sDevIOId));


	usErreur = DevIOCmdInLineExtractNameAndHandle(pszCommand,&pszName,&pszHandle, &hDevIOHandle);


	if (!usErreur)
	{
		if (pszHandle)
		{
			// le HANDLE est précisé ou à ?

			pszAcces =	CmdInLineNextParam(pszHandle);
			if (pszAcces)
			{
				if(strcmp(pszAcces,DEVIO_CMD_IN_LINE_OPTIONNAL_PARAMETER) != 0 )
				{
					// le type d'acces est précisé
					usAcces = atoi(pszAcces);
				}

				usErreur = DevIOGetIdentity(pszName, hDevIOHandle, &sDevIOId);

				if (!usErreur)
				{
					pszValeur =	CmdInLineNextParam(pszAcces);

					if (pszValeur)
					{
						if (sDevIOId.usObjectType != DEVIO_DATA_ARRAY)
						{
							// Donnée de type simple

							usErreur = DevIOCmdInLineText2Value (sDevIOId.usObjectType, pszValeur, &sValue);
						}
						else
						{
							// Donnée de type tableau

							pvBuffer = MemAlloc(sDevIOId.usBufferLengthMax);
							if (pvBuffer)
							{
								USHORT i, sizeOfType, nbMaxValues;

								sValue.sBuffer.pvData = pvBuffer;
								sValue.sBuffer.usLengthMax = sDevIOId.usBufferLengthMax;
								sValue.sBuffer.usLength = 0;
								sValue.sBuffer.usObjectType = sDevIOId.usBufferObjectType;

								sizeOfType = DevIoGetSizeType (sValue.sBuffer.usObjectType);
								nbMaxValues = DevIOMaxNumberOfValueInBuffer (&sValue);

								for (i=0; i < nbMaxValues && !usErreur; i++)
								{
									usErreur = DevIOCmdInLineText2Bin (sValue.sBuffer.usObjectType, pszValeur, (PBYTE)sValue.sBuffer.pvData + (sizeOfType * i));

									if (!usErreur)
									{
										// Une valeur en plus
										sValue.sBuffer.usLength += sizeOfType;

										// Pasage à la valeur suivant
										pszValeur =	CmdInLineNextParam(pszValeur);

										if (!pszValeur)
											// C'est terminé
											break;
									}
								}

								if (sValue.sBuffer.usLength == sValue.sBuffer.usLengthMax)
								{
									pszValeur = CmdInLineNextParam(pszValeur);

									if (pszValeur)
									{
										// Le buffer est au max et il reste encore une ou plusieurs valeurs !!!
										usErreur = DEVIO_TOO_SMALL;
									}
								}
							}
							else
							{
								usErreur = DEVIO_SYSTEM_ERROR;
							}
						}
					}
					else
					{
						// Il manque la ou les valeurs
						usErreur = DEVIO_BAD_PARAMETERS;
					}
				}
			 }
			 else
			 {
				// Il manque des paramètres obligatoires
				usErreur = DEVIO_BAD_PARAMETERS;
			 }
		}
		else
		{
			// Il manque des paramètres obligatoires
			usErreur = DEVIO_BAD_PARAMETERS;
		}
	}


	if (!usErreur)
	{
		// L'horodatage est initialisée à l'heure courante
		DevIOGetTime(&sTime);

		usErreur = DevIOWrite2(pszName,hDevIOHandle, usAcces, &sValue,
						  &sStatus, &usObjectState, &sTime, &sDevIOId);

		bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,usErreur,psOptions);

		if(!bError)
		{
			bError = DevIoFormatObjectIDInLine(usMaxLenResponse,pusLenResponse,pszResponse,
														sDevIOId,psOptions);
			if(!bError)
			{
				
				bError = DevIoFormatObjectValueInLine(usMaxLenResponse,pusLenResponse,
																pszResponse,
																sDevIOId.usObjectType,
																sValue,psOptions);

				if(!bError)
				{
					bError = DevIoFormatObjectStateInLine(usMaxLenResponse,pusLenResponse,
																pszResponse,usObjectState,psOptions);

					if(!bError)
					{
						bError = DevIoFormatTimeInLine(usMaxLenResponse,pusLenResponse,pszResponse,
															sTime,psOptions);

						if(!bError)
						{
							bError = DevIoFormatStatusInLine(usMaxLenResponse,pusLenResponse,pszResponse,
															sStatus,psOptions);
						}
					}
				}
			}
		}

		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}
	else
	{

		DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,
												usErreur,psOptions);

		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);		
	}

	if (pvBuffer)
		MemFree (pvBuffer);

return(usErreur);
}


USHORT DevIOVersionInLine(PSZ pszCommand,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
BOOL   bError;
_DEVIO_VERSION sDevIOVersion;

	usErreur = DevIOGetVersion(&sDevIOVersion);

	// rappeler la commande, l'ID commande et l'erreur
	bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,
											usErreur,psOptions);

	if(!bError)
	{
		if(!usErreur)
		{
			// la version sous forme affichable
			*pusLenResponse += sprintf(&pszResponse[*pusLenResponse],
								"[%s %s %02u %02u]",
								sDevIOVersion.achId,sDevIOVersion.achName,
								sDevIOVersion.usVersion,sDevIOVersion.usRevision);
		}
	}

	DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);

return(usErreur);
}


USHORT DevIOSuspendResumeInLine(PSZ pszCommand,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_OK ;
BOOL   bError;
PSZ pszName,pszHandle;
_DEVIO_OBJECT_HANDLE hDevIOHandle;
_DEVIO_ID sDevIOId;

	pszName = pszHandle = NULL ;
	memset(&sDevIOId, 0, sizeof(sDevIOId));

	usErreur = DevIOCmdInLineExtractNameAndHandle(pszCommand,&pszName,&pszHandle, &hDevIOHandle);	

	if(!usErreur)
	{
		if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_SUSPEND))
			usErreur = DevIOSuspend2(pszName,hDevIOHandle,&sDevIOId);	
		else
			usErreur = DevIOResume2(pszName,hDevIOHandle,&sDevIOId);	

		// rappeler la commande, l'ID commande et l'erreur
		bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,
												usErreur,psOptions);
		if(!bError)
		{
			if(!bError)
			{
				bError = DevIoFormatObjectIDInLine(usMaxLenResponse,pusLenResponse,pszResponse,sDevIOId,
													psOptions);
			}
		}

		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}
	else
	{
		DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,usErreur,psOptions);
		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}

return(usErreur);
}


USHORT DevIOFileInLine(PSZ pszCommand,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
BOOL   bError;

/*
	usErreur = DevIOFile(PSZ pszName,_DEVIO_OBJECT_HANDLE	hDevIOHandle,
					  enum e_DEVIO_Access usAccess,_PDEVIO_FILE_ATTRIBUTS psFileAttributs,
					  _PDEVIO_STATUS psStatus,PUSHORT pusObjectState,_PDEVIO_TIME psTime,
					  _PDEVIO_ID psDevIOId);
*/

	// rappeler la commande, l'ID commande et l'erreur
	bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,
											usErreur,psOptions);

	DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);

return(usErreur);
}


USHORT DevIOHistoInLine(PSZ pszCommand,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;

_DEVIO_STATUS sStatus;
USHORT usObjectState;
_DEVIO_TIME sTime;
 _DEVIO_ID sDevIOId;
_DEVIO_OBJECT_HANDLE	hDevIOHandle = DEVIO_NO_HANDLE; // par défaut pas de handle
enum e_DEVIO_Acces usAcces = DEVIO_ASYNCHRONE;	// par défaut : asynchrone
PSZ pszNextParam,pszName,pszHandle, pszAcces;
BOOL bError = FALSE ;
PVOID pvData = NULL ;

	pszNextParam = pszName = pszHandle = pszAcces =  NULL ;
	memset(&sDevIOId, 0, sizeof(sDevIOId));

	// décoder la commande
	// HISTO <IdCmd><Historical>[<HistoricalHandle><Acces>]

	usErreur = DevIOCmdInLineExtractNameAndHandle(pszCommand,&pszName,&pszHandle, &hDevIOHandle);

	// paramtres optionnels ou à ? si d'autres paramètres derrières
	// optenir le type d'accès
	if(pszHandle)
	{
		// le HANDLE est précisé ou à ?, donc peut-être des paramètres derrière...
		pszAcces = 	CmdInLineNextParam(pszHandle);

		if(pszAcces)
		{
			if(strcmp(pszAcces,DEVIO_CMD_IN_LINE_OPTIONNAL_PARAMETER) != 0 )
			{
				// le type d'acces est précisé
				usAcces = atoi(pszAcces);
			}
		}
	}

	if(!usErreur)
	{
		usErreur = DevIOHistorical2(pszName,hDevIOHandle, usAcces,NULL,
					  &sStatus,&usObjectState,&sTime,&sDevIOId);

		// rappeler la commande, l'ID commande et l'erreur
		bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,
									pszResponse,pszCommand,	usErreur,psOptions);

		if(!bError)
		{
			bError = DevIoFormatObjectIDInLine(usMaxLenResponse,pusLenResponse,pszResponse,
														sDevIOId,psOptions);

			if(!bError)
			{
				bError = DevIoFormatObjectStateInLine(usMaxLenResponse,pusLenResponse,
															pszResponse,usObjectState,psOptions);

				if(!bError)
				{
					bError = DevIoFormatTimeInLine(usMaxLenResponse,pusLenResponse,pszResponse,
														sTime,psOptions);

					if(!bError)
					{
						bError = DevIoFormatStatusInLine(usMaxLenResponse,pusLenResponse,pszResponse,
														sStatus,psOptions);
					}
				}
			}
		}

		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}
	else
	{
		DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,usErreur,psOptions);
		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}

return(usErreur);
}

USHORT DevIoStartObjectEventTcpip(SOCKET sSocket,
								  _DEVIO_OBJECT_HANDLE	hDevIOHandle,
								   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_OK;
PDEVIO_EVENT_APITCPIP psLast,psAbonne ;

	// liste chainées sur les demandes
	psLast = psAbonne = pEventApiTcpipList ;

	while( (psAbonne) )
	{
		// est-ce que la données est déjà en abonnement pour ce client
		if((psAbonne->hDevIoObjectHandle == hDevIOHandle) 
				&& (psAbonne->sSocket == sSocket ) )
		{
			// cette extension de même référence pour ce même client existe déjà
			usErreur = DEVIO_ALREADY ;
			break;
		}
		else
		{
			// mémoriser la dernière extension de la liste
			psLast = psAbonne ;
			// passer à la suivante
			psAbonne = psAbonne->pNext ;
		}
	}

	if(!usErreur)
	{
		// ok pas d'erreur donc on a blayé toutes les extensions et il n'y en a pas de
		// similaire => on ajoute à la fin de la liste

		// on alloue la structure extension
		psAbonne = MemAlloc(sizeof(DEVIO_EVENT_APITCPIP) );

		if(psAbonne)
		{
			psAbonne->pNext = NULL ;
			psAbonne->sSocket = sSocket;
			psAbonne->hDevIoObjectHandle = hDevIOHandle;
			psAbonne->sOptions = *psOptions ;

			if(psLast )
			{
				// il y a au moins une extension
				psLast->pNext = psAbonne;
			}
			else
			{
				pEventApiTcpipList = psAbonne;
			}
		}
		else
		{
			// Pb allocation
			usErreur = DEVIO_SYSTEM_ERROR ;
		}
	}


return(usErreur);
}


USHORT DevIOSetDataServerAPITcpIp(PSZ pszName,
									_PDEVIO_PASSPORT psPassport,
									enum e_DEVIO_IOType usDevioObjectType,
									_DEVIO_VALUE sValue,
									_DEVIO_STATE usObjectState,
									_DEVIO_TIME  sTime)
{
USHORT usErreur = DEVIO_OK;
PDEVIO_EVENT_APITCPIP psAbonne ;
BOOL  bError;
SIZE_T	usLenResponse=0; 
UCHAR	auchResponse[DEVIO_LEN_CMD_RESP_LIGNE*2];// buffer de fourniture des réponses

	// liste chainées sur les demandes
	psAbonne = pEventApiTcpipList ;

	while( (psAbonne) )
	{
		// est-ce que la données est déjà en abonnement pour ce client
		if(psAbonne->hDevIoObjectHandle == psPassport->sId.hObjectHandle) 
		{
			// Ok c'est un abonnement à l'entité
			// rappeler la commande, l'ID commande et l'erreur
			bError = DevIoFormatStartResponseInLine(DEVIO_LEN_CMD_RESP_LIGNE,&usLenResponse,
										auchResponse,DEVIO_CMD_IN_LINE_EVENT,
										DEVIO_OK,&psAbonne->sOptions);

			if(!bError)
			{
				bError = DevIoFormatObjectIDInLine(DEVIO_LEN_CMD_RESP_LIGNE,&usLenResponse,auchResponse,
															psPassport->sId,&psAbonne->sOptions);
				if(!bError)
				{
					
					bError = DevIoFormatObjectValueInLine(DEVIO_LEN_CMD_RESP_LIGNE,&usLenResponse,
																	auchResponse,
																	psPassport->sId.usObjectType,
																	sValue,
																	&psAbonne->sOptions);

					if(!bError)
					{
						bError = DevIoFormatObjectStateInLine(DEVIO_LEN_CMD_RESP_LIGNE,&usLenResponse,
																	auchResponse,usObjectState,
																	&psAbonne->sOptions);

						if(!bError)
						{
							bError = DevIoFormatTimeInLine(DEVIO_LEN_CMD_RESP_LIGNE,&usLenResponse,
																auchResponse,
																sTime,
																&psAbonne->sOptions);
						}
					}
				}
			}

			DevIoFormatEndResponseInLine(DEVIO_LEN_CMD_RESP_LIGNE,&usLenResponse,auchResponse);
		}

		// transmettre à l'abonné
		send(psAbonne->sSocket,(PCHAR)auchResponse,(INT)usLenResponse,MSG_DONTROUTE);

		memset(auchResponse,0,sizeof(auchResponse));
		usLenResponse = 0 ;

		psAbonne = psAbonne->pNext;
	}

return(usErreur);
}

USHORT DevIOEventInLineStart(SOCKET sSocket,PSZ pszCommandInLine,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_OK;
_DEVIO_OBJECT_HANDLE	hDevIOHandle = DEVIO_NO_HANDLE; // par défaut pas de handle
PSZ pszCommand,pszNextParam,pszName,pszHandle, pszAcces;
BOOL bError = FALSE ;
_DEVIO_PASSPORT sPassportObject;
 _DEVIO_ID sDevIOId;
_DEVIO_STATUS sStatus;
USHORT usObjectState;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
_DEVIO_DB_INFOS sDevIOInfos;
PVOID pvData = NULL ;

	DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommandInLine,DEVIO_NOT_SUPPORTED,psOptions);
	DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);

	return DEVIO_NOT_SUPPORTED;

	pszCommand = pszNextParam = pszName = pszHandle = pszAcces =  NULL ;
	memset(&sDevIOId, 0, sizeof(sDevIOId));

	// décoder la commande
	// READ <IdCmd><EquipmentName>[<EquipmentHandle><Acces>]

	pszCommand = pszCommandInLine ; // on est calé sur le prefixe et l'ID CMD

	usErreur = DevIOCmdInLineExtractNameAndHandle(pszCommand,&pszName,&pszHandle, &hDevIOHandle);

	if(!usErreur)
	{
		// on s'abonne aux modifications de valeurs ou états d'une entité
		// on enregistre la demande..
		// enregistrer la demande
		usErreur = DevIOGetPassport(pszName,
										hDevIOHandle,&sPassportObject);
		
		if(!usErreur)
		{
			usErreur = DevIoStartObjectEventTcpip(sSocket,
												sPassportObject.sId.hObjectHandle,
												psOptions);

			if(!usErreur)
			{
				// mémoriser la fonction TCPIP en abonnement...
				sPassportObject.sMem.psHeader->ulClients |= DEVIO_TCPIP ;
			}
		}
	}

	if(!usErreur)
	{
		// obtenir la taille maximale des ARRAY...
		DevIoDBGetGeneralInfos(&sDevIOInfos);

		sValue.sBuffer.usLengthMax = sDevIOInfos.usMaxSizeArray ;

		if(sValue.sBuffer.usLengthMax)
		{
			// dynamique...
			pvData = sValue.sBuffer.pvData = MemAlloc(sValue.sBuffer.usLengthMax);
		}

		usErreur = DevIORead2( pszName,	hDevIOHandle, DEVIO_MEMORY,
								&sValue, &sStatus,&usObjectState,&sTime,
								&sDevIOId);
	}	

	// rappeler la commande, l'ID commande et l'erreur
	bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,
								pszResponse,pszCommand,	usErreur,psOptions);

	if(!bError)
	{
		bError = DevIoFormatObjectIDInLine(usMaxLenResponse,pusLenResponse,pszResponse,
													sDevIOId,psOptions);
		if(!bError)
		{
			
			bError = DevIoFormatObjectValueInLine(usMaxLenResponse,pusLenResponse,
															pszResponse,
															sDevIOId.usObjectType,
															sValue,psOptions);

			if(pvData)
			{
				MemFree(pvData);
			}

			if(!bError)
			{
				bError = DevIoFormatObjectStateInLine(usMaxLenResponse,pusLenResponse,
															pszResponse,usObjectState,psOptions);

				if(!bError)
				{
					bError = DevIoFormatTimeInLine(usMaxLenResponse,pusLenResponse,pszResponse,
														sTime,psOptions);

					if(!bError)
					{
						bError = DevIoFormatStatusInLine(usMaxLenResponse,pusLenResponse,pszResponse,
														sStatus,psOptions);

					}
				}
			}
		}
	}

	DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);

return(usErreur);
}

USHORT DevIOEventInLineStop(PSZ pszCommandInLine,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
BOOL   bError;


	// rappeler la commande, l'ID commande et l'erreur
	bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,
											pszCommandInLine,
											usErreur,psOptions);

	DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);		

return(usErreur);
}


USHORT DevIOArchiveInLine(PSZ pszCommand,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
BOOL   bError;
PSZ pszName,pszHandle,pszPeriodicity,pszStartStop;
_DEVIO_OBJECT_HANDLE hDevIOHandle;
USHORT usStartStop;
_DEVIO_ID sDevIOId;
BOOL bOnOff;

	pszName = pszHandle = pszPeriodicity = pszStartStop = NULL;
	memset(&sDevIOId, 0, sizeof(sDevIOId));

	// ARCHIVExx (name | ?) [ Handle | ? ] (ON | OFF) 

	usErreur = DevIOCmdInLineExtractNameAndHandle(pszCommand,&pszName,&pszHandle, &hDevIOHandle);	
	
	// paramètres optionnels ou à ? si d'autres paramètres derrières
	// optenir le type d'accès
	if(pszHandle)
	{
		pszStartStop = 	CmdInLineNextParam(pszHandle);

		if(pszStartStop)
		{
			// on ou of du cycle...
			usErreur = DevIOOptionsOnOffInLine(pszStartStop, &bOnOff);

			if(!usErreur)
			{
				usStartStop = (bOnOff == TRUE) ? DEVIO_START: DEVIO_STOP ;
			}
			else
				usErreur = DEVIO_BAD_PARAMETERS;
		}
		else
			usErreur = DEVIO_BAD_PARAMETERS;
	}
	else
		usErreur = DEVIO_BAD_PARAMETERS;

	if(!usErreur)
	{
		usErreur = DevIOArchive(pszName, hDevIOHandle,  usStartStop,  &sDevIOId);

		// rappeler la commande, l'ID commande et l'erreur
		bError = DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,
												usErreur,psOptions);
		if(!bError)
		{
			bError = DevIoFormatStringInLine(usMaxLenResponse,pusLenResponse,pszResponse,
																pszStartStop);
			if(!bError)
			{
				bError = DevIoFormatObjectIDInLine(usMaxLenResponse,pusLenResponse,pszResponse,sDevIOId,
													psOptions);
			}
		}

		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}
	else
	{
		DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,usErreur,psOptions);
		DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
	}

return(usErreur);
}


USHORT DevIOStartICInLine(PSZ pszCommand,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
PSZ pszName,pszHandle;
_DEVIO_OBJECT_HANDLE hDevIOHandle;
UCHAR  achApiricName[LENMNEMO+1];
_DEVIO_PASSPORT sPassportObject;

	pszName = pszHandle = NULL;

	// START_IC (name | ?) [ Handle | ? ] 

	usErreur = DevIOCmdInLineExtractNameAndHandle(pszCommand, &pszName, &pszHandle, &hDevIOHandle);	

	if(!usErreur)
	{
		usErreur = DevIOGetPassport( pszName, hDevIOHandle, &sPassportObject );

		if (!usErreur && sPassportObject.psChannel->hWntHandle == NULL)
		{
			//ED26032007 : pour permettre un même nom sur une même machine (multiserveur)
			sprintf(achApiricName, "%s%s", pszDevIONameServeur, sPassportObject.psChannel->sHeader.aucName);

			// fermeture boite aux lettres
			MbxClose(achApiricName);

			DevIOKillApiricProcess(achApiricName);

			// initialisation des ports
			DevIOChannelInterfaceInitialisation(sPassportObject.psChannel->usChannelInterfaceNumber);

			DevIOSendInitIncomingCall( sPassportObject.psChannel->usChannelInterfaceNumber, DEVIO_UNSIGNIFIANT );

			DevIOWatchDogRefresh();
		}
	}

return(usErreur);
}


USHORT DevIOStartIEInLine(PSZ pszCommand,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
PSZ pszName,pszHandle;
_DEVIO_OBJECT_HANDLE hDevIOHandle;
UCHAR  achApiricName[LENMNEMO+1];
_DEVIO_PASSPORT sPassportObject;

	pszName = pszHandle = NULL;

	// START_IE (name | ?) [ Handle | ? ] 

	usErreur = DevIOCmdInLineExtractNameAndHandle(pszCommand, &pszName, &pszHandle, &hDevIOHandle);	

	if(!usErreur)
	{
		usErreur = DevIOGetPassport( pszName, hDevIOHandle, &sPassportObject );

		if (!usErreur && sPassportObject.psEquipmentInterface->hWntHandle == NULL)
		{
			// remise à zéro du nombre de services en cours de traitement...
			sPassportObject.psEquipmentInterface->usNbCurrentServices = 0 ;

			//ED26032007 : pour permettre un même nom sur une même machine (multiserveur)
			sprintf(achApiricName,"%s%s",pszDevIONameServeur,sPassportObject.psEquipmentInterface->sHeader.aucName);

			// fermeture boite aux lettres
			MbxClose(achApiricName);

			// suppression des références dans le segmen APIRIC..
			DevIOKillApiricProcess(achApiricName);

			// initialisation des interfaces de dialogue éuipements
			DevIOEqInterfaceInitialisation(sPassportObject.ulNumEquipmentInterface);

			DevIOSendInitIncomingCall( DEVIO_UNSIGNIFIANT, sPassportObject.ulNumEquipmentInterface );

			DevIOWatchDogRefresh();
		}
	}

return(usErreur);
}


USHORT DevIODumpInLine(PSZ pszCommand,USHORT usMaxLenResponse,
							   PSIZE_T pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur = DEVIO_NO_OK ;
time_t now;
static time_t last = 0;

	now = time(0);
	if (now - last > 60)
	{
		// pas plus d'un dump par minute
		last = now;

		createMiniDumpForProcess(GetCurrentProcess(), GetCurrentProcessId(), 0, "Devio.fromCMD");

		usErreur = DEVIO_OK;
	}

	DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,usErreur,psOptions);
	DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);

return(usErreur);
}


DWORD WINAPI DevioThreadStopInLine (LPVOID param)
{
_DEVIO_CLIENT_HANDLE	hMyHandle = 0;
INT value = (INT)param;

	if (value == 0)
		DevIOStop (hMyHandle);
	else
		DevIOStop2(hMyHandle, FALSE, TRUE);

	// arret du serveur DevIO
	exit (0);
}


USHORT DevIOStopInLine( PSZ pszCommand, USHORT usMaxLenResponse,
						PSIZE_T pusLenResponse, PSZ pszResponse,
						_PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT	usErreur = DEVIO_OK ;
BOOL	bError;
HANDLE	hThread;
DWORD	dwThreadID;
PSZ pszArgument = NULL;
INT value = 0;

	pszArgument = CmdInLineNextParam(pszCommand);

	if(pszArgument)
	{
		value = atoi(pszArgument);
	}

	// rappeler la commande, l'ID commande et l'erreur
	bError = DevIoFormatStartResponseInLine( usMaxLenResponse, pusLenResponse, pszResponse, pszCommand, usErreur, psOptions);

	if( !bError )
	{
		// creation d'1 thread pour appeler le STOP pour rcuperer les evts
		hThread = DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
									0, 
									DevioThreadStopInLine,
									(LPVOID)value, // paramètres du thread
									0,
									&dwThreadID);
		DevIOLogMsg( "DevIOStopInLine", "DevIOCreateThread %u : %s", dwThreadID, "DevioThreadStopInLine" );

		DevIoFormatEndResponseInLine( usMaxLenResponse, pusLenResponse, pszResponse );		
	}

return(usErreur);
}


USHORT DevIOInterpreteCommande(HANDLE hHandle,
							   USHORT usLenCmd,		   PSZ pszCommandInLine, 
							   USHORT usMaxLenResponse,
							   SIZE_T* pusLenResponse, PSZ pszResponse,
							   _PDEVIO_CMD_RESPONSE_LIGNE_OPTIONS psOptions)
{
USHORT usErreur;
PSZ pszCommand;

	usErreur = DevIoDBLock("DevIOInterpreteCommande");

	if(!usErreur)
	{
		*pusLenResponse = 0 ;
		// RAZ de la réponse à la commande
		memset(pszResponse,0,usMaxLenResponse);

		pszCommand = DevIOCmdInLineExtractCommand (pszCommandInLine);

		if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_DCNX))
		{
			// demande de connexion :
			usErreur = DevIODisconnectionInLine(pszCommand,usMaxLenResponse,
												pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_CNX))
		{
			// demande de connexion :
			usErreur = DevIOConnectionInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_OPTIONS))
		{
			// demande de positionnement d'options pour le formattage des réponses :
			usErreur = DevIOOptionsInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_DEBUG))
		{
			usErreur = DevIODebugInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_READ_DAYTIME))
		{
			// demande de lecture d'un DTime
			usErreur = DevIOReadDayTimeInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_WRITE_DAYTIME))
		{
			// demande d'écriture d'un DTime
			usErreur = DevIOWriteDayTimeInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_READ_PERIODIC))
		{
			// demande de lancement d'une lecture périodique
			usErreur = DevIOReadPeriodicInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_READ))
		{
			// demande de lecture :
			usErreur = DevIOReadInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_WRITE))
		{
			// demande d'écriture :
			usErreur = DevIOWriteInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_VER))
		{
			// demande de la version de DevIO
			usErreur = DevIOVersionInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_SUSPEND))
		{
			// demande d'inhibition d'une entité
			usErreur = DevIOSuspendResumeInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_RESUME))
		{
			// demande de levée d'inhibition d'une entité
			usErreur = DevIOSuspendResumeInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_EVENT_START))
		{
			usErreur = DevIOEventInLineStart((SOCKET)hHandle,pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_EVENT_STOP))
		{
			usErreur = DevIOEventInLineStop(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_FILE))
		{
			usErreur = DevIOFileInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_HISTO))
		{
			// demande d'un historique
			usErreur = DevIOHistoInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_ARCHIVE))
		{
			// demande d'archive
			usErreur = DevIOArchiveInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, "START_IC"))
		{
			usErreur = DevIOStartICInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, "START_IE"))
		{
			usErreur = DevIOStartIEInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, "DUMP"))
		{
			usErreur = DevIODumpInLine(pszCommand,usMaxLenResponse,
											 pusLenResponse,pszResponse,psOptions);
		}
		else if (!_stricmp(pszCommand, DEVIO_CMD_IN_LINE_STOP))
		{
			// demande d'arrêt
			usErreur = DevIOStopInLine( pszCommand, usMaxLenResponse, pusLenResponse, pszResponse, psOptions );
		}
		else if (!_stricmp(pszCommand, "DUMP"))
		{
			// dump mémoire
			MemTrace("c:\\DevIOMemTrace.txt");
		}
		else
		{
			if (pszCommand)
			{
				DevIoFormatStartResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse,pszCommand,DEVIO_NOT_SUPPORTED,psOptions);
				DevIoFormatEndResponseInLine(usMaxLenResponse,pusLenResponse,pszResponse);
			}

		}

		// RAZ de la commande
		memset(pszCommandInLine,0,usLenCmd);

		DevIoDBUnLock("DevIOInterpreteCommande");
	}

return(usErreur);
}


USHORT DevIOOPCCmdRespEnLigne(POPCINFOVAR psDevioOPCServerData)
{
USHORT usErreur;
_DEVIO_PASSPORT sPassport;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
//JR les STRING en OPC sont des chaine de WCHAR(2 octets)
USHORT usIndiceCmd,usLengthCmd;
PSZ pszDataCmd;
PUSHORT pusDataString;
USHORT  ausDataResp[DEVIO_LEN_CMD_RESP_LIGNE];


	memset(&sPassport,0,sizeof(sPassport));

	switch(psDevioOPCServerData->ulHandle)
	{
	case DEVIO_CMD_LINE_RESERVED_HANDLE:
		{
			// on positionne une commande en ligne : on interprète et on crée la réponse
			//JR
			usLengthCmd = psDevioOPCServerData->Valeur.sBuffer.usLength;
			pusDataString = (PUSHORT) psDevioOPCServerData->Valeur.sBuffer.pvData;
			pszDataCmd = (PCHAR) MemAlloc(usLengthCmd+2);// + 2 pour rester compatible avec l'ancien 
			// algo d'analyse des chaines de commande issues d'OPC (x 0 y 0 z 0 0) qui attend deux 0
			// en fin de chaine (les 0 pouvaient être dans les caractères UNICODE !!)
			
			if(pszDataCmd)
			{
				memset(pszDataCmd,0,usLengthCmd+2);
				for(usIndiceCmd = 0;usIndiceCmd <usLengthCmd;usIndiceCmd++)
				{
					pszDataCmd[usIndiceCmd] = (CHAR) pusDataString[usIndiceCmd];
				}

				usErreur = DevIOInterpreteCommande((HANDLE)INVALID_SOCKET,usLengthCmd,
										(PSZ)(pszDataCmd),
										(USHORT)DEVIO_LEN_CMD_RESP_LIGNE,
										&(sDevIOCmdLineOPC.usLenResponse),
										(PSZ)sDevIOCmdLineOPC.auchResponse,&sDevIOCmdLineOPC.sOptions);

				/*if(!usErreur)
				{*/
				// datation
				DevIOGetTime(&sTime);

				// Handle de la réponse
				sPassport.sId.hObjectHandle = DEVIO_RESP_LINE_RESERVED_HANDLE;
				// valeur de l'information réponse
//JR				//sValue.sBuffer.pvData   = sDevIOCmdLineOPC.auchResponse ;					
				sValue.sBuffer.usLength = (USHORT)(2 * sDevIOCmdLineOPC.usLenResponse);
				sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				//sValue.sBuffer.usLengthMax = sizeof(sDevIOCmdLineOPC.auchResponse);
				for(usIndiceCmd = 0;usIndiceCmd <sDevIOCmdLineOPC.usLenResponse;usIndiceCmd++)
				{
					ausDataResp[usIndiceCmd] = (USHORT) sDevIOCmdLineOPC.auchResponse[usIndiceCmd] ;
				}	
				sValue.sBuffer.pvData = ausDataResp;
//JR
				// on transmet la réponse via OPC
				usErreur = DevIOSetDataServerOPC(DEVIO_RESP_LINE,
										&sPassport,
										DEVIO_DATA_STRING,
										sValue ,
										DEVIO_OK,
										sTime, HISTO_RECORD_TYPE_MEASURE_STATE_ALARM, FALSE);
									
				//}
				MemFree(pszDataCmd);
			}
			else
			{
				usErreur = DEVIO_SYSTEM_ERROR ;
			}
		}
		break;
	default:
			usErreur = DEVIO_BAD_OBJECT ;
		break;
	}


return(usErreur);
}


USHORT DevIOInitInterpreteurCommandeEnLigneOPC(VOID)
{
USHORT usErreur ;
_DEVIO_VALUE sValue;
_DEVIO_TIME sTime;
UCHAR	aucGroupOPC[MAX_PATH+1];
UCHAR	aucNameChange[MAX_PATH+1];

	// options de formattage des réponses plus ou moins élaborées
	memset(&sDevIOCmdLineOPC.sOptions,0,sizeof(sDevIOCmdLineOPC.sOptions));


	// buffer de commande
	// valeur par défaut : on pointe sur le buffer de commande en ligne
	sValue.sBuffer.usLengthMax = sizeof(sDevIOCmdLineOPC.ausCommand) ;
	sValue.sBuffer.usLength = 0 ;
	sValue.sBuffer.pvData = sDevIOCmdLineOPC.ausCommand ;
	sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;

	// datation
	DevIOGetTime(&sTime);

	// On crée les données OPC associées au buffer de commande et réponse en ligne
	// ces commandes sont des chaînes ASCII, des STRING en OPC DA...
	
	sDevIOCmdLineOPC.hCommandHandleOPC = DEVIO_CMD_LINE_RESERVED_HANDLE;

	//JR danger 
	
	
	DevIOFindGroupServerOPC(DEVIO_CMD_LINE,DEVIO_NO_HANDLE,DEVIO_DATA_STRING,aucGroupOPC,aucNameChange);

	
	usErreur = DevIORegisterServerOPC(	DEVIO_CMD_LINE,
										DEVIO_NO_HANDLE,
											DEVIO_DATA_STRING,
											DEVIO_INPUT_OUTPUT,
											sValue,
											DEVIO_OK,
											sTime, &(sDevIOCmdLineOPC.hCommandHandleOPC),aucGroupOPC,aucNameChange);


	if(!usErreur)
	{
		// valeur par défaut : on pointe sur le buffer de commande en ligne
		sValue.sBuffer.usLengthMax = sizeof(sDevIOCmdLineOPC.ausResponse) ;
		sValue.sBuffer.usLength = 0 ;
		sValue.sBuffer.pvData = sDevIOCmdLineOPC.ausResponse ;
		sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;

		sDevIOCmdLineOPC.hResponseHandleOPC = DEVIO_RESP_LINE_RESERVED_HANDLE;


		DevIOFindGroupServerOPC(DEVIO_RESP_LINE,DEVIO_NO_HANDLE,DEVIO_DATA_STRING,aucGroupOPC,aucNameChange);

		
		usErreur = DevIORegisterServerOPC(	DEVIO_RESP_LINE,
								DEVIO_NO_HANDLE,
								DEVIO_DATA_STRING,
								DEVIO_INPUT_OUTPUT,
								sValue,
								DEVIO_OK,
								sTime,&(sDevIOCmdLineOPC.hResponseHandleOPC),aucGroupOPC,aucNameChange);
		
	}

return(usErreur);
}


VOID DevIOCleanMessage (PUCHAR puchMessage, PINT piLenMessage)
{
	INT i;
	INT iLenMessage = *piLenMessage;
	BOOL bEspace = FALSE, bSuppression;

	// On remplace les TAB par des espaces, et on supprime les espaces consécutifs
	// On supprime le LF d'une séquence CR LF
	for (i = 0; i < iLenMessage - 1; i++)
	{
		bSuppression = FALSE;

		if (puchMessage[i] == ' ' || puchMessage[i] == '\t')
		{
			if (!bEspace && i > 0 && puchMessage[i-1] != '\r')
			{
				bEspace = TRUE;
				if(puchMessage[i] != ' ')
					puchMessage[i] = ' ';
			}
			else
				bSuppression = TRUE;
		}
		else
		{
			bEspace = FALSE;

			if (puchMessage[i] == '\n' && i > 0 && puchMessage[i-1] == '\r')
				bSuppression = TRUE;
			else if (puchMessage[i] == '\r' && i > 0 && puchMessage[i-1] == ' ')
			{
				i -= 1;
				bSuppression = TRUE;
			}
		}

		if (bSuppression)
		{
			memmove(&puchMessage[i], &puchMessage[i+1], iLenMessage - i - 1);
			iLenMessage -= 1;
			puchMessage[iLenMessage] = 0;
			i -= 1;
		}
	}

	// Pour le dernier caractère
	if ( puchMessage[i] == '\t' ||
		 puchMessage[i] == ' ' )
	{
		iLenMessage -= 1;
	}

	*piLenMessage = iLenMessage;
}


DWORD WINAPI ThreadDevIOClientCmdInLineTCPIP(SOCKET				*pskSocketService)
{
SOCKET	skSocketService;
INT		iNbCar =0;
SIZE_T	usLenCommand;
SIZE_T	usLenResponse;
SIZE_T  usLen;
UCHAR	auchBuffer[DEVIO_LEN_CMD_RESP_LIGNE+1]; // buffer de réception
UCHAR	auchCommand[DEVIO_LEN_CMD_RESP_LIGNE+2]; // buffer de passage de commandes
UCHAR	auchResponse[DEVIO_LEN_CMD_RESP_LIGNE+2];// buffer de fourniture des réponses
PSZ     pszFinCmd;
HANDLE  hThread;
_DEVIO_CMD_RESPONSE_LIGNE_OPTIONS sOptions;


	// Récupération du handle du thread lui même
	hThread = hThreadClientCmdInLine;

	// Déblocage du thread père
	if(hMutexThreadClientCmdInLine)
		ReleaseSemaphore(hMutexThreadClientCmdInLine, 1, NULL);

	// options de formattage des réponses plus ou moins élaborées
	memset(&sOptions,0,sizeof(sOptions));

	// par défaut en mode TEXTE
	sOptions.FlagModeText = TRUE;
	sOptions.FlagId = TRUE;
	sOptions.FlagStatus = TRUE;
	sOptions.FlagTime = TRUE;
	sOptions.FlagErrorText = FALSE;

	// mémoriser le contenu car au préochain accept, le thread ListenAccept va changer 
	// la valeur
	skSocketService = *pskSocketService ;

	memset(auchCommand,0,sizeof(auchCommand));
	memset(auchResponse,0,sizeof(auchResponse));
	usLenResponse = 0 ;
	usLenCommand = 0 ;

	// se placer en attente de commande.

	do{
		// Fonction bloquante de reception
		memset(auchBuffer, 0, sizeof(auchBuffer));
		iNbCar = recv(skSocketService,auchBuffer,
							DEVIO_LEN_CMD_RESP_LIGNE, NO_FLAGS_SET);

		// si pas d erreur de reception socket et des caractères reçus
		if((iNbCar !=0) && (iNbCar != SOCKET_ERROR))
		{
			// Nettoyage
			DevIOCleanMessage (auchBuffer, &iNbCar);

			// Un message de commande se termine par CR
			while (iNbCar && (pszFinCmd = strstr(auchBuffer, "\r")))
			{
				// On a au moins une commande complète
				usLen = pszFinCmd - auchBuffer;
				if (usLenCommand + usLen <= DEVIO_LEN_CMD_RESP_LIGNE)
				{
					memcpy(&auchCommand[usLenCommand], auchBuffer, usLen);
					usLenCommand += usLen;

					DevIOLogMsg( "ThreadDevIOClientCmdInLineTCPIP", "CMD received : %s", auchCommand );

					// Traitement de la commande
					DevIOInterpreteCommande((HANDLE)skSocketService,
								(USHORT)(usLenCommand), // deux caractères entete en moins
								(PCHAR)auchCommand,	// passer le caracactère d'entete
								(USHORT)DEVIO_LEN_CMD_RESP_LIGNE,
								&usLenResponse,	(PCHAR)auchResponse,&sOptions);

					send(skSocketService,(PCHAR)auchResponse,(INT)usLenResponse,MSG_DONTROUTE);

					DevIOLogMsg( "ThreadDevIOClientCmdInLineTCPIP", "CMD response : %s", auchResponse );

					usLenCommand = 0;
					memset(auchCommand,0,sizeof(auchCommand));
					memset(auchResponse,0,sizeof(auchResponse));
					usLenResponse = 0 ;
				}
				else
				{
					// Problème, la commande est trop longue !!!
					// On l'ignore
					DevIOLogMsg( "ThreadDevIOClientCmdInLineTCPIP", "CMD received TOO LONG : %s ...", auchCommand );
					usLenCommand = 0;
					memset(auchCommand,0,sizeof(auchCommand));
				}

				// Pasage à la commande suivante
				if (iNbCar > usLen + 1)
				{
					memmove(auchBuffer, &auchBuffer[usLen+1], iNbCar - (usLen + 1));
				}
				iNbCar -= (int)(usLen + 1);
				auchBuffer[iNbCar] = 0;
			}


			// On peut avoir reçu le début d'un message de commande sans en avoir eu la fin (\r)
			if (iNbCar && usLenCommand + iNbCar <= DEVIO_LEN_CMD_RESP_LIGNE)
				memcpy(&auchCommand[usLenCommand], auchBuffer, iNbCar);
			else
			{
				// Problème, la commande est trop longue !!!
				// On l'ignore
				DevIOLogMsg( "ThreadDevIOClientCmdInLineTCPIP", "CMD received TOO LONG (%d) : %s ...", iNbCar, auchBuffer );
				usLenCommand = 0;
				memset(auchCommand,0,sizeof(auchCommand));
			}

		}

	}while ( iNbCar != SOCKET_ERROR && iNbCar != 0 );

	closesocket(skSocketService);
	CloseHandle(hThread);

	return 0;
}

DWORD WINAPI ThreadDevIOListenAcceptCmdInLineTCPIP(LPVOID unused)
{
SOCKET				skSocketEcoute;
SOCKET				skSocketService;
INT					iErreur;
BOOL				bFound = FALSE;
INT					iLongueurEcoute;
INT					iLongueurService;
SOCKADDR_IN			sinAdresseSocketEcoute;		// Adresse de la socket d'écoute
SOCKADDR_IN			sinAdresseSocketService;		// Adresse de la socket de service
BOOL				bOption;
DWORD	dwThreadID;	// ID du thread .


	// création de la socket format d'échange :AF_INET type: SOCK_STREAM (point à point)
	// protocole particulier: 0 
	skSocketEcoute = socket(AF_INET, SOCK_STREAM, 0); 

	if (skSocketEcoute == INVALID_SOCKET)
	{
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();
	}
	else
	{
		// positionnement de la structure d'adresse 
		sinAdresseSocketEcoute.sin_family = AF_INET;
		sinAdresseSocketEcoute.sin_addr.s_addr = INADDR_ANY;

		if(sDevIOInitialisation.iNumeroPortCmdInLineTCPIP == 0 )
		{
			// port par défaut
			sDevIOInitialisation.iNumeroPortCmdInLineTCPIP = DEVIO_DEFAULT_PORT_IP_CMD_IN_LINE;
		}

		sinAdresseSocketEcoute.sin_port = 
					htons((u_short)sDevIOInitialisation.iNumeroPortCmdInLineTCPIP);	
		
		strncpy(sinAdresseSocketEcoute.sin_zero, "00000000", 8);

		// Option pour pouvoir réutiliser la même adresse
		bOption = TRUE;
		iErreur = setsockopt (skSocketEcoute,  SOL_SOCKET,  SO_REUSEADDR,  (char *) &bOption,
							  sizeof (bOption));
		
		if (iErreur == SOCKET_ERROR)
		{
			iErreur = WSAGetLastError();
			closesocket (skSocketEcoute);
		}
		else
		{
			/** attachement de la socket à une adresse **/
			iErreur = bind(skSocketEcoute, (PSOCKADDR)&sinAdresseSocketEcoute, 
							sizeof(sinAdresseSocketEcoute));
			if (iErreur)
			{
				/** on détaille le code de l'erreur **/
				iErreur = WSAGetLastError();
				closesocket (skSocketEcoute);
			}
			else
			{
				/** obtention du nom de la socket **/
				iLongueurEcoute = sizeof(SOCKADDR_IN);

				iErreur = getsockname(skSocketEcoute, (PSOCKADDR)&sinAdresseSocketEcoute,
										&iLongueurEcoute);
				if (iErreur)
				{
					/** on détaille le code de l'erreur **/
					iErreur = WSAGetLastError();
					closesocket (skSocketEcoute);
				}
				else
				{
					/** création de la file de connexions pendantes **/
					iErreur = listen(skSocketEcoute,SOMAXCONN);

					if (iErreur)				
					{
						/** on détaille le code de l'erreur **/
						iErreur = WSAGetLastError();
						closesocket (skSocketEcoute);
					}
					else
					{
						iLongueurService = sizeof(sinAdresseSocketService);

						if (!hMutexThreadClientCmdInLine)
						{
							hMutexThreadClientCmdInLine = CreateSemaphore(NULL, 1, 1, "MUTEXCLIENTCMDINLINE");
							if(hMutexThreadClientCmdInLine)
								ReleaseSemaphore(hMutexThreadClientCmdInLine, 1, NULL);
						}

						do{

							/** on récupère l'adresse dans le domaine Internet de la socket crée par le client **/
							skSocketService = accept(skSocketEcoute, 
													 (PSOCKADDR)&sinAdresseSocketService,
													 &iLongueurService);
							
							if (skSocketService == INVALID_SOCKET)
							{
								/** on détaille le code de l'erreur **/
								iErreur = WSAGetLastError();
								closesocket (skSocketEcoute);
							}
							else
							{
								// on a créer une socket de service.. on lance le thread de gestion des
								// commande sur cette dernière

								// lancer le THREAD d'écoute des client DevIOCmd.exe : il lance un thread par 
								// connexion client;
								if(hMutexThreadClientCmdInLine)
								{
									ReleaseSemaphore(hMutexThreadClientCmdInLine, 1, NULL);
									WaitForSingleObject(hMutexThreadClientCmdInLine,DEVIO_WAIT_MUTEX);
								}

								hThreadClientCmdInLine = 
									DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
													0, 
													ThreadDevIOClientCmdInLineTCPIP,
													&skSocketService, // paramètres du thread
													0,&dwThreadID);
								DevIOLogMsg( "ThreadDevIOListenAcceptCmdInLineTCPIP", "DevIOCreateThread %u : %s", dwThreadID, "ThreadDevIOClientCmdInLineTCPIP" );

								if(hThreadClientCmdInLine == NULL)
									iErreur = DEVIO_SYSTEM_ERROR ;
								
								// Synchronisation
								if(hMutexThreadClientCmdInLine)
									WaitForSingleObject(hMutexThreadClientCmdInLine,DEVIO_WAIT_MUTEX);
							}
						}while( (!iErreur) && sDevIOInitialisation.usNbClients);
					}
				}
			}
		}
	}

	return 0;
}


USHORT DevIOTCPIPSocketInit(VOID)
{
USHORT usErreur = DEVIO_OK ;
WORD	wVersionVoulue;
WSADATA	wsaData;
INT iErreur;

	wVersionVoulue = MAKEWORD(TCPIP_SOCKETVERSION_H,TCPIP_SOCKETVERSION_L);

	/** négociation avec la DLL sur l'emploi du numéro de version des fonctions Windows Socket **/
	iErreur = WSAStartup(wVersionVoulue, &wsaData);

	if (iErreur)
	{
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();

		printf("\n Error WSAStartup Code: %hu",iErreur);

		usErreur = DEVIO_SYSTEM_ERROR ;
	}
	else
	{
		/** si la version sur laquelle a abouti la négociation est différente de 1.1 **/
		if ( LOBYTE(wsaData.wVersion) != TCPIP_SOCKETVERSION_L || 
			HIBYTE(wsaData.wVersion) != TCPIP_SOCKETVERSION_H)
		{
			//** on termine l'utilisation de la DLL Windows Socket **/
			WSACleanup();
		}
	}

return(usErreur);
}

USHORT DevIOInitInterpreteurCommandeLigneTCPIP(VOID)
{
USHORT usErreur = DEVIO_OK ;
DWORD	dwThreadID;	// ID du thread .

	// initialisation de TCPIP
	usErreur = DevIOTCPIPSocketInit();

	if(!usErreur)
	{
		// lancer le THREAD d'écoute des client DevIOCmd.exe : il lance un thread par 
		// connexion client;
		hThreadlistenAcceptCmdInLine = 
			DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
							0, 
							ThreadDevIOListenAcceptCmdInLineTCPIP,
							NULL, // paramètres du thread
							0,&dwThreadID);
		DevIOLogMsg( "DevIOInitInterpreteurCommandeLigneTCPIP", "DevIOCreateThread %u : %s", dwThreadID, "ThreadDevIOListenAcceptCmdInLineTCPIP" );


		if(hThreadlistenAcceptCmdInLine == NULL)
			usErreur = DEVIO_SYSTEM_ERROR ;
	}

return(usErreur);
}


USHORT DevIOInitInterpreteurCommandesEnLigne(VOID)
{
USHORT usErreur;

	// création des variables associées aux échanges de commandes via OPC
	usErreur = DevIOInitInterpreteurCommandeEnLigneOPC();

	if(!usErreur)
	{
		if(sDevIOInitialisation.bInterpreteCmdTcpIp)
			usErreur = DevIOInitInterpreteurCommandeLigneTCPIP();
	}

return(usErreur);
}


/********************************* API CMD IN LINE *********************************************/
// Pour intégration de clients ...
//

DWORD WINAPI ThreadDevIOClientApiCmdTCPIP( PDEVIO_APICMDTCPIP_HANDLE pDevioApiTcpIpHandle)
{
INT		iNbCar =0;
USHORT	usLenResponse; 
UCHAR	auchResponse[DEVIO_LEN_CMD_RESP_LIGNE*2];// buffer de fourniture des réponses
PSZ     pszFinCmd;
INT		iErreur;
PCHAR   pcEspace;
USHORT  usOrderNumber;

	// se placer en attente de commande.
	memset(auchResponse,0,sizeof(auchResponse));
	usLenResponse = 0 ;

	do{
		// Fonction bloquante de reception
		iNbCar = recv(pDevioApiTcpIpHandle->sSocketService,&auchResponse[usLenResponse],
							DEVIO_LEN_CMD_RESP_LIGNE, NO_FLAGS_SET);

		// si pas d erreur de reception socket et des caractères reçus
		if((iNbCar !=0) && (iNbCar != SOCKET_ERROR))
		{
			// a-ton une commande entiêre délémitée par les caractères <  >
			if(auchResponse[0] != DEVIO_CMD_IN_LINE_TCPIP_START)
			{
				// anormal, on repart
				usLenResponse = 0 ;
				memset(auchResponse,0,sizeof(auchResponse));
			}
			else
			{
				// on démarre bien par '<'
				// des caractères en plus
				usLenResponse += (USHORT)iNbCar;

				if(usLenResponse > DEVIO_LEN_CMD_RESP_LIGNE)
				{
					// anormal, on repart
					usLenResponse = 0 ;
					memset(auchResponse,0,sizeof(auchResponse));
				}
				else
				{
					if( pszFinCmd = strchr(auchResponse,DEVIO_CMD_IN_LINE_TCPIP_END)  )
					{
						// fin de commande
						*pszFinCmd = 0 ;

						// transmettre la réponse ou l'événement au client...
						// extraire la commande et le numéro de commande
						pcEspace = strchr(auchResponse,' ');

						if(pcEspace)
						{
							// mettre une terminaison de chaine pour délimiter la commande et le numéro
							*pcEspace = 0 ; 
							// ce placer devant le numéro de la commande
							usOrderNumber = atoi(&auchResponse[strlen(auchResponse)-2]);
							// mettre une terminaison de châine derriere la commande
							auchResponse[strlen(auchResponse)-2] = 0 ;
							// passer la commande le numéro et les paramètres de réponse
							pDevioApiTcpIpHandle->pDevioApiTcpipCallBack(auchResponse,usOrderNumber,
																		 pcEspace+1);
						}

						// se placer en attente de commande.
						memset(auchResponse,0,sizeof(auchResponse));
						usLenResponse = 0 ;
					}
				}
			}
		}
		else 
		{	
			iErreur = WSAGetLastError();
		}

	}while(iNbCar != SOCKET_ERROR);

	return 0;
}

INT DevIOSocketConnect(PSZ pszAddressIp,	INT iPort, 
					   PDEVIO_APICMDTCPIP_HANDLE pDevioApiTcpIpHandle)
{
	BOOL		bFound = FALSE;
	INT			iErreur;
	SOCKADDR_IN sinAdresseSocket;		// Adresse de la socket destinataire 
	PHOSTENT	pheAdresseServeur;		// structure de paramètres lus dans le fichiers host
	INT			iRcvBufferSize;
	PCHAR pcSlach = NULL;

	// création de la socket format d'échange :AF_INET type: SOCK_STREAM (point à point)
	// protocole particulier: 0 
	pDevioApiTcpIpHandle->sSocketService = socket(AF_INET, SOCK_STREAM, 0); 

	if (pDevioApiTcpIpHandle->sSocketService == INVALID_SOCKET)
	{
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();
	}
	else
	{
		// positionnement des options d'utilisation de la socket.
		iRcvBufferSize = DEVIO_LEN_CMD_RESP_LIGNE;	

		iErreur = setsockopt (pDevioApiTcpIpHandle->sSocketService,
							  SOL_SOCKET,
							  SO_RCVBUF, (char *) &iRcvBufferSize,
							  sizeof (iRcvBufferSize));
		
		if (iErreur == SOCKET_ERROR)
		{
			iErreur = WSAGetLastError();
			closesocket (pDevioApiTcpIpHandle->sSocketService);
			pDevioApiTcpIpHandle->sSocketService = INVALID_SOCKET;
		}
		else
		{
			pheAdresseServeur = gethostbyname(pszAddressIp);

			if (pheAdresseServeur == NULL)
			{
				iErreur = DEVIO_ERROR_OPEN;
				// on referme la socket
				closesocket (pDevioApiTcpIpHandle->sSocketService);
				pDevioApiTcpIpHandle->sSocketService = INVALID_SOCKET;
			}
			else 
			{
				// Préparation de l'adresse de la socket destinataire 
				// renseignement de la structure sockaddr_in
				memcpy((char FAR *)&sinAdresseSocket.sin_addr,
						pheAdresseServeur->h_addr,
						pheAdresseServeur->h_length);
				sinAdresseSocket.sin_family = AF_INET;

				sinAdresseSocket.sin_port = htons((u_short)iPort);
				strncpy(sinAdresseSocket.sin_zero, "00000000", 8);

				// on se connecte
				iErreur = connect(pDevioApiTcpIpHandle->sSocketService, (PSOCKADDR)&sinAdresseSocket,
													sizeof(sinAdresseSocket)); 
				
				if (iErreur == SOCKET_ERROR)
				{
					/** on détaille le code de l'erreur **/
					iErreur = WSAGetLastError();
					closesocket (pDevioApiTcpIpHandle->sSocketService);
					pDevioApiTcpIpHandle->sSocketService = INVALID_SOCKET;
				}
				else
				{
						pDevioApiTcpIpHandle->hThread = 
							DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
								0, 
								ThreadDevIOClientApiCmdTCPIP,
								pDevioApiTcpIpHandle, // paramètres du thread
								0,&(pDevioApiTcpIpHandle->dwThreadID) );
						DevIOLogMsg( "DevIOSocketConnect", "DevIOCreateThread %u : %s", pDevioApiTcpIpHandle->dwThreadID, "ThreadDevIOClientApiCmdTCPIP" );
				}
			}
		}
	}

	// retourner la socket...

return(iErreur);
}	

DEVIO_API USHORT DevIOApiCmdTcpIpStart(PSZ pszHost, INT iTcpIpPort,
									   PDEVIO_APICMDTCPIP_CALLBACK pCallBackFunction, 
									   PDEVIO_APICMDTCPIP_HANDLE psDevioCmdHandle)
{
USHORT usErreur = DEVIO_SYSTEM_ERROR ;
INT    iErreur;

	// on établit un canal de communication de type Commande en ligne via TCPIP

	if((!psDevioCmdHandle->sSocketService) || (psDevioCmdHandle->sSocketService == INVALID_SOCKET )  )
	{
		// première ouverture
		iErreur = DevIOTCPIPSocketInit();

		if(!iErreur)
		{
			// mémoriser la callback
			psDevioCmdHandle->pDevioApiTcpipCallBack = pCallBackFunction;
			// donner un numéro de client...
			psDevioCmdHandle->usClientNumber = usDevioApiTcpipClient++;

			// Conexion à la socket d'écoute serveur...
			iErreur = DevIOSocketConnect(pszHost,iTcpIpPort,psDevioCmdHandle);	


			if(!iErreur)
			{
				usErreur = DEVIO_OK;
			}
		}
	}

return(usErreur);
}

DEVIO_API USHORT DevIOApiCmdTcpIpStop(PDEVIO_APICMDTCPIP_HANDLE psDevioCmdHandle)
{
USHORT usErreur = DEVIO_DISCONNECTION ;

	if(psDevioCmdHandle->sSocketService)
	{
		// arrêter le thread d'écoute en supprimant la socket..et supprimer la socket
		closesocket (psDevioCmdHandle->sSocketService);

		// fermeture du Handle
		CloseHandle(psDevioCmdHandle->hThread);

		psDevioCmdHandle->sSocketService = INVALID_SOCKET  ;
	}
	else
	{
		usErreur = DEVIO_ERROR_OPEN ;
	}

return(usErreur);
}

DEVIO_API USHORT DevIOApiCmdTcpIpSend(PDEVIO_APICMDTCPIP_HANDLE psDevioCmdHandle,
										  PSZ pszCmd,PSZ pszParametersIn,
										  PUSHORT pusOrderNumber)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED ;
INT iErreur;
UCHAR	auchCommand[DEVIO_LEN_CMD_RESP_LIGNE*2];// buffer de fourniture des commandes

	// une commande en argument.	
	memset(auchCommand,0,sizeof(auchCommand));
	
	// commande du type "<XXXii xxx xxx xxx>"
	auchCommand[0] = DEVIO_CMD_IN_LINE_TCPIP_START;
	strcpy(&auchCommand[1],pszCmd);

	sprintf(&auchCommand[strlen(auchCommand)],"%02u ",(USHORT)psDevioCmdHandle->byLastCmd);
	strcpy(&auchCommand[strlen(auchCommand)],pszParametersIn);

	auchCommand[strlen(auchCommand)] = DEVIO_CMD_IN_LINE_TCPIP_END;

	iErreur = send(psDevioCmdHandle->sSocketService,(PCHAR)auchCommand,
								(int)strlen(auchCommand),MSG_DONTROUTE);

	if(iErreur != (INT)(strlen(auchCommand)) )
	{
		usErreur = (USHORT)iErreur ;
	}
	else
	{
		usErreur = DEVIO_OK ;
	}


return(usErreur);
}