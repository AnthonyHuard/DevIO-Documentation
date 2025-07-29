#include <stdio.h>
#include "DevioAgentMib.h"      


// Prefixe de l'OID de tout les objets de la MIB
// "1.3.6.1.4.1" représente le chemin vers la branche "private.Entreprise"
// ".70" est le numero de l'entreprise (factice pour les tests, il faut demander
// ce numero a un organisme gerant la normalisation de la MIB
UINT OID_Prefix[] = { 1, 3, 6, 1, 4, 1, 70 };
RFC1157VarBind TempVarBind;

AsnObjectIdentifier MIB_OidPrefix = { OID_SIZEOF(OID_Prefix), OID_Prefix };



AsnObjectSyntax* G_pGenData;
DWORD	  G_dwGenDataNumber = 0;


// OID des objets de la MIB
UINT MIB_String1_OID[] = { 2, 1, 0 };
UINT MIB_String2_OID[] = { 2, 2, 0 };
UINT Integer1_OID[] = { 2, 3, 0 };
UINT Integer2_OID[] = { 2, 4, 0 };
UINT Integer3_OID[] = { 2, 5, 0 };

// Valeur des données stockées dans la MIB
char MIB_String1_Data[] = "Test Trap";
char MIB_String2_Data[] = "test";
AsnInteger MIB_Integer1_Data = 1;
AsnInteger MIB_Integer2_Data = 2;
AsnInteger MIB_Integer3_Data = 3;


//MIB entry
//JR pointeur sur la mib mise à jour en fonction de la lecture du fichier DevioAgentMib.txt
MIB_ENTRY* pMib = NULL;

//prefix de l'adresse OI commun à toute les variables de la mib
AsnObjectIdentifier G_prefixOID;

/*---------------------------------------------------|
| JR 14/09/2004 |                                    |
|----------------------------------------------------|
|                                                    |
| description: recherche d'argument ds la registry   |
|                                                    |
|                                                    |
|                                                    |
|---------------------------------------------------*/
BOOL DevioSearchInRegistry(PSZ pszCle, PSZ pszResult)
{
	HKEY	hKeyHandle;
	DWORD   dwTaille;
	BOOL	bParam;
	LONG    lRet;
	CHAR	szNomService[MAX_PATH];

	// recuperer les données dans la registry
	lRet = RegOpenKeyEx(HKEY_LOCAL_MACHINE,
		"SOFTWARE\\TECHNILOG\\SNMPAGENT",
		0,
		KEY_QUERY_VALUE,
		&hKeyHandle);

	if (lRet == ERROR_SUCCESS)
	{
		// Initialisation de la taille du buffer.
		dwTaille = sizeof(szNomService);

		// recup le chemin de base
		lRet = RegQueryValueEx(hKeyHandle,
			pszCle,
			NULL,
			NULL,
			szNomService,
			&dwTaille);
		// si succes de recup 	
		if (lRet == ERROR_SUCCESS)
		{
			bParam = TRUE;
			strcpy(pszResult, szNomService);
		}
		else
		{
			bParam = FALSE;
		}
		// Fermer la clé.
		RegCloseKey(hKeyHandle);
	}
	else
	{
		bParam = FALSE;
	}
	return bParam;
}
/*
typedef struct mib_entry
{
  AsnObjectIdentifier Oid;
  void *              Storage;
  BYTE                Type;
  UINT                Access;
  UINT                (*MibFunc) (UINT, struct mib_entry *,
					  RFC1157VarBind *);
  struct mib_entry *  MibNext;
} MIB_ENTRY;
*/
// MIB definiton
MIB_ENTRY Mib[] = {
	  {{OID_SIZEOF(MIB_String1_OID), MIB_String1_OID},
		&MIB_String1_Data, ASN_RFC1213_DISPSTRING,
		MIB_ACCESS_READWRITE, MIB_Trap, &Mib[1]},

	  {{OID_SIZEOF(MIB_String2_OID), MIB_String2_OID},
		&MIB_String2_Data, ASN_RFC1213_DISPSTRING,
		MIB_ACCESS_READWRITE, MIB_Trap, &Mib[2]},

	  {{OID_SIZEOF(Integer1_OID), Integer1_OID},
		&MIB_Integer1_Data, ASN_INTEGER,
		MIB_ACCESS_READWRITE, MIB_Trap, &Mib[3]},

	  {{OID_SIZEOF(Integer2_OID), Integer2_OID},
		&MIB_Integer2_Data, ASN_INTEGER,
		MIB_ACCESS_READWRITE, MIB_leaf_func, &Mib[4]},

	  {{OID_SIZEOF(Integer3_OID), Integer3_OID},
		&MIB_Integer3_Data, ASN_INTEGER,
		MIB_ACCESS_READ, MIB_leaf_func, NULL} };

UINT MIB_num_variables = sizeof Mib / sizeof(MIB_ENTRY);

/***********************************************************************************
Helper pour retrouver le type
***********************************************************************************/
BYTE searchtype(PSZ pszType)
{
	BYTE byRet = 0;
	if (strncmp(pszType, STR_ASN_INTEGER, strlen(STR_ASN_INTEGER)) == 0)
		byRet = ASN_INTEGER;
	else if (strncmp(pszType, STR_ASN_UNSIGNED32, strlen(STR_ASN_UNSIGNED32)) == 0)
		byRet = ASN_UNSIGNED32;
	else if (strncmp(pszType, STR_ASN_COUNTER64, strlen(STR_ASN_COUNTER64)) == 0)
		byRet = ASN_COUNTER64;
	else if (strncmp(pszType, STR_ASN_OCTETSTRING, strlen(STR_ASN_OCTETSTRING)) == 0)
		byRet = ASN_OCTETSTRING;
	else if (strncmp(pszType, STR_ASN_BITS, strlen(STR_ASN_BITS)) == 0)
		byRet = ASN_BITS;
	else if (strncmp(pszType, STR_ASN_OBJECTIDENTIFIER, strlen(STR_ASN_OBJECTIDENTIFIER)) == 0)
		byRet = ASN_OBJECTIDENTIFIER;
	else if (strncmp(pszType, STR_ASN_SEQUENCE, strlen(STR_ASN_SEQUENCE)) == 0)
		byRet = ASN_SEQUENCE;
	else if (strncmp(pszType, STR_ASN_IPADDRESS, strlen(STR_ASN_IPADDRESS)) == 0)
		byRet = ASN_IPADDRESS;
	else if (strncmp(pszType, STR_ASN_COUNTER32, strlen(STR_ASN_COUNTER32)) == 0)
		byRet = ASN_COUNTER32;
	else if (strncmp(pszType, STR_ASN_GAUGE32, strlen(STR_ASN_GAUGE32)) == 0)
		byRet = ASN_GAUGE32;
	else if (strncmp(pszType, STR_ASN_TIMETICKS, strlen(STR_ASN_TIMETICKS)) == 0)
		byRet = ASN_TIMETICKS;
	else if (strncmp(pszType, STR_ASN_OPAQUE, strlen(STR_ASN_OPAQUE)) == 0)
		byRet = ASN_OPAQUE;


	return(byRet);
}
/***********************************************************************************
Helper pour retrouver l'initailiser un pointeur sur la valeur en fonction de son type
***********************************************************************************/
void* initObjectVal(BYTE byType, PSZ pszBuffer)
{
	void* pRetour = NULL;

	if (G_pGenData == NULL)
	{
		G_dwGenDataNumber++;
		G_pGenData = (AsnObjectSyntax*)SnmpUtilMemAlloc(sizeof(AsnObjectSyntax));
	}
	else
	{
		G_dwGenDataNumber++;
		G_pGenData = (AsnObjectSyntax*)SnmpUtilMemReAlloc(G_pGenData, sizeof(AsnObjectSyntax) * G_dwGenDataNumber);
	}
	if (G_pGenData)
	{
		switch (byType)
		{
		case ASN_INTEGER:
			G_pGenData[(G_dwGenDataNumber - 1)].asnType = ASN_INTEGER;
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.number = (AsnInteger32)atoi(pszBuffer);
			pRetour = &(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.number);

			break;
		case ASN_UNSIGNED32:
			G_pGenData[(G_dwGenDataNumber - 1)].asnType = ASN_UNSIGNED32;
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.unsigned32 = (AsnUnsigned32)atoi(pszBuffer);
			pRetour = &(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.unsigned32);
			break;
		case ASN_COUNTER64:
			G_pGenData[(G_dwGenDataNumber - 1)].asnType = ASN_COUNTER64;
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.counter64.QuadPart = (LONGLONG)_atoi64(pszBuffer);
			pRetour = &(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.counter64.QuadPart);
			break;
		case ASN_OCTETSTRING:
			G_pGenData[(G_dwGenDataNumber - 1)].asnType = ASN_OCTETSTRING;
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.string.length = strlen(pszBuffer);
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.string.stream = SnmpUtilMemAlloc(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.string.length + 1);
			sprintf(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.string.stream, "%s", pszBuffer);
			pRetour = G_pGenData[(G_dwGenDataNumber - 1)].asnValue.string.stream;
			break;
		case ASN_BITS:
			G_pGenData[(G_dwGenDataNumber - 1)].asnType = ASN_BITS;
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.bits.length = strlen(pszBuffer);
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.bits.stream = SnmpUtilMemAlloc(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.string.length + 1);
			sprintf(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.bits.stream, "%s", pszBuffer);
			pRetour = G_pGenData[(G_dwGenDataNumber - 1)].asnValue.bits.stream;
			break;
		case ASN_OBJECTIDENTIFIER:
			break;
		case ASN_SEQUENCE:
			G_pGenData[(G_dwGenDataNumber - 1)].asnType = ASN_SEQUENCE;
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.sequence.length = strlen(pszBuffer);
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.sequence.stream = SnmpUtilMemAlloc(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.string.length + 1);
			sprintf(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.sequence.stream, "%s", pszBuffer);
			pRetour = G_pGenData[(G_dwGenDataNumber - 1)].asnValue.sequence.stream;
			break;
		case ASN_IPADDRESS:
			G_pGenData[(G_dwGenDataNumber - 1)].asnType = ASN_IPADDRESS;
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.address.length = strlen(pszBuffer);
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.address.stream = SnmpUtilMemAlloc(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.string.length + 1);
			sprintf(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.address.stream, "%s", pszBuffer);
			pRetour = G_pGenData[(G_dwGenDataNumber - 1)].asnValue.address.stream;
			break;
			break;
		case ASN_COUNTER32:
			G_pGenData[(G_dwGenDataNumber - 1)].asnType = ASN_COUNTER32;
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.counter = (AsnCounter32)atoi(pszBuffer);
			pRetour = &(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.counter);
			break;
		case ASN_GAUGE32:
			G_pGenData[(G_dwGenDataNumber - 1)].asnType = ASN_GAUGE32;
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.gauge = (AsnGauge32)atoi(pszBuffer);
			pRetour = &(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.gauge);
			break;
		case ASN_TIMETICKS:
			G_pGenData[(G_dwGenDataNumber - 1)].asnType = ASN_TIMETICKS;
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.ticks = (AsnTimeticks)atoi(pszBuffer);
			pRetour = &(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.ticks);
			break;
		case ASN_OPAQUE:
			G_pGenData[(G_dwGenDataNumber - 1)].asnType = ASN_OPAQUE;
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.arbitrary.length = strlen(pszBuffer);
			G_pGenData[(G_dwGenDataNumber - 1)].asnValue.arbitrary.stream = SnmpUtilMemAlloc(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.string.length + 1);
			sprintf(G_pGenData[(G_dwGenDataNumber - 1)].asnValue.arbitrary.stream, "%s", pszBuffer);
			pRetour = G_pGenData[(G_dwGenDataNumber - 1)].asnValue.arbitrary.stream;
			break;
		default:
			break;
		}
	}

	return(pRetour);
}
/***********************************************************************************
FONCTION DE creation de la MIB en fonction de l'image du fichier DEVIO
***********************************************************************************/
INT	DevioSnmpCreateOid(PSZ buffer, AsnObjectIdentifier * pOIDtemp)
{
	UINT  uiOidLenght = 0;
	DWORD dwLengthBuf;
	DWORD dwCmp;
	UINT  uiIndice = 0;
	INT	  iRetour = 0;
	dwLengthBuf = strlen(buffer);

	for (dwCmp = 0; dwCmp < dwLengthBuf; dwCmp++)
	{
		if (buffer[dwCmp] == '.')
		{
			uiOidLenght++;
		}
	}
	if (uiOidLenght != 0)
	{
		pOIDtemp->ids = SnmpUtilMemAlloc(sizeof(UINT) * uiOidLenght);
		if (pOIDtemp)
		{

			pOIDtemp->idLength = uiOidLenght;
			for (dwCmp = 0; dwCmp < dwLengthBuf; dwCmp++)
			{
				if (buffer[dwCmp] == '.')
				{
					pOIDtemp->ids[uiIndice] = (UINT)atoi(&(buffer[dwCmp + 1]));
					uiIndice++;
				}
			}
			if (uiIndice == uiOidLenght)
				iRetour = 1;
		}

	}
	return iRetour;
}

int compareOid(const void* arg1, const void* arg2)
{
	MIB_ENTRY* pMibElem1, * pMibElem2;
	INT result;

	pMibElem1 = (MIB_ENTRY*)arg1;
	pMibElem2 = (MIB_ENTRY*)arg2;


	result = SnmpUtilOidCmp(&pMibElem1->Oid, &pMibElem2->Oid);

	return(result);
}


/***********************************************************************************
FONCTION DE creation de la MIB en fonction de l'image du fichier DEVIO
***********************************************************************************/
INT CreateMiB(PINI_LECTURE pFicIni)
{
	DWORD	dwIndex;
	DWORD	dwIndexMib = 0;
	ULONG	ulNbSnmpObject = 0;
	PSZ     pszBuffer;
	//CHAR	aucVarAddress[MAX_PATH];
	AsnObjectIdentifier OID;
	INT     iSnmpRetour;
	PSZ     pBufReturn;
	INT     iRetourfonction = 0;

	//Beep(500,500);

	pszBuffer = strstr(pFicIni->pchVue, CLE_MIB_OID);
	if (pszBuffer)
	{
		pBufReturn = strchr(pszBuffer, 0x0d);
		if (pBufReturn)
			pBufReturn[0] = 0;
		iRetourfonction = DevioSnmpCreateOid(&(pszBuffer[strlen(CLE_MIB_OID)]), &G_prefixOID);
		if (pBufReturn)
			pBufReturn[0] = '\n';
	}

	//Sleep(50000);
	//recherche du nombre de variable SNMP
	for (dwIndex = 0; dwIndex < pFicIni->dwTaille; dwIndex++)
	{
		if (pFicIni->pchVue[dwIndex] == '[')
			ulNbSnmpObject++;
		//on remplace les  ' ' par '0'
		/*if(pFicIni->pchVue[dwIndex]=='"')
		{

			//on garde les espace entre les '"'
			dwIndex++;
			while(pFicIni->pchVue[dwIndex]=='"')
			{
				dwIndex++;
			}
		}*/

	}

	//allocation de la taille de la mib
	pMib = (MIB_ENTRY*)SnmpUtilMemAlloc(sizeof(MIB_ENTRY) * ulNbSnmpObject);

	if (pMib != NULL)
	{
		dwIndex = 0;
		while (dwIndex < pFicIni->dwTaille)
		{
			if (pFicIni->pchVue[dwIndex] == '[')
			{
				pszBuffer = strstr(&(pFicIni->pchVue[dwIndex]), CLE_OBJECT_OID);
				if (pszBuffer != NULL)
				{
					pBufReturn = strchr(pszBuffer, '\n');
					if (pBufReturn)
						pBufReturn[0] = 0;

					iSnmpRetour = DevioSnmpCreateOid(&(pszBuffer[strlen(CLE_OBJECT_OID)]), &OID);
					if (iSnmpRetour != 0)
					{
						if (pBufReturn)
							pBufReturn[0] = '\n';
						//Sleep(500);
						//Beep(500,500);
						iSnmpRetour = SnmpUtilOidCpy(&(pMib[dwIndexMib].Oid), &OID);

						if (OID.ids)
							SnmpUtilMemFree(OID.ids);
						if (iSnmpRetour != 0)
						{
							pszBuffer = NULL;

							pszBuffer = strstr(&(pFicIni->pchVue[dwIndex]), CLE_OBJECT_TYPE);
							if (pszBuffer != NULL);
							{
								//Sleep(500);
								//Beep(500,500);
								pMib[dwIndexMib].Type = searchtype(&pszBuffer[strlen(CLE_OBJECT_TYPE)]);
								if (pMib[dwIndexMib].Type != 0)
								{
									pszBuffer = NULL;
									pszBuffer = strstr(&(pFicIni->pchVue[dwIndex]), CLE_OBJECT_VAL);
									if (pszBuffer != NULL);
									{
										pBufReturn = strchr(pszBuffer, 0x0d);
										if (pBufReturn)
											pBufReturn[0] = 0;
										//Sleep(500);
										//Beep(500,500);
										pMib[dwIndexMib].Storage = initObjectVal(pMib[dwIndexMib].Type,
											&(pszBuffer[strlen(CLE_OBJECT_VAL)]));
										if (pBufReturn)
											pBufReturn[0] = 0x0d;
									}
								}
							}
							pMib[dwIndexMib].Access = MIB_ACCESS_READWRITE;
							pMib[dwIndexMib].MibFunc = MIB_Trap;
							/*	if(dwIndexMib < (ulNbSnmpObject-1))
									pMib[dwIndexMib].MibNext = &pMib[dwIndexMib+1];
								else
									pMib[dwIndexMib].MibNext = NULL;*/
							dwIndexMib++;
						}
					}
				}



				dwIndex++;
			}
			else
			{
				dwIndex++;
			}
		}
		//il faut remetre dans l'ordre les données 
		/*void qsort(
		   void *base,
		   size_t num,
		   size_t width,
		   int (__cdecl *compare )(const void *, const void *)
		);*/


		qsort(pMib, ulNbSnmpObject, sizeof(MIB_ENTRY), compareOid);
		for (dwIndexMib = 0; dwIndexMib < ulNbSnmpObject; dwIndexMib++)
		{
			if (dwIndexMib < (ulNbSnmpObject - 1))
				pMib[dwIndexMib].MibNext = &pMib[dwIndexMib + 1];
			else
				pMib[dwIndexMib].MibNext = NULL;
		}


	}

	return iRetourfonction;
}


/***********************************************************************************
FONCTION DE creation d'un image du fichier DEVIO
***********************************************************************************/
PINI_LECTURE CreateDevioMIBFileMapping(VOID)
{
	HANDLE  hFichierIni;// Handle du fichier
	HANDLE  hFichierMappe;// Handle du fichier mappé en mémoire.
	PVOID   pvVue;// Vue du fichier en mémoire :
	DWORD   dwIdxLecture;// Index de lecture
	DWORD   dwIdxEcriture;// Index d'écriture
	PCHAR   pchDonnees;// Données du fichier
	DWORD   dwValeur;// 
	PINI_LECTURE pFicCtxt = NULL;// Contexte de lecture du fichier:
	DWORD   dwErreur;
	CHAR	pszRepMibFile[MAX_PATH];
	// Ouverture du fichier MIB.TXT :

	if (DevioSearchInRegistry("PATH_DEVIOMIB", pszRepMibFile) == 0)
	{
		sprintf(pszRepMibFile, "%s", "c:\\DEVIO_MIB\\ficsnmp.txt");
	}

	hFichierIni = CreateFile(pszRepMibFile,
		GENERIC_READ,
		FILE_SHARE_READ,
		NULL,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL,
		NULL);

	if (hFichierIni != INVALID_HANDLE_VALUE)
	{
		// Le fichier d'initialisation a été ouvert :
		pFicCtxt = (PINI_LECTURE)SnmpUtilMemAlloc((ULONG)sizeof(INI_LECTURE));
		if (pFicCtxt != NULL)
		{
			// Mémorisation de la taille du fichier.
			pFicCtxt->dwTaille = GetFileSize(hFichierIni, &dwValeur);
			// Création d'un objet fichier mappé pour le fichier :
			hFichierMappe = CreateFileMapping(hFichierIni,
				NULL,
				PAGE_READONLY,
				0,
				0,
				NULL);
			if (hFichierMappe != NULL)
			{
				// Création d'une vue en mémoire
				pvVue = MapViewOfFile(hFichierMappe,
					FILE_MAP_READ, 0, 0, 0);
				if (pvVue != NULL)
				{
					// Allocation d'un flot de caractère
					pFicCtxt->pchVue = (PCHAR)SnmpUtilMemAlloc(pFicCtxt->dwTaille + 1);
					if (pFicCtxt->pchVue != NULL)
					{
						pchDonnees = (PCHAR)pvVue;
						dwIdxLecture = 0;
						dwIdxEcriture = 0;

						// Extraction de tous les commentaires du fichier :
						while (dwIdxLecture < pFicCtxt->dwTaille)
						{
							if (pchDonnees[dwIdxLecture] == ';')
							{
								// C'est une ligne de commentaire :
								// on recherche la fin de ligne  
								while (pchDonnees[dwIdxLecture] != '\n')
								{
									dwIdxLecture++;
								}
								// Prise en compte du caractère '\r'
								dwIdxLecture++;
							}
							else
							{
								// C'est un caractère de donnée :
								pFicCtxt->pchVue[dwIdxEcriture] =
									pchDonnees[dwIdxLecture];
								dwIdxLecture++;
								dwIdxEcriture++;
							}
						}

						// Fin de la vue :    
						pFicCtxt->pchVue[dwIdxEcriture++] = 0;
						pFicCtxt->dwTaille = dwIdxEcriture;

						// Initialisation des données du contexte
						pFicCtxt->dwIndexLecture = 0;
						pFicCtxt->dwFinRubrique = 0;
					}
				}
				else
				{
					SnmpUtilMemFree(pFicCtxt);
					pFicCtxt = NULL;
				}

				// On démappe la vue en mémoire.
				UnmapViewOfFile(pvVue);

				// Fermeture du fichier
				CloseHandle(hFichierIni);
				// Fermeture du fichier mappé en mémoire
				CloseHandle(hFichierMappe);
			}
			else
			{
				// Echec de la lecture des informations du fichier :
				CloseHandle(hFichierIni);
				SnmpUtilMemFree(pFicCtxt);
				pFicCtxt = NULL;
			}
		}
		else
		{
			// Echec de l'allocation mémoire :
			CloseHandle(hFichierIni);
		}
	}
	else
	{
		dwErreur = GetLastError();
	}
	return(pFicCtxt);
}



/***********************************************************************************
FONCTION DE RESOLUTION DES REQUETES SNMP. C'est le lien entre la MIB et le service.
***********************************************************************************/
UINT ResolveVarBind(
	IN OUT RFC1157VarBind * VarBind,
	IN UINT PduAction)
{
	MIB_ENTRY* MibPtr;
	AsnObjectIdentifier  TempOid;
	int                  CompResult;
	UINT                 I;
	UINT                 nResult;
	AsnObjectIdentifier* pOidPrefix;

	I = 0;
	MibPtr = NULL;



	if (G_prefixOID.idLength == 0)
	{
		pOidPrefix = &MIB_OidPrefix;
	}
	else
	{
		pOidPrefix = &G_prefixOID;

	}


	while (MibPtr == NULL && I < G_dwGenDataNumber)
	{
		// Reconstruction de l'OID complet avec le prefix pour la comparaison
		SnmpUtilOidCpy(&TempOid, pOidPrefix);//&MIB_OidPrefix);
		SnmpUtilOidAppend(&TempOid, &pMib[I].Oid);

		// Recherche de l'OID dans la MIB - Sur une requête GET-NEXT l'OID n'a pas besoin de 
		// correspondre exactement à une variable dans la MIB.
		CompResult = SnmpUtilOidCmp(&VarBind->name, &TempOid);
		if (0 > CompResult)
		{
			// Il n'y a pas de correspondance avec la variable souhaitée mais d'autres variables
			//peuvent se trouver en dessous dans l'arbre de la MIB. La seule requête valide est
			//GET NEXT
			if (MIB_ACTION_GETNEXT != PduAction)
			{
				nResult = SNMP_ERRORSTATUS_NOSUCHNAME;
				break;
			}

			PduAction = MIB_ACTION_GET;
			MibPtr = &pMib[I];

			// Remplace le nom de la variable par le nom de la variable qui suit
			SnmpUtilOidFree(&VarBind->name);
			SnmpUtilOidCpy(&VarBind->name, pOidPrefix);//&MIB_OidPrefix);
			SnmpUtilOidAppend(&VarBind->name, &MibPtr->Oid);
		}
		else
		{
			// Si une variable correspond à l'OID de la requête.
			if (0 == CompResult)
				MibPtr = &pMib[I];// pointeur sur la variable dans la MIB
		}

		// Libere la mémoire
		SnmpUtilOidFree(&TempOid);

		I++;
	} // while

// Si l'OID n'est pas dans cette MIB
	if (MibPtr == NULL)
	{
		nResult = SNMP_ERRORSTATUS_NOSUCHNAME;
	}
	else
	{
		// Appel de la fonction de transfert. Chaque entrée de la MIB a un pointeur sur une fonction
		// qui traite la requête pour cette variable.
		nResult = (*MibPtr->MibFunc) (PduAction, MibPtr, VarBind);
	}

	return nResult;
} // ResolveVarBind



/*******************************************************************************
FONCTION DE TRANSFERT ENTRE LA MIB ET UNE STRUCTURE DE PASSAGE VarBind SANS TRAP
********************************************************************************/
UINT MIB_leaf_func(
	IN UINT Action,
	IN MIB_ENTRY * MibPtr,
	IN RFC1157VarBind * VarBind)
{
	UINT   ErrStat;
	AsnObjectIdentifier* pOidPrefix;

	if (G_prefixOID.idLength == 0)
	{
		pOidPrefix = &MIB_OidPrefix;
	}
	else
	{
		pOidPrefix = &G_prefixOID;

	}

	switch (Action)
	{
	case MIB_ACTION_GETNEXT:

		if (MibPtr->MibNext == NULL)
		{
			ErrStat = SNMP_ERRORSTATUS_NOSUCHNAME;
			break;
		}

		SnmpUtilOidFree(&VarBind->name);
		SnmpUtilOidCpy(&VarBind->name, pOidPrefix);//&MIB_OidPrefix);
		SnmpUtilOidAppend(&VarBind->name, &MibPtr->MibNext->Oid);

		ErrStat = (*MibPtr->MibNext->MibFunc) (MIB_ACTION_GET, MibPtr->MibNext, VarBind);
		break;

	case MIB_ACTION_GET:

		if (MibPtr->Access != MIB_ACCESS_READ && MibPtr->Access != MIB_ACCESS_READWRITE)
		{
			ErrStat = SNMP_ERRORSTATUS_NOSUCHNAME;
			break;
		}
		else
			ErrStat = SNMP_ERRORSTATUS_NOERROR;

		if (ErrStat != SNMP_ERRORSTATUS_NOSUCHNAME)
		{
			VarBind->value.asnType = MibPtr->Type;
			switch (VarBind->value.asnType)
			{
			case ASN_RFC1155_COUNTER:
			case ASN_RFC1155_GAUGE:
			case ASN_INTEGER:
				VarBind->value.asnValue.number = *(AsnInteger*)(MibPtr->Storage);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;

			case ASN_OCTETSTRING:
				VarBind->value.asnValue.string.length = strlen((LPSTR)MibPtr->Storage);

				if (NULL == (VarBind->value.asnValue.string.stream = SnmpUtilMemAlloc(VarBind->value.asnValue.string.length * sizeof(char))))
				{
					ErrStat = SNMP_ERRORSTATUS_GENERR;
					break;
				}

				memcpy(VarBind->value.asnValue.string.stream, (LPSTR)MibPtr->Storage, VarBind->value.asnValue.string.length);
				VarBind->value.asnValue.string.dynamic = TRUE;
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;

			default:
				ErrStat = SNMP_ERRORSTATUS_GENERR;
				break;
			}// fin du switch
		}
		break;// fin MIB_ACTION_GET

	case MIB_ACTION_SET:
		if (MibPtr->Access != MIB_ACCESS_READWRITE && MibPtr->Access != MIB_ACCESS_WRITE)
		{
			ErrStat = SNMP_ERRORSTATUS_READONLY;
			break;
		}

		if (MibPtr->Type != VarBind->value.asnType)
		{
			ErrStat = SNMP_ERRORSTATUS_BADVALUE;
			break;
		}
		else
			ErrStat = SNMP_ERRORSTATUS_NOERROR;

		if (ErrStat != SNMP_ERRORSTATUS_READONLY && ErrStat != SNMP_ERRORSTATUS_BADVALUE)
		{
			switch (VarBind->value.asnType)
			{
			case ASN_RFC1155_COUNTER:
			case ASN_RFC1155_GAUGE:
			case ASN_INTEGER:
				*(AsnInteger*)(MibPtr->Storage) = VarBind->value.asnValue.number;
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;

			case ASN_OCTETSTRING:
				memcpy((LPSTR)MibPtr->Storage, VarBind->value.asnValue.string.stream, VarBind->value.asnValue.string.length);
				((LPSTR)MibPtr->Storage)[VarBind->value.asnValue.string.length] = '\0';
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;

			default:
				ErrStat = SNMP_ERRORSTATUS_GENERR;
				break;
			}// fin du switch Type
		}
		break;// fin de case SET

	default:
		ErrStat = SNMP_ERRORSTATUS_GENERR;
		break;
	} // switch

	return ErrStat;
} // MIB_leaf_func

/*******************************************************************************
FONCTION DE TRANSFERT ENTRE LA MIB ET UNE STRUCTURE DE PASSAGE VarBind AVEC TRAP
********************************************************************************/
UINT MIB_Trap(
	IN UINT Action,
	IN MIB_ENTRY * MibPtr,
	IN RFC1157VarBind * VarBind)
{
	UINT   ErrStat;
	INT ExInteger = 0;
	INT NewInteger = 0;
	ULONG ExUnsigned = 0;
	ULONG NewUnsigned = 0;
	ULONGLONG ExCounter64 = 0;
	ULONGLONG NewCounter64 = 0;
	int comp = 0;
	LPSTR pszNewString;
	LPSTR pszExString;

	AsnObjectIdentifier* pOidPrefix;

	if (G_prefixOID.idLength == 0)
	{
		pOidPrefix = &MIB_OidPrefix;
	}
	else
	{
		pOidPrefix = &G_prefixOID;

	}


	switch (Action)
	{
	case MIB_ACTION_GETNEXT:
		// S'il n'y a pas de pointeur GETNEXT : Fin de la MIB
		if (MibPtr->MibNext == NULL)
		{
			ErrStat = SNMP_ERRORSTATUS_NOSUCHNAME;
			break;
		}

		// Configure VarBind.name pour la variable suivante
		SnmpUtilOidFree(&VarBind->name);
		SnmpUtilOidCpy(&VarBind->name, pOidPrefix);//&MIB_OidPrefix);
		SnmpUtilOidAppend(&VarBind->name, &MibPtr->MibNext->Oid);

		// Appel de la fonction permettant la resolution de la requete 
		ErrStat = (*MibPtr->MibNext->MibFunc) (MIB_ACTION_GET, MibPtr->MibNext, VarBind);
		break;

	case MIB_ACTION_GET:
		// Verifie le droit de lecture
		if (MibPtr->Access != MIB_ACCESS_READ && MibPtr->Access != MIB_ACCESS_READWRITE)
		{
			ErrStat = SNMP_ERRORSTATUS_NOSUCHNAME;
			break;
		}
		else
			ErrStat = SNMP_ERRORSTATUS_NOERROR;

		if (ErrStat != SNMP_ERRORSTATUS_NOSUCHNAME)
		{
			// Selection du type de variable
			VarBind->value.asnType = MibPtr->Type;
			switch (VarBind->value.asnType)
			{
				//JR complete avec tous les types de la norme 

			case ASN_INTEGER:
				// Recopie de la valeur de la variable demandée dans VarBind
				VarBind->value.asnValue.number = *(AsnInteger*)(MibPtr->Storage);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;

			case ASN_UNSIGNED32:
				// Recopie de la valeur de la variable demandée dans VarBind
				VarBind->value.asnValue.unsigned32 = *(AsnUnsigned32*)(MibPtr->Storage);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_COUNTER64:
				VarBind->value.asnValue.counter64.QuadPart = *(ULONGLONG*)(MibPtr->Storage);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_OCTETSTRING:
				VarBind->value.asnValue.string.length = strlen((LPSTR)MibPtr->Storage);

				// Allocation de memoire
				if (NULL == (VarBind->value.asnValue.string.stream = SnmpUtilMemAlloc(VarBind->value.asnValue.string.length * sizeof(char))))
				{
					ErrStat = SNMP_ERRORSTATUS_GENERR;
					break;
				}
				// Recopie de la variable dans VarBind
				memcpy(VarBind->value.asnValue.string.stream, (LPSTR)MibPtr->Storage, VarBind->value.asnValue.string.length);
				VarBind->value.asnValue.string.dynamic = TRUE;
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_BITS:
				VarBind->value.asnValue.bits.length = strlen((LPSTR)MibPtr->Storage);

				// Allocation de memoire
				if (NULL == (VarBind->value.asnValue.bits.stream = SnmpUtilMemAlloc(VarBind->value.asnValue.bits.length * sizeof(char))))
				{
					ErrStat = SNMP_ERRORSTATUS_GENERR;
					break;
				}
				// Recopie de la variable dans VarBind
				memcpy(VarBind->value.asnValue.bits.stream, (LPSTR)MibPtr->Storage, VarBind->value.asnValue.bits.length);
				VarBind->value.asnValue.bits.dynamic = TRUE;
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_SEQUENCE:
				VarBind->value.asnValue.sequence.length = strlen((LPSTR)MibPtr->Storage);

				// Allocation de memoire
				if (NULL == (VarBind->value.asnValue.sequence.stream = SnmpUtilMemAlloc(VarBind->value.asnValue.sequence.length * sizeof(char))))
				{
					ErrStat = SNMP_ERRORSTATUS_GENERR;
					break;
				}
				// Recopie de la variable dans VarBind
				memcpy(VarBind->value.asnValue.sequence.stream, (LPSTR)MibPtr->Storage, VarBind->value.asnValue.sequence.length);
				VarBind->value.asnValue.sequence.dynamic = TRUE;
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_IPADDRESS:
				VarBind->value.asnValue.address.length = strlen((LPSTR)MibPtr->Storage);

				// Allocation de memoire
				if (NULL == (VarBind->value.asnValue.address.stream = SnmpUtilMemAlloc(VarBind->value.asnValue.address.length * sizeof(char))))
				{
					ErrStat = SNMP_ERRORSTATUS_GENERR;
					break;
				}
				// Recopie de la variable dans VarBind
				memcpy(VarBind->value.asnValue.address.stream, (LPSTR)MibPtr->Storage, VarBind->value.asnValue.address.length);
				VarBind->value.asnValue.address.dynamic = TRUE;
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;

			case ASN_COUNTER32:
				// Recopie de la valeur de la variable demandée dans VarBind
				VarBind->value.asnValue.counter = *(AsnUnsigned32*)(MibPtr->Storage);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_GAUGE32:
				// Recopie de la valeur de la variable demandée dans VarBind
				VarBind->value.asnValue.gauge = *(AsnUnsigned32*)(MibPtr->Storage);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_TIMETICKS:
				// Recopie de la valeur de la variable demandée dans VarBind
				VarBind->value.asnValue.ticks = *(AsnUnsigned32*)(MibPtr->Storage);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_OPAQUE:
				VarBind->value.asnValue.arbitrary.length = strlen((LPSTR)MibPtr->Storage);

				// Allocation de memoire
				if (NULL == (VarBind->value.asnValue.arbitrary.stream = SnmpUtilMemAlloc(VarBind->value.asnValue.arbitrary.length * sizeof(char))))
				{
					ErrStat = SNMP_ERRORSTATUS_GENERR;
					break;
				}
				// Recopie de la variable dans VarBind
				memcpy(VarBind->value.asnValue.arbitrary.stream, (LPSTR)MibPtr->Storage, VarBind->value.asnValue.arbitrary.length);
				VarBind->value.asnValue.arbitrary.dynamic = TRUE;
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;

				/*
				case ASN_RFC1155_COUNTER:
				case ASN_RFC1155_GAUGE:
				case ASN_INTEGER:
					// Recopie de la valeur de la variable demandée dans VarBind
					VarBind->value.asnValue.number = * (AsnInteger *) (MibPtr->Storage);
					ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;

				case ASN_OCTETSTRING:
					VarBind->value.asnValue.string.length = strlen ((LPSTR)MibPtr->Storage);

					// Allocation de memoire
					if (NULL == (VarBind->value.asnValue.string.stream = SnmpUtilMemAlloc (VarBind->value.asnValue.string.length* sizeof (char))))
							{
							ErrStat = SNMP_ERRORSTATUS_GENERR;
							break;
							}
					// Recopie de la variable dans VarBind
					memcpy (VarBind->value.asnValue.string.stream,(LPSTR)MibPtr->Storage,VarBind->value.asnValue.string.length);
					VarBind->value.asnValue.string.dynamic = TRUE;
					ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
				*/
			case ASN_OBJECTIDENTIFIER:
			default:
				ErrStat = SNMP_ERRORSTATUS_GENERR;
				break;
			}// fin du switch
		}
		break;// fin MIB_ACTION_GET

	case MIB_ACTION_SET:
		// Verifie le droit d'écriture
		if (MibPtr->Access != MIB_ACCESS_READWRITE && MibPtr->Access != MIB_ACCESS_WRITE)
		{
			ErrStat = SNMP_ERRORSTATUS_READONLY;
			break;
		}

		// Verifie la compatibilité des types
		if (MibPtr->Type != VarBind->value.asnType)
		{
			ErrStat = SNMP_ERRORSTATUS_BADVALUE;
			break;
		}
		else
			ErrStat = SNMP_ERRORSTATUS_NOERROR;

		if (ErrStat != SNMP_ERRORSTATUS_READONLY && ErrStat != SNMP_ERRORSTATUS_BADVALUE)
		{
			switch (VarBind->value.asnType)
			{

			case ASN_INTEGER:
				SnmpUtilVarBindCpy(&TempVarBind, VarBind);
				ExInteger = *(AsnInteger*)(MibPtr->Storage);
				NewInteger = VarBind->value.asnValue.number;
				*(AsnInteger*)(MibPtr->Storage) = VarBind->value.asnValue.number;
				if (hSimulateTrap != NULL && ExInteger != NewInteger)
					SetEvent(hSimulateTrap);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_UNSIGNED32:
				SnmpUtilVarBindCpy(&TempVarBind, VarBind);
				ExUnsigned = *(AsnUnsigned32*)(MibPtr->Storage);
				NewUnsigned = VarBind->value.asnValue.unsigned32;
				*(AsnUnsigned32*)(MibPtr->Storage) = VarBind->value.asnValue.unsigned32;
				if (hSimulateTrap != NULL && ExUnsigned != NewUnsigned)
					SetEvent(hSimulateTrap);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_COUNTER64:
				/*	SnmpUtilVarBindCpy(&TempVarBind, VarBind);
					ExCounter64 = * (ULONGLONG *) (MibPtr->Storage);
					NewCounter64 = VarBind->value.asnValue.counter64.QuadPart;
					* (ULONGLONG *) (MibPtr->Storage) = VarBind->value.asnValue.counter64.QuadPart;
					if (hSimulateTrap != NULL && ExCounter64 != NewCounter64)
						SetEvent (hSimulateTrap);
					ErrStat = SNMP_ERRORSTATUS_NOERROR;*/
				break;
			case ASN_OCTETSTRING:
				SnmpUtilVarBindCpy(&TempVarBind, VarBind);//recopie de la structure de passage
				pszExString = malloc(sizeof(char) * strlen((LPSTR)MibPtr->Storage) + 1);
				memcpy(pszExString, (LPSTR)MibPtr->Storage, strlen((LPSTR)MibPtr->Storage));// recopie de la valeur de la variable avant l'action SET
				pszExString[(strlen((LPSTR)MibPtr->Storage))] = '\0';
				//Si la nouvelle chaine est plus longue on la réaloue
				if ((strlen(pszExString)) < (VarBind->value.asnValue.string.length))
					(LPSTR)MibPtr->Storage = SnmpUtilMemReAlloc(((LPSTR)MibPtr->Storage), (VarBind->value.asnValue.string.length + 1));

				memcpy((LPSTR)MibPtr->Storage, VarBind->value.asnValue.string.stream, VarBind->value.asnValue.string.length);// recopie de la nouvelle valeur dans la MIB
				((LPSTR)MibPtr->Storage)[VarBind->value.asnValue.string.length] = '\0';

				pszNewString = malloc(sizeof(char) * strlen((LPSTR)MibPtr->Storage) + 1);
				memcpy(pszNewString, (LPSTR)MibPtr->Storage, strlen((LPSTR)MibPtr->Storage));
				pszNewString[VarBind->value.asnValue.string.length] = '\0';
				comp = strcmp(pszExString, pszNewString);
				if (hSimulateTrap != NULL)
				{
					if (comp != 0)
						SetEvent(hSimulateTrap);
				}
				free(pszNewString);
				free(pszExString);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;

				break;
			case ASN_BITS:
				SnmpUtilVarBindCpy(&TempVarBind, VarBind);//recopie de la structure de passage
				pszExString = malloc(sizeof(char) * strlen((LPSTR)MibPtr->Storage) + 1);
				memcpy(pszExString, (LPSTR)MibPtr->Storage, strlen((LPSTR)MibPtr->Storage));// recopie de la valeur de la variable avant l'action SET
				pszExString[(strlen((LPSTR)MibPtr->Storage))] = '\0';
				//Si la nouvelle chaine est plus longue on la réaloue
				if ((strlen(pszExString)) < (VarBind->value.asnValue.bits.length))
					(LPSTR)MibPtr->Storage = SnmpUtilMemReAlloc(((LPSTR)MibPtr->Storage), (VarBind->value.asnValue.bits.length + 1));

				memcpy((LPSTR)MibPtr->Storage, VarBind->value.asnValue.bits.stream, VarBind->value.asnValue.bits.length);// recopie de la nouvelle valeur dans la MIB
				((LPSTR)MibPtr->Storage)[VarBind->value.asnValue.bits.length] = '\0';

				pszNewString = malloc(sizeof(char) * strlen((LPSTR)MibPtr->Storage) + 1);
				memcpy(pszNewString, (LPSTR)MibPtr->Storage, strlen((LPSTR)MibPtr->Storage));
				pszNewString[VarBind->value.asnValue.bits.length] = '\0';
				comp = strcmp(pszExString, pszNewString);
				if (hSimulateTrap != NULL)
				{
					if (comp != 0)
						SetEvent(hSimulateTrap);
				}
				free(pszNewString);
				free(pszExString);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_SEQUENCE:
				SnmpUtilVarBindCpy(&TempVarBind, VarBind);//recopie de la structure de passage
				pszExString = malloc(sizeof(char) * strlen((LPSTR)MibPtr->Storage) + 1);
				memcpy(pszExString, (LPSTR)MibPtr->Storage, strlen((LPSTR)MibPtr->Storage));// recopie de la valeur de la variable avant l'action SET
				pszExString[(strlen((LPSTR)MibPtr->Storage))] = '\0';
				//Si la nouvelle chaine est plus longue on la réaloue
				if ((strlen(pszExString)) < (VarBind->value.asnValue.sequence.length))
					(LPSTR)MibPtr->Storage = SnmpUtilMemReAlloc(((LPSTR)MibPtr->Storage), (VarBind->value.asnValue.sequence.length + 1));

				memcpy((LPSTR)MibPtr->Storage, VarBind->value.asnValue.sequence.stream, VarBind->value.asnValue.sequence.length);// recopie de la nouvelle valeur dans la MIB
				((LPSTR)MibPtr->Storage)[VarBind->value.asnValue.sequence.length] = '\0';

				pszNewString = malloc(sizeof(char) * strlen((LPSTR)MibPtr->Storage) + 1);
				memcpy(pszNewString, (LPSTR)MibPtr->Storage, strlen((LPSTR)MibPtr->Storage));
				pszNewString[VarBind->value.asnValue.sequence.length] = '\0';
				comp = strcmp(pszExString, pszNewString);
				if (hSimulateTrap != NULL)
				{
					if (comp != 0)
						SetEvent(hSimulateTrap);
				}
				free(pszNewString);
				free(pszExString);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_IPADDRESS:
				SnmpUtilVarBindCpy(&TempVarBind, VarBind);//recopie de la structure de passage
				pszExString = malloc(sizeof(char) * strlen((LPSTR)MibPtr->Storage) + 1);
				memcpy(pszExString, (LPSTR)MibPtr->Storage, strlen((LPSTR)MibPtr->Storage));// recopie de la valeur de la variable avant l'action SET
				pszExString[(strlen((LPSTR)MibPtr->Storage))] = '\0';
				//Si la nouvelle chaine est plus longue on la réaloue
				if ((strlen(pszExString)) < (VarBind->value.asnValue.address.length))
					(LPSTR)MibPtr->Storage = SnmpUtilMemReAlloc(((LPSTR)MibPtr->Storage), (VarBind->value.asnValue.address.length + 1));

				memcpy((LPSTR)MibPtr->Storage, VarBind->value.asnValue.address.stream, VarBind->value.asnValue.address.length);// recopie de la nouvelle valeur dans la MIB
				((LPSTR)MibPtr->Storage)[VarBind->value.asnValue.address.length] = '\0';

				pszNewString = malloc(sizeof(char) * strlen((LPSTR)MibPtr->Storage) + 1);
				memcpy(pszNewString, (LPSTR)MibPtr->Storage, strlen((LPSTR)MibPtr->Storage));
				pszNewString[VarBind->value.asnValue.address.length] = '\0';
				comp = strcmp(pszExString, pszNewString);
				if (hSimulateTrap != NULL)
				{
					if (comp != 0)
						SetEvent(hSimulateTrap);
				}
				free(pszNewString);
				free(pszExString);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_OPAQUE:
				SnmpUtilVarBindCpy(&TempVarBind, VarBind);//recopie de la structure de passage
				pszExString = malloc(sizeof(char) * strlen((LPSTR)MibPtr->Storage) + 1);
				memcpy(pszExString, (LPSTR)MibPtr->Storage, strlen((LPSTR)MibPtr->Storage));// recopie de la valeur de la variable avant l'action SET
				pszExString[(strlen((LPSTR)MibPtr->Storage))] = '\0';
				//Si la nouvelle chaine est plus longue on la réaloue
				if ((strlen(pszExString)) < (VarBind->value.asnValue.arbitrary.length))
					(LPSTR)MibPtr->Storage = SnmpUtilMemReAlloc(((LPSTR)MibPtr->Storage), (VarBind->value.asnValue.arbitrary.length + 1));

				memcpy((LPSTR)MibPtr->Storage, VarBind->value.asnValue.arbitrary.stream, VarBind->value.asnValue.arbitrary.length);// recopie de la nouvelle valeur dans la MIB
				((LPSTR)MibPtr->Storage)[VarBind->value.asnValue.arbitrary.length] = '\0';

				pszNewString = malloc(sizeof(char) * strlen((LPSTR)MibPtr->Storage) + 1);
				memcpy(pszNewString, (LPSTR)MibPtr->Storage, strlen((LPSTR)MibPtr->Storage));
				pszNewString[VarBind->value.asnValue.arbitrary.length] = '\0';
				comp = strcmp(pszExString, pszNewString);
				if (hSimulateTrap != NULL)
				{
					if (comp != 0)
						SetEvent(hSimulateTrap);
				}
				free(pszNewString);
				free(pszExString);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_COUNTER32:
				SnmpUtilVarBindCpy(&TempVarBind, VarBind);
				ExUnsigned = *(AsnUnsigned32*)(MibPtr->Storage);
				NewUnsigned = VarBind->value.asnValue.counter;
				*(AsnUnsigned32*)(MibPtr->Storage) = VarBind->value.asnValue.counter;
				if (hSimulateTrap != NULL && ExUnsigned != NewUnsigned)
					SetEvent(hSimulateTrap);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_GAUGE32:
				SnmpUtilVarBindCpy(&TempVarBind, VarBind);
				ExUnsigned = *(AsnUnsigned32*)(MibPtr->Storage);
				NewUnsigned = VarBind->value.asnValue.gauge;
				*(AsnUnsigned32*)(MibPtr->Storage) = VarBind->value.asnValue.gauge;
				if (hSimulateTrap != NULL && ExUnsigned != NewUnsigned)
					SetEvent(hSimulateTrap);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
			case ASN_TIMETICKS:
				SnmpUtilVarBindCpy(&TempVarBind, VarBind);
				ExUnsigned = *(AsnUnsigned32*)(MibPtr->Storage);
				NewUnsigned = VarBind->value.asnValue.ticks;
				*(AsnUnsigned32*)(MibPtr->Storage) = VarBind->value.asnValue.ticks;
				if (hSimulateTrap != NULL && ExUnsigned != NewUnsigned)
					SetEvent(hSimulateTrap);
				ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;
				/*
				case ASN_RFC1155_COUNTER:
				case ASN_RFC1155_GAUGE:
				case ASN_INTEGER:
					SnmpUtilVarBindCpy(&TempVarBind, VarBind);
					ExInteger = * (AsnInteger *) (MibPtr->Storage);
					NewInteger = VarBind->value.asnValue.number;
					* (AsnInteger *) (MibPtr->Storage) = VarBind->value.asnValue.number;
					if (hSimulateTrap != NULL && ExInteger != NewInteger)
						SetEvent (hSimulateTrap);
					ErrStat = SNMP_ERRORSTATUS_NOERROR;
				break;

				case ASN_OCTETSTRING:
					SnmpUtilVarBindCpy(&TempVarBind, VarBind);//recopie de la structure de passage
					pszExString = malloc(sizeof(char)* strlen ((LPSTR)MibPtr->Storage));
					memcpy (pszExString, (LPSTR)MibPtr->Storage, strlen ((LPSTR)MibPtr->Storage));// recopie de la valeur de la variable avant l'action SET

					memcpy ((LPSTR)MibPtr->Storage,VarBind->value.asnValue.string.stream,VarBind->value.asnValue.string.length);// recopie de la nouvelle valeur dans la MIB
					((LPSTR)MibPtr->Storage)[VarBind->value.asnValue.string.length] = '\0';

					pszNewString = malloc(sizeof(char)* strlen ((LPSTR)MibPtr->Storage));
					memcpy (pszNewString, (LPSTR)MibPtr->Storage, strlen ((LPSTR)MibPtr->Storage));
					comp=strcmp(pszExString, pszNewString);
					if (hSimulateTrap != NULL)
						{
						if (comp!=0)
							SetEvent (hSimulateTrap);
						}
					free(pszNewString);
					free(pszExString);
					ErrStat = SNMP_ERRORSTATUS_NOERROR;

				break;
				*/
			case ASN_OBJECTIDENTIFIER:
			default:
				ErrStat = SNMP_ERRORSTATUS_GENERR;
				break;
			}// fin du switch Type
		}// fin du If
		break;// fin de case SET

	default:
		ErrStat = SNMP_ERRORSTATUS_GENERR;
		break;
	} // switch

	return ErrStat;
} // MIB_Trap