#include "DevioAgentMib.h"

extern PINI_LECTURE CreateDevioMIBFileMapping(VOID);
extern INT			CreateMiB(PINI_LECTURE pFicIni);
extern MIB_ENTRY* pMib;
DWORD dwTimeZero = 0;
HANDLE hSimulateTrap = NULL;
int n = 0;


extern AsnObjectIdentifier G_prefixOID;


BOOL SNMP_FUNC_TYPE DLLEntry(HANDLE hDll, DWORD dwReason, LPVOID lpReserved)
{
	switch (dwReason)
	{
	case DLL_PROCESS_ATTACH:
	case DLL_PROCESS_DETACH:
	case DLL_THREAD_ATTACH:
	case DLL_THREAD_DETACH:
	default:
		break;
	} // end switch ()

	return TRUE;
} // end DllEntryPoint ()


BOOL SNMP_FUNC_TYPE SnmpExtensionInit(
	IN  DWORD               dwTimeZeroReference,
	OUT HANDLE* hPollForTrapEvent,
	OUT AsnObjectIdentifier* supportedView)
{
	PINI_LECTURE pFicCtxt;
	INT			 iRETCreateMIB;

	//Beep(400,400);
	if ((*hPollForTrapEvent = CreateEvent(NULL, FALSE, FALSE, NULL)) == NULL)
	{
	}

	//on va lire le fichier DevioAgentMib.txt pour créer une image mémoire.
	pFicCtxt = CreateDevioMIBFileMapping();
	if (pFicCtxt != NULL)
	{
		iRETCreateMIB = CreateMiB(pFicCtxt);
		if (iRETCreateMIB != 0)
		{
			*supportedView = G_prefixOID;
		}
		else
		{
			*supportedView = MIB_OidPrefix;
		}
		/**/
	}

	//*supportedView = MIB_OidPrefix;  
	hSimulateTrap = *hPollForTrapEvent;
	return TRUE;
} // fin SnmpExtensionInit ()



BOOL SNMP_FUNC_TYPE SnmpExtensionTrap(
	OUT AsnObjectIdentifier* enterprise,
	OUT AsnInteger* genericTrap,
	OUT AsnInteger* specificTrap,
	OUT AsnTimeticks* timeStamp,
	OUT RFC1157VarBindList* variableBindings)
{
	static UINT OidList[] = { 1, 3, 6, 1, 4, 1, 70 };
	static UINT OidListLen = 7;
	static whichTime = 0;
	if (whichTime == 0)
	{
		whichTime = 1;
		if (G_prefixOID.idLength == 0)
		{
			enterprise->idLength = OidListLen;
			enterprise->ids = OidList;
		}
		else
		{
			enterprise->idLength = G_prefixOID.idLength;
			enterprise->ids = G_prefixOID.ids;
		}
		*genericTrap = SNMP_GENERICTRAP_ENTERSPECIFIC;
		*specificTrap = 1;   // ToasterControl Up trap.
		*timeStamp = SnmpSvcGetUptime();

		variableBindings->list = NULL; // &TempVarBind;
		variableBindings->len = 0; // 1;
		return TRUE;
	}
	else
	{
		whichTime = 0;
		return FALSE;
	}

} // fin SnmpExtensionTrap(). 


BOOL SNMP_FUNC_TYPE SnmpExtensionQuery(
	IN BYTE                   requestType,
	IN OUT RFC1157VarBindList* variableBindings,
	OUT AsnInteger* errorStatus,
	OUT AsnInteger* errorIndex)
{
	UINT I;
	static unsigned long requestCount = 0;

	if (G_prefixOID.idLength == 0)
	{
		for (I = 0; I < variableBindings->len; I++)
		{
			*errorStatus = ResolveVarBind(&variableBindings->list[I], requestType);

			if (*errorStatus == SNMP_ERRORSTATUS_NOSUCHNAME && requestType == MIB_ACTION_GETNEXT)
			{
				*errorStatus = SNMP_ERRORSTATUS_NOERROR;

				SnmpUtilOidFree(&variableBindings->list[I].name);
				SnmpUtilOidCpy(&variableBindings->list[I].name, &MIB_OidPrefix);
				variableBindings->list[I].name.ids[MIB_PREFIX_LEN - 1] ++;
			}

			if (*errorStatus != SNMP_ERRORSTATUS_NOERROR)
			{
				*errorIndex = I + 1;
			}
		}
	}
	else
	{
		for (I = 0; I < variableBindings->len; I++)
		{
			*errorStatus = ResolveVarBind(&variableBindings->list[I], requestType);

			if (*errorStatus == SNMP_ERRORSTATUS_NOSUCHNAME && requestType == MIB_ACTION_GETNEXT)
			{
				*errorStatus = SNMP_ERRORSTATUS_NOERROR;

				SnmpUtilOidFree(&variableBindings->list[I].name);
				SnmpUtilOidCpy(&variableBindings->list[I].name, &G_prefixOID);
				variableBindings->list[I].name.ids[G_prefixOID.idLength - 1] ++;
			}

			if (*errorStatus != SNMP_ERRORSTATUS_NOERROR)
			{
				*errorIndex = I + 1;
			}
		}
	}

	return SNMPAPI_NOERROR;
} // fin SnmpExtensionQuery ()

VOID SNMP_FUNC_TYPE SnmpExtensionClose()
{
	SnmpUtilVarBindFree(&TempVarBind);
}
