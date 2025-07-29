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

#include "EventManager.h"
#include "ActionReadHistorical.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include <boost/tokenizer.hpp>
#include <iostream>
#include <string>


namespace DevIO { namespace IENull {

std::wstring loremIpsum = L"Lorem ipsum dolor sit am't, consectetur adipiscing elit. Duis efficitur aliquam tempor. "
						L"Nullam fringilla tristique congue. Morbi vitae nulla quis purus tempor varius et et lacus. "
						L"Duis vel mollis lacus. Vestibulum quis enim felis. Integer efficitur sem ac ante tincidunt "
						L"consectetur. In diam leo, aliquet quis dictum et, aliquam a dui.\nSuspendisse nec justo quam. "
						L"Suspendisse malesuada ipsum ut consequat sagittis. Aenean consectetur rutrum urna a fringilla. "
						L"Quisque ultrices elit massa, eget suscipit felis varius ut. Nullam porta sagittis congue. "
						L"Integer cursus ex ultricies accumsan vehicula. Nulla felis eros, fringilla id aliquet id, "
						L"laoreet non metus. Etiam gravida, augue sed eleifend egestas, lorem nunc semper massa, a "
						L"rutrum quam sapien in sapien. In ac lacus at neque euismod varius at id lectus. Integer "
						L"euismod orci vitae arcu dapibus, nec tincidunt velit sagittis. Integer lacinia mauris neque, "
						L"eget efficitur mauris venenatis at. Sed venenatis sit amet velit eget tincidunt. Praesent et "
						L"masa id metus pharetra. ";

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, time_t startRecordTime)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle( 0 )
	, m_startRecordTime(m_startRecordTime)
	, m_stopRecordTime(0)
	, m_saveStopTimer(0)
	, m_data(0)
	, m_ulCmpRecord(0)
	, m_ulTimeToWait(0)
	, m_ulWaitingTime(0)
	, m_numberRecord(0)
	, m_valBool(true)

{
}

std::string ActionReadHistorical::traceName() const
{
	return "reading historical";
}

void ActionReadHistorical::clean()
{
	Action::clean();
	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

Action::Result ActionReadHistorical::start()
{	
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if ( !getParameters() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameter")
			% m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	if ( m_historicalRequest->usNumberOfData == 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameter")
			% m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

    //TODO:: Debut Historique
	DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);
	time(&m_stopRecordTime);

	if( loadRecentDate2() != 0) // si il ya une date dans le context
	{
		m_startRecordTime = loadRecentDate2();

		// Si entre l'heure de début et la fin on aura un nombre d'échantillons plus grand que celui indiqué comme paramétre dans l'interface
		if( (m_stopRecordTime - m_startRecordTime)/(Interface::global().getSamplingPeriod()) > Interface::global().getMaxSamples()) 
		{
			m_saveStopTimer = 1+m_stopRecordTime - Interface::global().getSamplingPeriod()*Interface::global().getMaxSamples();
			m_startRecordTime = m_saveStopTimer;
		}
		else // sinon on touche pas à l'heure de début
		{
			m_saveStopTimer = m_startRecordTime;
		}

	}
	else
	{
		m_startRecordTime = Interface::global().getStartRecordTime();

		if( (m_stopRecordTime - m_startRecordTime)/(Interface::global().getSamplingPeriod()) > Interface::global().getMaxSamples())
		{
			m_saveStopTimer = 1+m_stopRecordTime - Interface::global().getSamplingPeriod()*Interface::global().getMaxSamples();
			m_startRecordTime = m_saveStopTimer;
		}
		else
		{
			m_saveStopTimer = m_startRecordTime;
		}
	}

	//eventManager.pushEvent( new EventTimerEquipment( m_equipment.id,) );

	m_equipment.startTimer(100);

return StillActive;
}

Action::Result ActionReadHistorical::processEvent(const EventTimerEquipment & event)
{
	USHORT usErreur;
	time_t j=0;
	DEVIO_OBJECT_NUMBER usNbData = m_historicalRequest->usNumberOfData;
	if (false)
	{
		usNbData += 1;
	}


	m_numberRecord = 0;
	for (j = m_saveStopTimer; j < m_stopRecordTime; j += Interface::global().getSamplingPeriod())
	{
		m_numberRecord++;
		for(DEVIO_OBJECT_NUMBER i = 0; i < usNbData; i++)
		{
			std::string block;
			std::string address;

			DEVIO_SRV_OBJECT& object = i < m_historicalRequest->usNumberOfData ? m_historicalRequest->sObject[i] : DEVIO_SRV_OBJECT();

			bool unknown = false;
			if (i >= m_historicalRequest->usNumberOfData)
			{
				memset(&object, 0, sizeof(DEVIO_SRV_OBJECT));
				object.usType = DEVIO_DATA_DOUBLE;
				char *pt = strstr((PSZ)m_historicalRequest->sObject[0].aucAddress, "][");
				strncpy((PSZ)object.aucAddress, (PSZ)m_historicalRequest->sObject[0].aucAddress, pt - (PSZ)m_historicalRequest->sObject[0].aucAddress);
				strcat((PSZ)object.aucAddress, "][XXX]");
				unknown = true;
			}

			if (decodeHistoAddress((PSZ)object.aucAddress, address, block))
			{
				memset(&sRecord,0,sizeof(sRecord));
				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), address.c_str());
				strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), block.c_str());
				sRecord.usObjectType = object.usType;
				sRecord.sValue = object.sValue;
				sRecord.usFreeState = sRecord.usState = DEVIO_OK;

				int loremIpsumCnt = 0;

				std::wstring text; // doit survir jusqu'à l'appel à DevIOSetHistoricalRecord

				sRecord.sTime.ulTimeT = j;
				sRecord.sTime.usMs = 0 ;
				switch(sRecord.usObjectType)
				{
					case DEVIO_DATA_ARRAY:
					case DEVIO_DATA_STRUCTURE:
						break;
					case DEVIO_DATA_STRING:
						{
							int nb = (sRecord.sValue.sBuffer.usLengthMax * rand()) / (2 * RAND_MAX);
							if (loremIpsumCnt + nb < loremIpsum.length())
							{
								text = loremIpsum.substr(loremIpsumCnt, nb);
								loremIpsumCnt += nb;
							}
							else
							{
								text = loremIpsum.substr(loremIpsumCnt);
								loremIpsumCnt = 0;
							}
							sRecord.sValue.sBuffer.usLength = text.length() * 2;
							sRecord.sValue.sBuffer.pvData = (void*)text.c_str();
						break;
						}
					case DEVIO_DATA_FLOAT:
					{
						USHORT usSeconds = j % 60,
								usMinutes = (j / 60) % 60,
								usHours = (j / 3600) % 24;
						sRecord.sValue.f = (FLOAT)(usHours * 100.0f + usMinutes + (0.01f * usSeconds));
						//sRecord.sValue.f = (FLOAT)(0.1*(m_numberRecord));
						sRecord.usRecordType = 1;
						break;
					}
					case DEVIO_DATA_DOUBLE:
					{
						USHORT usSeconds = j % 60,
								usMinutes = (j / 60) % 60,
								usHours = (j / 3600) % 24;
						sRecord.sValue.d = usHours*100. + usMinutes + 0.01 * usSeconds;
						//sRecord.sValue.d = 0.001*(m_numberRecord);
						if (unknown)
							sRecord.sValue.d += 100.;
						sRecord.usRecordType = 1;
						break;
					}
					case DEVIO_DATA_BOOL:
						sRecord.sValue.b = ! m_valBool ;
						m_valBool = !m_valBool;
						sRecord.usRecordType = 2;
						break;
					default:
						sRecord.sValue.ul += 1 ;
						sRecord.usRecordType = 1;
						break;
				}

				if (j > loadRecentDate2())
				{
					usErreur = DevIOSetHistoricalRecord(m_historicalHandle,sRecord);
					if (Interface::global().getSpeedFactor2() != 0)
					{	
						m_ulCmpRecord += 1;

						m_ulTimeToWait = m_ulCmpRecord * Interface::global().getSpeedFactor1() / Interface::global().getSpeedFactor2();

						if (m_ulTimeToWait  >= m_ulWaitingTime + 500)
						{
							m_ulWaitingTime += 500;
							m_saveStopTimer = j+Interface::global().getSamplingPeriod();  // Sauvegarde le temps du prochain echantillon qd on lance le timer
							m_data = i;		// On sauvegarde aussi l'indice du data avant de lancer le timer pour ne pas refaire le tout												
							m_equipment.startTimer(500);
							return StillActive;
						}

					}

					if(usErreur != DEVIO_OK)
					{
						setState(DEVIO_NO_OK);  // Stop History
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n End of Read-History with error");
						return Failed;
					}
				}
			}

			m_data+=1;
			m_saveStopTimer = m_startRecordTime;
		}
	}




/*







	for(int i = m_data; i < usNbData; i++)
	{
		std::string block;
		std::string address;
		m_numberRecord = 0;

		DEVIO_SRV_OBJECT& object = i < m_historicalRequest->usNumberOfData ? m_historicalRequest->sObject[i] : DEVIO_SRV_OBJECT();

		bool unknown = false;
		if (i >= m_historicalRequest->usNumberOfData)
		{
			memset(&object, 0, sizeof(DEVIO_SRV_OBJECT));
			object.usType = DEVIO_DATA_DOUBLE;
			char *pt = strstr((PSZ)m_historicalRequest->sObject[0].aucAddress, "][");
			strncpy((PSZ)object.aucAddress, (PSZ)m_historicalRequest->sObject[0].aucAddress, pt - (PSZ)m_historicalRequest->sObject[0].aucAddress);
			strcat((PSZ)object.aucAddress, "][XXX]");
			unknown = true;
		}

		if (decodeHistoAddress((PSZ)object.aucAddress, address, block))
		{
			memset(&sRecord,0,sizeof(sRecord));
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), address.c_str());
			strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), block.c_str());
			sRecord.usObjectType = object.usType;
			sRecord.sValue = object.sValue;
			sRecord.usFreeState = sRecord.usState = DEVIO_OK;

			int loremIpsumCnt = 0;

			for(j= m_saveStopTimer; j < m_stopRecordTime ; j+= Interface::global().getSamplingPeriod())
			{
				std::wstring text; // doit survir jusqu'à l'appel à DevIOSetHistoricalRecord

				m_numberRecord++;
				sRecord.sTime.ulTimeT = static_cast<ULONG>(j);
				sRecord.sTime.usMs = 0 ;
				switch(sRecord.usObjectType)
				{
					case DEVIO_DATA_ARRAY:
					case DEVIO_DATA_STRUCTURE:
						break;
					case DEVIO_DATA_STRING:
						{
							int nb = (sRecord.sValue.sBuffer.usLengthMax * rand()) / (2 * RAND_MAX);
							if (loremIpsumCnt + nb < loremIpsum.length())
							{
								text = loremIpsum.substr(loremIpsumCnt, nb);
								loremIpsumCnt += nb;
							}
							else
							{
								text = loremIpsum.substr(loremIpsumCnt);
								loremIpsumCnt = 0;
							}
							sRecord.sValue.sBuffer.usLength = text.length() * 2;
							sRecord.sValue.sBuffer.pvData = (void*)text.c_str();
						break;
						}
					case DEVIO_DATA_FLOAT:
						sRecord.sValue.f = (FLOAT)(0.1*(m_numberRecord));
						sRecord.usRecordType = 1;
						break;
					case DEVIO_DATA_DOUBLE:
						sRecord.sValue.d = 0.001*(m_numberRecord);
						if (unknown)
							sRecord.sValue.d += 100.;
						sRecord.usRecordType = 1;
						break;
					case DEVIO_DATA_BOOL:
						sRecord.sValue.b = ! m_valBool ;
						m_valBool = !m_valBool;
						sRecord.usRecordType = 2;
						break;
					default:
						sRecord.sValue.ul += 1 ;
						sRecord.usRecordType = 1;
						break;
				}

				if (j > loadRecentDate2())
				{
					usErreur = DevIOSetHistoricalRecord(m_historicalHandle,sRecord);
					if (Interface::global().getSpeedFactor2() != 0)
					{	
						m_ulCmpRecord += 1;

						m_ulTimeToWait = m_ulCmpRecord * Interface::global().getSpeedFactor1() / Interface::global().getSpeedFactor2();

						if (m_ulTimeToWait  >= m_ulWaitingTime + 500)
						{
							m_ulWaitingTime += 500;
							m_saveStopTimer = j+Interface::global().getSamplingPeriod();  // Sauvegarde le temps du prochain echantillon qd on lance le timer
							m_data = i;		// On sauvegarde aussi l'indice du data avant de lancer le timer pour ne pas refaire le tout												
							m_equipment.startTimer(500);
							return StillActive;
						}

					}

					if(usErreur != DEVIO_OK)
					{
						setState(DEVIO_NO_OK);  // Stop History
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n End of Read-History with error");
						return Failed;
					}
				}
			}
			m_data+=1;
			m_saveStopTimer=m_startRecordTime;
			
		}					
	}
*/
	if(j > m_startRecordTime)
		saveRecentDate(static_cast<ULONG>(j));

	setState(DEVIO_OK);
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n End of Read-History with success");
	return Completed;
			
}

bool ActionReadHistorical::getParameters()
{
	return true;
}

bool ActionReadHistorical::getItemParameters(const DEVIO_SRV_OBJECT & historicalItem)
{
	return true;
}

void ActionReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();

	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord(m_historicalHandle, usState);
	}
}
 //////// jj//mm/aa hh:mm:ss --------> Nombre en secondes ///////////////
// Decoder les Adresses
bool ActionReadHistorical::decodeHistoAddress( std::string address, std::string &indice, std::string &block )
{
	std::string::size_type p = address.find( '[' );
	if ( p == std::string::npos )
		return false;
	address.erase( 0, p+1 );

	p = address.find( "][" );
	if ( p == std::string::npos )
		return false;
	block = address.substr( 0, p );
	address.erase( 0, p + 2 );

	p = address.find( "]" );
	if ( p == std::string::npos )
		return false;
	address.erase( p );
	indice = address;

	if ( address.length() < 1 )
		return false;

	return true;
}

// Sauvegarde la date de l'évenement le plus recent J

void ActionReadHistorical::saveRecentDate(ULONG date)
{
	sprintf((PSZ) m_historicalRequest->sHistorical.achIEContext,"%u",date);
}

LONG ActionReadHistorical::loadRecentDate2()
{
	std::string date(m_historicalRequest->sHistorical.achIEContext);

	if( date.find_first_not_of("0123456789") == std::string::npos)
	{
		std::istringstream iss (date);
		LONG date2;
		iss >> date2;
		if ( date2 < 0)
			return 0;
		else
			return date2;
	}
	else
	{
		date.erase(0,string::npos);
		return 0;
	}
}

} }

