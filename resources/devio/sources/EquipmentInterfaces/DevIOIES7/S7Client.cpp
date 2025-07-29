//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "S7Client.h"

namespace DevIO { namespace S7IE {

//----------------------------Snap7 Error ----------------------------------------------------------//
//--------------------------------------------------------------------------------------------------//
std::string S7Client::CliErrorText(int Error)
{
	static char Text[1024] ;
	char *TextError = Text;
	memset(TextError, 0, 1024);
	std::string MsgError;
	int CliError = Cli_ErrorText(Error, TextError, 1024);
	if(CliError==0)
	{
		if (Error<0)
		{
			MsgError = "Library Error";
		}
		else
		{
			std::string s(TextError);
			MsgError = s;
		}
	}
	else
	{
		MsgError = "Cannot get Message Text";
	}
	return MsgError;
}

USHORT S7Client::resultCodeToDevIO(uint32_t resultCode)
{
	USHORT err;
	switch (resultCode)
	{
		case 0:									err = DEVIO_OK;						break;
		case errCliInvalidWordLen:				err = DEVIO_BAD_PARAMETERS;			break;
		case errCliSizeOverPDU: 				err = DEVIO_BAD_PARAMETERS;			break;
		case errCliAddressOutOfRange:			err = DEVIO_SYSTEM_ERROR;			break;
		case errNegotiatingPDU: 				err = DEVIO_SYSTEM_ERROR;			break;
		case errCliInvalidParams: 				err = DEVIO_SYSTEM_ERROR;			break;
		case errCliInvalidTransportSize:		err = DEVIO_SYSTEM_ERROR;			break;
		case errCliWriteDataSizeMismatch:		err = DEVIO_SYSTEM_ERROR;			break;
		case errCliInvalidValue:				err = DEVIO_ILLEGAL;				break;
		case errCliInvalidPlcAnswer:			err = DEVIO_ILLEGAL;				break;
		case errCliNeedPassword: 				err = DEVIO_ACCES_DENIED;			break;
		case errCliInvalidPassword: 			err = DEVIO_AUTHENTICATION_FAILURE; break;
		case errCliNoPasswordToSetOrClear:		err = DEVIO_AUTHENTICATION_FAILURE; break;
		case errCliJobTimeout:					err = DEVIO_TIMEOUT_RESPONSE;		break;
		case errCliJobPending:					err = DEVIO_BUSY;					break;
		case errCliFunNotAvailable:				err = DEVIO_NOT_AVAILABLE;			break;
		case errCliItemNotAvailable:			err = DEVIO_NOT_AVAILABLE;			break;
		case errCliFunctionRefused:				err = DEVIO_NO_OK;					break;
		default: 								err = DEVIO_NO_OK;					break;
	}

	return err;
}
bool S7Client::PLCStatus(S7Object Client) const
{
	int Status;
	int res = Cli_GetPlcStatus(Client, &Status);
	if (res == 0)
	{
		switch (Status)
		{
			case S7CpuStatusRun :	return true ; break;
			case S7CpuStatusStop:	return false; break;
			default:				return false; break;
		}
	}
	return false;
}
bool S7Client::IsConnected(S7Object Client) const
{
	if(PLCStatus(Client))
	{
		int ClientStatus;
		if (Cli_GetConnected(Client ,&ClientStatus)==0)
		{
			if(ClientStatus!=0)
			{
				return true;
			}
		}
		return false;
	}
	else 
	return false;
}
std::string S7Client::IntToString (size_t number)
{
	std::ostringstream oss;
	oss<< number;
	return oss.str();
}
std::string S7Client::AreaIntToString (int Areanumber)
{
	std::string area;
	if(Areanumber==S7AreaDB)
	{area = "S7AreaDB";}
	else if (Areanumber==S7AreaPE)
	{area = "S7AreaPE";}
	else if (Areanumber==S7AreaPA)
	{area = "S7AreaPA";}
	else if (Areanumber==S7AreaMK)
	{area = "S7AreaMK";}
	else if (Areanumber==S7AreaCT)
	{area = "S7AreaCT";}
	else if (Areanumber==S7AreaTM )
	{area = "S7AreaTM";}
	else
	{area = "incorrect Area";}
return area;	
}
std::string S7Client::WLIntToString (int WLnumber)
{
	std::string WL;
	if(WLnumber==S7WLBit)
	{WL = "S7WLBit";}
	else if (WLnumber==S7WLByte)
	{WL = "S7WLByte";}
	else if (WLnumber==S7WLWord)
	{WL = "S7WLWord ";}
	else if (WLnumber==S7WLDWord)
	{WL = "S7WLDWord";}
	else if (WLnumber==S7WLReal)
	{WL = "S7WLReal";}
	else if (WLnumber==S7WLCounter )
	{WL = "S7WLCounter";}
	else if (WLnumber==S7WLTimer )
	{WL = "S7WLTimer";}
	else
	{WL = "0";}
return WL;	
}
}}