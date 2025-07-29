/***F0***********************************************************************
 *                                                                          *
 *   Nom Fonction           : ItpString
 *                                                                          *
 ****************************************************************************/
#pragma warning(disable:4200 4786)

#include <windows.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>

#include <boost/regex.hpp>

#define _LANGAGE_
extern "C" {
#include "DevioLangage.h"
#include "Itp_decl.h"		// Include interpréteur de programme

#include "servren.h"
#include "serv.h"
}
extern VALEUR	CurrentValue;


USHORT ItpStrPush(VOID)
{
	USHORT usErreur;
	ITPELTSTACK	ItpElt;
	PITPPROG pTmp;
	size_t len;
	
	// On extrait un HANDLE du pseudo code. La structure IptEltStack
	// est initialisée avec l'ID BDTR correspondant
	// Le pointeur de programme est incrémenté.
	
	ItpTracer("StrPush ");

	pTmp = pItpProgAscii;
	pItpProgAscii = strstr(pItpProgAscii, ITP_CODE_SEP);
	len = pItpProgAscii - pTmp;
	pItpProgAscii += strlen(ITP_CODE_SEP) ;	

	ItpElt.Valeur.pvDataArray = (char*)MemAlloc(len + 1);
	memcpy(ItpElt.Valeur.pvDataArray, pTmp, len);
	ItpElt.Valeur.pvDataArray[len] = '\0';
	ItpElt.Valeur.usLen = len;
	ItpElt.Valeur.usTypeData = DEVIO_DATA_CHAR;

	ItpElt.usType = ITP_DATA_ARRAY;
	ItpElt.Handle = 0;
	ItpElt.pszSymbole[0] = 0;

	ItpElt.Valeur.usEtat = OK;
	ItpElt.Valeur.ulHoro.Horo = 0L; // pour être le min de l'origine des temps
	ItpElt.Valeur.ulHoro.usMs = 0; // pour être le min de l'origine des temps

	ItpTracer("String const '%s'  ", ItpElt.Valeur.pvDataArray);

	// on empile la donnée. Le pointeur de donnée est incrémenté
	usErreur = ItpPush(&ItpElt);
	
	return(usErreur);
}

USHORT ItpMatch(VOID)
{
USHORT usErreur;
ITPELTSTACK	Op1;	// opérande 1
ITPELTSTACK	Op2;	// opérande 2
ITPELTSTACK	Op3;	// résultat

	ItpTracer("Match ");

	usErreur = ItpPop(&Op2);

	if(!usErreur)
	{
		usErreur = ItpPop(&Op1);

		if(!usErreur)
		{
			if (Op1.usType == ITP_DATA_ARRAY && Op2.usType == ITP_DATA_ARRAY)
			{
				PCHAR valOp1 = 0, valOp2 = 0;
				do {
					if (Op1.Valeur.usTypeData == DEVIO_DATA_USHORT)
					{
						wchar_t* pw = (wchar_t*)MemAlloc(Op1.Valeur.usLen + 2);
						memcpy(pw, Op1.Valeur.pvDataArray, Op1.Valeur.usLen);
						pw[Op1.Valeur.usLen / 2] = (wchar_t)0;

						valOp1 = (char*)MemAlloc(Op1.Valeur.usLen + 2);
						wcstombs(valOp1, pw, Op1.Valeur.usLen + 2);

						MemFree(pw);
					}
					else if (Op1.Valeur.usTypeData == DEVIO_DATA_CHAR)
					{
						valOp1 = (char*)MemAlloc(Op1.Valeur.usLen + 1);
						memcpy(valOp1, Op1.Valeur.pvDataArray, Op1.Valeur.usLen);
						valOp1[Op1.Valeur.usLen] = 0;
					}
					else
					{
						usErreur = ERR_ITP_FCT_ILLEGALE;
						break;
					}

					if (Op2.Valeur.usTypeData == DEVIO_DATA_USHORT)
					{
						wchar_t* pw = (wchar_t*)MemAlloc(Op2.Valeur.usLen + 2);
						memcpy(pw, Op2.Valeur.pvDataArray, Op2.Valeur.usLen);
						pw[Op2.Valeur.usLen / 2] = (wchar_t)0;

						valOp2 = (char*)MemAlloc(Op2.Valeur.usLen + 2);
						wcstombs(valOp2, pw, Op2.Valeur.usLen + 2);

						MemFree(pw);
					}
					else if (Op2.Valeur.usTypeData == DEVIO_DATA_CHAR)
					{
						valOp2 = (char*)MemAlloc(Op2.Valeur.usLen + 1);
						memcpy(valOp2, Op2.Valeur.pvDataArray, Op2.Valeur.usLen);
						valOp2[Op2.Valeur.usLen] = 0;
					}
					else
					{
						usErreur = ERR_ITP_FCT_ILLEGALE;
						break;
					}

					// on empile le résultat: ce dernier est banalisé.
					Op3.usType = ITP_DATA_VAL;
					Op3.Valeur.d = (double)boost::regex_match(valOp1, boost::regex(valOp2));

					// ED le 26/05/2004 : tnir copte des états et horodatage.
					ItpStateHoro2Ope(Op2, Op1, &Op3);

					ItpPush(&Op3);
				} while (false);

				if (valOp1 != 0)
					MemFree(valOp1);
				if (valOp2 != 0)
					MemFree(valOp2);
			}
			else
				usErreur = ERR_ITP_FCT_ILLEGALE ;

			ItpRelease(&Op1);
		}

		ItpRelease(&Op2);
	}
	
	return(usErreur);
}

USHORT ItpLeft(VOID)
{
USHORT usErreur;
ITPELTSTACK	Op1;	// opérande 1
ITPELTSTACK	Op2;	// opérande 2
ITPELTSTACK	Op3;	// résultat

	ItpTracer("Left ");

	usErreur = ItpPop(&Op2);

	if(!usErreur)
	{
		usErreur = ItpPop(&Op1);

		if(!usErreur)
		{
			if (Op1.usType == ITP_DATA_ARRAY && Op2.usType == ITP_DATA_VAL && floor(Op2.Valeur.d) == Op2.Valeur.d)
			{
				PCHAR valOp1 = 0;
				do {
					if (Op1.Valeur.usTypeData == DEVIO_DATA_USHORT)
					{
						wchar_t* pw = (wchar_t*)MemAlloc(Op1.Valeur.usLen + 2);
						memcpy(pw, Op1.Valeur.pvDataArray, Op1.Valeur.usLen);
						pw[Op1.Valeur.usLen / 2] = (wchar_t)0;

						valOp1 = (char*)MemAlloc(Op1.Valeur.usLen + 2);
						wcstombs(valOp1, pw, Op1.Valeur.usLen + 2);

						MemFree(pw);
					}
					else if (Op1.Valeur.usTypeData == DEVIO_DATA_CHAR)
					{
						valOp1 = (char*)MemAlloc(Op1.Valeur.usLen + 1);
						memcpy(valOp1, Op1.Valeur.pvDataArray, Op1.Valeur.usLen);
						valOp1[Op1.Valeur.usLen] = 0;
					}
					else
					{
						usErreur = ERR_ITP_FCT_ILLEGALE;
						break;
					}

					// on empile le résultat: ce dernier est banalisé.
					Op3.usType = ITP_DATA_ARRAY;
					if (Op2.Valeur.d >= strlen(valOp1))
					{
						Op3.Valeur.pvDataArray = valOp1;
						Op3.Valeur.usLen = strlen(valOp1);
						valOp1 = 0;
					}
					else
					{
						valOp1[(USHORT)Op2.Valeur.d] = '\0';
						Op3.Valeur.pvDataArray = valOp1;
						Op3.Valeur.usLen = strlen(valOp1);
						valOp1 = 0;
					}
					Op3.Valeur.usTypeData = DEVIO_DATA_CHAR;

					// ED le 26/05/2004 : tnir copte des états et horodatage.
					ItpStateHoro2Ope(Op2, Op1, &Op3);

					ItpPush(&Op3);
				} while (false);

				if (valOp1 != 0)
					MemFree(valOp1);
			}
			else
				usErreur = ERR_ITP_FCT_ILLEGALE ;

			ItpRelease(&Op1);
		}

		ItpRelease(&Op2);
	}
	
	return(usErreur);
}

USHORT ItpRight(VOID)
{
USHORT usErreur;
ITPELTSTACK	Op1;	// opérande 1
ITPELTSTACK	Op2;	// opérande 2
ITPELTSTACK	Op3;	// résultat

	ItpTracer("Right ");

	usErreur = ItpPop(&Op2);

	if(!usErreur)
	{
		usErreur = ItpPop(&Op1);

		if(!usErreur)
		{
			if (Op1.usType == ITP_DATA_ARRAY && Op2.usType == ITP_DATA_VAL && floor(Op2.Valeur.d) == Op2.Valeur.d)
			{
				PCHAR valOp1 = 0;
				do {
					if (Op1.Valeur.usTypeData == DEVIO_DATA_USHORT)
					{
						wchar_t* pw = (wchar_t*)MemAlloc(Op1.Valeur.usLen + 2);
						memcpy(pw, Op1.Valeur.pvDataArray, Op1.Valeur.usLen);
						pw[Op1.Valeur.usLen / 2] = (wchar_t)0;

						valOp1 = (char*)MemAlloc(Op1.Valeur.usLen + 2);
						wcstombs(valOp1, pw, Op1.Valeur.usLen + 2);

						MemFree(pw);
					}
					else if (Op1.Valeur.usTypeData == DEVIO_DATA_CHAR)
					{
						valOp1 = (char*)MemAlloc(Op1.Valeur.usLen + 1);
						memcpy(valOp1, Op1.Valeur.pvDataArray, Op1.Valeur.usLen);
						valOp1[Op1.Valeur.usLen] = 0;
					}
					else
					{
						usErreur = ERR_ITP_FCT_ILLEGALE;
						break;
					}

					// on empile le résultat: ce dernier est banalisé.
					Op3.usType = ITP_DATA_ARRAY;
					if (Op2.Valeur.d >= strlen(valOp1))
					{
						Op3.Valeur.pvDataArray = valOp1;
						Op3.Valeur.usLen = strlen(valOp1);
						valOp1 = 0;
					}
					else
					{
						memmove(valOp1, valOp1 + strlen(valOp1) - (size_t) Op2.Valeur.d, (size_t)Op2.Valeur.d);
						valOp1[(USHORT)Op2.Valeur.d] = '\0';
						Op3.Valeur.pvDataArray = valOp1;
						Op3.Valeur.usLen = strlen(valOp1);
						valOp1 = 0;
					}
					Op3.Valeur.usTypeData = DEVIO_DATA_CHAR;

					// ED le 26/05/2004 : tnir copte des états et horodatage.
					ItpStateHoro2Ope(Op2, Op1, &Op3);

					ItpPush(&Op3);
				} while (false);

				if (valOp1 != 0)
					MemFree(valOp1);
			}
			else
				usErreur = ERR_ITP_FCT_ILLEGALE ;

			ItpRelease(&Op1);
		}

		ItpRelease(&Op2);
	}
	
	return(usErreur);
}

USHORT ItpStrEqual(VOID)
{
USHORT usErreur;
ITPELTSTACK	Op1;	// opérande 1
ITPELTSTACK	Op2;	// opérande 2
ITPELTSTACK	Op3;	// résultat

	ItpTracer("StrEqual ");

	usErreur = ItpPop(&Op2);

	if(!usErreur)
	{
		usErreur = ItpPop(&Op1);

		if(!usErreur)
		{
			if (Op1.usType == ITP_DATA_ARRAY && Op2.usType == ITP_DATA_ARRAY)
			{
				PCHAR valOp1 = 0, valOp2 = 0;
				do {
					if (Op1.Valeur.usTypeData == DEVIO_DATA_USHORT)
					{
						wchar_t* pw = (wchar_t*)MemAlloc(Op1.Valeur.usLen + 2);
						memcpy(pw, Op1.Valeur.pvDataArray, Op1.Valeur.usLen);
						pw[Op1.Valeur.usLen / 2] = (wchar_t)0;

						valOp1 = (char*)MemAlloc(Op1.Valeur.usLen + 2);
						wcstombs(valOp1, pw, Op1.Valeur.usLen + 2);

						MemFree(pw);
					}
					else if (Op1.Valeur.usTypeData == DEVIO_DATA_CHAR)
					{
						valOp1 = (char*)MemAlloc(Op1.Valeur.usLen + 1);
						memcpy(valOp1, Op1.Valeur.pvDataArray, Op1.Valeur.usLen);
						valOp1[Op1.Valeur.usLen] = 0;
					}
					else
					{
						usErreur = ERR_ITP_FCT_ILLEGALE;
						break;
					}

					if (Op2.Valeur.usTypeData == DEVIO_DATA_USHORT)
					{
						wchar_t* pw = (wchar_t*)MemAlloc(Op2.Valeur.usLen + 2);
						memcpy(pw, Op2.Valeur.pvDataArray, Op2.Valeur.usLen);
						pw[Op2.Valeur.usLen / 2] = (wchar_t)0;

						valOp2 = (char*)MemAlloc(Op2.Valeur.usLen + 2);
						wcstombs(valOp2, pw, Op2.Valeur.usLen + 2);

						MemFree(pw);
					}
					else if (Op2.Valeur.usTypeData == DEVIO_DATA_CHAR)
					{
						valOp2 = (char*)MemAlloc(Op2.Valeur.usLen + 1);
						memcpy(valOp2, Op2.Valeur.pvDataArray, Op2.Valeur.usLen);
						valOp2[Op2.Valeur.usLen] = 0;
					}
					else
					{
						usErreur = ERR_ITP_FCT_ILLEGALE;
						break;
					}

					// on empile le résultat: ce dernier est banalisé.
					Op3.usType = ITP_DATA_VAL;
					Op3.Valeur.d = (double)(strcmp(valOp1, valOp2) == 0);

					// ED le 26/05/2004 : tnir copte des états et horodatage.
					ItpStateHoro2Ope(Op2, Op1, &Op3);

					ItpPush(&Op3);
				} while (false);

				if (valOp1 != 0)
					MemFree(valOp1);
				if (valOp2 != 0)
					MemFree(valOp2);
			}
			else
				usErreur = ERR_ITP_FCT_ILLEGALE ;

			ItpRelease(&Op1);
		}

		ItpRelease(&Op2);
	}
	
	return(usErreur);
}

USHORT ItpStrNotEqual(VOID)
{
USHORT usErreur;
ITPELTSTACK	Op1;	// opérande 1
ITPELTSTACK	Op2;	// opérande 2
ITPELTSTACK	Op3;	// résultat

	ItpTracer("StrNotEqual ");

	usErreur = ItpPop(&Op2);

	if(!usErreur)
	{
		usErreur = ItpPop(&Op1);

		if(!usErreur)
		{
			if (Op1.usType == ITP_DATA_ARRAY && Op2.usType == ITP_DATA_ARRAY)
			{
				PCHAR valOp1 = 0, valOp2 = 0;
				do {
					if (Op1.Valeur.usTypeData == DEVIO_DATA_USHORT)
					{
						wchar_t* pw = (wchar_t*)MemAlloc(Op1.Valeur.usLen + 2);
						memcpy(pw, Op1.Valeur.pvDataArray, Op1.Valeur.usLen);
						pw[Op1.Valeur.usLen / 2] = (wchar_t)0;

						valOp1 = (char*)MemAlloc(Op1.Valeur.usLen + 2);
						wcstombs(valOp1, pw, Op1.Valeur.usLen + 2);

						MemFree(pw);
					}
					else if (Op1.Valeur.usTypeData == DEVIO_DATA_CHAR)
					{
						valOp1 = (char*)MemAlloc(Op1.Valeur.usLen + 1);
						memcpy(valOp1, Op1.Valeur.pvDataArray, Op1.Valeur.usLen);
						valOp1[Op1.Valeur.usLen] = 0;
					}
					else
					{
						usErreur = ERR_ITP_FCT_ILLEGALE;
						break;
					}

					if (Op2.Valeur.usTypeData == DEVIO_DATA_USHORT)
					{
						wchar_t* pw = (wchar_t*)MemAlloc(Op2.Valeur.usLen + 2);
						memcpy(pw, Op2.Valeur.pvDataArray, Op2.Valeur.usLen);
						pw[Op2.Valeur.usLen / 2] = (wchar_t)0;

						valOp2 = (char*)MemAlloc(Op2.Valeur.usLen + 2);
						wcstombs(valOp2, pw, Op2.Valeur.usLen + 2);

						MemFree(pw);
					}
					else if (Op2.Valeur.usTypeData == DEVIO_DATA_CHAR)
					{
						valOp2 = (char*)MemAlloc(Op2.Valeur.usLen + 1);
						memcpy(valOp2, Op2.Valeur.pvDataArray, Op2.Valeur.usLen);
						valOp2[Op2.Valeur.usLen] = 0;
					}
					else
					{
						usErreur = ERR_ITP_FCT_ILLEGALE;
						break;
					}

					// on empile le résultat: ce dernier est banalisé.
					Op3.usType = ITP_DATA_VAL;
					Op3.Valeur.d = (double)(strcmp(valOp1, valOp2) != 0);

					// ED le 26/05/2004 : tnir copte des états et horodatage.
					ItpStateHoro2Ope(Op2, Op1, &Op3);

					ItpPush(&Op3);
				} while (false);

				if (valOp1 != 0)
					MemFree(valOp1);
				if (valOp2 != 0)
					MemFree(valOp2);
			}
			else
				usErreur = ERR_ITP_FCT_ILLEGALE ;

			ItpRelease(&Op1);
		}

		ItpRelease(&Op2);
	}
	
	return(usErreur);
}

USHORT ItpSubscript(VOID)
{
USHORT 	usErreur;
ITPELTSTACK	Op1;	// opérande 1
ITPELTSTACK	Op2;	// opérande 2
ITPELTSTACK	Op3;	// résultat

	ItpTracer("Subscript ");

	usErreur = ItpPop(&Op2);

	if(!usErreur)
	{
		usErreur = ItpPop(&Op1);

		if(!usErreur)
		{
			if (Op1.usType == ITP_DATA_ARRAY && Op2.usType == ITP_DATA_VAL)
			{
				USHORT usSize = 0;
				switch(Op1.Valeur.usTypeData)
				{
				case DEVIO_DATA_BOOL : usSize =  sizeof(BOOL); break;
				case DEVIO_DATA_BYTE : usSize =  sizeof(BYTE); break;
				case DEVIO_DATA_UCHAR : usSize =  sizeof(UCHAR); break;
				case DEVIO_DATA_CHAR : usSize =  sizeof(CHAR); break;
				case DEVIO_DATA_USHORT : usSize =  sizeof(USHORT); break;
				case DEVIO_DATA_SHORT : usSize = sizeof(SHORT); break;
				case DEVIO_DATA_UINT : usSize =  sizeof(UINT); break;
				case DEVIO_DATA_INT : usSize =  sizeof(INT); break;
				case DEVIO_DATA_ULONG : usSize =  sizeof(ULONG); break;
				case DEVIO_DATA_LONG : usSize =  sizeof(LONG); break;
				case DEVIO_DATA_FLOAT : usSize =  sizeof(FLOAT); break;
				case DEVIO_DATA_DOUBLE : usSize = sizeof(DOUBLE); break;
				default: usSize = 0 ; break;
				}

				if (usSize != 0 && Op1.Valeur.usLen / usSize > (ULONG)Op2.Valeur.d)
				{
					switch(Op1.Valeur.usTypeData)
					{
					case DEVIO_DATA_BOOL : Op3.Valeur.d = (DOUBLE)(*(PBOOL)(Op1.Valeur.pvDataArray + (ULONG)Op2.Valeur.d * usSize)); break;
					case DEVIO_DATA_BYTE : Op3.Valeur.d = (DOUBLE)(*(PBYTE)(Op1.Valeur.pvDataArray + (ULONG)Op2.Valeur.d * usSize)); break;
					case DEVIO_DATA_UCHAR : Op3.Valeur.d = (DOUBLE)(*(PUCHAR)(Op1.Valeur.pvDataArray + (ULONG)Op2.Valeur.d * usSize)); break;
					case DEVIO_DATA_CHAR : Op3.Valeur.d = (DOUBLE)(*(PCHAR)(Op1.Valeur.pvDataArray + (ULONG)Op2.Valeur.d * usSize)); break;
					case DEVIO_DATA_USHORT : Op3.Valeur.d = (DOUBLE)(*(PUSHORT)(Op1.Valeur.pvDataArray + (ULONG)Op2.Valeur.d * usSize)); break;
					case DEVIO_DATA_SHORT : Op3.Valeur.d = (DOUBLE)(*(PSHORT)(Op1.Valeur.pvDataArray + (ULONG)Op2.Valeur.d * usSize)); break;
					case DEVIO_DATA_UINT : Op3.Valeur.d = (DOUBLE)(*(PUINT)(Op1.Valeur.pvDataArray + (ULONG)Op2.Valeur.d * usSize)); break;
					case DEVIO_DATA_INT : Op3.Valeur.d = (DOUBLE)(*(PINT)(Op1.Valeur.pvDataArray + (ULONG)Op2.Valeur.d * usSize)); break;
					case DEVIO_DATA_ULONG : Op3.Valeur.d = (DOUBLE)(*(PULONG)(Op1.Valeur.pvDataArray + (ULONG)Op2.Valeur.d * usSize)); break;
					case DEVIO_DATA_LONG : Op3.Valeur.d = (DOUBLE)(*(PLONG)(Op1.Valeur.pvDataArray + (ULONG)Op2.Valeur.d * usSize)); break;
					case DEVIO_DATA_FLOAT : Op3.Valeur.d = (DOUBLE)(*(PFLOAT)(Op1.Valeur.pvDataArray + (ULONG)Op2.Valeur.d * usSize)); break;
					case DEVIO_DATA_DOUBLE : Op3.Valeur.d = (DOUBLE)(*(PDOUBLE)(Op1.Valeur.pvDataArray + (ULONG)Op2.Valeur.d * usSize)); break;
					default: usSize = 0 ; break;
					}

					//ItpTracer("%e[%e]=%e\n",Op2.Valeur.d,Op1.Valeur.d,Op3.Valeur.d);

					// on empile le résultat: ce dernier est banalisé.
					Op3.usType = ITP_DATA_VAL;

					// ED le 26/05/2004 : tnir copte des états et horodatage.
					ItpStateHoro2Ope(Op2,Op1,&Op3);

					ItpPush(&Op3);
				}
				else
					usErreur = ERR_ITP_FCT_ILLEGALE ;
			}
			else
				usErreur = ERR_ITP_FCT_ILLEGALE ;

			ItpRelease(&Op1);
		}

		ItpRelease(&Op2);
	}

	return usErreur;
}

USHORT ItpEvalStrHandle(VOID)
{
	return ItpEvalHandle();
}