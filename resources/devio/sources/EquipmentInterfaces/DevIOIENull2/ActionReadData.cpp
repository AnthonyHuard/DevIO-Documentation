//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "ActionReadData.h"
#include "Interface.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "DevIOKitTime.h"

#include <algorithm>
#include <boost/regex.hpp>

namespace DevIO { namespace IENull {

// class ActionReadData
ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest ) 
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
}

Action::Result ActionReadData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->usBlocTypeIO == DEVIO_OUTPUT ||
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input") 
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	if (m_readWriteRequest->aucBlocAddress[0] != '\0' && Interface::global().parameters[Interface::ParamBlocUpdateRate].in((PSZ)m_readWriteRequest->aucBlocParameters).isSet())
	{
		long updateRate;
		Interface::global().parameters[Interface::ParamBlocUpdateRate].in((PSZ)m_readWriteRequest->aucBlocParameters).getValue(updateRate);

		m_equipment.registerOPCSimulation(updateRate, m_readWriteRequest.length(), m_readWriteRequest.data());

		setAllDataState(DEVIO_NO_BD_REFRESH);
		return Completed;
	}

	if ( !setup() )
	{
		setAllDataState(DEVIO_BAD_CONFIG);
		return Failed;
	}
	setAllDataState(DEVIO_OK);
	if (Interface::global().getSpeedFactor2() != 0)
	{
		m_equipment.startTimer(100 + (m_readWriteRequest->usNumberOfData)*(Interface::global().getSpeedFactor1() / Interface::global().getSpeedFactor2()));
	}
	else
		m_equipment.startTimer(0);    // par défaut si SF2 = 0

	return StillActive;

}

Action::Result ActionReadData::processEvent(const EventTimerEquipment & event)
{
	std::ostringstream oss;
	oss	<< "<READ " 
		<< m_readWriteRequest->aucEquipmentAddress
		<< " "
		<< m_readWriteRequest->aucBlocAddress
		<< " "
		<< m_readWriteRequest->usNumberOfData 
		<< " ";
	for ( int i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
	{
		m_readWriteRequest->sObject[i].usState = DEVIO_OK; // etat OK
		DevIOTime now = DevIOTime::now();
		if( m_readWriteRequest->sObject[i].usTypeIO != DEVIO_OUTPUT )
		{
			SimulAutoEvolution(m_readWriteRequest->sObject[i].usType, m_readWriteRequest->sObject[i].sValue, m_readWriteRequest->sObject[i].aucParameters);
		}
		else
		{
			m_readWriteRequest->sObject[i].usState = DEVIO_BAD_CONFIG;
			m_readWriteRequest->sObject[i].sTime=now;
		}
		
		m_readWriteRequest->sObject[i].sTime=now;
		std::ostringstream sadr;sadr<<m_readWriteRequest->sObject[i].aucAddress;
		oss << m_readWriteRequest->sObject[i].aucAddress
			<< " ";	
	}

	oss << ">";

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Data to Read : %s")
		%oss.str();
			
return Completed;
}

template <class T>
void getRandValue(T& v, double r, bool dtMinSet, double dtMin, bool dtMaxSet, double dtMax)
{
	dtMin = dtMinSet ? std::max((T)dtMin, std::numeric_limits<T>::min()) : std::numeric_limits<T>::min();
	dtMax = dtMaxSet ? std::min((T)dtMax, std::numeric_limits<T>::max()) : std::numeric_limits<T>::max();
	v = static_cast<T>(dtMin + (dtMax - dtMin) * r);
}

void ActionReadData::SimulAutoEvolution(USHORT usDevIOObjectType, _DEVIO_VALUE& sValue, PUCHAR pucParameters)
{
	USHORT usCmp;

	double r = (double)rand() / RAND_MAX;
	double dtMin, dtMax;
	bool dtMinSet, dtMaxSet;
	boost::cmatch m;
	if (dtMinSet = boost::regex_match((PSZ)pucParameters, m, boost::regex("(^| )-MIN +([0-9]+(\.[0-9]*)?)($| )")))
	{
		dtMin = std::stod(m.str(2));
	}
	if (dtMaxSet = boost::regex_match((PSZ)pucParameters, m, boost::regex("(^| )-MAX +([0-9]+(\.[0-9]*)?)($| )")))
	{
		dtMax = std::stod(m.str(2));
	}

	// c'est une union : on incrément le float, cela va changer les autres valeurs.
	switch(usDevIOObjectType)
	{
	case DEVIO_DATA_BOOL :
		sValue.b = (r >= 0.5);
		break;
	case DEVIO_DATA_BYTE :
		getRandValue(sValue.by, r, dtMinSet, dtMin, dtMaxSet, dtMax);
		break;
	case DEVIO_DATA_UCHAR :
		getRandValue(sValue.uc, r, dtMinSet, dtMin, dtMaxSet, dtMax);
		break;
	case DEVIO_DATA_CHAR :
		getRandValue(sValue.c, r, dtMinSet, dtMin, dtMaxSet, dtMax);
		break;
	case DEVIO_DATA_USHORT : 
		getRandValue(sValue.us, r, dtMinSet, dtMin, dtMaxSet, dtMax);
		break;
	case DEVIO_DATA_SHORT :       
		getRandValue(sValue.s, r, dtMinSet, dtMin, dtMaxSet, dtMax);
		break;
	case DEVIO_DATA_UINT :
		getRandValue(sValue.ui, r, dtMinSet, dtMin, dtMaxSet, dtMax);
		break;
	case DEVIO_DATA_INT :
		getRandValue(sValue.i, r, dtMinSet, dtMin, dtMaxSet, dtMax);
		break;
	case DEVIO_DATA_ULONG :
		getRandValue(sValue.ul, r, dtMinSet, dtMin, dtMaxSet, dtMax);
		break;
	case DEVIO_DATA_LONG :
		getRandValue(sValue.l, r, dtMinSet, dtMin, dtMaxSet, dtMax);
		break;
	case DEVIO_DATA_FLOAT :
		getRandValue(sValue.f, r, dtMinSet, dtMin, dtMaxSet, dtMax);
		break;
	case DEVIO_DATA_DOUBLE :	
		getRandValue(sValue.d, r, dtMinSet, dtMin, dtMaxSet, dtMax);
		break;
	case DEVIO_DATA_ARRAY :	
	case DEVIO_DATA_STRING :	
		/// simulation des tableaux
		// longueur rélle qui varie..pour simulation
/*
		if(sValue.sBuffer.usLength == sValue.sBuffer.usLengthMax)
		{
			sValue.sBuffer.usLength = 0 ;
		}
		else if(sValue.sBuffer.usLength == 0  )
		{
			sValue.sBuffer.usLength = sValue.sBuffer.usLengthMax / 2 ;
		}
		else
		{
			sValue.sBuffer.usLength = sValue.sBuffer.usLengthMax  ;
		}
*/
		sValue.sBuffer.usLength = sValue.sBuffer.usLengthMax;

		for(usCmp = 0 ; usCmp < DevIOMaxNumberOfValueInBuffer(&sValue) ; usCmp++ )
		{
			switch(sValue.sBuffer.usObjectType)
			{
			case DEVIO_DATA_BOOL :
				*((PBOOL)DevIOAddressOfValueInBuffer(&sValue,usCmp)) = 
								!(*((PBOOL)DevIOAddressOfValueInBuffer(&sValue,usCmp)));
				break;
			case DEVIO_DATA_BYTE :
				*((PBYTE)DevIOAddressOfValueInBuffer(&sValue,usCmp)) = 
								(*((PBYTE)DevIOAddressOfValueInBuffer(&sValue,usCmp)))+1;
				break;
			case DEVIO_DATA_UCHAR :
				*((PUCHAR)DevIOAddressOfValueInBuffer(&sValue,usCmp)) = 
								(*((PUCHAR)DevIOAddressOfValueInBuffer(&sValue,usCmp)))+1;
				break;
			case DEVIO_DATA_CHAR :
				*((PUCHAR)DevIOAddressOfValueInBuffer(&sValue,usCmp)) = 
								(*((PUCHAR)DevIOAddressOfValueInBuffer(&sValue,usCmp)))+1;
				break;
			case DEVIO_DATA_USHORT : 
				if (usDevIOObjectType == DEVIO_DATA_STRING)
				{
					*((PUSHORT)DevIOAddressOfValueInBuffer(&sValue,usCmp)) = (*((PUSHORT)DevIOAddressOfValueInBuffer(&sValue,usCmp))) ? (USHORT)'A' : (USHORT)'B';
				}
				else
				{
					*((PUSHORT)DevIOAddressOfValueInBuffer(&sValue,usCmp)) = 
									(*((PUSHORT)DevIOAddressOfValueInBuffer(&sValue,usCmp)))+1;
				}
				break;
			case DEVIO_DATA_SHORT :       
				*((PSHORT)DevIOAddressOfValueInBuffer(&sValue,usCmp)) = 
								(*((PSHORT)DevIOAddressOfValueInBuffer(&sValue,usCmp)))+1;
				break;
			case DEVIO_DATA_UINT :
				*((PUINT)DevIOAddressOfValueInBuffer(&sValue,usCmp)) = 
								(*((PUINT)DevIOAddressOfValueInBuffer(&sValue,usCmp)))+1;
				break;
			case DEVIO_DATA_INT :
				*((PINT)DevIOAddressOfValueInBuffer(&sValue,usCmp)) = 
								(*((PINT)DevIOAddressOfValueInBuffer(&sValue,usCmp)))+1;
				break;
			case DEVIO_DATA_ULONG :
				*((PBYTE)DevIOAddressOfValueInBuffer(&sValue,usCmp)) = 
								(*((PBYTE)DevIOAddressOfValueInBuffer(&sValue,usCmp)))+1;
				break;
			case DEVIO_DATA_LONG :
				*((PULONG)DevIOAddressOfValueInBuffer(&sValue,usCmp)) = 
								(*((PULONG)DevIOAddressOfValueInBuffer(&sValue,usCmp)))+1;
				break;
			case DEVIO_DATA_FLOAT :
				*((PFLOAT)DevIOAddressOfValueInBuffer(&sValue,usCmp)) = 
								(*((PFLOAT)DevIOAddressOfValueInBuffer(&sValue,usCmp)))+(FLOAT)1.01;
				break;
			case DEVIO_DATA_DOUBLE :	
				*((PDOUBLE)DevIOAddressOfValueInBuffer(&sValue,usCmp)) = 
								(*((PDOUBLE)DevIOAddressOfValueInBuffer(&sValue,usCmp)))+1.01;
				break;
			}
		}
		break;
	}
}

}}
