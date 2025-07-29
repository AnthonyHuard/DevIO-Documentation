#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <sys\types.h>
#include <sys\stat.h>


#include "servren.h"
#include "serv.h"
#include "LNK.H"
#include <snmp.h>
#include <mgmtapi.h>
#include "devio.h"
#include "DevIoKit.h"
#include "DevIOIESnmpManager.h"


USHORT translateSnmpStatustoDevio(LONG SnmpError)
{
USHORT usDevioErreur;

	switch(SnmpError)
	{
		case SNMP_MGMTAPI_TIMEOUT:	
			usDevioErreur = DEVIO_TIMEOUT_RESPONSE; 
		break;
		case SNMP_ERRORSTATUS_TOOBIG:	
			usDevioErreur = DEVIO_BAD_OBJECT; 
		break;
		case SNMP_ERRORSTATUS_NOSUCHNAME:	
			usDevioErreur = DEVIO_NOT_FOUND; 
		break;
		case SNMP_ERRORSTATUS_BADVALUE:	
			usDevioErreur = DEVIO_NO_OK; 
		break;
		case SNMP_ERRORSTATUS_READONLY:	
			usDevioErreur = DEVIO_ILLEGAL; 
		break;
		case SNMP_ERRORSTATUS_GENERR:	
			usDevioErreur = DEVIO_NO_OK; 
		break;
		default:
			usDevioErreur = DEVIO_EQUIPMENT_DISCONNECTION;
		break;

	}

return usDevioErreur;
}

PUCHAR translateSnmpStatustoTexte(LONG SnmpError)
{
PUCHAR pszTexte;

	switch(SnmpError)
	{
		case SNMP_MGMTAPI_TIMEOUT:
			pszTexte = MemAlloc( strlen( "SNMP_MGMTAPI_TIMEOUT") +1); 
			strcpy( pszTexte, "SNMP_MGMTAPI_TIMEOUT" ); 
		break;
		case SNMP_ERRORSTATUS_TOOBIG:	
			pszTexte = MemAlloc( strlen( "SNMP_ERRORSTATUS_TOOBIG") +1); 
			strcpy( pszTexte, "SNMP_ERRORSTATUS_TOOBIG" ); 
		break;
		case SNMP_ERRORSTATUS_NOSUCHNAME:	
			pszTexte = MemAlloc( strlen( "SNMP_ERRORSTATUS_NOSUCHNAME") +1); 
			strcpy( pszTexte, "SNMP_ERRORSTATUS_NOSUCHNAME" ); 
		break;
		case SNMP_ERRORSTATUS_BADVALUE:	
			pszTexte = MemAlloc( strlen( "SNMP_ERRORSTATUS_BADVALUE") +1); 
			strcpy( pszTexte, "SNMP_ERRORSTATUS_BADVALUE" ); 
		break;
		case SNMP_ERRORSTATUS_READONLY:	
			pszTexte = MemAlloc( strlen( "SNMP_ERRORSTATUS_READONLY") +1); 
			strcpy( pszTexte, "SNMP_ERRORSTATUS_READONLY" ); 
		break;
		case SNMP_ERRORSTATUS_GENERR:	
			pszTexte = MemAlloc( strlen( "SNMP_ERRORSTATUS_GENERR") +1); 
			strcpy( pszTexte, "SNMP_ERRORSTATUS_GENERR" ); 
		break;
		default:
			pszTexte = MemAlloc( strlen("") +1); 
			strcpy( pszTexte, "" ); 
		break;

	}

return pszTexte;
}

USHORT VarDevIOToVarSNMP(RFC1157VarBindList *p_variableBindings,DEVIO_SRV_OBJECT sObject,PSZ * ppszBuftoFree)
{
USHORT usErreur = DEVIO_OK;
PCHAR  pvData;
CHAR   aucStringFloat[100];
PUSHORT pString;
USHORT usCmp;

	*ppszBuftoFree = NULL;

	if(strstr(sObject.aucParameters,PARAM_AsnInteger32) != NULL)
	{
		p_variableBindings->list->value.asnType = ASN_INTEGER32;
		switch(sObject.usType)
		{
			case DEVIO_DATA_LONG:
				p_variableBindings->list->value.asnValue.number = (LONG) sObject.sValue.l;
			break;
			case DEVIO_DATA_ULONG:
				p_variableBindings->list->value.asnValue.number = (LONG) sObject.sValue.ul;
			break;
			case DEVIO_DATA_INT:
				p_variableBindings->list->value.asnValue.number = (LONG)sObject.sValue.i;
			break;
			case DEVIO_DATA_UINT:
				p_variableBindings->list->value.asnValue.number = (LONG) sObject.sValue.ui;
			break;
			case DEVIO_DATA_SHORT:
				p_variableBindings->list->value.asnValue.number = (LONG) sObject.sValue.s;
			break;
			case DEVIO_DATA_USHORT:
				p_variableBindings->list->value.asnValue.number = (LONG) sObject.sValue.us;
			break;
			case DEVIO_DATA_CHAR:
				 p_variableBindings->list->value.asnValue.number = (LONG) sObject.sValue.c;
			break;
			case DEVIO_DATA_UCHAR:
				p_variableBindings->list->value.asnValue.number = (LONG) sObject.sValue.uc;
			break;
			case DEVIO_DATA_BYTE:
				p_variableBindings->list->value.asnValue.number = (LONG) sObject.sValue.by;
			break;
			case DEVIO_DATA_BOOL:
				if(sObject.sValue.b == FALSE)
					p_variableBindings->list->value.asnValue.number = FALSE;
				else
					p_variableBindings->list->value.asnValue.number = sObject.sValue.b;
			break;
			default:
				DevIOScreenMsg(DEVIO_SCR_RED,"VarDevIOToVarSNMP error type of Var %s is not good",	sObject.aucAddress); 
				sObject.usState = DEVIO_BAD_CONFIG;
			break;
		}


	}
	else if(strstr(sObject.aucParameters,PARAM_AsnOctetString) != NULL)
	{
		p_variableBindings->list->value.asnType = ASN_OCTETSTRING;
		switch(sObject.usType)
		{
			case DEVIO_DATA_FLOAT:
				memset(aucStringFloat,0,100);
				sprintf(aucStringFloat,"%f",sObject.sValue.f);
				*ppszBuftoFree = (PCHAR) MemAlloc(strlen(aucStringFloat)+1);
				p_variableBindings->list->value.asnValue.string.length = strlen(aucStringFloat)+1;
				p_variableBindings->list->value.asnValue.string.stream = *ppszBuftoFree;
				p_variableBindings->list->value.asnValue.string.dynamic = TRUE;
				memcpy(	p_variableBindings->list->value.asnValue.string.stream, 
						aucStringFloat,
						p_variableBindings->list->value.asnValue.string.length);
				
				break;
			case DEVIO_DATA_ARRAY:
				if(	(sObject.sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR)||
					(sObject.sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)||
					(sObject.sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE))
				{
					
					p_variableBindings->list->value.asnValue.string.length =
						sObject.sValue.sBuffer.usLength;

					*ppszBuftoFree = (PCHAR) MemAlloc(sizeof(CHAR)*sObject.sValue.sBuffer.usLength);
					p_variableBindings->list->value.asnValue.string.stream = *ppszBuftoFree;
					p_variableBindings->list->value.asnValue.string.dynamic = TRUE;
									
					memcpy(	p_variableBindings->list->value.asnValue.string.stream, 
							sObject.sValue.sBuffer.pvData,
							sObject.sValue.sBuffer.usLength);
				}
				else
				{
					printf("error type or length of Var %s is not good",	sObject.aucAddress); 
					sObject.usState = DEVIO_BAD_CONFIG;
				}
			break;
			case DEVIO_DATA_STRING:
					p_variableBindings->list->value.asnValue.string.length =
						sObject.sValue.sBuffer.usLength/2;
					*ppszBuftoFree = (PCHAR) MemAlloc(sizeof(CHAR)*p_variableBindings->list->value.asnValue.string.length);
					p_variableBindings->list->value.asnValue.string.stream = *ppszBuftoFree;
					p_variableBindings->list->value.asnValue.string.dynamic = FALSE;
					pString = (PUSHORT) sObject.sValue.sBuffer.pvData;
					for(usCmp = 0; usCmp < p_variableBindings->list->value.asnValue.string.length;usCmp++)
					{
						p_variableBindings->list->value.asnValue.string.stream[usCmp] = 
						(CHAR) pString[usCmp];
					}
				break;

			default:
				DevIOScreenMsg(DEVIO_SCR_RED,"VarDevIOToVarSNMP error type of Var %s is not good",	sObject.aucAddress); 
				sObject.usState = DEVIO_BAD_CONFIG;
			break;
		}
	}
	else if(strstr(sObject.aucParameters,PARAM_AsnBits) != NULL)
	{
		p_variableBindings->list->value.asnType = ASN_BITS;
		switch(sObject.usType)
		{
			case DEVIO_DATA_ARRAY:
				if(	(sObject.sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR)||
					(sObject.sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)||
					(sObject.sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE))
				{
					
					p_variableBindings->list->value.asnValue.bits.length =
						sObject.sValue.sBuffer.usLength;

					*ppszBuftoFree = (PCHAR) MemAlloc(sizeof(CHAR)*sObject.sValue.sBuffer.usLength);
					p_variableBindings->list->value.asnValue.bits.stream = *ppszBuftoFree;
					p_variableBindings->list->value.asnValue.bits.dynamic = TRUE;
									
					memcpy(	p_variableBindings->list->value.asnValue.bits.stream, 
							sObject.sValue.sBuffer.pvData,
							sObject.sValue.sBuffer.usLength);
				}
				else
				{
					printf("error type or length of Var %s is not good",	sObject.aucAddress); 
					sObject.usState = DEVIO_BAD_CONFIG;
				}
			break;
			case DEVIO_DATA_STRING:
					p_variableBindings->list->value.asnValue.bits.length =
						sObject.sValue.sBuffer.usLength/2;
					*ppszBuftoFree = (PCHAR) MemAlloc(sizeof(CHAR)*p_variableBindings->list->value.asnValue.bits.length);
					p_variableBindings->list->value.asnValue.bits.stream = *ppszBuftoFree;
					p_variableBindings->list->value.asnValue.bits.dynamic = TRUE;
					pString = (PUSHORT) sObject.sValue.sBuffer.pvData;
					for(usCmp = 0; usCmp < p_variableBindings->list->value.asnValue.bits.length;usCmp++)
					{
						p_variableBindings->list->value.asnValue.bits.stream[usCmp] = 
						(CHAR) pString[usCmp];
					}
				break;

			default:
				DevIOScreenMsg(DEVIO_SCR_RED,"VarDevIOToVarSNMP error type of Var %s is not good",	sObject.aucAddress); 
				sObject.usState = DEVIO_BAD_CONFIG;
			break;
		}

	}
	else if(sObject.usType == DEVIO_DATA_STRING)
	{
		p_variableBindings->list->value.asnType = ASN_OCTETSTRING;
		p_variableBindings->list->value.asnValue.string.length =
						sObject.sValue.sBuffer.usLength/2;
		*ppszBuftoFree = (PCHAR) MemAlloc(sizeof(CHAR)*p_variableBindings->list->value.asnValue.string.length);
		p_variableBindings->list->value.asnValue.string.stream = *ppszBuftoFree;
		p_variableBindings->list->value.asnValue.string.dynamic = TRUE;
		pString = (PUSHORT) sObject.sValue.sBuffer.pvData;
		for(usCmp = 0; usCmp < p_variableBindings->list->value.asnValue.string.length;usCmp++)
		{
			p_variableBindings->list->value.asnValue.string.stream[usCmp] = 
			(CHAR) pString[usCmp];
		}
	}
	else if(sObject.usType == DEVIO_DATA_FLOAT)
	{
		memset(aucStringFloat,0,100);
		sprintf(aucStringFloat,"%f",sObject.sValue.f);
		*ppszBuftoFree = (PCHAR) MemAlloc(strlen(aucStringFloat)+1);
		p_variableBindings->list->value.asnValue.string.length = strlen(aucStringFloat)+1;
		p_variableBindings->list->value.asnValue.string.stream = *ppszBuftoFree;
		p_variableBindings->list->value.asnValue.string.dynamic = TRUE;
		memcpy(	p_variableBindings->list->value.asnValue.string.stream, 
						aucStringFloat,
						p_variableBindings->list->value.asnValue.string.length);
	}
	else if(sObject.usType == DEVIO_DATA_INT)
	{
		//si on a pas de type Asn on s'adapte au type le plus proche de INTEGER32(intuitif) INT
		p_variableBindings->list->value.asnType = ASN_INTEGER32;		
		p_variableBindings->list->value.asnValue.number = (LONG)sObject.sValue.i;
	}
	else if(sObject.usType == DEVIO_DATA_UINT)
	{
		//si on a pas de type Asn on s'adapte au type le plus proche de UNSIGNED32(intuitif) INT
		p_variableBindings->list->value.asnType = ASN_UNSIGNED32;		
		p_variableBindings->list->value.asnValue.number = (LONG)sObject.sValue.ui;
	}
	else if(sObject.usType == DEVIO_DATA_ULONG)
	{
		//si on a pas de type Asn on s'adapte au type le plus proche de UNSIGNED32(intuitif) INT
		p_variableBindings->list->value.asnType = ASN_COUNTER32;		
		p_variableBindings->list->value.asnValue.number = (LONG)sObject.sValue.ul;
	}
	else if(sObject.usType == DEVIO_DATA_LONG)
	{
		//si on a pas de type Asn on s'adapte au type le plus proche de UNSIGNED32(intuitif) INT
		p_variableBindings->list->value.asnType = ASN_GAUGE32;		
		p_variableBindings->list->value.asnValue.number = (LONG)sObject.sValue.l;
	}
	else if(sObject.usType == DEVIO_DATA_ARRAY)
	{
		//si on a pas de type Asn on s'adapte au type le plus proche de INTEGER32(intuitif) INT
		if(	(sObject.sValue.sBuffer.usObjectType == DEVIO_DATA_ULONG)&&
					(sObject.sValue.sBuffer.usLengthMax == 2))
		{
			p_variableBindings->list->value.asnType = ASN_COUNTER64;
			memcpy(&p_variableBindings->list->value.asnValue.counter64.LowPart,sObject.sValue.sBuffer.pvData,4);
			pvData = sObject.sValue.sBuffer.pvData;
			memcpy(&p_variableBindings->list->value.asnValue.counter64.HighPart,(pvData + sizeof(ULONG)),4);
										
		}
		else if( sObject.sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)
		{
			p_variableBindings->list->value.asnType = ASN_OCTETSTRING;
			p_variableBindings->list->value.asnValue.string.length =
						sObject.sValue.sBuffer.usLength;

			*ppszBuftoFree = (PCHAR) MemAlloc(sizeof(CHAR)*sObject.sValue.sBuffer.usLength);
			p_variableBindings->list->value.asnValue.string.stream = *ppszBuftoFree;
			p_variableBindings->list->value.asnValue.string.dynamic = TRUE;
									
			memcpy(	p_variableBindings->list->value.asnValue.string.stream, 
							sObject.sValue.sBuffer.pvData,
							sObject.sValue.sBuffer.usLength);
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED,"VarDevIOToVarSNMP error parameter of Var %s is not good",	sObject.aucAddress);
			sObject.usState = DEVIO_BAD_PARAMETERS;
		}
		
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"VarDevIOToVarSNMP error parameter of Var %s is not good",	sObject.aucAddress);
		sObject.usState = DEVIO_BAD_PARAMETERS;
	}

return(sObject.usState);

}


USHORT VarSNMPToVarDevIO(RFC1157VarBindList variableBindings,PDEVIO_SRV_OBJECT p_sObject)
{
USHORT usErreur = DEVIO_OK;
PUSHORT pusData;
USHORT usCmp;
PUINT pUIdata;
PINT pIdata;

	p_sObject->usState = DEVIO_OK;
	switch(variableBindings.list->value.asnType)
	{
		case ASN_INTEGER32:
			switch(p_sObject->usType)
			{
				case DEVIO_DATA_LONG:
					p_sObject->sValue.l = variableBindings.list->value.asnValue.number;
				break;
				case DEVIO_DATA_ULONG:
					p_sObject->sValue.ul = (ULONG) variableBindings.list->value.asnValue.number;
				break;
				case DEVIO_DATA_INT:
					p_sObject->sValue.i =  variableBindings.list->value.asnValue.number;
				break;
				case DEVIO_DATA_UINT:
					p_sObject->sValue.ui = (UINT) variableBindings.list->value.asnValue.number;
				break;
				case DEVIO_DATA_SHORT:
					p_sObject->sValue.s = (SHORT) variableBindings.list->value.asnValue.number;
				break;
				case DEVIO_DATA_USHORT:
					p_sObject->sValue.us = (USHORT)variableBindings.list->value.asnValue.number;
				break;
				case DEVIO_DATA_CHAR:
					p_sObject->sValue.c = (CHAR) variableBindings.list->value.asnValue.number;
				break;
				case DEVIO_DATA_UCHAR:
					p_sObject->sValue.uc = (UCHAR) variableBindings.list->value.asnValue.number;
				break;
				case DEVIO_DATA_BYTE:
					p_sObject->sValue.by = (BYTE) variableBindings.list->value.asnValue.number;
				break;
				case DEVIO_DATA_BOOL:
					if(variableBindings.list->value.asnValue.number == FALSE)
						p_sObject->sValue.b = FALSE;
					else
						p_sObject->sValue.b = TRUE;
				break;
				default:
					DevIOScreenMsg(DEVIO_SCR_RED,"\nVarSNMPToVarDevIO error type of Var %s is not good",	p_sObject->aucAddress); 
					p_sObject->usState = DEVIO_BAD_CONFIG;
				break;
			}	
		break;
	
		case ASN_OCTETSTRING:
			switch(p_sObject->usType)
			{
				case DEVIO_DATA_STRING:
					pusData = (PUSHORT) MemAlloc(variableBindings.list->value.asnValue.bits.length * 2);
					memset(pusData,0,variableBindings.list->value.asnValue.bits.length * 2);
					p_sObject->sValue.sBuffer.usLength = 
						min(	p_sObject->sValue.sBuffer.usLengthMax,
								(variableBindings.list->value.asnValue.bits.length*2));
					for(usCmp = 0; usCmp < (p_sObject->sValue.sBuffer.usLength/2);usCmp++)
					{
						pusData[usCmp] = (USHORT) variableBindings.list->value.asnValue.bits.stream[usCmp];
					}
					memcpy(p_sObject->sValue.sBuffer.pvData,pusData,
							p_sObject->sValue.sBuffer.usLength);
					MemFree(pusData);

				break;
				case DEVIO_DATA_ARRAY:
					if(	(p_sObject->sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR)||
						(p_sObject->sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)||
						(p_sObject->sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE))
					{
						//remise à 0 de la chaine
						memset(p_sObject->sValue.sBuffer.pvData,0,p_sObject->sValue.sBuffer.usLengthMax);
						p_sObject->sValue.sBuffer.usLength = 
							min(	p_sObject->sValue.sBuffer.usLengthMax,
									variableBindings.list->value.asnValue.bits.length);

						memcpy(	p_sObject->sValue.sBuffer.pvData, 
								variableBindings.list->value.asnValue.bits.stream,
								p_sObject->sValue.sBuffer.usLength);
					}
					else
					{
						DevIOScreenMsg(DEVIO_SCR_RED,"\nVarSNMPToVarDevIOerror type or length of Var %s is not good",	p_sObject->aucAddress); 
						p_sObject->usState = DEVIO_BAD_CONFIG;
					}
				break;
				case DEVIO_DATA_FLOAT:
					p_sObject->sValue.f = (FLOAT) atof(variableBindings.list->value.asnValue.string.stream);
					break;
				case DEVIO_DATA_INT:
					if(variableBindings.list->value.asnValue.string.length >= 4)
					{
						pIdata = (PINT) variableBindings.list->value.asnValue.string.stream;
						p_sObject->sValue.i =  *pIdata;
					}
					else
					{
						p_sObject->usState = DEVIO_BAD_CONFIG;
					}
				break;
				case DEVIO_DATA_UINT:
					if(variableBindings.list->value.asnValue.string.length >= 4)
					{
						pUIdata = (PUINT) variableBindings.list->value.asnValue.string.stream;
						p_sObject->sValue.ui = (UINT) *pUIdata;
					}
					else
					{
						p_sObject->usState = DEVIO_BAD_CONFIG;
					}
				break;
				default:
					DevIOScreenMsg(DEVIO_SCR_RED,"\nVarSNMPToVarDevIOerror type of Var %s is not good",	p_sObject->aucAddress); 
					p_sObject->usState = DEVIO_BAD_CONFIG;
				break;				
			}
		break;
		case ASN_BITS:
			switch(p_sObject->usType)
			{
				case DEVIO_DATA_STRING:
					pusData = (PUSHORT) MemAlloc(variableBindings.list->value.asnValue.string.length * 2);
					memset(pusData,0,variableBindings.list->value.asnValue.string.length * 2);
					p_sObject->sValue.sBuffer.usLength = 
						min(	p_sObject->sValue.sBuffer.usLengthMax,
								(variableBindings.list->value.asnValue.string.length*2));
					for(usCmp = 0; usCmp < (p_sObject->sValue.sBuffer.usLength/2);usCmp++)
					{
						pusData[usCmp] = (USHORT) variableBindings.list->value.asnValue.string.stream[usCmp];
					}
					memcpy(p_sObject->sValue.sBuffer.pvData,pusData,
							p_sObject->sValue.sBuffer.usLength);
					MemFree(pusData);

				break;
				case DEVIO_DATA_ARRAY:
					if(	(p_sObject->sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR)||
						(p_sObject->sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)||
						(p_sObject->sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE))
					{
						//remise à 0 de la chaine
						memset(p_sObject->sValue.sBuffer.pvData,0,p_sObject->sValue.sBuffer.usLengthMax);
						p_sObject->sValue.sBuffer.usLength = 
							min(	p_sObject->sValue.sBuffer.usLengthMax,
									variableBindings.list->value.asnValue.string.length);

						memcpy(	p_sObject->sValue.sBuffer.pvData, 
								variableBindings.list->value.asnValue.string.stream,
								p_sObject->sValue.sBuffer.usLength);
					}
					else
					{
						DevIOScreenMsg(DEVIO_SCR_RED,"\nVarSNMPToVarDevIOerror type or length of Var %s is not good",	p_sObject->aucAddress); 
						p_sObject->usState = DEVIO_BAD_CONFIG;
					}
				break;
				case DEVIO_DATA_INT:
					if(variableBindings.list->value.asnValue.string.length >= 4)
					{
						pIdata = (PINT) variableBindings.list->value.asnValue.string.stream;
						p_sObject->sValue.i =  *pIdata;
					}
					else
					{
						p_sObject->usState = DEVIO_BAD_CONFIG;
					}
				break;
				case DEVIO_DATA_UINT:
					if(variableBindings.list->value.asnValue.string.length >= 4)
					{
						pUIdata = (PUINT) variableBindings.list->value.asnValue.string.stream;
						p_sObject->sValue.ui = (UINT) *pUIdata;
					}
					else
					{
						p_sObject->usState = DEVIO_BAD_CONFIG;
					}
				break;
				default:
					DevIOScreenMsg(DEVIO_SCR_RED,"\nVarSNMPToVarDevIO error type of Var %s is not good",	p_sObject->aucAddress); 
					p_sObject->usState = DEVIO_BAD_CONFIG;
				break;				
			}
		break;	
		default:
			DevIOScreenMsg(DEVIO_SCR_RED,"\nVarSNMPToVarDevIO asnType not supported");
			p_sObject->usState = DEVIO_NOT_SUPPORTED;
		break;

	}
return(p_sObject->usState);	

}