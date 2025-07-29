/*------------------------------------------------------------------------------|
|														Date	XX/XX/XXXX		|
|	Nom du fichier : DevioManagerSNMP.c						 					|
|														Auteur: Julian RITOU	|
--------------------------------------------------------------------------------|
|	Ce fichier contient les fonctions d'interfaçage avec l'agent SNMP			|
|	de technilog																|																		|
|																				|
|																				|
|------------------------------------------------------------------------------*/
#include <windows.h>
#include <mgmtapi.h>
#include <stdio.h>
#include <snmp.h>

#include "DevIOCreateThread.h"
#include "DevioManagerSnmp.h"


//LPSNMP_MGR_SESSION SNMPsession =NULL;
DWORD dwAllocSNMPSession = TLS_OUT_OF_INDEXES;
PFCTECRSNMP pNomFctCallBack=NULL;
PINI_LECTURE pFicCtxt;
HANDLE	G_hThreadTrap = NULL;
DWORD	G_dwThreadTrap;


CHAR			G_aucMIB[MAX_PATH+1];


extern PINI_LECTURE CreateMIBFileMapping(PSZ PathFileMIB);
extern BOOL    IniChercheRubrique(PINI_LECTURE    pFicIni,
                                  PSZ             pszRubrique);
extern BOOL    IniChercheCle(PINI_LECTURE        pFicIni,
                             PSZ                 pszCle,
                             PSZ                 pszDefaut,
                             PCHAR               pchBuffer,
                             DWORD               dwLgBuffer);

extern BYTE searchtype(PSZ pszType);

extern BOOL   IniChercheMnemoparOID(PINI_LECTURE    pFicIni,
                             PSZ             pszOid,
							 PSZ			 pszFound,
							 INT			 iLengthMax);

//----------------------------------------------------------------------------
//    FONCTION :
//       Notiftrap()
//
//    DESCRIPTION :
//		remonter à la cALLback
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//       INT : Code retour
//
//  Technilog Gif-sur-Yvette : J.RITOU.
//----------------------------------------------------------------------------
VOID Notiftrap(RFC1157VarBindList  variableBindings)
{
	UINT ui;
	USHORT usRetour;
	PCHAR  string;	
	SNMPINFOVAR SnmpVar;
	BOOL bTrouve;
	PCHAR pszPrefix;


	//on peut avoir plusieurs trap sur un equipement
	for (ui = 0; ui < variableBindings.len; ui++)
	{
		string = SnmpUtilOidToA(&variableBindings.list[ui].name);
			
		if (string)
		{
			if(pFicCtxt)
			{
				pszPrefix = strstr(string,&G_aucMIB[1]);

				if(pszPrefix)
				{
					bTrouve =    IniChercheMnemoparOID(	pFicCtxt,
														&pszPrefix[strlen(G_aucMIB)-1],
														SnmpVar.aucName,
														MAX_PATH);
					if(bTrouve)
					{
						if(	SnmpUtilAsnAnyCpy(&(SnmpVar.SnmpValue),&(variableBindings.list[ui].value) )	)
						{
							usRetour = pNomFctCallBack(&SnmpVar );
							

							SnmpUtilAsnAnyFree(&(SnmpVar.SnmpValue));
						}
					}
				}
			}
			SNMP_free(string);
		}
	}
}
//----------------------------------------------------------------------------
//    FONCTION :
//      TrapEvent()
//
//    DESCRIPTION :
//		Notification des changement d'etat ()
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//      INT : Code retour
//
//  Technilog Gif-sur-Yvette : J.RITOU.
//----------------------------------------------------------------------------
DWORD WINAPI TrapEvent(LPVOID unused)
{
	AsnObjectIdentifier enterprise;
    AsnNetworkAddress   IPAddress;
    AsnInteger          genericTrap;
    AsnInteger          specificTrap;
    AsnTimeticks        timeStamp;
    RFC1157VarBindList  variableBindings;
	HANDLE hTrapAvailable=NULL;
	BOOL   bGetTrap=FALSE;
	DWORD dwResult;
	CHAR acAddressEquip[26];
	char *string = NULL;
	
    while(1)
	{
		//cette fonction est appelé pour initialiser les traps
		if(SnmpMgrTrapListen(&hTrapAvailable))
		{
			do
			{
				printf("attente traps...\n");
				if ((dwResult = WaitForSingleObject(hTrapAvailable, 0xffffffff)) == 0xffffffff)
					printf("error on WaitForSingleObject %d\n", GetLastError());
				else if (!ResetEvent(hTrapAvailable))
					printf("error on ResetEvent %d\n", GetLastError());
				else
				{
					while(SnmpMgrGetTrap(&enterprise, &IPAddress, &genericTrap, &specificTrap, &timeStamp, &variableBindings))
					{
						sprintf(acAddressEquip,"%d.%d.%d.%d",(int)IPAddress.stream[0],
															(int)IPAddress.stream[1],
															(int)IPAddress.stream[2],
															(int)IPAddress.stream[3]);
						
						if(strcmp(acAddressEquip,"127.0.0.1")==0)
						{
							Notiftrap(variableBindings);
							break;
						}
							
						
						SnmpUtilOidFree(&enterprise);
						SnmpUtilVarBindListFree(&variableBindings);
					}
				}
				Sleep(500);
			}while(1);
		}
		else
		{
			//on recommence
			//printf("error on SnmpMgrTrapListen %d\n", GetLastError());
		}
		
		Sleep(1000);
	}

	return 0;
}
//----------------------------------------------------------------------------
//    FONCTION :
//      InitAPIDLLSnmp()
//
//    DESCRIPTION :
//		Initialisation du Manager SNMP ()
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//      INT : Code retour
//
//  Technilog Gif-sur-Yvette : J.RITOU.
//----------------------------------------------------------------------------
INTERFAGENTSNMP BOOL InitAPIDLLSnmp(SNMPINIT strINIT)
{
	//on reçoit en parametres la fonction callback pour les TRAP
	BOOL bRetour = FALSE;
	BOOL bTrouve;
	DWORD			dwLgBuffer ;
	CHAR			G_aucMIBtemp[MAX_PATH+1];

	if(strINIT.pFctEcrSNMP != NULL)
	{
		LPSNMP_MGR_SESSION SNMPsession =NULL;
		SNMPsession = SnmpMgrOpen("127.0.0.1", //agent Local
								  "DEVIO"		,
								  2000,
								  3);
		if ( SNMPsession != NULL )
		{
			SnmpMgrClose(SNMPsession);

			pNomFctCallBack = strINIT.pFctEcrSNMP;
			pFicCtxt = CreateMIBFileMapping(strINIT.aucRepBase);
			if(pFicCtxt)
			{
				//
				dwLgBuffer = MAX_PATH;

				pFicCtxt->dwIndexLecture=0;

				// la taille est deja superieur de 1 a la taille reelle
				pFicCtxt->dwFinRubrique=pFicCtxt->dwTaille - 1;

				bTrouve = IniChercheCle(pFicCtxt,
										CLE_MIB_OID,
										NULL,
										G_aucMIBtemp,//G_aucMIB,
										dwLgBuffer);

				if(G_aucMIBtemp[0]==' ')
					sprintf(G_aucMIB,"%s",&G_aucMIBtemp[1]);
				else
					sprintf(G_aucMIB,"%s",G_aucMIBtemp);

				G_hThreadTrap   = DevIOCreateThread( (LPSECURITY_ATTRIBUTES) NULL,
												0, 
												TrapEvent,
												NULL,				// paramètres du thread
												0,	
												&G_dwThreadTrap);

				if(G_hThreadTrap)
					bRetour = TRUE;
			}
		}
	}

	return( bRetour);
}


//----------------------------------------------------------------------------
//    FONCTION :
//       SNMPWriteVar()
//
//    DESCRIPTION :
//		Ecriture d'une valeur d'une var OPC
//
//    PARAMETRES:
//
//    CODE DE RETOUR :
//       INT : Code retour
//
//  Technilog Gif-sur-Yvette : J.RITOU.
//----------------------------------------------------------------------------
INTERFAGENTSNMP BOOL SNMPWriteVar(AsnAny str_SnmpValue, PSZ pszName)
{
SnmpVarBindList StrWriteSNMP;
SnmpVarBind		StrElt;
BOOL			bTrouve = FALSE;
BOOL			bErreur = FALSE;
CHAR			aucStrOid[MAX_PATH+1];	
CHAR			aucBuffer[MAX_PATH+1];
DWORD			dwLgBuffer ;	
INT				iSnmpRetour;	
//AsnObjectIdentifier OID;
AsnInteger errorStatus, errorIndex;
DWORD dwError;
LPSNMP_MGR_SESSION SNMPsession =NULL;

//@@@@@@@pour test
//UINT VARSTRING[]={1,3,6,1,4,4,70,4,6,0};
//@@@@@@@

	//initialisation de la structure d'écriture
	StrWriteSNMP.len = 1;
	StrWriteSNMP.list = &StrElt;
	if(pFicCtxt)
	{
		
		//On recherche le Mnémonique
		bTrouve = IniChercheRubrique(pFicCtxt,pszName);
		if(bTrouve)
		{
			if (dwAllocSNMPSession == TLS_OUT_OF_INDEXES)
			{
				dwAllocSNMPSession = TlsAlloc ();
			}

			if (dwAllocSNMPSession != TLS_OUT_OF_INDEXES)
			{
				SNMPsession = (LPSNMP_MGR_SESSION)TlsGetValue (dwAllocSNMPSession);
			}

			if(SNMPsession == NULL)
			{
				SNMPsession = SnmpMgrOpen("127.0.0.1", //agent Local
										  "DEVIO"		,
										  2000,
										  3);

				if (dwAllocSNMPSession != TLS_OUT_OF_INDEXES)
				{
					TlsSetValue (dwAllocSNMPSession, SNMPsession);
				}
			}

			if(SNMPsession)
			{
				dwLgBuffer = MAX_PATH;
				
				bTrouve =IniChercheCle(pFicCtxt,
										CLE_OBJECT_OID,
										NULL,
										aucBuffer,
										dwLgBuffer);
				

				if(bTrouve)
				{
					sprintf(aucStrOid,"%s%s",G_aucMIB,aucBuffer);


 					iSnmpRetour = SnmpMgrStrToOid(aucStrOid, &(StrWriteSNMP.list[0].name));
					if(iSnmpRetour != 0)
					{

						dwLgBuffer = MAX_PATH;
						bTrouve =IniChercheCle(pFicCtxt,
										CLE_OBJECT_TYPE,
										NULL,
										aucBuffer,
										dwLgBuffer);
						if(bTrouve)
						{
							StrWriteSNMP.list[0].value.asnType = searchtype(aucBuffer);
							
							if(StrWriteSNMP.list[0].value.asnType == str_SnmpValue.asnType )
							{
								iSnmpRetour = SnmpUtilAsnAnyCpy(&(StrWriteSNMP.list[0].value),  // destination structure
																&str_SnmpValue);
								if(iSnmpRetour != 0)
								{

									iSnmpRetour = SnmpMgrRequest(	SNMPsession,
																	SNMP_PDU_SET,
																	&StrWriteSNMP,
																	&errorStatus,
																	&errorIndex);
									if (iSnmpRetour != 0)
									{
										bErreur = TRUE;
									}
									else
									{
										SnmpMgrClose(SNMPsession);
										SNMPsession = NULL;
										bErreur = FALSE;
										if (dwAllocSNMPSession != TLS_OUT_OF_INDEXES)
										{
											TlsSetValue (dwAllocSNMPSession, SNMPsession);
										}

										dwError = GetLastError ();
									}
									SnmpUtilAsnAnyFree(&(StrWriteSNMP.list[0].value));
								}
								else
									bErreur = FALSE;
							}
							else
								bErreur = FALSE;

						}
						else
							bErreur = FALSE;
						//libération de la mémoire alloué par SnmpMgrStrToOid
						SnmpUtilOidFree(&(StrWriteSNMP.list[0].name));
					}
					else
						bErreur = FALSE;

				}
				else
					bErreur = FALSE;


				if ((SNMPsession) && (dwAllocSNMPSession == TLS_OUT_OF_INDEXES))
				{
					SnmpMgrClose(SNMPsession);
				}	

			}
			else
				bErreur = FALSE;

		}
		else
			bErreur = FALSE;


	}
	else
		bErreur = FALSE;

	return(bErreur);
}
