/******************************************************************************/
//
// NOM DU FICHIER: DevIOThreadActivity.c			
//								
//   COMMENTAIRES:				
//
// Ce fichier contient les fonctions utiles à l'enregistrement des threads qui 
// après terminaison doivent provoquer la libération de leur HANDLE.
//
//   COMPILATION :	
//					
//   LIBRAIRIE   :	
//					
//   REFERENCES  :	
//					
// (c) Technilog - Gif Sur Yvette -    E.DECKE			14/10/2003
//	Produit déposé APP
//
/******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <direct.h>

#include <sys\types.h>
#include <sys\stat.h>

#include "servren.h"
#include "serv.h"
#include "lnk.h"        // Définitions et prototypes de l'API LNK
#include "trace.h"      // Gestion des step

#include "DevIO.h"
#include "DevIOKit.h"

#include "FtpLib.h"

#include "DevIOIETCPIP.h"
#include "ctxIETCIPchannel.h"

#define MAX_THREAD_STILL_ACTIVE	100

USHORT usNumberOfThread;	// nombre de thread en fonctionnement et soumis à une libération
							// de leur handle

USHORT usMaxNumberOfThread;	// nombre maximum de thread en fonctionnement et soumis à une libération
							// de leur handle
HANDLE *ahThreadHandle ;	// tableau des handles des threads en fonctionnement


extern USHORT FtpPutAccesReserve(VOID);
extern USHORT FtpPutAccesLibere(VOID);

typedef struct _sFtpSurvTimeOut
{
	HANDLE hSurvPut;
	time_t StartTime;
	PDEVIO_SRV_IOCTRL psReqIoCtrl;
	USHORT usLength;

}FTP_SURV_TIMEOUT,*P_FTP_SURV_TIMEOUT;


extern P_FTP_SURV_TIMEOUT pStrFtpSurvTimeOut; 

VOID ThreadFreeHandle(VOID)
{
USHORT usCmpHandle;
DWORD dwExitCode;
BOOL  bSuccess;

	
	if(usNumberOfThread)
	{
		// au moins un thread en fonctionnement
		for(usCmpHandle = 0 ; usCmpHandle < usMaxNumberOfThread ; usCmpHandle++)
		{
			
			if(pStrFtpSurvTimeOut[usCmpHandle].hSurvPut != NULL)
			{
				
				// un thread en fonctionnement.
				// On test son état
				bSuccess = GetExitCodeThread(pStrFtpSurvTimeOut[usCmpHandle].hSurvPut,// handle to the thread
											&dwExitCode)	;				 // termination status
				if(bSuccess)
				{
					// 	le thread est-il arrété ?
					if(dwExitCode != STILL_ACTIVE )
					{
						// le thread est arrété
						// on libère le handle
						CloseHandle(pStrFtpSurvTimeOut[usCmpHandle].hSurvPut);
						pStrFtpSurvTimeOut[usCmpHandle].hSurvPut = NULL;
						//CloseHandle(ahThreadHandle[usCmpHandle]);
						//ahThreadHandle[usCmpHandle] = NULL;

						// un thread en moins
						usNumberOfThread -= 1 ;
						
					}
					
				}
				
			}
			

		}
	}
}


USHORT ThreadRegisterActivity(HANDLE hThread,PDEVIO_SRV_IOCTRL psReqIoCtrlLocal,
						   USHORT usLength)
{
USHORT usErreur = DEVIO_TOO_SMALL;
USHORT usCmpHandle;
time_t TimeLocal;


	if(pStrFtpSurvTimeOut == NULL)
	{
		usMaxNumberOfThread  = MAX_THREAD_STILL_ACTIVE ;

		// premier appel, on alloue la liste
		pStrFtpSurvTimeOut = MemAlloc(sizeof(FTP_SURV_TIMEOUT) * usMaxNumberOfThread);
		// dans un premier temps, on fait simple : MAX_THREAD_STILL_ACTIVE thread au maximum en parallèle

	}

	if(pStrFtpSurvTimeOut)
	{
		// on a la liste
		for(usCmpHandle = 0 ; usCmpHandle < usMaxNumberOfThread ; usCmpHandle++)
		{
			
			if(pStrFtpSurvTimeOut[usCmpHandle].hSurvPut == NULL)
			{
				pStrFtpSurvTimeOut[usCmpHandle].psReqIoCtrl = psReqIoCtrlLocal;
				pStrFtpSurvTimeOut[usCmpHandle].usLength = usLength;
				
				time(&TimeLocal);
				pStrFtpSurvTimeOut[usCmpHandle].StartTime = TimeLocal;
				
				pStrFtpSurvTimeOut[usCmpHandle].hSurvPut = hThread;
				// un thread en plus
				usNumberOfThread += 1 ;
				break;
			}
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR;
	}


	/*if(ahThreadHandle == NULL)
	{
		usMaxNumberOfThread  = MAX_THREAD_STILL_ACTIVE ;

		// premier appel, on alloue la liste
		ahThreadHandle = MemAlloc(sizeof(HANDLE) * usMaxNumberOfThread);
		// dans un premier temps, on fait simple : MAX_THREAD_STILL_ACTIVE thread au maximum en parallèle

	}

	if(ahThreadHandle)
	{
		// on a la liste
		for(usCmpHandle = 0 ; usCmpHandle < usMaxNumberOfThread ; usCmpHandle++)
		{
			if(ahThreadHandle[usCmpHandle] == NULL)
			{
				ahThreadHandle[usCmpHandle] = hThread;
				// un thread en plus
				usNumberOfThread += 1 ;
				break;
			}
		}
	}
	else
	{
		usErreur = DEVIO_SYSTEM_ERROR;
	}*/

return(usErreur);
}