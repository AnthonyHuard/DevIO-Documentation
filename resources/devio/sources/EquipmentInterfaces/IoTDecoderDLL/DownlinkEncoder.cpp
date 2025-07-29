#ifdef _MSC_VER
	#pragma warning( disable : 4244 4275 4786 4251)
#endif
#include "IDecoder.h"
#include "DownlinkEncoder.h"

#include "ENLESS.h"
#include "CONNIT.h"
#include "SECBOX.h"
#include "ATIM.h"
#include "ADEUNIS.h"
#include "NKE.h"
#include "MClimate.h"
#include "Nexelec.h"
#include "SENSUS.h"
#include "Skiply.h"
#include "ENLESS_LoRaWAN.h"
#include "SOFREL.h"

#include <boost/assign.hpp>

#define _DEVIO_IOT_
#define arrondi(a) (floor((a) + 0.5))

namespace DevIO { namespace IoT {

	EncoderFactory::EncoderFactory(const std::string& intf)
		:	m_interface(intf)
	{
	}

	void ResetInputDataResponseACW(PDEVIO_SRV_READWRITE pRequest, std::string address, int i)
	{
		DevIOTime now = DevIOTime::now();
		for ( USHORT usDataIndex = 0; usDataIndex < pRequest->usNumberOfData; usDataIndex++ )
		{	
			if( ( pRequest->sObject[usDataIndex].usTypeIO == DEVIO_INPUT) &&
				strstr( (PSZ) pRequest->sObject[usDataIndex].aucAddress ,address.c_str())	)
			{
				pRequest->sObject[usDataIndex].sValue.i = i;
				pRequest->sObject[usDataIndex].usState = DEVIO_OK;
				pRequest->sObject[usDataIndex].sTime = now;
			}
		}
	}
	void setInputDataState(PDEVIO_SRV_READWRITE pRequest,USHORT usState) 
	{
		DevIOTime now = DevIOTime::now();
		for ( USHORT usDataIndex = 0; usDataIndex < pRequest->usNumberOfData; usDataIndex++ )
		{
			if( pRequest->sObject[usDataIndex].usTypeIO == DEVIO_INPUT)
			{
				pRequest->sObject[usDataIndex].usState = usState;
				pRequest->sObject[usDataIndex].sTime = now;
			}
		}
	}
	void setOutputAllDataState(PDEVIO_SRV_READWRITE pRequest, USHORT usState)
	{
		DevIOTime now = DevIOTime::now();
		for ( USHORT usDataIndex = 0; usDataIndex < pRequest->usNumberOfData; usDataIndex++ )
		{
			if( pRequest->sObject[usDataIndex].usTypeIO != DEVIO_INPUT)
			{
				pRequest->sObject[usDataIndex].usState = usState;
				pRequest->sObject[usDataIndex].sTime = now;
			}
		}
	}
	void setOutputDataState(PDEVIO_SRV_READWRITE pRequest, USHORT usState, USHORT usDataIndex)
	{
		DevIOTime now = DevIOTime::now();
		if( pRequest->sObject[usDataIndex].usTypeIO != DEVIO_INPUT)
		{
			pRequest->sObject[usDataIndex].usState = usState;
			pRequest->sObject[usDataIndex].sTime = now;
		}
	}
	void setOutputDataState(DEVIO_SRV_OBJECT& object, USHORT usState)
	{
		DevIOTime now = DevIOTime::now();
		if( object.usTypeIO != DEVIO_INPUT)
		{
			object.usState = usState;
			object.sTime = now;
		}
	}
	std::string decodeDataDCBA(ULONG ulValue)
	{
		union {
			byte by[4];
			unsigned long ul;
		} p;
		p.ul = ulValue;

		std::stringstream ssDownlink;
		ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)p.by[0]
			<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)p.by[1]
			<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)p.by[2]
			<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)p.by[3];
		return ssDownlink.str();
	}
	std::string decodeDataBA(USHORT usValue)
	{
		union { unsigned short us; byte by[2]; } u;
		u.us = usValue;
		std::swap(u.by[0], u.by[1]);

		std::stringstream ssDownlink;
		ssDownlink << std::hex << std::setfill('0') << std::setw(4) << u.us;
		return ssDownlink.str();
	}
	std::string AdeunisFrames(PDEVIO_SRV_READWRITE pRequest,USHORT &usDownlinkSize,USHORT usconfIdIndex,USHORT usconfIdValueIndex)
	{
		std::stringstream ssDownlink;
		if (usconfIdIndex >= 300)
			usconfIdIndex -= 300;
		USHORT usconfId = pRequest->sObject[usconfIdIndex].sValue.us;
		SHORT  confIdValue = pRequest->sObject[usconfIdValueIndex].sValue.s;
		if(((usconfId == 24) || (usconfId == 26) || (usconfId == 28) || (usconfId  == 30)) && usDownlinkSize>=5)
		{
			ssDownlink << std::hex << std::setfill('0')
						<< std::setw(2) << usconfId;

			if(confIdValue<0)
				ssDownlink << std::hex << std::setfill('0')
							<< std::setw(8) << (USHORT)(65536 -(abs(confIdValue)*10));
			else
				ssDownlink << std::hex << std::setfill('0')
							<< std::setw(8) << (USHORT)(confIdValue *10);

			usDownlinkSize -= 5;
			setOutputDataState(pRequest,DEVIO_OK,usconfIdIndex);
			setOutputDataState(pRequest,DEVIO_OK,usconfIdValueIndex);
		}
		else if(((usconfId == 4) || (usconfId == 7)) && usDownlinkSize>=3)
		{
			ssDownlink << std::hex << std::setfill('0')
						<< std::setw(2) << usconfId;

			ssDownlink << std::hex << std::setfill('0')
						<< std::setw(4) << (USHORT)confIdValue;

			usDownlinkSize -= 3;
			setOutputDataState(pRequest,DEVIO_OK,usconfIdIndex);
			setOutputDataState(pRequest,DEVIO_OK,usconfIdValueIndex);
		}
		else if((usconfId != 24) && (usconfId != 26) && (usconfId != 28) && (usconfId  != 30) && (usconfId != 4)
			&& (usconfId != 7) && usDownlinkSize>=2)
		{
			ssDownlink << std::hex << std::setfill('0')
						<< std::setw(2) << usconfId;
			if((usconfId == 25) || (usconfId == 27) || (usconfId == 29) || (usconfId  == 31))
				ssDownlink << std::hex << std::setfill('0')
							<< std::setw(2) << (USHORT)(confIdValue *10);
			else
				ssDownlink << std::hex << std::setfill('0')
							<< std::setw(2) << (USHORT)confIdValue;

			usDownlinkSize -= 2;
			setOutputDataState(pRequest,DEVIO_OK,usconfIdIndex);
			setOutputDataState(pRequest,DEVIO_OK,usconfIdValueIndex);
		}

		return ssDownlink.str();
	}
	bool findAddress(PDEVIO_SRV_READWRITE pRequest, std::string address, PUSHORT pusIndexfound)
	{
		for (*pusIndexfound = 0; *pusIndexfound < pRequest->usNumberOfData; (*pusIndexfound)++ )
		{
			DEVIO_SRV_OBJECT& object = pRequest->sObject[*pusIndexfound];
			std::string dataAdr((PSZ)object.aucAddress);
			if (dataAdr == address)
				return true;
			else
			{
				size_t found = dataAdr.find(ADD_RESS_SEPARATOR);
				if (found != std::string::npos)
				{
					std::string key = dataAdr.substr(found+1);
					if (key == address)
						return true;
				}
			}
		}
		return false;
	}
	unsigned short GetTemperatureTrigger(short value)
	{
		if(value<0)
			return USHORT((abs(value) + 0x80));
		else
			return USHORT(value);
	}

	std::string DownlinkEncoderAcwV2(std::string Updata, PDEVIO_SRV_READWRITE pRequest, std::string model, bool write)
	{
		std::multimap<DevIOTime,USHORT> CmdOrder;
		for(USHORT usCmp= 0; usCmp < pRequest->usNumberOfData; usCmp++ )
		{
			if(pRequest->sObject[usCmp].usState == DEVIO_TEMPORIZE)
				CmdOrder.insert(std::make_pair(pRequest->sObject[usCmp].sTime,usCmp));
		}
		if(CmdOrder.size()==0)
			return "";
		std::stringstream ssDownlink;
		USHORT usByteDownlinkSize = 0;
		bool bParm = false;
		for(auto it = CmdOrder.begin(); it != CmdOrder.end(); ++it)
		{
			DevIOTime now = DevIOTime::now();
			std::string DataAddr((PSZ)pRequest->sObject[it->second].aucAddress);
			size_t found = DataAddr.find(ADD_RESS_SEPARATOR);
			if( found != std::string::npos )
				DataAddr = DataAddr.substr(found+1);

			if((DataAddr == ADD_CMD_REBOOT)&&(usByteDownlinkSize == 0))
			{
				ssDownlink << "0101";
				usByteDownlinkSize += 2;
				pRequest->sObject[it->second].sValue.b = FALSE;
				pRequest->sObject[it->second].usState = DEVIO_OK;
				pRequest->sObject[it->second].sTime = now;
				break; //on peut envoyé qu'une seule commande
			}
			else if((DataAddr == ADD_CMD_ABOUT)&&(usByteDownlinkSize == 0))
			{
				ssDownlink << "0102";
				usByteDownlinkSize += 2;
				pRequest->sObject[it->second].sValue.b = FALSE;
				pRequest->sObject[it->second].usState = DEVIO_OK;
				pRequest->sObject[it->second].sTime = now;
				break; //on peut envoyé qu'une seule commande
			}
			else if((DataAddr == ADD_CMD_DEFAULT_SETTING)&&(usByteDownlinkSize == 0))
			{
				ssDownlink << "0103";
				usByteDownlinkSize += 2;
				pRequest->sObject[it->second].sValue.b = FALSE;
				pRequest->sObject[it->second].usState = DEVIO_OK;
				pRequest->sObject[it->second].sTime = now;
				ResetInputDataResponseACW(pRequest,ADD_RESP_DEFAULT_SETTING,-1);
				break; //on peut envoyé qu'une commande
			}
			else if((DataAddr == ADD_CMD_GET_CONFIGURATION)&&(usByteDownlinkSize == 0))
			{
				ssDownlink << "0104";
				usByteDownlinkSize += 2;
				pRequest->sObject[it->second].sValue.b = FALSE;
				pRequest->sObject[it->second].usState = DEVIO_OK;
				pRequest->sObject[it->second].sTime = now;
				break; //on peut envoyé qu'une commande
			}
			else if((DataAddr == ADD_PARAM_DATE)&&(usByteDownlinkSize <= 8-5)) //il faut 5 octets de libre
			{
				ssDownlink << "82";
				union {
					unsigned long ul;
					BYTE byte[4];
				} u;
				if(pRequest->sObject[it->second].sValue.ul == 0)
					pRequest->sObject[it->second].sValue.ul = now.ulTimeT;
				u.ul = pRequest->sObject[it->second].sValue.ul/60; //timestamp UNIX en minute
				
				ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[0];  // poid faible en premier;
				ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[1];  
				ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[2];  
				ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[3];  
				usByteDownlinkSize += 5;
				pRequest->sObject[it->second].usState = DEVIO_OK;
				pRequest->sObject[it->second].sTime = now;
				bParm = true;
			}
			else if((DataAddr == ADD_PARAM_KEEPALIVE)&&(usByteDownlinkSize <= 8-2)) //il faut 2 octets de libre
			{
				if((model == MODEL_ACW_V2_TH) && (pRequest->sObject[it->second].sValue.by > 0x02))
				{
					pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
				}
				else if(( model == MODEL_ACW_V2_TM1||model == MODEL_ACW_V2_TM1DV5||model == MODEL_ACW_V2_TM2)&&
						!( pRequest->sObject[it->second].sValue.by == 0 ||
							pRequest->sObject[it->second].sValue.by == 0x04 ||
							pRequest->sObject[it->second].sValue.by == 0x05 ||
							pRequest->sObject[it->second].sValue.by == 0x0A ||
							pRequest->sObject[it->second].sValue.by == 0x0B ||
							pRequest->sObject[it->second].sValue.by == 0x0C ||
							pRequest->sObject[it->second].sValue.by == 0x06 ||
							pRequest->sObject[it->second].sValue.by == 0x0D ||
							pRequest->sObject[it->second].sValue.by == 0x0E ||
							pRequest->sObject[it->second].sValue.by == 0x0F ||
							pRequest->sObject[it->second].sValue.by == 0x07 ||
							pRequest->sObject[it->second].sValue.by == 0x08	))
				{
					pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
				}
				else
				{
					ssDownlink << "03";
					ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) pRequest->sObject[it->second].sValue.by; 
					usByteDownlinkSize += 2;
					pRequest->sObject[it->second].usState = DEVIO_OK;
					bParm = true;
				}
				pRequest->sObject[it->second].sTime = now;
			}
			else if(model == MODEL_ACW_V2_TH)
			{
				if((DataAddr == ADD_PARAM_DELTA)&&(usByteDownlinkSize <= 8-2)) //il faut 2 octets de libre
				{
					if((pRequest->sObject[it->second].sValue.f < 0.3)||(pRequest->sObject[it->second].sValue.f > 10.0))
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "06";
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) arrondi(pRequest->sObject[it->second].sValue.f * 10); 
						usByteDownlinkSize += 2;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_MODE)&&(usByteDownlinkSize <= 8-2)) //il faut 2 octets de libre
				{
					ssDownlink << "07";
					if(pRequest->sObject[it->second].sValue.b)
						ssDownlink << "01";
					else
						ssDownlink << "00";
					usByteDownlinkSize += 2;
					pRequest->sObject[it->second].usState = DEVIO_OK;
					pRequest->sObject[it->second].sTime = now;
					bParm = true;
				}
				else if((DataAddr == ADD_PARAM_LOW_THRESHOLD)&&(usByteDownlinkSize <= 8-3)) //il faut 3 octets de libre
				{
					if((pRequest->sObject[it->second].sValue.f < -20.0)||(pRequest->sObject[it->second].sValue.f > 50.0))
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "48";
						double seuil = (double)pRequest->sObject[it->second].sValue.f;
						union {
						unsigned short us;
						BYTE byte[2];
						} u;
						u.us = (USHORT) arrondi(((seuil+46.85)/175.72)*65536);
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[0]; // poid faible en premier;
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[1];
						usByteDownlinkSize += 3;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_HIGH_THRESHOLD)&&(usByteDownlinkSize <= 8-3)) //il faut 3 octets de libre
				{
					if((pRequest->sObject[it->second].sValue.f < -20.0)||(pRequest->sObject[it->second].sValue.f > 50.0))
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "49";
						double seuil = (double)pRequest->sObject[it->second].sValue.f;
						union {
						unsigned short us;
						BYTE byte[2];
						} u;
						u.us = (USHORT) arrondi(((seuil+46.85)/175.72)*65536);
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[0]; // poid faible en premier;
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[1];
						usByteDownlinkSize += 3;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_HOUR_ISSUE_PERIOD)&&(usByteDownlinkSize <= 8-2)) //il faut 2 octets de libre
				{
					if(pRequest->sObject[it->second].sValue.by > 24) //24 heures
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "0A";
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) pRequest->sObject[it->second].sValue.by;
						usByteDownlinkSize += 2;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_MINUTE_ISSUE_PERIOD)&&(usByteDownlinkSize <= 8-2)) //il faut 2 octets de libre
				{
					if(pRequest->sObject[it->second].sValue.by > 59) //59 minutes
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "0B";
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) pRequest->sObject[it->second].sValue.by;
						usByteDownlinkSize += 2;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_HOUR_MEASUR_PERIOD)&&(usByteDownlinkSize <= 8-2)) //il faut 2 octets de libre
				{
					if(pRequest->sObject[it->second].sValue.by > 24) //24 heures
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "0C";
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) pRequest->sObject[it->second].sValue.by;
						usByteDownlinkSize += 2;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_MINUTE_MEASUR_PERIOD)&&(usByteDownlinkSize <= 8-2)) //il faut 2 octets de libre
				{
					if(pRequest->sObject[it->second].sValue.by > 59) //59 minutes
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "0D";
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) pRequest->sObject[it->second].sValue.by;
						usByteDownlinkSize += 2;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_TEMP_OFFSET)&&(usByteDownlinkSize <= 8-2)) //il faut 2 octets de libre
				{
					if((pRequest->sObject[it->second].sValue.f < -3.0)||(pRequest->sObject[it->second].sValue.f > 3.0))
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "0E";
						int ioffset = (int) arrondi(pRequest->sObject[it->second].sValue.f*10);
						union {
							char c;
							unsigned char uc;
						} u;
						u.c = ioffset;
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.uc;
						usByteDownlinkSize += 2;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_LORAWAN)&&(usByteDownlinkSize <= 8-2)) //il faut 2 octets de libre
				{
					ssDownlink << "0F";
					if(pRequest->sObject[it->second].sValue.b)
						ssDownlink << "01";
					else
						ssDownlink << "00";
					usByteDownlinkSize += 2;
					pRequest->sObject[it->second].usState = DEVIO_OK;
					pRequest->sObject[it->second].sTime = now;
					bParm = true;
				}
			}
			else if((model == MODEL_ACW_V2_TM1)||(model == MODEL_ACW_V2_TM1DV5)||(model == MODEL_ACW_V2_TM2))
			{
				if((DataAddr == ADD_PARAM_MODE)&&(usByteDownlinkSize <= 8-2)) //il faut 2 octets de libre
				{
					ssDownlink << "0A";
					if(pRequest->sObject[it->second].sValue.b)
						ssDownlink << "01";
					else
						ssDownlink << "00";
					usByteDownlinkSize += 2;
					pRequest->sObject[it->second].usState = DEVIO_OK;
					pRequest->sObject[it->second].sTime = now;
					bParm = true;
				}
				else if((DataAddr == ADD_PARAM_LOW_THRESHOLD)&&(usByteDownlinkSize <= 8-3)) //il faut 3 octets de libre
				{
					if((pRequest->sObject[it->second].sValue.f < -55.0)||(pRequest->sObject[it->second].sValue.f > 125.0))
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "4B";
						double seuil = (double)pRequest->sObject[it->second].sValue.f;
						union {
						short s;
						BYTE byte[2];
						} u;
						u.s = (short) arrondi((seuil*10000)/625);
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[0]; // poid faible en premier;
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[1];
						usByteDownlinkSize += 3;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_HIGH_THRESHOLD)&&(usByteDownlinkSize <= 8-3)) //il faut 3 octets de libre
				{
					if((pRequest->sObject[it->second].sValue.f < -55.0)||(pRequest->sObject[it->second].sValue.f > 125.0))
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "4C";
						double seuil = (double)pRequest->sObject[it->second].sValue.f;
						union {
						short s;
						BYTE byte[2];
						} u;
						u.s = (short) arrondi((seuil*10000)/625);
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[0]; // poid faible en premier;
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[1];
						usByteDownlinkSize += 3;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_MEASUR_PERIOD)&&(usByteDownlinkSize <= 8-3)) //il faut 3 octets de libre
				{
					if(( pRequest->sObject[it->second].sValue.us < 10)||(pRequest->sObject[it->second].sValue.f > 0x059F))
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "4D";	
						union {
						unsigned short us;
						BYTE byte[2];
						} u;
						u.us =  pRequest->sObject[it->second].sValue.us;
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[0]; // poid faible en premier;
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[1];
						usByteDownlinkSize += 3;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_TEMP_OFFSET)&&(usByteDownlinkSize <= 8-2)) //il faut 2 octets de libre
				{
					if((pRequest->sObject[it->second].sValue.f < -10.0)||(pRequest->sObject[it->second].sValue.f > 10.0))
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "0E";
						int ioffset = (int) arrondi(pRequest->sObject[it->second].sValue.f*10);
						union {
							char c;
							unsigned char uc;
						} u;
						u.c = ioffset;
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.uc;
						usByteDownlinkSize += 2;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_LORAWAN)&&(usByteDownlinkSize <= 8-2)) //il faut 2 octets de libre
				{
					ssDownlink << "0F";
					if(pRequest->sObject[it->second].sValue.b)
						ssDownlink << "01";
					else
						ssDownlink << "00";
					usByteDownlinkSize += 2;
					pRequest->sObject[it->second].usState = DEVIO_OK;
					pRequest->sObject[it->second].sTime = now;
					bParm = true;
				}
				else if((DataAddr == ADD_PARAM_DELTA)&&(usByteDownlinkSize <= 8-2)) //il faut 2 octets de libre
				{
					if((pRequest->sObject[it->second].sValue.f < 0.3)||(pRequest->sObject[it->second].sValue.f > 10.0))
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "10";
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) arrondi(pRequest->sObject[it->second].sValue.f * 10); 
						usByteDownlinkSize += 2;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_ISSUE_PERIOD)&&(usByteDownlinkSize <= 8-3)) //il faut 3 octets de libre
				{
					if(( pRequest->sObject[it->second].sValue.us < 10)||(pRequest->sObject[it->second].sValue.f > 0x059F))
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "51";	
						union {
						unsigned short us;
						BYTE byte[2];
						} u;
						u.us =  pRequest->sObject[it->second].sValue.us;
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[0]; // poid faible en premier;
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[1];
						usByteDownlinkSize += 3;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_LOW_THRESHOLD_2)&&(usByteDownlinkSize <= 8-3)) //il faut 3 octets de libre
				{
					if((pRequest->sObject[it->second].sValue.f < -55.0)||(pRequest->sObject[it->second].sValue.f > 125.0))
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "53";
						double seuil = (double)pRequest->sObject[it->second].sValue.f;
						union {
						short s;
						BYTE byte[2];
						} u;
						u.s = (short) ((seuil*10000)/625);
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[0]; // poid faible en premier;
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[1];
						usByteDownlinkSize += 3;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_HIGH_THRESHOLD_2)&&(usByteDownlinkSize <= 8-3)) //il faut 3 octets de libre
				{
					if((pRequest->sObject[it->second].sValue.f < -55.0)||(pRequest->sObject[it->second].sValue.f > 125.0))
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "54";
						double seuil = (double)pRequest->sObject[it->second].sValue.f;
						union {
						short s;
						BYTE byte[2];
						} u;
						u.s = (short) arrondi((seuil*10000)/625);
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[0]; // poid faible en premier;
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[1];
						usByteDownlinkSize += 3;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_TEMP_OFFSET_2)&&(usByteDownlinkSize <= 8-2)) //il faut 2 octets de libre
				{
					if((pRequest->sObject[it->second].sValue.f < -10.0)||(pRequest->sObject[it->second].sValue.f > 10.0))
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "15";
						int ioffset = (int) arrondi(pRequest->sObject[it->second].sValue.f*10);
						union {
							char c;
							unsigned char uc;
						} u;
						u.c = ioffset;
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.uc;
						usByteDownlinkSize += 2;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
				else if((DataAddr == ADD_PARAM_DELTA_2)&&(usByteDownlinkSize <= 8-2)) //il faut 2 octets de libre
				{
					if((pRequest->sObject[it->second].sValue.f < 0.3)||(pRequest->sObject[it->second].sValue.f > 10.0))
					{
						pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
					}
					else
					{
						ssDownlink << "16";
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) arrondi(pRequest->sObject[it->second].sValue.f * 10); 
						usByteDownlinkSize += 2;
						pRequest->sObject[it->second].usState = DEVIO_OK;
						bParm = true;
					}
					pRequest->sObject[it->second].sTime = now;
				}
			}
			else
			{
				pRequest->sObject[it->second].usState = DEVIO_ILLEGAL;
				pRequest->sObject[it->second].sTime = now;
			}
			if(usByteDownlinkSize > 6 ) //On n'aura plus de place pour un autre paramètre!
				break;
		}
		if(usByteDownlinkSize == 0)
			return "";
		else
		{
			while(usByteDownlinkSize < 8)
			{
				ssDownlink << "00";
				usByteDownlinkSize++;
			}
		}
		ResetInputDataResponseACW(pRequest,ADD_WRONG_FRAME, 0);
		if(bParm)
			ResetInputDataResponseACW(pRequest,ADD_RESPONSE_PARAM,-1);
		
		return ssDownlink.str();
	}

	std::string DownlinkEncoderAcwV3FrameParameters(PDEVIO_SRV_READWRITE& pRequest, USHORT& usByteDownlinkSize)
	{
		std::stringstream ssDownlink;
		USHORT usSmplNbr, usHistoryDepth, usTransmissionPeriod;
		if (!findAddress(pRequest,ADD_PARAM_SAMPLES_NBR,&usSmplNbr) || !findAddress(pRequest,ADD_PARAM_HISTORY_DEPTH,&usHistoryDepth) ||
				!findAddress(pRequest,ADD_PARAM_TRANSMISSION_PERIOD,&usTransmissionPeriod))
				return "";

		ssDownlink << "D40400";
		// nombre d’échantillon & profondeur d’historique : octet 4(000YY0ZZZ).
		// période d’envoi : octet 5&6 =0xZZYY.
		byte smplNbr = pRequest->sObject[usSmplNbr].sValue.by;
		byte historyDepth = pRequest->sObject[usHistoryDepth].sValue.by;

		ssDownlink << std::hex << std::setfill('0') << std::setw(2) << ((((historyDepth - 1) & 0x03) << 4) + ((smplNbr - 1) & 0x07));
		setOutputDataState(pRequest,DEVIO_OK,usSmplNbr);
		setOutputDataState(pRequest,DEVIO_OK,usHistoryDepth);

		union { unsigned int ui; BYTE by[2]; } p;
		p.ui = pRequest->sObject[usTransmissionPeriod].sValue.ui;
		std::swap(p.by[0], p.by[1]);
		ssDownlink << std::hex << std::setfill('0') << std::setw(4) << p.ui;
		setOutputDataState(pRequest,DEVIO_OK,usTransmissionPeriod);

		usByteDownlinkSize += 6;
		return ssDownlink.str();
	}

	std::string DownlinkEncoderAcwV3CountersThreshold(PDEVIO_SRV_READWRITE& pRequest, int code, USHORT& usIDX, USHORT& usActivateThreshold, USHORT& usByteDownlinkSize)
	{
		std::stringstream ssDownlink;
		ssDownlink << "D506";
		// compteur 1 : (octet 3) 0x00, compteur 2 : (octet 3) 0x05, compteur 3 : (octet 3) 0x0a, compteur 4 : (octet 3) 0x0f.
		// les 4 premiers pour la valeur de seuil (0xZZYYXXWW) et 
		switch(code)
		{
		case 1:
			ssDownlink << "00";
			break;
		case 2:
			ssDownlink << "05";
			break;
		case 3:
			ssDownlink << "0A";
			break;
		case 4:
			ssDownlink << "0F";
			break;
		default:
			return "";
		}

		ssDownlink << decodeDataDCBA(pRequest->sObject[usIDX].sValue.ul);
		// le dernier octet pour activer ou désactiver le seuil.
		ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)pRequest->sObject[usActivateThreshold].sValue.b;
		setOutputDataState(pRequest,DEVIO_OK,usIDX);
		setOutputDataState(pRequest,DEVIO_OK,usActivateThreshold);
		usByteDownlinkSize += 8;
		return ssDownlink.str();
	}

	std::string DownlinkEncoderAcwV3THAQSensor(PDEVIO_SRV_READWRITE& pRequest, USHORT& usByteDownlinkSize)
	{
		std::stringstream ssDownlink;
		USHORT usEnableTempHR, usEnableVOC, usEnableCO2;
		if (!findAddress(pRequest,ADD_PARAM_ENABLE_TEMP_HR,&usEnableTempHR) || !findAddress(pRequest,ADD_PARAM_ENABLE_VOC,&usEnableVOC) ||
				!findAddress(pRequest,ADD_PARAM_ENABLE_CO2,&usEnableCO2))
				return "";

		// activer/désactiver le capteur de température-humidité(Z) && activer/désactiver le capteur de qualité d’air(Y) &&
		// activer/désactiver le capteur de CO2(X) : octet 1(00 00 0X YZ)
		ssDownlink << "15";
		ssDownlink << std::hex << std::setfill('0') << std::setw(2) << USHORT((pRequest->sObject[usEnableTempHR].sValue.b & 0x01) + 
			(pRequest->sObject[usEnableVOC].sValue.b << 1) + (pRequest->sObject[usEnableCO2].sValue.b << 2));
		usByteDownlinkSize += 2;
		setOutputDataState(pRequest,DEVIO_OK,usEnableTempHR);
		setOutputDataState(pRequest,DEVIO_OK,usEnableVOC);
		setOutputDataState(pRequest,DEVIO_OK,usEnableCO2);
		return ssDownlink.str();
	}

	std::string DownlinkEncoderAcwV3THAQThreshold(PDEVIO_SRV_READWRITE& pRequest, USHORT& usLow, USHORT& usHight, USHORT& usHys, USHORT& usTrigger, USHORT& usTX, USHORT resolution = 1)
	{
		std::stringstream ssDownlink;
		ssDownlink << decodeDataBA((USHORT)(pRequest->sObject[usHight].sValue.f * resolution));
		ssDownlink << decodeDataBA((USHORT)(pRequest->sObject[usLow].sValue.f * resolution));
		ssDownlink << decodeDataBA((USHORT)(pRequest->sObject[usHys].sValue.f * resolution));
		ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) pRequest->sObject[usTrigger].sValue.by;
		ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) pRequest->sObject[usTX].sValue.by;

		setOutputDataState(pRequest,DEVIO_OK,usLow);
		setOutputDataState(pRequest,DEVIO_OK,usHight);
		setOutputDataState(pRequest,DEVIO_OK,usHys);
		setOutputDataState(pRequest,DEVIO_OK,usTrigger);
		setOutputDataState(pRequest,DEVIO_OK,usTX);
		return ssDownlink.str();
	}

	std::string DownlinkEncoderAcwV3TMxPThreshold(PDEVIO_SRV_READWRITE& pRequest, USHORT& usLow, USHORT& usHight, USHORT& usHys, USHORT& usTrigger, USHORT resolution = 1)
	{
		std::stringstream ssDownlink;
		ssDownlink << decodeDataBA((USHORT)(pRequest->sObject[usHight].sValue.f * resolution));
		ssDownlink << decodeDataBA((USHORT)(pRequest->sObject[usLow].sValue.f * resolution));
		ssDownlink << decodeDataBA((USHORT)(pRequest->sObject[usHys].sValue.f * resolution));
		ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) pRequest->sObject[usTrigger].sValue.by;

		setOutputDataState(pRequest,DEVIO_OK, usLow);
		setOutputDataState(pRequest,DEVIO_OK, usHight);
		setOutputDataState(pRequest,DEVIO_OK, usHys);
		setOutputDataState(pRequest,DEVIO_OK, usTrigger);
		return ssDownlink.str();
	}

	std::string DownlinkEncoderAcwV3InputConfiguration(PDEVIO_SRV_READWRITE& pRequest, USHORT& usTrigger, USHORT& usResistance, USHORT& usInput)
	{
		//Bits 7,6 (AA) => choix du front de déclenchement : Front montant - AA = 1 ; front descendant - AA = 2 ; fonts montant et descendant – AA = 3
		//Bits 5,4 (BB) => choix de la résistance de tirage : tirage au « + » - BB = 1 ; tirage à la masse – BB = 2.
		//Bits 2-0 (CCC) => choix du mode de l’entrée : Détection de front - CCC = 1 ; compteur 1 - CCC = 2 ; 
		//compteur 2 - CCC = 3 ; compteur 3 - CCC = 4 ; compteur 4 - CCC = 5
		std::stringstream ssDownlink;
		ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) ((pRequest->sObject[usInput].sValue.by & 0x07) +
			((pRequest->sObject[usResistance].sValue.b & 0x03) << 4) + ((pRequest->sObject[usTrigger].sValue.b & 0x03) << 6));

		setOutputDataState(pRequest,DEVIO_OK, usTrigger);
		setOutputDataState(pRequest,DEVIO_OK, usResistance);
		setOutputDataState(pRequest,DEVIO_OK, usInput);
		return ssDownlink.str();
	}

	std::string DownlinkEncoderAcwV3(std::string Updata, PDEVIO_SRV_READWRITE pRequest, std::string model, bool write, bool sigfox, bool dataAddressManager)
	{
		std::multimap<DevIOTime,USHORT> cmdOrder;
		for(USHORT usCmp= 0; usCmp < pRequest->usNumberOfData; usCmp++ )
		{
			if(pRequest->sObject[usCmp].usState == DEVIO_TEMPORIZE)
				cmdOrder.insert(std::make_pair(pRequest->sObject[usCmp].sTime,usCmp));
		}
		if(cmdOrder.size()==0)
			return "";

		std::stringstream ssDownlink;
		USHORT usByteDownlinkSize = 0;
		bool bParm = false;
		for(auto it = cmdOrder.begin(); it != cmdOrder.end(); ++it)
		{
			DEVIO_SRV_OBJECT& object = pRequest->sObject[it->second];
			std::string dataAddress((PSZ)object.aucAddress);
			if(dataAddressManager)
			{
				size_t found = dataAddress.find(ADD_RESS_SEPARATOR);
				if( found != std::string::npos )
					dataAddress = dataAddress.substr(found+1);
			}

			if((dataAddress == ADD_CMD_REBOOT)&&(usByteDownlinkSize == 0))  // Trame de commande 0x01
			{
				ssDownlink << "0101"; // 0x01 = Redémarrage
				usByteDownlinkSize += 2;
				object.sValue.b = FALSE;
				setOutputDataState(pRequest,DEVIO_OK,it->second);
				break; //on peut envoyé qu'une seule commande
			}
			else if((dataAddress == ADD_CMD_ABOUT)&&(usByteDownlinkSize == 0))
			{
				ssDownlink << "0102"; // 0x02 = A propos
				usByteDownlinkSize += 2;
				object.sValue.b = FALSE;
				setOutputDataState(pRequest,DEVIO_OK,it->second);
				break; //on peut envoyé qu'une seule commande
			}
			else if((dataAddress == ADD_CMD_DEFAULT_SETTING)&&(usByteDownlinkSize == 0))
			{
				ssDownlink << "0103"; // 0x03 = Paramètres par défaut 
				usByteDownlinkSize += 2;
				object.sValue.b = FALSE;
				setOutputDataState(pRequest,DEVIO_OK,it->second);
				ResetInputDataResponseACW(pRequest,ADD_RESP_DEFAULT_SETTING,-1);
				break; //on peut envoyé qu'une commande
			}
			else if((dataAddress == ADD_CMD_GET_CONFIGURATION)&&(usByteDownlinkSize == 0))
			{
				ssDownlink << "0104"; // 0x04 = Paramètres de la configuration
				usByteDownlinkSize += 2;
				object.sValue.b = FALSE;
				setOutputDataState(pRequest,DEVIO_OK,it->second);
				break; //on peut envoyé qu'une commande
			}
			else if((dataAddress == ADD_CMD_GET_DATE)&&(usByteDownlinkSize == 0))
			{
				ssDownlink << "0108"; // 0x08 = Date/timestamp
				usByteDownlinkSize += 2;
				object.sValue.b = FALSE;
				setOutputDataState(pRequest,DEVIO_OK,it->second);
				break; //on peut envoyé qu'une commande
			}
			else if((dataAddress == ADD_PARAM_KEEPALIVE)
				&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
			{
				// Configuration de la trame de vie 0x03, il faut 2 octets de libre.
				ssDownlink << "03";
				ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) object.sValue.by; 
				usByteDownlinkSize += 2;
				setOutputDataState(pRequest,DEVIO_OK,it->second);
				bParm = true;
				continue;
			}
			else if(((dataAddress == ADD_PARAM_SAMPLES_NBR)|| (dataAddress == ADD_PARAM_HISTORY_DEPTH) || (dataAddress == ADD_PARAM_TRANSMISSION_PERIOD)
				)&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-6))))
			{
				// Configuration des paramètres de la trame(période d’envoi, nombre d’échantillon...)
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				//il faut 6 octets de libre
				ssDownlink << DownlinkEncoderAcwV3FrameParameters(pRequest, usByteDownlinkSize);
				bParm = true;
				continue;
			}

			if(model == MODEL_ACW_V3_MR4 || model == MODEL_ACW_V3_TMxP)
			{
				boost::smatch mr;
				boost::regex reTriggerEdgeTor(ADD_PARAM_TRIGGER_EDGE_TORx_RE);
				boost::regex reDrawResisTor(ADD_PARAM_DRAW_RESISTANCE_TORx_RE);
				boost::regex reInputModeTor(ADD_PARAM_INPUT_MODE_TORx_RE);
				if((boost::regex_match(dataAddress, mr, reTriggerEdgeTor)) || (boost::regex_match(dataAddress, mr, reDrawResisTor)) || (boost::regex_match(dataAddress, mr, reInputModeTor))
					&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
				{
					// Configuration des entrées
					if(object.usState != DEVIO_TEMPORIZE)
						continue;

					int code = atoi(mr.str(1).c_str());
					USHORT usTrigger, usResistance, usInput;
					if (!findAddress(pRequest,(boost::format(ADD_PARAM_TRIGGER_EDGE_TORx) %code).str(),&usTrigger) || !findAddress(pRequest,(boost::format(ADD_PARAM_DRAW_RESISTANCE_TORx) %code).str(),&usResistance) ||
						!findAddress(pRequest,(boost::format(ADD_PARAM_INPUT_MODE_TORx) %code).str(),&usInput))
						continue;

					//il faut 2 octets de libre	
					if(code == 1) ssDownlink << ((model == MODEL_ACW_V3_MR4 )? "16":"1B");
					else if(code == 2 && (model == MODEL_ACW_V3_MR4 )) ssDownlink << "17";
					else if(code == 3 && (model == MODEL_ACW_V3_MR4 )) ssDownlink << "18";
					else if(code == 4 && (model == MODEL_ACW_V3_MR4 )) ssDownlink << "19";

					ssDownlink << DownlinkEncoderAcwV3InputConfiguration(pRequest, usTrigger, usResistance, usInput);
					usByteDownlinkSize += 2;
					bParm = true;
					continue;
				}
				else if((dataAddress == ADD_PARAM_ANTI_REBOUND)
					&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
				{
					// Configuration de l’anti-rebond
					//il faut 2 octets de libre, valeur octet 2 comprise entre 0x0A et 0xFF
					ssDownlink << ((model == MODEL_ACW_V3_MR4 )? "1A":"1C");
					ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) object.sValue.by; 
					usByteDownlinkSize += 2;
					setOutputDataState(pRequest,DEVIO_OK,it->second);
					bParm = true;
					continue;
				}
			}

			if(model == MODEL_ACW_V3_MR4)
			{
				// Configuration du seuil des compteurs
				boost::smatch mr;
				boost::regex reIdx(ADD_PARAM_THRESHOLD_IDXx_RE);
				boost::regex reActivateThre(ADD_PARAM_ACTIVATE_THRESHOLD_IDXx_RE);
				if ((boost::regex_match(dataAddress, mr, reIdx) || (boost::regex_match(dataAddress , mr, reActivateThre))
					)&&(!sigfox || (sigfox && (usByteDownlinkSize == 0))))
				{
					if(object.usState != DEVIO_TEMPORIZE)
						continue;

					int code = atoi(mr.str(1).c_str());
					USHORT usIDX, usActivateThreshold;
					if (!findAddress(pRequest,(boost::format(ADD_PARAM_THRESHOLD_IDXx) %code).str(),&usIDX) || !findAddress(pRequest,(boost::format(ADD_PARAM_ACTIVATE_THRESHOLD_IDXx) %code).str(),&usActivateThreshold))
						continue;

					//il faut 8 octets de libre
					ssDownlink << DownlinkEncoderAcwV3CountersThreshold(pRequest, code, usIDX, usActivateThreshold, usByteDownlinkSize);
					bParm = true;
					if(sigfox) break;
					continue;
				}
			}

			if(model == MODEL_ACW_V3_THAQ)
			{
				if(((dataAddress == ADD_PARAM_ENABLE_TEMP_HR) || (dataAddress == ADD_PARAM_ENABLE_VOC) || (dataAddress == ADD_PARAM_ENABLE_CO2)
					)&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
				{
					// Activation des capteurs
					if(object.usState != DEVIO_TEMPORIZE)
						continue;

					ssDownlink << DownlinkEncoderAcwV3THAQSensor(pRequest, usByteDownlinkSize);
					bParm = true;
				}
				else if(((dataAddress == ADD_PARAM_TEMP_LOWTHRESHOLD) || (dataAddress == ADD_PARAM_TEMP_HIGHTHRESHOLD) || (dataAddress == ADD_PARAM_TEMP_HYSTERESIS)
					|| (dataAddress == ADD_PARAM_TEMP_TRIGGER_DURATION) || (dataAddress == ADD_PARAM_TEMP_TXTHRESHOLD)
					)&& !sigfox)
				{
					// Configuration des seuils
					if(object.usState != DEVIO_TEMPORIZE)
						continue;

					USHORT usLow, usHight, usHys, usTrigger, usTX;
					if (!findAddress(pRequest,ADD_PARAM_TEMP_LOWTHRESHOLD,&usLow) || !findAddress(pRequest,ADD_PARAM_TEMP_HIGHTHRESHOLD,&usHight) ||
						!findAddress(pRequest,ADD_PARAM_TEMP_HYSTERESIS,&usHys) || !findAddress(pRequest,ADD_PARAM_TEMP_TRIGGER_DURATION,&usTrigger) ||
						!findAddress(pRequest,ADD_PARAM_TEMP_TXTHRESHOLD,&usTX))
						continue;

					// seuil température
					ssDownlink << "D60900";
					ssDownlink << DownlinkEncoderAcwV3THAQThreshold(pRequest, usLow, usHight, usHys,usTrigger, usTX, 100);
					usByteDownlinkSize += 11;
					bParm = true;
				}
				else if(((dataAddress == ADD_PARAM_HR_LOWTHRESHOLD) || (dataAddress == ADD_PARAM_HR_HIGHTHRESHOLD) || (dataAddress == ADD_PARAM_HR_HYSTERESIS)
					|| (dataAddress == ADD_PARAM_HR_TRIGGER_DURATION) || (dataAddress == ADD_PARAM_HR_TXTHRESHOLD)
					)&& !sigfox)
				{
					// Configuration des seuils
					if(object.usState != DEVIO_TEMPORIZE)
						continue;

					USHORT usLow, usHight, usHys, usTrigger, usTX;
					if (!findAddress(pRequest,ADD_PARAM_HR_LOWTHRESHOLD,&usLow) || !findAddress(pRequest,ADD_PARAM_HR_HIGHTHRESHOLD,&usHight) ||
						!findAddress(pRequest,ADD_PARAM_HR_HYSTERESIS,&usHys) || !findAddress(pRequest,ADD_PARAM_HR_TRIGGER_DURATION,&usTrigger) ||
						!findAddress(pRequest,ADD_PARAM_HR_TXTHRESHOLD,&usTX))
						continue;

					// seuil humidité
					ssDownlink << "D70900";
					ssDownlink << DownlinkEncoderAcwV3THAQThreshold(pRequest, usLow, usHight, usHys,usTrigger, usTX, 100);
					usByteDownlinkSize += 11;
					bParm = true;
				}
				else if(((dataAddress == ADD_PARAM_VOC_LOWTHRESHOLD) || (dataAddress == ADD_PARAM_VOC_HIGHTHRESHOLD) || (dataAddress == ADD_PARAM_VOC_HYSTERESIS)
					|| (dataAddress == ADD_PARAM_VOC_TRIGGER_DURATION) || (dataAddress == ADD_PARAM_VOC_TXTHRESHOLD)
					)&& !sigfox)
				{
					// Configuration des seuils
					if(object.usState != DEVIO_TEMPORIZE)
						continue;

					USHORT usLow, usHight, usHys, usTrigger, usTX;
					if (!findAddress(pRequest,ADD_PARAM_VOC_LOWTHRESHOLD,&usLow) || !findAddress(pRequest,ADD_PARAM_VOC_HIGHTHRESHOLD,&usHight) ||
						!findAddress(pRequest,ADD_PARAM_VOC_HYSTERESIS,&usHys) || !findAddress(pRequest,ADD_PARAM_VOC_TRIGGER_DURATION,&usTrigger) ||
						!findAddress(pRequest,ADD_PARAM_VOC_TXTHRESHOLD,&usTX))
						continue;

					// seuil COV
					ssDownlink << "DA0900";
					ssDownlink << DownlinkEncoderAcwV3THAQThreshold(pRequest, usLow, usHight, usHys,usTrigger, usTX);
					usByteDownlinkSize += 11;
					bParm = true;
				}
				else if(((dataAddress == ADD_PARAM_CO2_LOWTHRESHOLD) || (dataAddress == ADD_PARAM_CO2_HIGHTHRESHOLD) || (dataAddress == ADD_PARAM_CO2_HYSTERESIS)
					|| (dataAddress == ADD_PARAM_CO2_TRIGGER_DURATION) || (dataAddress == ADD_PARAM_CO2_TXTHRESHOLD)
					)&& !sigfox)
				{
					// Configuration des seuils
					if(object.usState != DEVIO_TEMPORIZE)
						continue;

					USHORT usLow, usHight, usHys, usTrigger, usTX;
					if (!findAddress(pRequest,ADD_PARAM_CO2_LOWTHRESHOLD,&usLow) || !findAddress(pRequest,ADD_PARAM_CO2_HIGHTHRESHOLD,&usHight) ||
						!findAddress(pRequest,ADD_PARAM_CO2_HYSTERESIS,&usHys) || !findAddress(pRequest,ADD_PARAM_CO2_TRIGGER_DURATION,&usTrigger) ||
						!findAddress(pRequest,ADD_PARAM_CO2_TXTHRESHOLD,&usTX))
						continue;

					// seuil CO2
					ssDownlink << "DE0900";
					ssDownlink << DownlinkEncoderAcwV3THAQThreshold(pRequest, usLow, usHight, usHys,usTrigger, usTX);
					usByteDownlinkSize += 11;
					bParm = true;
				}
				else if((dataAddress == ADD_PARAM_TEMP_OFFSET)
					&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-3))))
				{
					// Configuration de la compensation sur la Température - Offset
					// il faut 3 octets de libre, ajout ou soustraction d’une valeur donnée à la température mesurée par le capteur(comprise entre 10000 et -10000)
					ssDownlink << "58";
					ssDownlink << decodeDataBA(USHORT(object.sValue.f * 100));
					usByteDownlinkSize += 3;
					setOutputDataState(pRequest,DEVIO_OK,it->second);
					bParm = true;
				}
				else if((dataAddress == ADD_PARAM_TEMP_COEFF)
					&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-3))))
				{
					// Configuration de la compensation sur la Température - Coefficient
					// il faut 3 octets de libre, multiplication d’une valeur donnée à la température mesurée par le capteur(comprise entre 0 et 10000)
					ssDownlink << "59";
					ssDownlink << decodeDataBA(USHORT(object.sValue.f * 1000));
					usByteDownlinkSize += 3;
					setOutputDataState(pRequest,DEVIO_OK,it->second);
					bParm = true;
				}
				else if((dataAddress == ADD_PARAM_AIR_QUALITY)
					&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
				{
					// Configuration de l’indicateur de qualité d’air
					// il faut 2 octets de libre, valeur octet 2 : « 1 » (indicateur activé) ou « 0 » (indicateur désactivé)
					ssDownlink << "1C";
					ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) object.sValue.b;
					usByteDownlinkSize += 2;
					setOutputDataState(pRequest,DEVIO_OK,it->second);
					bParm = true;
				}
				else if((dataAddress == ADD_PARAM_CO2_ALTITUDE)
					&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-3))))
				{
					// Configuration de l’altitude (compensation du capteur CO2)
					// il faut 3 octets de libre, valeur octet 2&3 : valeur d’altitude (en mètres).
					ssDownlink << "5D";
					ssDownlink << decodeDataBA(object.sValue.us);
					usByteDownlinkSize += 3;
					setOutputDataState(pRequest,DEVIO_OK,it->second);
					bParm = true;
				}
				else if(((dataAddress == ADD_PARAM_LED_GY_THRESHOLD) || (dataAddress == ADD_PARAM_LED_YO_THRESHOLD) || (dataAddress == ADD_PARAM_LED_OR_THRESHOLD)
					) &&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-5))))
				{
					// Configuration des seuils de l’indicateur LED
					if(object.usState != DEVIO_TEMPORIZE)
						continue;

					// il faut 5 octets de libre, configuration des seuils de l’indicateur LED
					USHORT usLedGY, usLedYO, usLedOR;
					if (!findAddress(pRequest,ADD_PARAM_LED_GY_THRESHOLD,&usLedGY) || !findAddress(pRequest,ADD_PARAM_LED_YO_THRESHOLD,&usLedYO) ||
						!findAddress(pRequest,ADD_PARAM_LED_OR_THRESHOLD,&usLedOR))
						continue;

					ssDownlink << "9F";
					ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) (pRequest->sObject[usLedGY].sValue.us / 10);
					ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) (pRequest->sObject[usLedYO].sValue.us / 10);
					ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) (pRequest->sObject[usLedOR].sValue.us / 10);		
					ssDownlink << "00";

					setOutputDataState(pRequest,DEVIO_OK,usLedGY);
					setOutputDataState(pRequest,DEVIO_OK,usLedYO);
					setOutputDataState(pRequest,DEVIO_OK,usLedOR);
					usByteDownlinkSize += 5;
					bParm = true;
				}
				else if(((dataAddress == ADD_PARAM_START_NIGHT_MODE) || (dataAddress == ADD_PARAM_END_NIGHT_MODE) || (dataAddress == ADD_PARAM_ENABLE_NIGHT_MODE)
					)&&(!sigfox || (sigfox && (usByteDownlinkSize == 0))))
				{
					// Configuration du mode nuit
					if(object.usState != DEVIO_TEMPORIZE) 
						continue;

					// il faut 8 octets de libre, configuration du mode nuit
					USHORT usStart, usEnd, usEnable;
					if (!findAddress(pRequest,ADD_PARAM_START_NIGHT_MODE,&usStart) || !findAddress(pRequest,ADD_PARAM_END_NIGHT_MODE,&usEnd) ||
						!findAddress(pRequest,ADD_PARAM_ENABLE_NIGHT_MODE,&usEnable))
						continue;

					// valeur fixe pour la configuration du mode nuit
					ssDownlink << "E00600"; 
					// Octet 4 => 0x20 / Octet 5 => 0x45 pour l’heure de départ 20h45
					ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) (pRequest->sObject[usStart].sValue.us/60);
					ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) (pRequest->sObject[usStart].sValue.us%60);
					// Octet 6 => 0x06 / Octet 7 => 0x15 pour l’heure de fin  6h15
					ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) (pRequest->sObject[usEnd].sValue.us/60);
					ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) (pRequest->sObject[usEnd].sValue.us%60);
					// 0x00 pour désactiver le mode nuit ou 0xFF pour activer le mode nuit
					ssDownlink << (pRequest->sObject[usEnable].sValue.b == 1 ? "FF":"00");

					setOutputDataState(pRequest,DEVIO_OK,usStart);
					setOutputDataState(pRequest,DEVIO_OK,usEnd);
					setOutputDataState(pRequest,DEVIO_OK,usEnable);
					usByteDownlinkSize += 8;
					bParm = true;
					if(sigfox) break;
				}
			}

			if(model == MODEL_ACW_V3_TMxP)
			{	
				if((dataAddress == ADD_PARAM_ENABLED_PROBES)
					&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
				{
					// Nombre de sondes
					// il faut 2 octets de libre, 
					// 0x00 = aucune sonde activée, 0x01 = seulement sonde 1 activé, 0x10 = seulement sonde 2 activée, 0x11 = les deux sondes sont activées
					ssDownlink << "17";
					ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) object.sValue.by; 
					usByteDownlinkSize += 2;
					setOutputDataState(pRequest,DEVIO_OK,it->second);
					bParm = true;
				}
				else if(((dataAddress == ADD_PARAM_PROBE_TYPE) || (dataAddress == ADD_PARAM_PROBE2_TYPE))
					&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
				{
					// Type de sondes
					if(object.usState != DEVIO_TEMPORIZE)
						continue;

					// il faut 2 octets de libre, 
					// 0xYZ : le champ Z correspond à la sonde 1 et le champ Y à la sonde 2(1 => sonde PT100 2=> sonde PT1000)
					USHORT usType, usType2;
					if (!findAddress(pRequest,ADD_PARAM_PROBE_TYPE,&usType) || !findAddress(pRequest,ADD_PARAM_PROBE2_TYPE,&usType2))
						continue;

					ssDownlink << "18";
					ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) ((pRequest->sObject[usType].sValue.by & 0x0F) +
						((pRequest->sObject[usType2].sValue.by & 0x0F) << 4));
					usByteDownlinkSize += 2;
					setOutputDataState(pRequest,DEVIO_OK,usType);
					setOutputDataState(pRequest,DEVIO_OK,usType2);
					bParm = true;
				}
				else if(((dataAddress == ADD_PARAM_TEMP_LOWTHRESHOLD) || (dataAddress == ADD_PARAM_TEMP_HIGHTHRESHOLD) || (dataAddress == ADD_PARAM_TEMP_HYSTERESIS)
					|| (dataAddress == ADD_PARAM_TEMP_TRIGGER_DURATION)
					)&& !sigfox)
				{
					// Configuration des seuils - seuil sonde 1
					if(object.usState != DEVIO_TEMPORIZE)
						continue;

					USHORT usLow, usHight, usHys, usTrigger;
					if (!findAddress(pRequest,ADD_PARAM_TEMP_LOWTHRESHOLD,&usLow) || !findAddress(pRequest,ADD_PARAM_TEMP_HIGHTHRESHOLD,&usHight) ||
						!findAddress(pRequest,ADD_PARAM_TEMP_HYSTERESIS,&usHys) || !findAddress(pRequest,ADD_PARAM_TEMP_TRIGGER_DURATION,&usTrigger))
						continue;

					// seuil sonde 1
					ssDownlink << "D50800";
					ssDownlink << DownlinkEncoderAcwV3TMxPThreshold(pRequest, usLow, usHight, usHys, usTrigger, 100);
					usByteDownlinkSize += 10;
					bParm = true;
				}
				else if(((dataAddress == ADD_PARAM_TEMP2_LOWTHRESHOLD) || (dataAddress == ADD_PARAM_TEMP2_HIGHTHRESHOLD) || (dataAddress == ADD_PARAM_TEMP2_HYSTERESIS)
					|| (dataAddress == ADD_PARAM_TEMP2_TRIGGER_DURATION)
					)&& !sigfox)
				{
					// Configuration des seuils - seuil sonde 2
					if(object.usState != DEVIO_TEMPORIZE)
						continue;

					USHORT usLow, usHight, usHys, usTrigger;
					if (!findAddress(pRequest,ADD_PARAM_TEMP2_LOWTHRESHOLD,&usLow) || !findAddress(pRequest,ADD_PARAM_TEMP2_HIGHTHRESHOLD,&usHight) ||
						!findAddress(pRequest,ADD_PARAM_TEMP2_HYSTERESIS,&usHys) || !findAddress(pRequest,ADD_PARAM_TEMP2_TRIGGER_DURATION,&usTrigger))
						continue;

					// seuil sonde 2
					ssDownlink << "D60800";
					ssDownlink << DownlinkEncoderAcwV3TMxPThreshold(pRequest, usLow, usHight, usHys, usTrigger, 100);
					usByteDownlinkSize += 10;
					bParm = true;
				}
			}
		}

		if(usByteDownlinkSize == 0)
			return "";
		else if (sigfox)
		{
			while(usByteDownlinkSize < 8)
			{
				ssDownlink << "00";
				usByteDownlinkSize++;
			}
		}

		ResetInputDataResponseACW(pRequest,ADD_WRONG_FRAME, 0);
		// Réponse aux trames de configurations -> ADD_RESPONSE_PARAM
		if(bParm) ResetInputDataResponseACW(pRequest,ADD_RESPONSE_PARAM,-1);
		return ssDownlink.str();
	}

	std::string DownlinkEncoderAdeunisNew(std::string Updata, PDEVIO_SRV_READWRITE pRequest, std::string model, bool write, bool sigfox, bool dataAddressManager)
	{
		std::multimap<DevIOTime,USHORT> commandOrders;
		for (USHORT usCmp = 0; usCmp < pRequest->usNumberOfData; ++usCmp)
		{
			if (pRequest->sObject[usCmp].usState == DEVIO_TEMPORIZE)
				commandOrders.insert(std::make_pair(pRequest->sObject[usCmp].sTime, usCmp));
		}
		if (commandOrders.empty())
			return "";

		std::ostringstream ossDownlink;
		size_t cnt = 0;
		for (auto it = commandOrders.begin(); it != commandOrders.end(); ++it)
		{
			DevIOTime now = DevIOTime::now();
			DEVIO_SRV_OBJECT& object = pRequest->sObject[it->second];

			std::string dataAddr((PSZ)object.aucAddress);
			if(dataAddressManager)
			{
				size_t found = dataAddr.find(ADD_RESS_SEPARATOR);
				if( found != std::string::npos )
					dataAddr = dataAddr.substr(found+1);
			}

			boost::regex reReg("(?:[0-9a-fA-F]*_)?S3([0-9][0-9])");
			boost::smatch what;
			if (boost::regex_match(dataAddr, what, reReg))
			{
				if (cnt == 0)
				{
					ossDownlink << "41";
					++cnt;
				}

				size_t needed = 1;
				if (object.usType == DEVIO_DATA_BYTE)
					needed += 1;
				else if (object.usType == DEVIO_DATA_USHORT)
					needed += 2;
				else if (object.usType == DEVIO_DATA_UINT)
					needed += 4;
				else
					continue;

				if (sigfox && cnt + needed > 8)
					break;

				ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)atoi(what.str(1).c_str());
				if (object.usType == DEVIO_DATA_BYTE)
					ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)object.sValue.by;
				else if (object.usType == DEVIO_DATA_USHORT)
					ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (unsigned int)object.sValue.us;
				else if (object.usType == DEVIO_DATA_UINT)
					ossDownlink << std::hex << std::setfill('0') << std::setw(8) << (unsigned int)object.sValue.ui;

				object.usState = DEVIO_OK;
				cnt += needed;
			}
			else if (dataAddr == ADD_SEND_COMMAND)
			{
				object.usState = DEVIO_OK;
			}
		}

		if (cnt == 1)
			return "";
		else if (sigfox)
		{
			for (int i = cnt; i < 8; ++i)
			{
				if (i == cnt)
					ossDownlink << "ff";
				else
					ossDownlink << "00";
			}
		}

		return ossDownlink.str();
	}

	std::string DownlinkEncoderAdeunisModbus(std::string Updata, PDEVIO_SRV_READWRITE pRequest, std::string model, bool write, bool sigfox, bool dataAddressManager)
	{
		std::multimap<DevIOTime,USHORT> commandOrders;
		for (USHORT usCmp = 0; usCmp < pRequest->usNumberOfData; ++usCmp)
		{
			if (pRequest->sObject[usCmp].usState == DEVIO_TEMPORIZE)
			{
				std::string dataAddr((PSZ)pRequest->sObject[usCmp].aucAddress);
				if (dataAddr == ADD_SEND_COMMAND)
					pRequest->sObject[usCmp].usState = DEVIO_OK;
				else
					commandOrders.insert(std::make_pair(pRequest->sObject[usCmp].sTime, usCmp));
			}
		}
		if (commandOrders.empty())
			return "";

		std::ostringstream ossDownlink;
		size_t cnt = 0;
		for (auto it = commandOrders.begin(); it != commandOrders.end(); ++it)
		{
			DevIOTime now = DevIOTime::now();
			DEVIO_SRV_OBJECT& object = pRequest->sObject[it->second];

			std::string dataAddr((PSZ)object.aucAddress);
			if(dataAddressManager)
			{
				size_t found = dataAddr.find(ADD_RESS_SEPARATOR);
				if( found != std::string::npos )
					dataAddr = dataAddr.substr(found+1);
			}

			boost::regex reReg300("(?:[0-9a-fA-F]*_)?S3([0-9][0-9])");
			boost::regex reReg("(?:[0-9a-fA-F]*_)?S([0-9]*)");
			boost::regex reRegModbusRead("(?:[0-9a-fA-F]*_)?(H|I)([0-9]*)/([0-9]*)/([0-9]*)");
			boost::smatch what;
			if (boost::regex_match(dataAddr, what, reReg) || boost::regex_match(dataAddr, what, reReg300))
			{
				if (cnt == 0)
				{
					ossDownlink << "41";
					++cnt;
				}

				size_t needed = 1;
				if (object.usType == DEVIO_DATA_BYTE)
					needed += 1;
				else if (object.usType == DEVIO_DATA_USHORT)
					needed += 2;
				else if (object.usType == DEVIO_DATA_UINT)
					needed += 4;
				else
					continue;

				if (sigfox && cnt + needed > 8)
					break;

				ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)atoi(what.str(1).c_str());
				if (object.usType == DEVIO_DATA_BYTE)
					ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)object.sValue.by;
				else if (object.usType == DEVIO_DATA_USHORT)
					ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (unsigned int)object.sValue.us;
				else if (object.usType == DEVIO_DATA_UINT)
					ossDownlink << std::hex << std::setfill('0') << std::setw(8) << (unsigned int)object.sValue.ui;

				object.usState = DEVIO_OK;
				cnt += needed;
			}
			else if (boost::regex_match(dataAddr, what, reRegModbusRead) && ossDownlink.str().empty())
			{
				ossDownlink << "05";
				ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)atoi(what.str(2).c_str());
				ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((what.str(1) == "H")? "00":"01");
				ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (unsigned int)atoi(what.str(3).c_str());
				ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)atoi(what.str(4).c_str());

				object.usState = DEVIO_OK;
				cnt += 6;
				break;
			}
		}

		if (cnt == 1)
			return "";
		else if (sigfox)
		{
			for (int i = cnt; i < 8; ++i)
			{
				if (i == cnt)
					ossDownlink << "ff";
				else
					ossDownlink << "00";
			}
		}
		return ossDownlink.str();
	}

	std::string DownlinkEncoderAdeunisModbusWrite(std::string Updata, PDEVIO_SRV_READWRITE pRequest, std::string model, bool write, bool sigfox, bool dataAddressManager, USHORT firstRegister, USHORT slaveAddress)
	{
		std::multimap<DevIOTime,USHORT> commandOrders;
		std::list<USHORT> modbusRegisters;
		for (USHORT usCmp = 0; usCmp < pRequest->usNumberOfData; ++usCmp)
		{
			if (pRequest->sObject[usCmp].usState == DEVIO_TEMPORIZE)
			{
				std::string dataAddr((PSZ)pRequest->sObject[usCmp].aucAddress);
				boost::regex reReg300("(?:[0-9a-fA-F]*_)?S3([0-9][0-9])");
				boost::regex reReg("(?:[0-9a-fA-F]*_)?S([0-9]*)");
				boost::smatch what;
				if (boost::regex_match(dataAddr, what, reReg300) || boost::regex_match(dataAddr, what, reReg))
					modbusRegisters.push_back((unsigned short)atoi(what.str(1).c_str()));

				if (dataAddr == ADD_SEND_COMMAND)
					pRequest->sObject[usCmp].usState = DEVIO_OK;
				else
					commandOrders.insert(std::make_pair(pRequest->sObject[usCmp].sTime, usCmp));
			}
		}
		if (commandOrders.empty())
			return "";

		std::ostringstream ossDownlink;
		size_t cnt = 5;
		USHORT modbusRegister = firstRegister; // initialisé l'adresse du premier registre à écrire.
		USHORT modbusNumberRegister = 0; // initialisé le nombre de registres à écrire.
		auto it = commandOrders.begin();
		while(it != commandOrders.cend())
		{
			DevIOTime now = DevIOTime::now();
			DEVIO_SRV_OBJECT& object = pRequest->sObject[it->second];

			std::string dataAddr((PSZ)object.aucAddress);
			if(dataAddressManager)
			{
				size_t found = dataAddr.find(ADD_RESS_SEPARATOR);
				if( found != std::string::npos )
					dataAddr = dataAddr.substr(found+1);
			}

			boost::regex reReg300("(?:[0-9a-fA-F]*_)?S3([0-9][0-9])");
			boost::regex reReg("(?:[0-9a-fA-F]*_)?S([0-9]*)");
			boost::smatch what;
			if (boost::regex_match(dataAddr, what, reReg300) || boost::regex_match(dataAddr, what, reReg))
			{
				if(modbusRegister != (unsigned short)atoi(what.str(1).c_str()))
				{
					std::list<USHORT>::iterator it1 = std::find(modbusRegisters.begin(), modbusRegisters.end(), modbusRegister);
					if(it1 == modbusRegisters.end())
						break;

					++it;
					continue; 
				}
					
				size_t needed = 1;
				if (object.usType == DEVIO_DATA_BYTE)
					needed += 1;
				else if (object.usType == DEVIO_DATA_USHORT)
					needed += 2;
				else if (object.usType == DEVIO_DATA_UINT)
					needed += 4;
				else
				{
					it = commandOrders.erase(it);
					continue;
				}

				if (sigfox && cnt + needed > 8)
					break;

				if (object.usType == DEVIO_DATA_BYTE)
					ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)object.sValue.by;
				else if (object.usType == DEVIO_DATA_USHORT)
					ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (unsigned int)object.sValue.us;
				else if (object.usType == DEVIO_DATA_UINT)
					ossDownlink << std::hex << std::setfill('0') << std::setw(8) << (unsigned int)object.sValue.ui;

				object.usState = DEVIO_OK;
				it = commandOrders.erase(it);

				modbusRegister += 1;
				modbusNumberRegister +=1;
				cnt += needed;
			}
		}

		if (cnt == 5)
			return "";

		std::ostringstream modbusWriteDownlink;
		modbusWriteDownlink << "08";
		modbusWriteDownlink << std::hex << std::setfill('0') << std::setw(2) << (unsigned int) slaveAddress;
		modbusWriteDownlink << std::hex << std::setfill('0') << std::setw(4) << (unsigned int) firstRegister;
		modbusWriteDownlink << std::hex << std::setfill('0') << std::setw(2) << (unsigned int) modbusNumberRegister;
		modbusWriteDownlink << ossDownlink.str();

		if (sigfox)
		{
			for (int i = cnt; i < 8; ++i)
			{
				if (i == cnt)
					modbusWriteDownlink << "ff";
				else
					modbusWriteDownlink << "00";
			}
		}
		return modbusWriteDownlink.str();
	}

	std::string DownlinkEncoderNexelec(std::string Updata, PDEVIO_SRV_READWRITE pRequest, std::string model, bool write, bool sigfox, bool dataAddressManager, int& port)
	{
		port = 56;
		std::multimap<BYTE, USHORT> commandOrders;
		std::map<std::string, USHORT> commandBytes;
		for (USHORT usCmp = 0; usCmp < pRequest->usNumberOfData; ++usCmp)
		{
			DEVIO_SRV_OBJECT& object = pRequest->sObject[usCmp];
			if (object.usState == DEVIO_TEMPORIZE)
			{
				std::string dataAddress((PSZ)object.aucAddress);
				if(dataAddressManager)
				{
					size_t found = dataAddress.find(ADD_RESS_SEPARATOR);
					if( found != std::string::npos )
						dataAddress = dataAddress.substr(found+1);
				}

				boost::regex numeric("[0-9]+");
				boost::regex re(ADD_NEXELEC_ID_x_y_RE);
				boost::smatch what;

				if (boost::regex_match(dataAddress, numeric))
					commandOrders.insert(std::make_pair((unsigned int)atoi(dataAddress.c_str()), usCmp));
				else if(boost::regex_match(dataAddress, what, re))
					commandBytes.insert(std::make_pair(dataAddress, usCmp));
				else if(dataAddress == ADD_SEND_COMMAND)
					setOutputDataState(pRequest, DEVIO_OK, usCmp);
				else
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoderNexelec: incorrect data address(%s)") %dataAddress;
			}
		}
		if (commandOrders.empty() && commandBytes.empty())
			return "";

		size_t cnt = 1; // header
		bool pending = false; // no pending message on the server
		std::ostringstream oss;

		for (auto it = commandOrders.begin(); it != commandOrders.end(); ++it)
		{
			DEVIO_SRV_OBJECT& object = pRequest->sObject[it->second];
			std::string dataAddress((PSZ)object.aucAddress);
			if(dataAddressManager)
			{
				size_t found = dataAddress.find(ADD_RESS_SEPARATOR);
				if( found != std::string::npos )
					dataAddress = dataAddress.substr(found+1);
			}
		
			if(dataAddress == ADD_NEXELEC_ID_22)
				continue;

			size_t needed = 1; // ID
			if (object.usType == DEVIO_DATA_BYTE || object.usType == DEVIO_DATA_BOOL)
				needed += 1;
			else if (object.usType == DEVIO_DATA_FLOAT)
				needed += 2;
			else
				continue;

			if(sigfox && cnt + needed > 8)
			{
				pending = true;
				break;
			}

			oss << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)it->first;
			// ADD_NEXELEC_ID_3(LED enable), ADD_NEXELEC_ID_4(Button enable), ADD_NEXELEC_ID_5(Real Time Value enable), ADD_NEXELEC_ID_6(Datalog enable), 
			// ADD_NEXELEC_ID_7(Temperature Alert enable), ADD_NEXELEC_ID_8(Keepalive enable), ADD_NEXELEC_ID_9(Datalog decimation factor)
			if (object.usType == DEVIO_DATA_BOOL)
				oss << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)object.sValue.b;
			// ADD_NEXELEC_ID_11(Datalog decimation factor)
			else if (object.usType == DEVIO_DATA_BYTE)
				oss << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)object.sValue.by;
			else if (object.usType == DEVIO_DATA_FLOAT)
			{
				oss << std::hex << std::setfill('0');
				if(dataAddress == ADD_NEXELEC_ID_12 || dataAddress == ADD_NEXELEC_ID_13) // Temperature alert: Threshold - step = 0.1°C 
					oss << std::setw(4) << unsigned int(object.sValue.f*10);
				else if(dataAddress == ADD_NEXELEC_ID_14) // Temperature Delta - step = 0.1°C 
					oss << std::setw(2) << unsigned int(object.sValue.f*10);
				else if(dataAddress == ADD_NEXELEC_ID_15) // Humidity Delta - step = 0.5%RH
					oss << std::setw(2) << unsigned int(object.sValue.f*10/5);
				else if(dataAddress == ADD_NEXELEC_ID_16) // CO2 Delta  - step = 20ppm
					oss << std::setw(2) << unsigned int(object.sValue.f/20);
				else
					oss << std::setw(2) << unsigned int(object.sValue.f);
			}
			setOutputDataState(pRequest, DEVIO_OK, it->second);
			cnt += needed;
		}
		// Smart Period n°1 config
		if (!pending && commandBytes.count((boost::format(ADD_NEXELEC_ID_x_y) %20 %0).str()) != 0 && commandBytes.count((boost::format(ADD_NEXELEC_ID_x_y) %20 %1).str()) != 0 
			&& commandBytes.count((boost::format(ADD_NEXELEC_ID_x_y) %20 %2).str()) != 0)
		{
			size_t needed = 4; // ID & Value
			if(sigfox && cnt + needed > 8)
				pending = true;
			else
			{
				oss << std::hex << std::setfill('0') << std::setw(2) << 20;
				for (USHORT ucmp =0; ucmp < 3; ucmp ++)
				{
					std::string address = (boost::format(ADD_NEXELEC_ID_x_y) %20 %ucmp).str();
					byte value = pRequest->sObject[commandBytes[address]].sValue.by;
					oss << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)value;
					setOutputDataState(pRequest, DEVIO_OK, commandBytes[address]);
				}
				cnt += needed;
			}
		}
		// Smart Period n°2 config
		if (!pending && commandBytes.count((boost::format(ADD_NEXELEC_ID_x_y) %21 %0).str()) != 0 && commandBytes.count((boost::format(ADD_NEXELEC_ID_x_y) %21 %1).str()) != 0 
			&& commandBytes.count((boost::format(ADD_NEXELEC_ID_x_y) %21 %2).str()) != 0)
		{
			size_t needed = 4; // ID & Value
			if(sigfox && cnt + needed > 8)
				pending = true;
			else
			{
				oss << std::hex << std::setfill('0') << std::setw(2) << 21;
				for (USHORT ucmp = 0; ucmp < 3; ucmp ++)
				{
					std::string address = (boost::format(ADD_NEXELEC_ID_x_y) %21 %ucmp).str();
					byte value = pRequest->sObject[commandBytes[address]].sValue.by;
					oss << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)value;
					setOutputDataState(pRequest, DEVIO_OK, commandBytes[address]);
				}
				cnt += needed;
			}
		}
		// Altitude (used for CO2 level correction) - ADD_NEXELEC_ID_22
		auto it = commandOrders.find(22);
		if (!pending && it != commandOrders.end())
		{
			size_t needed = 2; // ID & Value
			if(sigfox && cnt + needed > 8)
				pending = true;
			else
			{
				DEVIO_SRV_OBJECT& object = pRequest->sObject[it->second];
				oss << std::hex << std::setfill('0') << std::setw(2) << (unsigned int) it->first;
				oss << std::hex << std::setfill('0') << std::setw(2) << unsigned int(object.sValue.f/4); // Altitude - step = 4m
				setOutputDataState(pRequest, DEVIO_OK, it->second);	
				cnt += needed;
			}
		}
		// RTC configuration (product will reboot after configuration)
		if (!pending && commandBytes.count((boost::format(ADD_NEXELEC_ID_x_y) %23 %0).str()) != 0 && commandBytes.count((boost::format(ADD_NEXELEC_ID_x_y) %23 %1).str()) != 0 && commandBytes.count((boost::format(ADD_NEXELEC_ID_x_y) %23 %2).str()) != 0
			&& commandBytes.count((boost::format(ADD_NEXELEC_ID_x_y) %23 %3).str()) != 0 && commandBytes.count((boost::format(ADD_NEXELEC_ID_x_y) %23 %4).str()) != 0 && commandBytes.count((boost::format(ADD_NEXELEC_ID_x_y) %23 %5).str()) != 0)
		{
			size_t needed = 7; // ID & Value
			if(sigfox && cnt + needed > 8)
				pending = true;
			else
			{
				oss << std::hex << std::setfill('0') << std::setw(2) << 23;
				for (USHORT ucmp = 0; ucmp < 6; ucmp ++)
				{
					std::string address = (boost::format(ADD_NEXELEC_ID_x_y) %23 %ucmp).str();
					byte value = pRequest->sObject[commandBytes[address]].sValue.by;
					oss << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)value;
					setOutputDataState(pRequest, DEVIO_OK, commandBytes[address]);
				}
				cnt += needed;
			}
		}

		if (cnt == 1)
			return "";

		std::ostringstream ossDownlink;
		std::string header = pending ? "56":"55";
		ossDownlink << header << oss.str();

		if (sigfox)
		{
			for (int i = cnt; i < 8; ++i)
				ossDownlink << "00";
		}
		return ossDownlink.str();
	}
	
	std::string DownlinkEncoderAtmoNexelec(std::string Updata, PDEVIO_SRV_READWRITE pRequest, int& port)
	{
		port = 56;
		std::ostringstream ossDownlink;
		ossDownlink << "55";
		bool Datas = false;

		USHORT usIndexGetConfiguration;

		if (findAddress(pRequest, ADD_NEXELEC_CMD_GET_CONFIGURATION, &usIndexGetConfiguration))
		{
			if ((pRequest->sObject[usIndexGetConfiguration].usState == DEVIO_TEMPORIZE))
			{
				Datas = true;
				ossDownlink << "01";
				pRequest->sObject[usIndexGetConfiguration].sValue.b = FALSE;
				setOutputDataState(pRequest, DEVIO_OK, usIndexGetConfiguration);
				return ossDownlink.str();
			}
		}
		USHORT usIndex;
		if (findAddress(pRequest, ADD_NEXELEC_CMD_LED, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE))
		{
			Datas = true;
			ossDownlink << "03";
			if(pRequest->sObject[usIndex].sValue.b)
				ossDownlink << "01";
			else
				ossDownlink << "00";
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if (findAddress(pRequest, ADD_NEXELEC_CMD_BUTTON, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE))
		{
			Datas = true;
			ossDownlink << "04";
			if (pRequest->sObject[usIndex].sValue.b)
				ossDownlink << "01";
			else
				ossDownlink << "00";
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if (findAddress(pRequest, ADD_NEXELEC_ATMO_CMD_KEEPALIVE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE))
		{
			Datas = true;
			ossDownlink << "09";
			if (pRequest->sObject[usIndex].sValue.b)
				ossDownlink << "01";
			else
				ossDownlink << "00";
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if (findAddress(pRequest, ADD_NEXELEC_CMD_NFC, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE))
		{
			Datas = true;
			ossDownlink << "0A";
			if (pRequest->sObject[usIndex].sValue.b)
				ossDownlink << "01";
			else
				ossDownlink << "00";
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if (findAddress(pRequest, ADD_NEXELEC_ATMO_CMD_KEEPALIVE_PERIOD, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE))
		{
			if (pRequest->sObject[usIndex].sValue.by >= 1 && pRequest->sObject[usIndex].sValue.by <= 99)
			{
				Datas = true;
				ossDownlink << "11";
				ossDownlink << std::hex << std::setfill('0')
					<< std::setw(2) << ((USHORT) pRequest->sObject[usIndex].sValue.by);
				setOutputDataState(pRequest, DEVIO_OK, usIndex);
			}
			else
				setOutputDataState(pRequest, DEVIO_ILLEGAL, usIndex);
		}
		if (findAddress(pRequest, ADD_NEXELEC_ATMO_CMD_CO2_THRESHOLD1, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE))
		{
			if ( pRequest->sObject[usIndex].sValue.us <= 5000)
			{
				Datas = true;
				ossDownlink << "12";
				ossDownlink << std::hex << std::setfill('0')
					<< std::setw(2) << ((USHORT) pRequest->sObject[usIndex].sValue.us/20);
				setOutputDataState(pRequest, DEVIO_OK, usIndex);
			}
			else
				setOutputDataState(pRequest, DEVIO_ILLEGAL, usIndex);
		}
		if (findAddress(pRequest, ADD_NEXELEC_ATMO_CMD_CO2_THRESHOLD2, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE))
		{
			if (pRequest->sObject[usIndex].sValue.us <= 5000)
			{
				Datas = true;
				ossDownlink << "13";
				ossDownlink << std::hex << std::setfill('0')
					<< std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.us / 20);
				setOutputDataState(pRequest, DEVIO_OK, usIndex);
			}
			else
				setOutputDataState(pRequest, DEVIO_ILLEGAL, usIndex);
		}
		if (findAddress(pRequest, ADD_NEXELEC_ATMO_CMD_CO2_THRESHOLD2, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE))
		{
			if (pRequest->sObject[usIndex].sValue.us <= 5000)
			{
				Datas = true;
				ossDownlink << "13";
				ossDownlink << std::hex << std::setfill('0')
					<< std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.us / 20);
				setOutputDataState(pRequest, DEVIO_OK, usIndex);
			}
			else
				setOutputDataState(pRequest, DEVIO_ILLEGAL, usIndex);
		}
		if (findAddress(pRequest, ADD_NEXELEC_ATMO_CMD_SCHEDULE_JOIN_REQUEST, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE))
		{
			if (pRequest->sObject[usIndex].sValue.us <= 10080)
			{
				Datas = true;
				ossDownlink << "1C";
				ossDownlink << std::hex << std::setfill('0')
					<< std::setw(4) << ((USHORT)pRequest->sObject[usIndex].sValue.us / 10);
				setOutputDataState(pRequest, DEVIO_OK, usIndex);
			}
			else
				setOutputDataState(pRequest, DEVIO_ILLEGAL, usIndex);
		}
		if (findAddress(pRequest, ADD_NEXELEC_ATMO_CMD_LED_FUNCTION, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE))
		{
			if ( pRequest->sObject[usIndex].sValue.by <= 3)
			{
				Datas = true;
				ossDownlink << "2D";
				ossDownlink << std::hex << std::setfill('0')
					<< std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.by);
				setOutputDataState(pRequest, DEVIO_OK, usIndex);
			}
			else
				setOutputDataState(pRequest, DEVIO_ILLEGAL, usIndex);
		}
		if (findAddress(pRequest, ADD_NEXELEC_ATMO_CMD_AVERAGE_LEVEL, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE))
		{
			Datas = true;
			ossDownlink << "2E";
			if (pRequest->sObject[usIndex].sValue.b)
				ossDownlink << "01";
			else
				ossDownlink << "00";
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if (findAddress(pRequest, ADD_NEXELEC_CMD_MEASURE_PERIOD, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE))
		{
			if (pRequest->sObject[usIndex].sValue.by >= 5 && pRequest->sObject[usIndex].sValue.by <= 60)
			{
				Datas = true;
				ossDownlink << "2F";
				ossDownlink << std::hex << std::setfill('0')
					<< std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.by);
				setOutputDataState(pRequest, DEVIO_OK, usIndex);
			}
			else
				setOutputDataState(pRequest, DEVIO_ILLEGAL, usIndex);
		}
		if (Datas)
			return ossDownlink.str();
		else
			return "";
	}

	std::string DownlinkEncoderFeelRiseMoveSignNexelec(std::string Updata, PDEVIO_SRV_READWRITE pRequest, std::string model, bool write, bool sigfox, bool dataAddressManager, int& port)
	{
		port = 56;
		SHORT usByteDownlinkSize = 1;
		std::ostringstream ossDownlink;
		ossDownlink << "55";

		USHORT usIndexGetConfiguration;
		if (findAddress(pRequest, ADD_NEXELEC_CMD_GET_CONFIGURATION, &usIndexGetConfiguration) && (pRequest->sObject[usIndexGetConfiguration].usState == DEVIO_TEMPORIZE))
		{
			ossDownlink << "01";
			pRequest->sObject[usIndexGetConfiguration].sValue.b = FALSE;
			usByteDownlinkSize += 1;
			setOutputDataState(pRequest, DEVIO_OK, usIndexGetConfiguration);
			if (sigfox)
			{
				while(usByteDownlinkSize < 8)
				{
					ossDownlink << "00";
					usByteDownlinkSize++;
				}
			}

			return ossDownlink.str();
		}

		// Nexelec recommande d'envoyer les ID de la valeur la plus basse à la valeur la plus élevée.
		USHORT usIndex;
		if (findAddress(pRequest, ADD_NEXELEC_CMD_LED, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE) 
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation de l’indicateur lumineux LED CO2 0x03, il faut 1 octets de libre.
			ossDownlink << "03";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_BUTTON, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation de l’envoi de données périodiques sur appui bouton 0x04, il faut 1 octets de libre.
			ossDownlink << "04";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_PERIODIC_DATA_ENABLE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation de l’envoi de données périodiques 0x05, il faut 1 octets de libre.
			ossDownlink << "05";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_DELTA_TEMP, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Delta température 0x08, il faut 1 octets de libre. pas de 0.1°C
			ossDownlink << "08";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT)(pRequest->sObject[usIndex].sValue.f * 10);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_NFC, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation de l’interface NFC 0x0A, il faut 1 octets de libre.
			ossDownlink << "0A";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_DELTA_CO2, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			if (pRequest->sObject[usIndex].sValue.us <= 1000)
			{
				// Delta CO2 0x10, il faut 1 octets de libre. pas de 20ppm
				ossDownlink << "10";
				ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT)(pRequest->sObject[usIndex].sValue.us / 20);
				usByteDownlinkSize += 2;
				setOutputDataState(pRequest, DEVIO_OK, usIndex);
			}
			else
				setOutputDataState(pRequest, DEVIO_ILLEGAL, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_CO2_MEDIUM_THRESHOLD, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			if (pRequest->sObject[usIndex].sValue.us <= 5000)
			{
				// Seuil CO2, niveau « orange » 0x12, il faut 1 octets de libre. pas de 20ppm
				ossDownlink << "12";
				ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT)(pRequest->sObject[usIndex].sValue.us / 20);
				usByteDownlinkSize += 2;
				setOutputDataState(pRequest, DEVIO_OK, usIndex);
			}
			else
				setOutputDataState(pRequest, DEVIO_ILLEGAL, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_CO2_HIGHT_THRESHOLD, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			if (pRequest->sObject[usIndex].sValue.us <= 5000)
			{
				// Seuil CO2, niveau « rouge » 0x13, il faut 1 octets de libre. pas de 20ppm
				ossDownlink << "13";
				ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT)(pRequest->sObject[usIndex].sValue.us / 20);
				usByteDownlinkSize += 2;
				setOutputDataState(pRequest, DEVIO_OK, usIndex);
			}
			else
				setOutputDataState(pRequest, DEVIO_ILLEGAL, usIndex);

		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_CO2_ENABLE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation de la mesure de CO2 0x19, il faut 1 octets de libre.
			ossDownlink << "19";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);

		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_NETWORK_JOINT_TIME, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-3))))
		{
			if (pRequest->sObject[usIndex].sValue.us <= 10080)
			{
				// Commande de connexion au réseau différée 0x1C, il faut 2 octets de libre.
				ossDownlink << "1C";
				ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)(pRequest->sObject[usIndex].sValue.us / 10);
				usByteDownlinkSize += 3;
				setOutputDataState(pRequest, DEVIO_OK, usIndex);
			}
			else
				setOutputDataState(pRequest, DEVIO_ILLEGAL, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_CO2_CALIBRATION, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-3))))
		{
			if (pRequest->sObject[usIndex].sValue.us <= 5000)
			{
				// Calibration manuelle capteur CO2 selon valeur 0x1D, il faut 2 octets de libre.
				ossDownlink << "1D";
				ossDownlink << std::hex << std::setfill('0') << std::setw(4) << ((USHORT)pRequest->sObject[usIndex].sValue.us);
				usByteDownlinkSize += 3;
				setOutputDataState(pRequest, DEVIO_OK, usIndex);
			}
			else
				setOutputDataState(pRequest, DEVIO_ILLEGAL, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_HISTORICAL_TEMP_ENABLE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation de l’envoi de données historisées de température 0x28, il faut 1 octets de libre.
			ossDownlink << "28";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_HISTORICAL_HUM_ENABLE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation de l’envoi de données historisées d’humidité 0x29, il faut 1 octets de libre.
			ossDownlink << "29";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_SOUND_VISUAL_SOURCE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Source de l’indicateur sonore et visuel 0x2D, il faut 1 octets de libre.
			ossDownlink << "2D";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.by);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_ORANGE_LED_ENABLE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation de la notification du niveau « Orange » LED CO2 0x2E, il faut 1 octets de libre.
			ossDownlink << "2E";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_MEASURE_PERIOD, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Période entre deux mesures 0x2F, il faut 1 octets de libre.
			ossDownlink << "2F";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.by);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_DATA_PERIOD, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Période d’envoi des données périodiques 0x49, il faut 1 octets de libre.
			ossDownlink << "49";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.by);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_REBOOT, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Commande de redémarrage du produit 0x4A, il faut 1 octets de libre.
			ossDownlink << "4A";
			pRequest->sObject[usIndex].sValue.b = FALSE;
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_FACTORY_CONF, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Commande de restauration en configuration usine 0x4B, il faut 1 octets de libre.
			ossDownlink << "4B";
			pRequest->sObject[usIndex].sValue.b = FALSE;
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_PIR_SENSOR_ENABLE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation du capteur de mouvement (PIR) 0x54, il faut 1 octets de libre.
			ossDownlink << "54";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_LUMINOSITY_SENSOR_ENABLE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation de la mesure de luminosité 0x55, il faut 1 octets de libre.
			ossDownlink << "55";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_MICROPHONE_SENSOR_ENABLE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation de la mesure du niveau sonore (microphone) 0x56, il faut 1 octets de libre.
			ossDownlink << "56";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);	
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_COV_SENSOR_ENABLE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation de la mesure de COV 0x57, il faut 1 octets de libre.
			ossDownlink << "57";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_LOCAL_STORAGE_ENABLE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation du stockage local des mesures sur carte SD 0x58, il faut 1 octets de libre.
			ossDownlink << "58";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_CO2_CALIBRATION_ENABLE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation de la calibration automatique de la mesure CO2 0x59, il faut 1 octets de libre.
			ossDownlink << "59";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_BUZZER_ENABLE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation de la notification buzzer changement de niveau 0x5A, il faut 1 octets de libre.
			ossDownlink << "5A";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_BUZZER_CONFIRMATION_ENABLE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation de la confirmation buzzer niveau mauvais 0x5B, il faut 1 octets de libre.
			ossDownlink << "5B";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_HISTORICAL_CO2_ENABLE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Activation / Désactivation de l’envoi de données historisées de CO2 0x5C, il faut 1 octets de libre.
			ossDownlink << "5C";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.b);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_DATALOG_RECORDS_NUMBER, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Nombre de nouvelles mesures incluses dans un message datalog 0x5D, il faut 1 octets de libre.
			ossDownlink << "5D";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.by);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_PERIOD_HISTORICAL_MESSAGE, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Période de transmission des données historisées 0x5E, il faut 1 octets de libre.
			ossDownlink << "5E";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT)(pRequest->sObject[usIndex].sValue.us / 10);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}
		if(findAddress(pRequest, ADD_NEXELEC_CMD_REP_NUMBER, &usIndex) && (pRequest->sObject[usIndex].usState == DEVIO_TEMPORIZE)
			&&(!sigfox || (sigfox && (usByteDownlinkSize <= 8-2))))
		{
			// Nombre de transmission d’une même mesure 0x5F, il faut 1 octets de libre.
			ossDownlink << "5F";
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << ((USHORT)pRequest->sObject[usIndex].sValue.by);
			usByteDownlinkSize += 2;
			setOutputDataState(pRequest, DEVIO_OK, usIndex);
		}

		if(usByteDownlinkSize == 1)
			return "";
		else if (sigfox)
		{
			while(usByteDownlinkSize < 8)
			{
				ossDownlink << "00";
				usByteDownlinkSize++;
			}
		}

		return ossDownlink.str();
	}

	std::string DownlinkEncoderSmilioAction(std::string Updata, PDEVIO_SRV_READWRITE pRequest, int& port)
	{
		port = 2;
		std::ostringstream ossDownlink;
		bool Datas = false;

		USHORT usIndexRuningMode;

		//C'est l'ecriture du runing mode qui décide de l'envoi de tous les paramètre! 
		if (findAddress(pRequest, ADD_SMILIO_W_CFG_rnm, &usIndexRuningMode))
		{
			if ((pRequest->sObject[usIndexRuningMode].usState == DEVIO_TEMPORIZE))
			{
				Datas = true;
			}
		}
		if (Datas)
		{
			//trame de config: 05 UU VVVV WW XX YZ TT
			ossDownlink << "05";
			//UU
			USHORT usIndexcsc;
			USHORT usIndexeat;
			bool csc;
			BYTE eat = 0;
			if (findAddress(pRequest, ADD_SMILIO_W_CFG_csc, &usIndexcsc))
			{	
				csc = (pRequest->sObject[usIndexcsc].sValue.b != 0)? true : false;
				setOutputDataState(pRequest, DEVIO_OK, usIndexcsc);
			}
			if (findAddress(pRequest, ADD_SMILIO_W_CFG_eat, &usIndexeat))
			{
				eat = pRequest->sObject[usIndexeat].sValue.by;
				setOutputDataState(pRequest, DEVIO_OK, usIndexeat);
				if (eat > 2)
					eat = 2;
			}
			if(csc)
				ossDownlink << "1";
			else
				ossDownlink << "0";
			ossDownlink << std::dec << std::setfill('0') << std::setw(1) << (USHORT)eat;
			//VVVV
			USHORT VVVV = 0000;
			USHORT usIndexdtx;
			USHORT usIndexa;
			USHORT usIndexb;
			USHORT usIndexc;
			USHORT usIndexd;
			USHORT usIndexe;
			bool a, b, c, d, e;
			a = b = c = d = e = false;
			USHORT dtx;
			if (findAddress(pRequest, ADD_SMILIO_W_CFG_a, &usIndexa))
			{
				a = (pRequest->sObject[usIndexa].sValue.b != 0)? true : false;
				setOutputDataState(pRequest, DEVIO_OK, usIndexa);
			}
			if (findAddress(pRequest, ADD_SMILIO_W_CFG_b, &usIndexb))
			{
				b = (pRequest->sObject[usIndexb].sValue.b != 0) ? true : false;
				setOutputDataState(pRequest, DEVIO_OK, usIndexb);
			}
			if (findAddress(pRequest, ADD_SMILIO_W_CFG_c, &usIndexc))
			{
				c = (pRequest->sObject[usIndexc].sValue.b != 0) ? true : false;
				setOutputDataState(pRequest, DEVIO_OK, usIndexc);
			}
			if (findAddress(pRequest, ADD_SMILIO_W_CFG_d, &usIndexd))
			{
				d = (pRequest->sObject[usIndexd].sValue.b != 0) ? true : false;
				setOutputDataState(pRequest, DEVIO_OK, usIndexd);
			}
			if (findAddress(pRequest, ADD_SMILIO_W_CFG_e, &usIndexe))
			{
				e = (pRequest->sObject[usIndexe].sValue.b != 0) ? true : false;
				setOutputDataState(pRequest, DEVIO_OK, usIndexe);
			}
			if (findAddress(pRequest, ADD_SMILIO_W_CFG_dtx, &usIndexdtx))
			{
				dtx = pRequest->sObject[usIndexdtx].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexdtx);
				if (dtx > 0x07FF)
					dtx = 0x07FF;
			}
			if (dtx == 0)
				dtx = 15;
			if (a)
				VVVV += 0x8000;
			if (b)
				VVVV += 0x4000;
			if (c)
				VVVV += 0x2000;
			if (d)
				VVVV += 0x1000;
			if (e)
				VVVV += 0x0800;
			VVVV += dtx;
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)VVVV;
			//WW
			BYTE WW = 00;
			USHORT usIndextpb;
			if (findAddress(pRequest, ADD_SMILIO_W_CFG_tpb, &usIndextpb))
			{
				WW = pRequest->sObject[usIndextpb].sValue.by;
				setOutputDataState(pRequest, DEVIO_OK, usIndextpb);
				if (WW > 60)
					WW = 60;
			}
			if (WW == 0)
				WW = 10;
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT)WW;
			//XX
			BYTE XX = 00;
			USHORT usIndexrnm;
			if (findAddress(pRequest, ADD_SMILIO_W_CFG_rnm, &usIndexrnm))
			{
				XX = pRequest->sObject[usIndexrnm].sValue.by;
				setOutputDataState(pRequest, DEVIO_OK, usIndexrnm);
				if (XX > 9)
					XX = 9;
			}
			if((XX == 0)||(XX == 5))
				XX = 9;
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT)XX;
			//YZ
			BYTE YZ = 00;
			USHORT usIndexLwf;
			if (findAddress(pRequest, ADD_SMILIO_W_CFG_Lwf, &usIndexLwf))
			{
				YZ = pRequest->sObject[usIndexLwf].sValue.by;
				setOutputDataState(pRequest, DEVIO_OK, usIndexLwf);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT)YZ;
			//TT
			BYTE TT = 00;
			USHORT usIndextpbq;
			if (findAddress(pRequest, ADD_SMILIO_W_CFG_tpbq, &usIndextpbq))
			{
				TT = pRequest->sObject[usIndextpbq].sValue.by;
				setOutputDataState(pRequest, DEVIO_OK, usIndextpbq);
				if (TT > 60)
					TT = 60;
			}
			if (TT < 3)
				TT = 3;
			ossDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT)TT;
		}

		if (Datas)
			return ossDownlink.str();
		else
			return "";
	}

	std::string DownlinkEncoderEnlessLoRaWAN(std::string Updata, PDEVIO_SRV_READWRITE pRequest, std::string model, int& port)
	{
		port = 1;
		std::ostringstream ossDownlink;
		bool Datas = false;

		USHORT usIndexRE_Tx_Time;

		//C'est l'ecriture de PARAM_RE_Tx_Time qui décide de l'envoi de tous les paramètre! 
		if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_RE_Tx_Time, &usIndexRE_Tx_Time))
		{
			if ((pRequest->sObject[usIndexRE_Tx_Time].usState == DEVIO_TEMPORIZE))
			{
				Datas = true;
			}
		}
		if (Datas)
		{
			//trame de config:"000000 03 0000 TTTT RRRR TWUP P1P1 P2P2 P3P3 P4P4 P5P5 P6P6 P7P7 P8P8 P9P9 PAPA PBPB PCPC 01"
			ossDownlink << "000000030000";
			USHORT TTTT = 0000;
			USHORT usIndexTTTT;
			if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_RE_Tx_Time, &usIndexTTTT))
			{
				TTTT = pRequest->sObject[usIndexTTTT].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexTTTT);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)TTTT;
			USHORT RRRR = 0000;
			USHORT usIndexRRRR;
			if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Re_Tx_retries, &usIndexRRRR))
			{
				RRRR = (pRequest->sObject[usIndexRRRR].sValue.b != FALSE)? 1:0;
				setOutputDataState(pRequest, DEVIO_OK, usIndexRRRR);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)RRRR;
			USHORT TWUP = 0000;
			USHORT usIndexTWUP;
			if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_TWU_Period, &usIndexTWUP))
			{
				TWUP = pRequest->sObject[usIndexTWUP].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexTWUP);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)TWUP;
			//P1
			USHORT P1P1 = 0000;
			USHORT usIndexP1P1;
			if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_TEMP_HI, &usIndexP1P1))
			{
				short value = (short) (pRequest->sObject[usIndexP1P1].sValue.f * 10);
				setOutputDataState(pRequest, DEVIO_OK, usIndexP1P1);
				P1P1 = (USHORT) value;
			}
			else if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_4_20_ma_HI, &usIndexP1P1))
			{
				short value = (short)(pRequest->sObject[usIndexP1P1].sValue.f * 100);
				setOutputDataState(pRequest, DEVIO_OK, usIndexP1P1);
				P1P1 = (USHORT)value;
			}
			else if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH1_HiFlow, &usIndexP1P1))
			{
				P1P1 = pRequest->sObject[usIndexP1P1].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP1P1);
			}
			else if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Input1_delay_before_Tx, &usIndexP1P1))
			{
				P1P1 = pRequest->sObject[usIndexP1P1].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP1P1);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)P1P1;
			//P2
			USHORT P2P2 = 0000;
			USHORT usIndexP2P2;
			if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_TEMP_LO, &usIndexP2P2))
			{
				short value = (short)(pRequest->sObject[usIndexP2P2].sValue.f * 10);
				setOutputDataState(pRequest, DEVIO_OK, usIndexP2P2);
				P2P2 = (USHORT)value;
			}
			else if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_4_20_ma_LO, &usIndexP2P2))
			{
				short value = (short)(pRequest->sObject[usIndexP2P2].sValue.f * 100);
				setOutputDataState(pRequest, DEVIO_OK, usIndexP2P2);
				P2P2 = (USHORT)value;
			}
			else if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH1_LoFlow, &usIndexP2P2))
			{
				P2P2 = pRequest->sObject[usIndexP2P2].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP2P2);
			}
			else if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Input2_delay_before_Tx, &usIndexP2P2))
			{
				P2P2 = pRequest->sObject[usIndexP2P2].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP2P2);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)P2P2;
			//P3
			USHORT P3P3 = 0000;
			USHORT usIndexP3P3;
			if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_HUM_HI, &usIndexP3P3))
			{
				short value = (short)(pRequest->sObject[usIndexP3P3].sValue.f * 10);
				setOutputDataState(pRequest, DEVIO_OK, usIndexP3P3);
				P3P3 = (USHORT)value;
			}
			else if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_TEMP2_HI, &usIndexP3P3))
			{
				short value = (short)(pRequest->sObject[usIndexP3P3].sValue.f * 10);
				setOutputDataState(pRequest, DEVIO_OK, usIndexP3P3);
				P3P3 = (USHORT)value;
			}
			else if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH1_FlowTime, &usIndexP3P3))
			{
				P3P3 = pRequest->sObject[usIndexP3P3].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP3P3);
			}
			else if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Loop_Power, &usIndexP3P3))
			{
				P3P3 = pRequest->sObject[usIndexP3P3].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP3P3);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)P3P3;
			//P4
			USHORT P4P4 = 0000;
			USHORT usIndexP4P4;
			if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_HUM_LO, &usIndexP4P4))
			{
				short value = (short)(pRequest->sObject[usIndexP4P4].sValue.f * 10);
				setOutputDataState(pRequest, DEVIO_OK, usIndexP4P4);
				P4P4 = (USHORT)value;
			}
			else if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_TEMP2_LO, &usIndexP4P4))
			{
				short value = (short)(pRequest->sObject[usIndexP4P4].sValue.f * 10);
				setOutputDataState(pRequest, DEVIO_OK, usIndexP4P4);
				P4P4 = (USHORT)value;
			}
			else if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH1_LeakThreshold, &usIndexP4P4))
			{
				P4P4 = pRequest->sObject[usIndexP4P4].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP4P4);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)P4P4;
			//P5
			USHORT P5P5 = 0000;
			USHORT usIndexP5P5;
			if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_VOC_HI, &usIndexP5P5))
			{
				P5P5 = pRequest->sObject[usIndexP5P5].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP5P5);
			}
			else if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH2_HiFlow, &usIndexP5P5))
			{
				P5P5 = pRequest->sObject[usIndexP5P5].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP5P5);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)P5P5;
			//P6
			USHORT P6P6 = 0000;
			USHORT usIndexP6P6;
			if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_VOC_LO, &usIndexP6P6))
			{
				P6P6 = pRequest->sObject[usIndexP6P6].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP6P6);
			}
			else if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH2_LoFlow, &usIndexP6P6))
			{
				P6P6 = pRequest->sObject[usIndexP6P6].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP6P6);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)P6P6;
			//P7
			USHORT P7P7 = 0000;
			USHORT usIndexP7P7;
			if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_CO2_HI, &usIndexP7P7))
			{
				P7P7 = pRequest->sObject[usIndexP7P7].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP7P7);
			}
			else if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH2_FlowTime, &usIndexP7P7))
			{
				P7P7 = pRequest->sObject[usIndexP7P7].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP7P7);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)P7P7;
			//P8
			USHORT P8P8 = 0000;
			USHORT usIndexP8P8;
			if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_CO2_LO, &usIndexP8P8))
			{
				P8P8 = pRequest->sObject[usIndexP8P8].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP8P8);
			}
			else if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Pulse_CH2_LeakThreshold, &usIndexP8P8))
			{
				P8P8 = pRequest->sObject[usIndexP8P8].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP8P8);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)P8P8;
			//P9
			USHORT P9P9 = 0000;
			USHORT usIndexP9P9;
			if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Pulse_OC_HiFlow, &usIndexP9P9))
			{
				P9P9 = pRequest->sObject[usIndexP9P9].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexP9P9);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)P9P9;
			//P10
			USHORT PAPA = 0000;
			USHORT usIndexPAPA;
			if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Pulse_OC_LoFlow, &usIndexPAPA))
			{
				PAPA = pRequest->sObject[usIndexPAPA].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexPAPA);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)PAPA;
			//P11
			USHORT PBPB = 0000;
			USHORT usIndexPBPB;
			if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Pulse_OC_FlowTime, &usIndexPBPB))
			{
				PBPB = pRequest->sObject[usIndexPBPB].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexPBPB);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)PBPB;
			//P12
			USHORT PCPC = 0000;
			USHORT usIndexPCPC;
			if (findAddress(pRequest, ADD_ENLESS_LORAWAN_PARAM_Pulse_OC_LeakThreshold, &usIndexPCPC))
			{
				PCPC = pRequest->sObject[usIndexPCPC].sValue.us;
				setOutputDataState(pRequest, DEVIO_OK, usIndexPCPC);
			}
			ossDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)PCPC;
			//End fixed (1)
			ossDownlink << "01";
		}
		if (Datas)
			return ossDownlink.str();
		else
			return "";
	}

	static std::map<std::string, byte> stringToLedTypeMClimate = boost::assign::map_list_of("OPEN",0)("CLOSE",1)("LEAKAGE",2)("FLOOD",3);
	static std::map<std::string, byte> stringToLedBehaviorMClimate = boost::assign::map_list_of("ON",1)("FAST",2)("SLOW",3)("OFF",4);
	std::string DownlinkEncoderMClimate(std::string Updata, PDEVIO_SRV_READWRITE pRequest, std::string model, bool write)
	{
		std::multimap<DevIOTime,USHORT> commandOrders;
		for (USHORT usCmp = 0; usCmp < pRequest->usNumberOfData; ++usCmp)
		{
			if (pRequest->sObject[usCmp].usState == DEVIO_TEMPORIZE)
				commandOrders.insert(std::make_pair(pRequest->sObject[usCmp].sTime, usCmp));
		}
		if (commandOrders.empty())
			return "";

		bool old = model.find("-OLD") != std::string::npos;
		typedef std::map<std::string, USHORT> ParameterMap;
		ParameterMap parameters;

		std::stringstream ssDownlink;
		for (auto it = commandOrders.begin(); it != commandOrders.end(); ++it)
		{
			DevIOTime now = DevIOTime::now();
			DEVIO_SRV_OBJECT& object = pRequest->sObject[it->second];

			std::string dataAddr((PSZ)object.aucAddress);
			size_t found = dataAddr.find(ADD_RESS_SEPARATOR);  
			if( found != std::string::npos )
				dataAddr = dataAddr.substr(found+1);

			if (old)
			{
				boost::regex reLED("LED-(OPEN|CLOSE|LEAKAGE|FLOOD)-(ON|FAST|SLOW|OFF)-CMD");
				boost::smatch what;
				if (dataAddr == ADD_VALVE_OPEN_CMD)
				{
					ssDownlink << CMD_VALVE_OPENING_CLOSING
						<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)object.sValue.by << "00";

					object.usState = DEVIO_OK;
				}
				else if (dataAddr == ADD_VALVE_CLOSE_CMD)
				{
					ssDownlink << CMD_VALVE_OPENING_CLOSING
						<< "00" << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)object.sValue.by;

					object.usState = DEVIO_OK;
				}
				else if (dataAddr == ADD_VALVE_OPENCLOSE_CMD)
				{
					ssDownlink << CMD_VALVE_OPENING_CLOSING
						<< std::hex << std::setfill('0') << std::setw(4) << (unsigned int)object.sValue.us;

					object.usState = DEVIO_OK;
				}
				else if (boost::regex_match(dataAddr, what, reLED))
				{
					ssDownlink << CMD_LED_ACTIVATION
						<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)stringToLedTypeMClimate[what.str(1)]
						<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)stringToLedBehaviorMClimate[what.str(2)]
						<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)object.sValue.by;

					object.usState = DEVIO_OK;
				}
				else if (dataAddr == ADD_BUZZER_CONTROL_CMD)
				{
					union {
						byte by[4];
						unsigned int ul;
					} convert;
					convert.ul = object.sValue.ul;
					ssDownlink << CMD_BUZZER_CONTROL
						<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)convert.by[3]
						<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)convert.by[2]
						<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)convert.by[1]
						<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)convert.by[0]
					;

					object.usState = DEVIO_OK;
				}
			}
			else if (dataAddr == ADD_VALVE_OPEN_TIME
					|| dataAddr == ADD_VALVE_CLOSE_TIME
					|| dataAddr == ADD_LED_ID
					|| dataAddr == ADD_LED_BEHAVIOR
					|| dataAddr == ADD_LED_DURATION
					|| dataAddr == ADD_BUZZER_VOLUME
					|| dataAddr == ADD_BUZZER_PITCH
					|| dataAddr == ADD_BUZZER_DURATION
					|| dataAddr == ADD_BUZZER_ONTIME
					|| dataAddr == ADD_BUZZER_OFFTIME)
			{
				parameters[dataAddr] = it->second;
			}

			if (dataAddr == ADD_RELOAD_EMERGENCY_OPENINGS)
			{
				ssDownlink << CMD_RELOAD_EMERGENCY_OPENINGS
					<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)object.sValue.us
				;

				object.usState = DEVIO_OK;
			}
			else if (dataAddr == ADD_MANUAL_VALVE_CONTROL)
			{
				ssDownlink << CMD_MANUAL_VALVE_CONTROL
					<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)object.sValue.by
				;

				object.usState = DEVIO_OK;
			}
			else if (dataAddr == ADD_GET_FLOW_TEMP)
			{
				ssDownlink << CMD_GET_FLOW_TEMP;

				object.sValue.b = FALSE;
				object.usState = DEVIO_OK;
			}
			else if (dataAddr == ADD_SET_FLOOD_ALARM)
			{
				if (model == MODEL_MCLIMATE_FLOOD)
				{
					ssDownlink << CMD_SET_FLOW_FLOOD_ALARM
						<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)object.sValue.by;
				}
				else
				{
					ssDownlink << CMD_SET_FLOOD_ALARM
						<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)object.sValue.by;
				}

				object.usState = DEVIO_OK;
			}
			else if (dataAddr == ADD_KEEPALIVE_PERIOD)
			{
				if (model == MODEL_MCLIMATE_FLOOD)
				{
					union { USHORT us; BYTE by[2]; } ka;
					ka.us = object.usType == DEVIO_DATA_USHORT ? object.sValue.us : object.sValue.by;
					std::swap(ka.by[0], ka.by[1]);
					ssDownlink << CMD_SET_FLOW_KEEPALIVE_PERIOD
						<< std::hex << std::setfill('0') << std::setw(4) << ka.us;
				}
				else
				{
					ssDownlink << CMD_SET_KEEPALIVE_PERIOD
						<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)object.sValue.by;
				}

				object.usState = DEVIO_OK;
			}
			else if (dataAddr == ADD_REQUEST_DATA)
			{
				ssDownlink << CMD_REQUEST_DATA;

				object.sValue.b = FALSE;
				object.usState = DEVIO_OK;
			}
			else if (dataAddr == ADD_SET_WORKING_VOLTAGE)
			{
				if (object.sValue.us >= 1600 && object.sValue.us <= (1600 + 8 * 255))
				{
					ssDownlink << CMD_SET_WORKING_VOLTAGE
							<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)((object.sValue.us - 1600) / 8);

					object.usState = DEVIO_OK;
				}
				else
					object.usState = DEVIO_ILLEGAL;
			}
			else if (dataAddr == ADD_ENABLE_FLOOD_SENSOR)
			{
				ssDownlink << CMD_ENABLE_FLOOD_SENSOR
						<< (object.sValue.b == FALSE ? "00" : "01");

				object.usState = DEVIO_OK;
			}
			else if (dataAddr == ADD_SEND_COMMAND)
			{
				object.sValue.b = FALSE;
				object.usState = DEVIO_OK;
			}
		}

		if (parameters.count(ADD_VALVE_OPEN_TIME) != 0 && parameters.count(ADD_VALVE_CLOSE_TIME) != 0)
		{
			byte openTime = pRequest->sObject[parameters[ADD_VALVE_OPEN_TIME]].sValue.by;
			byte closeTime = pRequest->sObject[parameters[ADD_VALVE_CLOSE_TIME]].sValue.by;

			ssDownlink << CMD_VALVE_OPENING_CLOSING
				<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)openTime
				<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)closeTime;

			pRequest->sObject[parameters[ADD_VALVE_OPEN_TIME]].usState = DEVIO_OK;
			pRequest->sObject[parameters[ADD_VALVE_CLOSE_TIME]].usState = DEVIO_OK;
		}
		if (parameters.count(ADD_LED_ID) != 0 && parameters.count(ADD_LED_BEHAVIOR) != 0 && parameters.count(ADD_LED_DURATION) != 0)
		{
			byte ledId = pRequest->sObject[parameters[ADD_LED_ID]].sValue.by;
			byte ledBehavior = pRequest->sObject[parameters[ADD_LED_BEHAVIOR]].sValue.by;
			byte ledDuration = pRequest->sObject[parameters[ADD_LED_DURATION]].sValue.by;

			ssDownlink << CMD_LED_ACTIVATION
				<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)ledId
				<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)ledBehavior
				<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)ledDuration;

			pRequest->sObject[parameters[ADD_LED_ID]].usState = DEVIO_OK;
			pRequest->sObject[parameters[ADD_LED_BEHAVIOR]].usState = DEVIO_OK;
			pRequest->sObject[parameters[ADD_LED_DURATION]].usState = DEVIO_OK;
		}
		if (parameters.count(ADD_BUZZER_VOLUME) != 0 && parameters.count(ADD_BUZZER_PITCH) != 0 && parameters.count(ADD_BUZZER_DURATION) != 0
				&& parameters.count(ADD_BUZZER_ONTIME) != 0 && parameters.count(ADD_BUZZER_OFFTIME) != 0)
		{
			byte buzzerVolume = pRequest->sObject[parameters[ADD_BUZZER_VOLUME]].sValue.by;
			byte buzzerPitch = pRequest->sObject[parameters[ADD_BUZZER_PITCH]].sValue.by;
			byte buzzerDuration = pRequest->sObject[parameters[ADD_BUZZER_DURATION]].sValue.by;
			byte buzzerOnTime = pRequest->sObject[parameters[ADD_BUZZER_ONTIME]].sValue.by;
			byte buzzerOffTime = pRequest->sObject[parameters[ADD_BUZZER_OFFTIME]].sValue.by;

			ssDownlink << CMD_BUZZER_CONTROL
				<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)(((buzzerVolume & 0xf) << 4) + (buzzerPitch & 0xf))
				<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)buzzerDuration
				<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)buzzerOnTime
				<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)buzzerOffTime;

			pRequest->sObject[parameters[ADD_BUZZER_VOLUME]].usState = DEVIO_OK;
			pRequest->sObject[parameters[ADD_BUZZER_PITCH]].usState = DEVIO_OK;
			pRequest->sObject[parameters[ADD_BUZZER_DURATION]].usState = DEVIO_OK;
			pRequest->sObject[parameters[ADD_BUZZER_ONTIME]].usState = DEVIO_OK;
			pRequest->sObject[parameters[ADD_BUZZER_OFFTIME]].usState = DEVIO_OK;
		}

		return ssDownlink.str();
	}

	std::string DownlinkEncoderSensus(std::string Updata, PDEVIO_SRV_READWRITE pRequest, std::string model, bool write, int& port, bool sigfox)
	{
		std::stringstream ssDownlink;
		USHORT usIndexReadIntervalTimer, usIndexConfigRequest;
		if (findAddress(pRequest,ADD_READ_INTERVAL_TIMER,&usIndexReadIntervalTimer) && pRequest->sObject[usIndexReadIntervalTimer].usState == DEVIO_TEMPORIZE)
		{
			port = 99;
			union {
					unsigned short us;
					BYTE byte[2];
				} u;
			u.us = pRequest->sObject[usIndexReadIntervalTimer].sValue.us;
			ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[0];
			ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (USHORT) u.byte[1];
		}
		else if (findAddress(pRequest,ADD_CONFIG_REQUEST,&usIndexConfigRequest) && pRequest->sObject[usIndexConfigRequest].usState == DEVIO_TEMPORIZE)
		{
			port = 98;
			ssDownlink << "01";
		}

		return ssDownlink.str();
	}

	std::string DownlinkEncoderSofrel(std::string Updata, PDEVIO_SRV_READWRITE pRequest, std::string model, bool write, int& port, bool dataAddressManager)
	{
		port = 2;
		std::multimap<DevIOTime,USHORT> commandOrders;
		for (USHORT usCmp = 0; usCmp < pRequest->usNumberOfData; ++usCmp)
		{
			if (pRequest->sObject[usCmp].usState == DEVIO_TEMPORIZE)
				commandOrders.insert(std::make_pair(pRequest->sObject[usCmp].sTime, usCmp));
		}
		if (commandOrders.empty())
			return "";

		// Downlinks - Identifiant 0x60
		// La trame Downlink sera prise en compte par la sonde lors de sa prochaine communication
		std::stringstream ssDownlink;
		std::stringstream ss;
		ssDownlink << "60";
		USHORT cnt = 1;
		for (auto it = commandOrders.begin(); it != commandOrders.end(); ++it)
		{
			DevIOTime now = DevIOTime::now();
			DEVIO_SRV_OBJECT& object = pRequest->sObject[it->second];

			std::string dataAddress((PSZ)object.aucAddress);
			if(dataAddressManager)
			{
				size_t found = dataAddress.find(ADD_RESS_SEPARATOR);
				if( found != std::string::npos )
					dataAddress = dataAddress.substr(found+1);
			}

			// DEMANDE DE REMONTEE DE CONFIGURATION DES MESURES (Identifiant 0X01)
			if(dataAddress == ADD_CMD_GET_BAT_CONFIGURATION || dataAddress == ADD_CMD_GET_TEMP_CONFIGURATION || dataAddress == ADD_CMD_GET_HR_CONFIGURATION ||
				dataAddress == ADD_CMD_GET_MOTION_CONFIGURATION || dataAddress == ADD_CMD_GET_CO2_CONFIGURATION || dataAddress == ADD_CMD_GET_MEASURE_PERIOD)
			{
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				USHORT measureCongiguration = 0;
				USHORT usCmdBatt, usCmdTemp, usCmdHum, usCmdMot, usCmdCo2, usCmdPeriod;
				// Il s’agit d’un bitmask, plusieurs bits peuvent être mis à 1
				// [b0] : Batterie			
				if (findAddress(pRequest,ADD_CMD_GET_BAT_CONFIGURATION,&usCmdBatt) && pRequest->sObject[usCmdBatt].usState == DEVIO_TEMPORIZE)
					measureCongiguration +=  (pRequest->sObject[usCmdBatt].sValue.b == TRUE) ? 1 : 0;
				// [b1] : Mesure de température
				if (findAddress(pRequest,ADD_CMD_GET_TEMP_CONFIGURATION,&usCmdTemp) && pRequest->sObject[usCmdTemp].usState == DEVIO_TEMPORIZE)
					measureCongiguration += (pRequest->sObject[usCmdTemp].sValue.b == TRUE) ? 2 : 0;
				// [b2] : Mesure d’humidité
				if (findAddress(pRequest,ADD_CMD_GET_HR_CONFIGURATION,&usCmdHum) && pRequest->sObject[usCmdHum].usState == DEVIO_TEMPORIZE)
					measureCongiguration += (pRequest->sObject[usCmdHum].sValue.b == TRUE) ? 4 : 0;
				// [b3] : Détection de mouvement
				if (findAddress(pRequest,ADD_CMD_GET_MOTION_CONFIGURATION,&usCmdMot) && pRequest->sObject[usCmdMot].usState == DEVIO_TEMPORIZE)
					measureCongiguration += (pRequest->sObject[usCmdMot].sValue.b == TRUE) ? 8 : 0;
				// [b4] : Mesure de CO2
				if (findAddress(pRequest,ADD_CMD_GET_CO2_CONFIGURATION,&usCmdCo2) && pRequest->sObject[usCmdCo2].usState == DEVIO_TEMPORIZE)
					measureCongiguration += (pRequest->sObject[usCmdCo2].sValue.b == TRUE) ? 16 : 0;
				// [b5] : Période de mesure
				if (findAddress(pRequest,ADD_CMD_GET_MEASURE_PERIOD,&usCmdPeriod) && pRequest->sObject[usCmdPeriod].usState == DEVIO_TEMPORIZE)
					measureCongiguration += (pRequest->sObject[usCmdPeriod].sValue.b == TRUE) ? 32 : 0;

				ss << "0104";
				// [B0]
				ss << std::hex << std::setfill('0') << std::setw(2) << measureCongiguration;
				// [B1] : 0x00 (Réservé)
				ss << "00";
				setOutputDataState(pRequest, DEVIO_OK, usCmdBatt);
				setOutputDataState(pRequest, DEVIO_OK, usCmdTemp);
				setOutputDataState(pRequest, DEVIO_OK, usCmdHum);
				setOutputDataState(pRequest, DEVIO_OK, usCmdMot);
				setOutputDataState(pRequest, DEVIO_OK, usCmdCo2);
				setOutputDataState(pRequest, DEVIO_OK, usCmdPeriod);
				cnt += 4;
				continue;
			}
			// DEMANDE DE REMONTEE DES VERSIONS DU PRODUIT (Identifiant 0X02)
			if(dataAddress == ADD_CMD_GET_SOFTWARE_VERSION || dataAddress == ADD_CMD_GET_FRAME_PROTOCOL_VERSION || dataAddress == ADD_CMD_GET_SBSFU_VERSION ||
				dataAddress == ADD_CMD_GET_STACK_BLEU_VERSION || dataAddress == ADD_CMD_GET_BLEU_PROTOCOL_VERSION || dataAddress == ADD_CMD_GET_HARDWARE_VERSION)
			{
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				USHORT usVersionProduct = 0;
				USHORT usCmdSof, usCmdFrameProtocol, usCmdSBSFU, usCmdStackBleu, usCmdProtocolBleu, usCmdHardware;

				// [b0] : Numéro de version software
				if (findAddress(pRequest,ADD_CMD_GET_SOFTWARE_VERSION,&usCmdSof) && pRequest->sObject[usCmdSof].usState == DEVIO_TEMPORIZE)
					usVersionProduct += (pRequest->sObject[usCmdSof].sValue.b == TRUE) ? 1 : 0;
				// [b1] : (Réservé)
				// [b2] : Version de protocole des trames LoRaWAN
				if (findAddress(pRequest,ADD_CMD_GET_FRAME_PROTOCOL_VERSION,&usCmdFrameProtocol) && pRequest->sObject[usCmdFrameProtocol].usState == DEVIO_TEMPORIZE)
					usVersionProduct += (pRequest->sObject[usCmdFrameProtocol].sValue.b == TRUE) ? 4 : 0;
				// [b3] : Numéro de version SBSFU
				if (findAddress(pRequest,ADD_CMD_GET_SBSFU_VERSION,&usCmdSBSFU) && pRequest->sObject[usCmdSBSFU].usState == DEVIO_TEMPORIZE)
					usVersionProduct += (pRequest->sObject[usCmdSBSFU].sValue.b == TRUE) ? 8 : 0;
				// [b4] : Numéro de version Stack Bluetooth
				if (findAddress(pRequest,ADD_CMD_GET_STACK_BLEU_VERSION,&usCmdStackBleu) && pRequest->sObject[usCmdStackBleu].usState == DEVIO_TEMPORIZE)
					usVersionProduct += (pRequest->sObject[usCmdStackBleu].sValue.b == TRUE) ? 16 : 0;
				// [b5] : Numéro de version du protocole Bluetooth
				if (findAddress(pRequest,ADD_CMD_GET_BLEU_PROTOCOL_VERSION,&usCmdProtocolBleu) && pRequest->sObject[usCmdProtocolBleu].usState == DEVIO_TEMPORIZE)
					usVersionProduct += (pRequest->sObject[usCmdProtocolBleu].sValue.b == TRUE) ? 32 : 0;
				// [b6] : Numéro de version hardware
				if (findAddress(pRequest,ADD_CMD_GET_HARDWARE_VERSION,&usCmdHardware) && pRequest->sObject[usCmdHardware].usState == DEVIO_TEMPORIZE)
					usVersionProduct += (pRequest->sObject[usCmdHardware].sValue.b == TRUE) ? 40 : 0;

				ss << "0203";
				// [B0]
				ss << std::hex << std::setfill('0') << std::setw(2) << usVersionProduct;
				setOutputDataState(pRequest, DEVIO_OK, usCmdSof);
				setOutputDataState(pRequest, DEVIO_OK, usCmdFrameProtocol);
				setOutputDataState(pRequest, DEVIO_OK, usCmdSBSFU);
				setOutputDataState(pRequest, DEVIO_OK, usCmdStackBleu);
				setOutputDataState(pRequest, DEVIO_OK, usCmdProtocolBleu);
				setOutputDataState(pRequest, DEVIO_OK, usCmdHardware);
				cnt += 3;
				continue;	
			}
			// PERIODE D’ENVOI DES MESSAGES LORAWAN (HEUR) (Identifiant 0x03)
			// Pour les versions SE-3.0.0 / SE-3.1.0 / SE-3.3.0 / SE-3.4.0
			if(dataAddress == ADD_PARAM_MESSAGE_PERIOD_H)
			{
				// Configuration des paramètres de la trame(période d’envoi des messages)
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				// Plage : de 1 à 48, Unité : heure, Valeur par défaut = 24
				ss << "0303";
				ss << std::hex << std::setfill('0') << std::setw(2) << (USHORT) (object.sValue.by);
				setOutputDataState(object, DEVIO_OK);
				cnt += 3;
				continue;
			}

			// PERIODE D’ENVOI DES MESSAGES LORAWAN (MINUTES) (Identifiant 0X04)
			// Pour un produit en version FIELD TEST SE-4.0.0 -> Identifiant 0x03
			if(dataAddress == ADD_PARAM_MESSAGE_PERIOD_M_4)
			{
				// Configuration des paramètres de la trame(période d’envoi des messages)
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				// Plage : de 5 à 1440, Unité : minute, Valeur par défaut = 1440
				ss << "0304";
				ss << std::hex << std::setfill('0') << std::setw(4) << (USHORT) (object.sValue.us);
				setOutputDataState(object, DEVIO_OK);
				cnt += 4;
				continue;
			}
			// Pour un produit en version >SE-4.1.0 -> Identifiant 0x04
			if(dataAddress == ADD_PARAM_MESSAGE_PERIOD_M)
			{
				// Configuration des paramètres de la trame(période d’envoi des messages)
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				// Plage : de 5 à 1440, Unité : minute, Valeur par défaut = 1440
				ss << "0404";
				ss << std::hex << std::setfill('0') << std::setw(4) << (USHORT) (object.sValue.us);
				setOutputDataState(object, DEVIO_OK);
				cnt += 4;
				continue;
			}
			// DEMANDE DE REMONTEE DU CALENDRIER (0X05)
			if(dataAddress == ADD_CMD_GET_TIME_CHANGE)
			{
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				ss << "0503";
				// [b0] : Calendrier (0x0D)
				// [b1] : Changement d’heure (été/hiver) (0x0E)
				ss << std::hex << std::setfill('0') << std::setw(2) << (USHORT) ((object.sValue.b == TRUE) ? 2 : 0);
				setOutputDataState(object, DEVIO_OK);
				cnt += 3;
				continue;
			}
			// DEMANDE DE REMONTEE DE CONFIGURATION LORAWAN (0X06)
			if(dataAddress == ADD_CMD_GET_ALARMS_ACKNOWLEDGMENT || dataAddress == ADD_CMD_GET_COMMUNICATION_PERIOD ||
				dataAddress == ADD_CMD_GET_LORAWAN_PARAMETERS || dataAddress == ADD_CMD_GET_LORA_APPNONCE)
			{
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				USHORT usConfLorawan = 0;
				USHORT usCmdAck, usCmdCommPeriod, usCmdLorawanParam, usCmdLoraAppnonce;

				// [b0] : Période de communication
				if (findAddress(pRequest,ADD_CMD_GET_COMMUNICATION_PERIOD,&usCmdCommPeriod) && pRequest->sObject[usCmdCommPeriod].usState == DEVIO_TEMPORIZE)
					usConfLorawan += (pRequest->sObject[usCmdCommPeriod].sValue.b == TRUE) ? 1 : 0;	
				// [b1] : Acquittement des alarmes
				if (findAddress(pRequest,ADD_CMD_GET_ALARMS_ACKNOWLEDGMENT,&usCmdAck) && pRequest->sObject[usCmdAck].usState == DEVIO_TEMPORIZE)
					usConfLorawan += (pRequest->sObject[usCmdAck].sValue.b == TRUE) ? 2 : 0;
				// [b2] : Paramètres du réseau LoRaWAN
				if (findAddress(pRequest,ADD_CMD_GET_LORAWAN_PARAMETERS,&usCmdLorawanParam) && pRequest->sObject[usCmdLorawanParam].usState == DEVIO_TEMPORIZE)
					usConfLorawan += (pRequest->sObject[usCmdLorawanParam].sValue.b == TRUE) ? 4 : 0;
				// [b3] : LoRa AppNonce
				if (findAddress(pRequest,ADD_CMD_GET_LORA_APPNONCE,&usCmdLoraAppnonce) && pRequest->sObject[usCmdLoraAppnonce].usState == DEVIO_TEMPORIZE)
					usConfLorawan += (pRequest->sObject[usCmdLoraAppnonce].sValue.b == TRUE) ? 8 : 0;
			
				ss << "0603";
				ss << std::hex << std::setfill('0') << std::setw(2) << usConfLorawan;
				setOutputDataState(pRequest, DEVIO_OK, usCmdAck);
				setOutputDataState(pRequest, DEVIO_OK, usCmdCommPeriod);
				setOutputDataState(pRequest, DEVIO_OK, usCmdLorawanParam);
				setOutputDataState(pRequest, DEVIO_OK, usCmdLoraAppnonce);
				cnt += 3;
				continue;
			}
			// CONFIGURATION DES CAPTEURS (Identifiant 0x09)
			// Seuil d’alarme de batterie faible (Identifiant 0x01), Plage = de 0 à 100, Unité = pourcentage, Valeur par défaut = 10 %
			if(dataAddress == ADD_PARAM_BATTERY_THRESHOLD)
			{
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				ss << "0905";
				// Sous-identifiant 0x01
				// Longueur 0x03
				ss << "0103";
				ss << std::hex << std::setfill('0') << std::setw(2) << (USHORT) (object.sValue.by);
				setOutputDataState(object, DEVIO_OK);
				cnt += 5;
				continue;
			}
			// Réglages des seuils de température
			if((dataAddress == ADD_PARAM_SOF_TEMP_LOWTHRESHOLD_VALUE) || (dataAddress == ADD_PARAM_SOF_TEMP_HIGHTHRESHOLD_VALUE) || (dataAddress == ADD_PARAM_SOF_TEMP_HYSTERESIS)
					|| (dataAddress == ADD_PARAM_SOF_TEMP_MEASURE_PERIOD))
			{
				// Configuration des seuils
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				USHORT usLow, usHight, usHys, usPeriod;
				if (!findAddress(pRequest,ADD_PARAM_SOF_TEMP_LOWTHRESHOLD_VALUE,&usLow) || !findAddress(pRequest,ADD_PARAM_SOF_TEMP_HIGHTHRESHOLD_VALUE,&usHight) ||
					!findAddress(pRequest,ADD_PARAM_SOF_TEMP_HYSTERESIS,&usHys) || !findAddress(pRequest,ADD_PARAM_SOF_TEMP_MEASURE_PERIOD,&usPeriod))
					continue;

				ss << "090A";
				// Sous-identifiant 0x02
				// Longueur 0x08
				ss << "0208";
				// [B0][B1] : Seuil d’alerte température bas
				ss << std::hex << std::setfill('0') << std::setw(4) << (USHORT)(pRequest->sObject[usLow].sValue.d*10);
				// [B2][B3] : Seuil d’alerte température haut
				ss << std::hex << std::setfill('0') << std::setw(4) << (USHORT)(pRequest->sObject[usHight].sValue.d*10);
				// [B4] : Valeur de l‘hystérésis
				ss << std::hex << std::setfill('0') << std::setw(2) << (USHORT)(pRequest->sObject[usHys].sValue.f*10);
				// [B5] : Période entre deux mesures en minutes (de 4 à 60 – valeur par défaut 60)
				// Note : permet d’assurer la retrocompatibilité avec les produits de versions inférieures à SE-4.0.0. Pour les versions de versions supérieures ou 
				// égales à SE-4.0.0, l’identifiant suivant doit être utilisé : Réglages de la période de mesure (0x06)
				ss << std::hex << std::setfill('0') << std::setw(2) << (USHORT) pRequest->sObject[usPeriod].sValue.by;

				setOutputDataState(pRequest,DEVIO_OK, usLow);
				setOutputDataState(pRequest,DEVIO_OK, usHight);
				setOutputDataState(pRequest,DEVIO_OK, usHys);
				setOutputDataState(pRequest,DEVIO_OK, usPeriod);
				cnt += 10;
				continue;
			}
			// Réglages des seuils de mesure d’humidité
			if((dataAddress == ADD_PARAM_SOF_HR_LOWTHRESHOLD_VALUE) || (dataAddress == ADD_PARAM_SOF_HR_HIGHTHRESHOLD_VALUE) || (dataAddress == ADD_PARAM_SOF_HR_HYSTERESIS))
			{
				// Configuration des seuils
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				USHORT usLow, usHight, usHys;
				if (!findAddress(pRequest,ADD_PARAM_SOF_HR_LOWTHRESHOLD_VALUE,&usLow) || !findAddress(pRequest,ADD_PARAM_SOF_HR_HIGHTHRESHOLD_VALUE,&usHight) ||
					!findAddress(pRequest,ADD_PARAM_SOF_HR_HYSTERESIS,&usHys))
					continue;

				ss << "0907";
				// Sous-identifiant 0x03
				// Longueur 0x05
				ss << "0305";
				// [B0] : Seuil d’alarme bas (%)
				ss << std::hex << std::setfill('0') << std::setw(2) << (USHORT)(pRequest->sObject[usLow].sValue.us);
				// [B1] : Seuil d’alarme haut (%)
				ss << std::hex << std::setfill('0') << std::setw(2) << (USHORT)(pRequest->sObject[usHight].sValue.us);
				// [B2] : Hystérésis [0 ; 10] (%)
				ss << std::hex << std::setfill('0') << std::setw(2) << (USHORT)(pRequest->sObject[usHys].sValue.us);

				setOutputDataState(pRequest,DEVIO_OK, usLow);
				setOutputDataState(pRequest,DEVIO_OK, usHight);
				setOutputDataState(pRequest,DEVIO_OK, usHys);
				cnt += 7;
				continue;
			}
			// Réglages des seuils de mesure de CO2
			if((dataAddress == ADD_PARAM_SOF_CO2_AVERAGETHRESHOLD_VALUE) || (dataAddress == ADD_PARAM_SOF_CO2_HIGHTHRESHOLD_VALUE) || (dataAddress == ADD_PARAM_SOF_CO2_HYSTERESIS))
			{
				// Configuration des seuils
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				USHORT usAvar, usHight, usHys;
				if (!findAddress(pRequest,ADD_PARAM_SOF_CO2_AVERAGETHRESHOLD_VALUE,&usAvar) || !findAddress(pRequest,ADD_PARAM_SOF_CO2_HIGHTHRESHOLD_VALUE,&usHight) ||
					!findAddress(pRequest,ADD_PARAM_SOF_CO2_HYSTERESIS,&usHys))
					continue;

				ss << "0909";
				// Sous-identifiant 0x05
				// Longueur 0x07
				ss << "0507";
				// [B0][B1] : Seuil d’alarme moyen (ppm)
				ss << std::hex << std::setfill('0') << std::setw(4) << (USHORT)(pRequest->sObject[usAvar].sValue.us);
				// [B2][B3] :  Seuil d’alarme haut (ppm)
				ss << std::hex << std::setfill('0') << std::setw(4) << (USHORT)(pRequest->sObject[usHight].sValue.us);
				// [B4]: Hystérésis [0 ; 250] (ppm)
				ss << std::hex << std::setfill('0') << std::setw(2) << (USHORT)(pRequest->sObject[usHys].sValue.us);

				setOutputDataState(pRequest,DEVIO_OK, usAvar);
				setOutputDataState(pRequest,DEVIO_OK, usHight);
				setOutputDataState(pRequest,DEVIO_OK, usHys);
				cnt += 9;
				continue;
			}
			// Réglages de la période de mesure (0x06)
			if(dataAddress == ADD_PARAM_MEASURE_PERIOD)
			{
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				// 0x05 : seuil d’alarme batterie faible, période de mesure
				ss << "0905";
				// Sous-identifiant 0x06
				// Longueur 0x03
				ss << "0603";
				// [B0] : Période entre deux mesures [1 ; 60] (minutes)
				ss << std::hex << std::setfill('0') << std::setw(2) << (USHORT) (object.sValue.us);
				setOutputDataState(object, DEVIO_OK);
				cnt += 5;
				continue;
			}
			// ACTIVATION DE L‘ACQUITTEMENT DES ALARMES (Identifiant 0x50)
			// Un message d'acquittement peut être demandé pour les messages d’alarme. 
			if(dataAddress == ADD_PARAM_ALARMS_ACKNOWLEDGMENT)
			{
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				ss << "5003";
				// 0x00 : désactiver l’acquittement des alarmes
				// 0x01 : activer l’acquittement des alarmes
				ss << std::hex << std::setfill('0') << std::setw(2) << (USHORT) (object.sValue.b);
				setOutputDataState(object, DEVIO_OK);
				cnt += 3;
				continue;
			}
			// ACTIVATION DES MESURES (0X51)
			// Activer ou désactiver unitairement la mesure des capteurs du produit
			if(dataAddress == ADD_PARAM_SOF_TEMP_ENABLE || dataAddress == ADD_PARAM_SOF_HR_ENABLE ||
				dataAddress == ADD_PARAM_SOF_CO2_ENABLE || dataAddress == ADD_PARAM_SOF_MOT_ENABLE)
			{
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				USHORT measureActivation = 0;
				USHORT usEnableTEMP, usEnableHR, usEnableCO2, usEnableMOT;
				// [b0] : (Réservé)
				// [b1] : Activation de la mesure de température
				if (findAddress(pRequest,ADD_PARAM_SOF_TEMP_ENABLE,&usEnableTEMP) && pRequest->sObject[usEnableTEMP].usState == DEVIO_TEMPORIZE)
					measureActivation += (pRequest->sObject[usEnableTEMP].sValue.b == TRUE) ? 2 : 0;
				// [b2] : Activation de la mesure d’humidité
				if (findAddress(pRequest,ADD_PARAM_SOF_HR_ENABLE,&usEnableHR) && pRequest->sObject[usEnableHR].usState == DEVIO_TEMPORIZE)
					measureActivation += (pRequest->sObject[usEnableHR].sValue.b == TRUE) ? 4 : 0;
				// [b3] : Activation de la détection de mouvement
				if (findAddress(pRequest,ADD_PARAM_SOF_MOT_ENABLE,&usEnableMOT) && pRequest->sObject[usEnableMOT].usState == DEVIO_TEMPORIZE)
					measureActivation += (pRequest->sObject[usEnableMOT].sValue.b == TRUE) ? 8 : 0;
				// [b4] : Activation de la mesure de CO2
				if (findAddress(pRequest,ADD_PARAM_SOF_CO2_ENABLE,&usEnableCO2) && pRequest->sObject[usEnableCO2].usState == DEVIO_TEMPORIZE)
					measureActivation += (pRequest->sObject[usEnableCO2].sValue.b == TRUE) ? 16 : 0;

				ss << "5103";
				ss << std::hex << std::setfill('0') << std::setw(2) << measureActivation;
				setOutputDataState(pRequest, DEVIO_OK, usEnableTEMP);
				setOutputDataState(pRequest, DEVIO_OK, usEnableHR);
				setOutputDataState(pRequest, DEVIO_OK, usEnableCO2);
				setOutputDataState(pRequest, DEVIO_OK, usEnableMOT);
				cnt += 3;
				continue;
			}
			// ACTIVATION DE LA MESURE (Identifiant 0x52)
			// Permet d’arrêter la prise de mesure de tous les capteurs du produit
			if(dataAddress == ADD_PARAM_ENABLE_MEASUREMENT)
			{
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				ss << "5203";
				// 0x00 : Désactiver la prise de mesure
				// 0x01 : Activer la prise de mesure
				ss << std::hex << std::setfill('0') << std::setw(2) << (USHORT) (object.sValue.b);
				setOutputDataState(object, DEVIO_OK);
				cnt += 3;
				continue;
			}
			// PARAMÈTRES DU RÉSEAU LORAWAN
			// Fréquence d’appairage (Identifiant 0x53)
			if(dataAddress == ADD_PARAM_PAIRING_FREQUENCY)
			{
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				ss << "5304";
				// 1 à 43200s Valeur par défaut = 86400s (LSB 2s 43200 = 86400s)
				// [B0] [B1]
				ss << std::hex << std::setfill('0') << std::setw(4) << (USHORT) (object.sValue.ui / 2);
				setOutputDataState(object, DEVIO_OK);
				cnt += 4;
				continue;
			}
			// Facteur de pondération (Identifiant 0x54)
			if(dataAddress == ADD_PARAM_WEIGHTHING_FACTOR)
			{
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				ss << "5404";
				// 1 à 65535 Valeur par défaut = 288
				// [B0] [B1]
				ss << std::hex << std::setfill('0') << std::setw(4) << (USHORT) (object.sValue.us);
				setOutputDataState(object, DEVIO_OK);
				cnt += 4;
				continue;
			}
			// Commande d’appairage (Identifiant 0x55)
			// [B0] : Durée avant l’appairage en heure (valeur signée en heure [0;255])
			// [B1…B8] : AppEui (MSB en premier)
			// [B9…B24] : AppKey (MSB en premier)


			// ACTIVATION DES ALARMES (0X56)
			if(dataAddress == ADD_PARAM_SOF_TEMP_ENABLE_ALARM || dataAddress == ADD_PARAM_SOF_HR_ENABLE_ALARM || dataAddress == ADD_PARAM_SOF_CO2_ENABLE_ALARM)
			{
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				USHORT alarmActivation = 0;
				USHORT usEnableAlarmTEMP, usEnableAlarmHR, usEnableAlarmCO2;	
				// [b1] : Activation de l’alarme de température
				if (findAddress(pRequest,ADD_PARAM_SOF_TEMP_ENABLE_ALARM,&usEnableAlarmTEMP) && pRequest->sObject[usEnableAlarmTEMP].usState == DEVIO_TEMPORIZE)
					alarmActivation += (pRequest->sObject[usEnableAlarmTEMP].sValue.b == TRUE) ? 2 : 0;
				// [b2] : Activation de l’alarme d’humidité
				if (findAddress(pRequest,ADD_PARAM_SOF_HR_ENABLE_ALARM,&usEnableAlarmHR) && pRequest->sObject[usEnableAlarmHR].usState == DEVIO_TEMPORIZE)
					alarmActivation += (pRequest->sObject[usEnableAlarmHR].sValue.b == TRUE) ? 4 : 0;
				// [b4] : Activation de l’alarme de CO2
				if (findAddress(pRequest,ADD_PARAM_SOF_CO2_ENABLE_ALARM,&usEnableAlarmCO2) && pRequest->sObject[usEnableAlarmCO2].usState == DEVIO_TEMPORIZE)
					alarmActivation += (pRequest->sObject[usEnableAlarmCO2].sValue.b == TRUE) ? 16 : 0;
				
				ss << "5603";
				ss << std::hex << std::setfill('0') << std::setw(2) << alarmActivation;
				setOutputDataState(pRequest, DEVIO_OK, usEnableAlarmTEMP);
				setOutputDataState(pRequest, DEVIO_OK, usEnableAlarmHR);
				setOutputDataState(pRequest, DEVIO_OK, usEnableAlarmCO2);
				cnt += 3;
				continue;
			}		
			// CALENDRIER (0X57)
			// CHANGEMENT D’HEURE (ETE/HIVER) (0X58)
			if(dataAddress == ADD_PARAM_ENABLE_TIME_CHANGE || dataAddress == ADD_PARAM_DEFAULT_TIME)
			{
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				USHORT timeChnage = 0;
				USHORT usTimeChange, usDefaultTime;	
				// [b0] : Activation du changement d’heure (été/hiver) 
				// 0x00 : Désactiver le changement d’heure
				// 0x01 : Activer le changement d’heure
				if (findAddress(pRequest,ADD_PARAM_ENABLE_TIME_CHANGE,&usTimeChange) && pRequest->sObject[usTimeChange].usState == DEVIO_TEMPORIZE)
					timeChnage += (pRequest->sObject[usTimeChange].sValue.b == TRUE) ? 1 : 0;
				// [b1] : Sélection de l’heure par défaut (été/hiver)
				// 0x00 : Heure d’hiver
				// 0x01 : Heure d’été
				if (findAddress(pRequest,ADD_PARAM_DEFAULT_TIME,&usDefaultTime) && pRequest->sObject[usDefaultTime].usState == DEVIO_TEMPORIZE)
					timeChnage += (pRequest->sObject[usDefaultTime].sValue.b == TRUE) ? 2 : 0;
				
				ss << "5803";
				ss << std::hex << std::setfill('0') << std::setw(2) << timeChnage;
				setOutputDataState(pRequest, DEVIO_OK, usTimeChange);
				setOutputDataState(pRequest, DEVIO_OK, usDefaultTime);
				cnt += 3;
				continue;
			}
			// ACTIVATION DE LA LED (0X59)
			// L’activation ou la désactivation de l’allumage de la LED sur dépassement de seuils de CO2.
			if(dataAddress == ADD_PARAM_SOF_CO2_ENABLE_LED)
			{
				if(object.usState != DEVIO_TEMPORIZE)
					continue;

				ss << "5903";
				// 0x00 : Désactiver la LED
				// 0x01 : Activer la LED
				ss << std::hex << std::setfill('0') << std::setw(2) << (USHORT) (object.sValue.b);
				setOutputDataState(object, DEVIO_OK);
				cnt += 3;
				continue;
			}
		}
		
		if (cnt == 1)
			return "";

		++cnt;
		// Longueur 0x03 à n 
		ssDownlink << std::hex << std::setfill('0') << std::setw(2) << cnt;
		// Données
		ssDownlink << ss.str();
		return ssDownlink.str();
	}

	std::string EncoderFactory::DownlinkEncoder(std::string Updata, PDEVIO_SRV_READWRITE pRequest, std::string model, bool write)
	{
		int port = -1;
		return DownlinkEncoder(Updata, pRequest, model, port, write);
	}

	std::string EncoderFactory::DownlinkEncoder(std::string Updata, PDEVIO_SRV_READWRITE pRequest, std::string model, int& port, bool write)
	{
		bool dataAddressManager = (m_interface == "sigfox" || (m_interface == "orange")|| (m_interface == "LoRaWan"))? true : false;
		setInputDataState(pRequest,DEVIO_NO_BD_REFRESH);
		std::stringstream ssDownlink;

		USHORT usIndexPayload, usIndexCmdMarche, usIndexFrequence, usIndexAdeunisCode, usIndexOutputsStatus;
		USHORT usIndexConfId1, usIndexConfId2, usIndexConfId3, usIndexValueConfId1, usIndexValueConfId2, usIndexValueConfId3;

		if(strstr(model.c_str(),MODEL_ACW_V2))
		{
			return DownlinkEncoderAcwV2(Updata, pRequest, model, write);
		}
		else if(strstr(model.c_str(),MODEL_ACW_V3))
		{
			return DownlinkEncoderAcwV3(Updata, pRequest, model, write, m_interface == "sigfox", dataAddressManager);
		}
		else if(strstr(model.c_str(),MODEL_SOFREL_IOT_SENSOR_TEMP) || strstr(model.c_str(),MODEL_SOFREL_IOT_SENSOR_TEMP_S) ||
			strstr(model.c_str(),MODEL_SOFREL_IOT_SENSOR_TEMP_HR) || strstr(model.c_str(),MODEL_SOFREL_IOT_SENSOR_TEMP_HR_S) ||
			strstr(model.c_str(),MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2) || strstr(model.c_str(),MODEL_SOFREL_IOT_SENSOR_TEMP_HR_CO2_S))
		{
			return DownlinkEncoderSofrel(Updata, pRequest, model, write, port, dataAddressManager);
		}
		else if (findAddress(pRequest, ADD_PAY_LOAD_W, &usIndexPayload))
		{
			if(pRequest->sObject[usIndexPayload].usState == DEVIO_TEMPORIZE && pRequest->sObject[usIndexPayload].sValue.sBuffer.usLength <= 16)
			{
				setOutputAllDataState(pRequest,DEVIO_OK);
				return std::string((char*)pRequest->sObject[usIndexPayload].sValue.sBuffer.pvData, pRequest->sObject[usIndexPayload].sValue.sBuffer.usLength);
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: data(%s) not write") % pRequest->sObject[usIndexPayload].aucAddress;
				return "";
			}
		}
		else if (findAddress(pRequest,ADD_SECBOX_CMD_MARCHE,&usIndexCmdMarche) && findAddress(pRequest,ADD_SECBOX_FREQUENCE,&usIndexFrequence))
		{
			if (pRequest->sObject[usIndexCmdMarche].usState == DEVIO_TEMPORIZE || pRequest->sObject[usIndexFrequence].usState == DEVIO_TEMPORIZE)
			{
				if(pRequest->sObject[usIndexCmdMarche].sValue.b == FALSE)
					ssDownlink << "0";
				else
					ssDownlink << "1";
				
				if(pRequest->sObject[usIndexFrequence].sValue.by == 0)
					pRequest->sObject[usIndexFrequence].sValue.by = 1;
				USHORT usFrequence = pRequest->sObject[usIndexFrequence].sValue.by;
				
				ssDownlink << std::hex << std::setfill('0') 
							<< std::setw(2) <<  usFrequence;

				setOutputAllDataState(pRequest,DEVIO_OK);
				ssDownlink << "0000000000000";
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: CMD_MARCHE or FREQUENCE not write");
				return "";
			}
		}
		else if(strstr(model.c_str(),MODEL_ADEUNIS_DRY_CONTACTS_V2) || strstr(model.c_str(),MODEL_ADEUNIS_COMFORT_V2)
			|| strstr(model.c_str(),MODEL_ADEUNIS_TEMP_V4))
		{
			USHORT usRebbotDelay;
			USHORT usYearTime, usMonthTime, usDayTime, usHourTime,usMinuteTime, usSecondTime, usClockDrift;
			if (findAddress(pRequest,ADD_REBOOT_DELAY,&usRebbotDelay) && pRequest->sObject[usRebbotDelay].usState == DEVIO_TEMPORIZE)
			{
				// This frame (0x48), allows to reboot the device
				ssDownlink << "48";
				ssDownlink << std::hex << std::setfill('0') << std::setw(4) << (USHORT)pRequest->sObject[usRebbotDelay].sValue.us;
				if(m_interface == "sigfox") ssDownlink << "0000000000";
				setOutputDataState(pRequest,DEVIO_OK,usRebbotDelay);
			}
			else if (findAddress(pRequest,ADD_YEAR_TIME,&usYearTime) && findAddress(pRequest,ADD_MONTH_TIME,&usMonthTime) 
				&& findAddress(pRequest,ADD_DAY_TIME,&usDayTime) && findAddress(pRequest,ADD_HOUR_TIME,&usHourTime)
				&& findAddress(pRequest,ADD_MINUTE_TIME,&usMinuteTime) && findAddress(pRequest,ADD_SECOND_TIME,&usSecondTime)
				&& findAddress(pRequest,ADD_CLOCK_DRIFT,&usClockDrift))
			{
				ssDownlink << "49";
				if(pRequest->sObject[usYearTime].usState == DEVIO_TEMPORIZE || pRequest->sObject[usMonthTime].usState == DEVIO_TEMPORIZE
					|| pRequest->sObject[usDayTime].usState == DEVIO_TEMPORIZE || pRequest->sObject[usHourTime].usState == DEVIO_TEMPORIZE
					|| pRequest->sObject[usMinuteTime].usState == DEVIO_TEMPORIZE || pRequest->sObject[usSecondTime].usState == DEVIO_TEMPORIZE)
				{	// This frame (0x49), allows to set the time of the device (EPOCH2013 1 January 2013 00:00:00) -> 0xFFFFFFFF value to not change current time
					unsigned long eproch2013Offset = 1356998400;
					struct tm date;
					date.tm_year = (int)(pRequest->sObject[usYearTime].sValue.us - 1900);
					date.tm_mon = (int)(pRequest->sObject[usMonthTime].sValue.by -1);
					date.tm_mday = (int)(pRequest->sObject[usDayTime].sValue.by);
					date.tm_hour = (int)(pRequest->sObject[usHourTime].sValue.by);
					date.tm_min = (int)(pRequest->sObject[usMinuteTime].sValue.by);
					date.tm_sec = (int)(pRequest->sObject[usSecondTime].sValue.by);
					date.tm_isdst = -1;
					time_t ts = _mkgmtime(&date);

					ssDownlink << std::hex << std::setfill('0') << std::setw(8) << (unsigned long )(ts - eproch2013Offset);
					setOutputDataState(pRequest,DEVIO_OK,usYearTime);
					setOutputDataState(pRequest,DEVIO_OK,usMonthTime);
					setOutputDataState(pRequest,DEVIO_OK,usDayTime);
					setOutputDataState(pRequest,DEVIO_OK,usHourTime);
					setOutputDataState(pRequest,DEVIO_OK,usMinuteTime);
					setOutputDataState(pRequest,DEVIO_OK,usSecondTime);
					// Clock drift compensation -> Use 0x80 value to not change current drift compensation
					// -100 to 100 (-10.0 to 10.0 seconds per day).
					if (pRequest->sObject[usClockDrift].usState == DEVIO_TEMPORIZE)
					{
						std::stringstream ss;
						ss << std::hex << std::setfill('0') << std::setw(2) << (short)(pRequest->sObject[usClockDrift].sValue.f * 10);

						std::string clockDrift = ss.str();
						clockDrift = (clockDrift.length() == 4) ? clockDrift.substr(2, 2).c_str() : clockDrift;
						ssDownlink << clockDrift;
						setOutputDataState(pRequest,DEVIO_OK,usClockDrift);
					}
					else
						ssDownlink << "80";
				}
				else if (pRequest->sObject[usClockDrift].usState == DEVIO_TEMPORIZE)
				{	// Clock drift compensation -> Use 0x80 value to not change current drift compensation
					// -100 to 100 (-10.0 to 10.0 seconds per day).	
					std::stringstream ss;
					ss << std::hex << std::setfill('0') << std::setw(2) << (short)(pRequest->sObject[usClockDrift].sValue.f * 10);

					std::string clockDrift = ss.str();
					clockDrift = (clockDrift.length() == 4) ? clockDrift.substr(2, 2).c_str() : clockDrift;

					ssDownlink << "FFFFFFFF";
					ssDownlink << clockDrift;
					setOutputDataState(pRequest,DEVIO_OK,usClockDrift);
				}

				if(m_interface == "sigfox") ssDownlink << "0000";
			}	
		}
		else if(strstr(model.c_str(),MODEL_ADEUNIS_COMFORT))
		{
			if (!findAddress(pRequest,ADD_ADEUNIS_DOWN_CODE,&usIndexAdeunisCode))
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: not find all Data in Request");
				return "";
			}

			USHORT usDownCode = pRequest->sObject[usIndexAdeunisCode].sValue.us;
			if (pRequest->sObject[usIndexAdeunisCode].usState == DEVIO_TEMPORIZE && (usDownCode == 1 || usDownCode == 2))
			{
				ssDownlink << std::hex << std::setfill('0') 
							<< std::setw(2) << usDownCode;

				if(m_interface == "sigfox")
					ssDownlink << "00000000000000";
				setOutputDataState(pRequest,DEVIO_OK,usIndexAdeunisCode);
			}
		}
		else if (model.find(MODEL_ADEUNIS_DELTA_P) != std::string::npos || model.find(MODEL_ADEUNIS_TEMP_V3) != std::string::npos || model.find(MODEL_ADEUNIS_PULSE) != std::string::npos
			|| model.find(MODEL_ADEUNIS_MOTION) != std::string::npos || model.find(MODEL_ADEUNIS_ANALOG) != std::string::npos)
		{
			return DownlinkEncoderAdeunisNew(Updata, pRequest, model, write, m_interface == "sigfox", dataAddressManager);
		}
		else if (model.find(MODEL_ADEUNIS_MODBUS) != std::string::npos)
		{
			std::string blocAddress((PSZ)pRequest->aucBlocAddress);
			boost::regex reRegModbusWrite("(?:[0-9a-fA-F]*_)?([0-9]*)/([0-9]*)");
			boost::smatch what;
			if (boost::regex_match(blocAddress, what, reRegModbusWrite))
			{
				USHORT slaveAddress = (unsigned short)atoi(what.str(1).c_str());
				USHORT firstRegister = (unsigned short)atoi(what.str(2).c_str());
				return DownlinkEncoderAdeunisModbusWrite(Updata, pRequest, model, write, m_interface == "sigfox", dataAddressManager, firstRegister, slaveAddress);
			}
			else
				return DownlinkEncoderAdeunisModbus(Updata, pRequest, model, write, m_interface == "sigfox", dataAddressManager);
		}
		else if (model.find(MODEL_ADEUNIS_TIC) != std::string::npos)
		{
			if (findAddress(pRequest, ADD_ADEUNIS_DOWN_CODE, &usIndexAdeunisCode))
			{
				USHORT usDownCode = pRequest->sObject[usIndexAdeunisCode].sValue.us;
				if (pRequest->sObject[usIndexAdeunisCode].usState == DEVIO_TEMPORIZE && (usDownCode == 1 || usDownCode == 2))
				{
					ssDownlink << std::hex << std::setfill('0')
						<< std::setw(2) << usDownCode;

					if (m_interface == "sigfox")
						ssDownlink << "00000000000000";

					setOutputDataState(pRequest, DEVIO_OK, usIndexAdeunisCode);
					return ssDownlink.str();
				}
			}
			return "";
		}
		else if (strstr(model.c_str(), MODEL_ADEUNIS_TEMP) || strstr(model.c_str(), MODEL_ADEUNIS_DRY_CONTACTS)
			|| strstr(model.c_str(), MODEL_ADEUNIS_DRY_CONTACTS_V2))
		{
			if (!findAddress(pRequest,ADD_ADEUNIS_DOWN_CODE,&usIndexAdeunisCode) || !findAddress(pRequest,ADD_CONFID1,&usIndexConfId1) ||
				!findAddress(pRequest,ADD_CONFID2,&usIndexConfId2) || !findAddress(pRequest,ADD_CONFID3,&usIndexConfId3) || 
				!findAddress(pRequest,ADD_CONFID1_VALUE,&usIndexValueConfId1) || !findAddress(pRequest,ADD_CONFID2_VALUE,&usIndexValueConfId2) || 
				!findAddress(pRequest,ADD_CONFID3_VALUE,&usIndexValueConfId3))
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: not find all Data in Request");
				return "";
			}

			if (!findAddress(pRequest,ADD_OUTPUTS_STATE,&usIndexOutputsStatus) &&
				strstr(model.c_str(),MODEL_ADEUNIS_DRY_CONTACTS))
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: OUTPUTS_STATE not found");
				return "";
			}

			// Down Code 1 : il générera une trame de configuration du produit (0x10).
			// Down Code 2 : il générera une trame de configuration réseau (0x20).
			// Down Code 5 : cela générera une trame KEEP ALIVE (0x30) -> MODEL_ADEUNIS_DRY_CONTACTS_V2.
			USHORT usDownCode = pRequest->sObject[usIndexAdeunisCode].sValue.us;
			if (pRequest->sObject[usIndexAdeunisCode].usState == DEVIO_TEMPORIZE &&
				(usDownCode == 1 || usDownCode == 2 || usDownCode == 5))
			{
				ssDownlink << std::hex << std::setfill('0') 
							<< std::setw(2) << usDownCode;

				if(m_interface == "sigfox")
					ssDownlink << "00000000000000";
				setOutputDataState(pRequest,DEVIO_OK,usIndexAdeunisCode) ;
			}
			else if (pRequest->sObject[usIndexOutputsStatus].usState == DEVIO_TEMPORIZE)
			{
				USHORT usOutputsStatus = pRequest->sObject[usIndexOutputsStatus].sValue.us;
				ssDownlink << "03";
				ssDownlink << std::hex << std::setfill('0') 
							<< std::setw(2) << usOutputsStatus;

				if(m_interface == "sigfox")
					ssDownlink << "000000000000";
				setOutputDataState(pRequest,DEVIO_OK,usIndexOutputsStatus) ;
			}
			else if( pRequest->sObject[usIndexValueConfId1].usState == DEVIO_TEMPORIZE ||
						pRequest->sObject[usIndexValueConfId2].usState == DEVIO_TEMPORIZE ||
						pRequest->sObject[usIndexValueConfId3].usState == DEVIO_TEMPORIZE )
			{
				USHORT usDownlinkSize = 7;
				typedef std::pair<USHORT,USHORT> ConfIdValues_Pair;
				std::map<USHORT,USHORT> ConfIdValues;
				ConfIdValues.clear();

				if (pRequest->sObject[usIndexValueConfId1].usState == DEVIO_TEMPORIZE)
					ConfIdValues.insert(ConfIdValues_Pair(usIndexConfId1, usIndexValueConfId1));

				if (pRequest->sObject[usIndexValueConfId2].usState == DEVIO_TEMPORIZE)
					ConfIdValues.insert(ConfIdValues_Pair(usIndexConfId2, usIndexValueConfId2));

				if (pRequest->sObject[usIndexValueConfId3].usState == DEVIO_TEMPORIZE)
					ConfIdValues.insert(ConfIdValues_Pair(usIndexConfId3, usIndexValueConfId3));

				if(ConfIdValues.size() == 0)
					return "";

				ssDownlink << "41";

				USHORT IndexConfId1 = 0 ,IndexValueConfId1=0;
				ULONG ulTime1 = 0 ;
				if (ConfIdValues.size() == 1)
				{
					IndexConfId1 = ConfIdValues.begin()->first;
					IndexValueConfId1 = ConfIdValues.begin()->second;
					ulTime1 = pRequest->sObject[ConfIdValues.begin()->second].sTime.ulTimeT;
					ConfIdValues.erase(ConfIdValues.begin()->first);

					ssDownlink << AdeunisFrames(pRequest,usDownlinkSize,IndexConfId1,IndexValueConfId1);
				}
				else if (ConfIdValues.size() == 2)
				{
					IndexConfId1 = ConfIdValues.begin()->first;
					IndexValueConfId1 = ConfIdValues.begin()->second;
					ulTime1 = pRequest->sObject[ConfIdValues.begin()->second].sTime.ulTimeT;
					ConfIdValues.erase(ConfIdValues.begin()->first);

					USHORT IndexConfId2 = ConfIdValues.begin()->first;
					USHORT IndexValueConfId2 = ConfIdValues.begin()->second;
					ULONG  ulTime2 = pRequest->sObject[ConfIdValues.begin()->second].sTime.ulTimeT;
					ConfIdValues.erase(ConfIdValues.begin()->first);

					if(ulTime1 < ulTime2)
						ssDownlink << AdeunisFrames(pRequest,usDownlinkSize,IndexConfId1,IndexValueConfId1)
									<< AdeunisFrames(pRequest,usDownlinkSize,IndexConfId2,IndexValueConfId2);
					else
						ssDownlink << AdeunisFrames(pRequest,usDownlinkSize,IndexConfId2,IndexValueConfId2)
									<< AdeunisFrames(pRequest,usDownlinkSize,IndexConfId1,IndexValueConfId1);
				}
				else if(ConfIdValues.size() == 3)
				{
					ULONG  ulTime1 = pRequest->sObject[usIndexValueConfId1].sTime.ulTimeT;
					ULONG  ulTime2 = pRequest->sObject[usIndexValueConfId2].sTime.ulTimeT;
					ULONG  ulTime3 = pRequest->sObject[usIndexValueConfId3].sTime.ulTimeT;

					if (ulTime1 < ulTime2 && ulTime1 < ulTime3)
					{
						ssDownlink << AdeunisFrames(pRequest,usDownlinkSize,usIndexConfId1,usIndexValueConfId1);
						if(ulTime2 < ulTime3)
							ssDownlink << AdeunisFrames(pRequest,usDownlinkSize,usIndexConfId2,usIndexValueConfId2)
										<< AdeunisFrames(pRequest,usDownlinkSize,usIndexConfId3,usIndexValueConfId3);
						else
							ssDownlink << AdeunisFrames(pRequest,usDownlinkSize,usIndexConfId3,usIndexValueConfId3) 
										<< AdeunisFrames(pRequest,usDownlinkSize,usIndexConfId2,usIndexValueConfId2);
					}
					else if (ulTime2 < ulTime1 && ulTime2 < ulTime3)
					{
						ssDownlink << AdeunisFrames(pRequest,usDownlinkSize,usIndexConfId2,usIndexValueConfId2);
						if(ulTime1 < ulTime3)
							ssDownlink << AdeunisFrames(pRequest,usDownlinkSize,usIndexConfId1,usIndexValueConfId1)
										<< AdeunisFrames(pRequest,usDownlinkSize,usIndexConfId3,usIndexValueConfId3);
						else
							ssDownlink << AdeunisFrames(pRequest,usDownlinkSize,usIndexConfId3,usIndexValueConfId3) 
										<< AdeunisFrames(pRequest,usDownlinkSize,usIndexConfId1,usIndexValueConfId1);
					}
					else if (ulTime3 < ulTime1 && ulTime3 < ulTime2)
					{
						ssDownlink << AdeunisFrames(pRequest,usDownlinkSize,usIndexConfId3,usIndexValueConfId3);
						if(ulTime1 < ulTime2)
							ssDownlink << AdeunisFrames(pRequest,usDownlinkSize,usIndexConfId1,usIndexValueConfId1)
										<< AdeunisFrames(pRequest,usDownlinkSize,usIndexConfId2,usIndexValueConfId2);
						else
							ssDownlink << AdeunisFrames(pRequest,usDownlinkSize,usIndexConfId2,usIndexValueConfId2) 
										<< AdeunisFrames(pRequest,usDownlinkSize,usIndexConfId1,usIndexValueConfId1);
					}
				}
				else
					return "";

				if(usDownlinkSize>=1)
				{
					ssDownlink << "FF";
					for (USHORT i = 1; i < usDownlinkSize;i++)
					{
						ssDownlink << "00";
					}
				}
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: ADEUNIS_DOWN_CODE or CONFIDX_VALUE not write");
				return "";
			}
		}
		else if (model.find(MODEL_NKE_INO) != std::string::npos)
		{
			for (int index = 1; index <= 4; ++index)
			{
				USHORT usIndexRelayCmd, usIndexRelayToggle, usIndexRelayPulse, usIndexRelayPulseTime;
				if ((findAddress(pRequest, (boost::format(ADD_RELAYx_CMD) % index).str(), &usIndexRelayCmd)) 
					&& pRequest->sObject[usIndexRelayCmd].usState == DEVIO_TEMPORIZE)
				{
					BOOL relayCmd = pRequest->sObject[usIndexRelayCmd].sValue.b;
					ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (((index - 1) & 0x07 )<< 5) + 0x11;
					ssDownlink << "500006" << std::string(relayCmd ? "01":"00");
					setOutputDataState(pRequest, DEVIO_OK, usIndexRelayCmd);
					return ssDownlink.str();
				}
				else if((findAddress(pRequest, (boost::format(ADD_RELAYx_TOGGLE) % index).str(), &usIndexRelayToggle)) 
					&& pRequest->sObject[usIndexRelayToggle].usState == DEVIO_TEMPORIZE)
				{
					BOOL relayToggle = pRequest->sObject[usIndexRelayToggle].sValue.b;
					if(relayToggle)
					{
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (((index - 1) & 0x07) << 5) + 0x11;
						ssDownlink << "50000602";
					}
					setOutputDataState(pRequest, DEVIO_OK, usIndexRelayToggle);
					return ssDownlink.str();
				}
				else if((findAddress(pRequest, (boost::format(ADD_RELAYx_PULSE) % index).str(), &usIndexRelayPulse)) 
					&& (findAddress(pRequest, (boost::format(ADD_RELAYx_PULSETIME) % index).str(), &usIndexRelayPulseTime)) 
					&& pRequest->sObject[usIndexRelayPulse].usState == DEVIO_TEMPORIZE)
				{
					BOOL relayPulse = pRequest->sObject[usIndexRelayPulse].sValue.b;
					USHORT relayPulsetime = (USHORT)pRequest->sObject[usIndexRelayPulseTime].sValue.by;
					if(relayPulse)
					{
						ssDownlink << std::hex << std::setfill('0') << std::setw(2) << (((index - 1) & 0x07) << 5) + 0x11;
						ssDownlink << "500006F0";
						ssDownlink << std::hex << std::setfill('0') 
									<< std::setw(2) << relayPulsetime;
					}
					
					setOutputDataState(pRequest, DEVIO_OK, usIndexRelayPulse);

					if(pRequest->sObject[usIndexRelayPulseTime].usState == DEVIO_TEMPORIZE)
						setOutputDataState(pRequest, DEVIO_OK, usIndexRelayPulseTime);
					return ssDownlink.str();
				}
			}

			return "";
		}
		else if (model.find(MODEL_NKE_PILOT) != std::string::npos)
		{
			USHORT usIndexModeCmd;
			if ( !findAddress(pRequest, ADD_MODE_CMD, &usIndexModeCmd) )
				return "";

			USHORT usCount =0;
			for (USHORT i = 0; i < pRequest->usNumberOfData; i++)
			{
				if (pRequest->sObject[i].usState == DEVIO_TEMPORIZE)
					usCount++;
			}
			if (usCount == 0)
				return "";

			BYTE modeCmd = pRequest->sObject[usIndexModeCmd].sValue.by;
			if (modeCmd > 5)
				return "";

			setOutputAllDataState(pRequest,DEVIO_OK);
			return "110500130055200" + std::string('0' + modeCmd, 1);
		}
		else if (model.find(MODEL_NEXELEC_INSAFE_PILOT) != std::string::npos || model.find(MODEL_NEXELEC_INSAFE_CARBON) != std::string::npos || model.find(MODEL_NEXELEC_INSAFE_CARBON_V2) != std::string::npos)
		{
			return DownlinkEncoderNexelec(Updata, pRequest, model, write, m_interface == "sigfox", dataAddressManager, port);
		}
		else if (model.find(MODEL_NEXELEC_FEEL) != std::string::npos || model.find(MODEL_NEXELEC_RISE) != std::string::npos || 
			model.find(MODEL_NEXELEC_MOVE) != std::string::npos || model.find(MODEL_NEXELEC_SIGN) != std::string::npos)
		{
			return DownlinkEncoderFeelRiseMoveSignNexelec(Updata, pRequest, model, write, m_interface == "sigfox", dataAddressManager, port);
		}
		else if (model.find(MODEL_NEXELEC_ATMO_LORA) != std::string::npos )
		{
			return DownlinkEncoderAtmoNexelec(Updata, pRequest, port);
		}
		else if (model.find(MODEL_SENSUS_POLLUTHERM) != std::string::npos)
		{
			return DownlinkEncoderSensus(Updata, pRequest, model, write, port, m_interface == "sigfox");
		}
		else if(model.find(MODEL_SMILIO_Action_RC1) != std::string::npos || model.find(MODEL_SMILIO_Action_RC2) != std::string::npos || model.find(MODEL_SMILIO_Action_RC3) != std::string::npos)
		{
			return DownlinkEncoderSmilioAction(Updata, pRequest, port);
		}
		else if (model.find(MODEL_ENLESS_LORAWAN_600_021) != std::string::npos ||
					model.find(MODEL_ENLESS_LORAWAN_600_022) != std::string::npos ||
					model.find(MODEL_ENLESS_LORAWAN_600_023) != std::string::npos ||
					model.find(MODEL_ENLESS_LORAWAN_600_031) != std::string::npos ||
					model.find(MODEL_ENLESS_LORAWAN_600_036) != std::string::npos ||
					model.find(MODEL_ENLESS_LORAWAN_600_037) != std::string::npos ||
					model.find(MODEL_ENLESS_LORAWAN_600_038) != std::string::npos ||
					model.find(MODEL_ENLESS_LORAWAN_600_039) != std::string::npos ||
					model.find(MODEL_ENLESS_LORAWAN_600_232) != std::string::npos ||
					model.find(MODEL_ENLESS_LORAWAN_600_035) != std::string::npos ||
					model.find(MODEL_ENLESS_LORAWAN_600_034) != std::string::npos ||
					model.find(MODEL_ENLESS_LORAWAN_600_032) != std::string::npos ||
					model.find(MODEL_ENLESS_LORAWAN_600_033) != std::string::npos ||
					model.find(MODEL_ENLESS_LORAWAN_600_233) != std::string::npos)
		{
			return DownlinkEncoderEnlessLoRaWAN(Updata, pRequest, model, port);
		}

		else if((strstr(model.c_str(),MODEL_ENLESS_TEMP_V2)) ||(strstr(model.c_str(),MODEL_ENLESS_TEMP_HUM_V2)) ||(strstr(model.c_str(),MODEL_ENLESS_PULSE_V2))
			||(strstr(model.c_str(),MODEL_ENLESS_CONTACT_V2)) || (strstr(model.c_str(),MODEL_ENLESS_TEMP_PT100_V2)))
		{
			int devicetype = 0;
			std::stringstream ssDevicetype;
			if(m_interface == "sigfox")
			{
				if(Updata.size() >= 14)
				{
					if(Updata.substr(0,12) == "434f4e464947" )
					{
						devicetype = (int) atoi(Updata.substr(12,2).c_str());	
					}
					else
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: Downlink not supported for this Up message:%s ") % Updata;
						//setOutputAllDataState(pRequest,DEVIO_NOT_SUPPORTED);
						return "";
					}
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: Downlink not supported for this Up message:%s ") % Updata;
					//setOutputAllDataState(pRequest,DEVIO_NOT_SUPPORTED);
					return "";
				}
			}
			else
			{
				if(strstr(model.c_str(),MODEL_ENLESS_TEMP_V2))
					devicetype = TX_TEMP;
				else if(strstr(model.c_str(),MODEL_ENLESS_TEMP_PT100_V2))
					devicetype = TX_PT_100;
				else if(strstr(model.c_str(),MODEL_ENLESS_TEMP_HUM_V2))
					devicetype = TX_TEMP_HUM;
				else if(strstr(model.c_str(),MODEL_ENLESS_PULSE_V2))
					devicetype = TX_PULSE;
				else if(strstr(model.c_str(),MODEL_ENLESS_CONTACT_V2))
					devicetype = TX_CONTACT;
			}


			USHORT usIndexHighTemp,usIndexLowTemp,usIndexHigHum,usIndexLowHum,usIndexLowPulseCount,usIndexHightPulseCount,usIndexTriggerPeriod,usIndexPeriodZeroCount;
			USHORT usIndexTransmitInterval,usIndexTwuUpdatePeriod,usIndexTemperatureSamplingPeriod,usIndexTwu,usIndexRbe;
			switch(devicetype)
			{
				case TX_TEMP :
				case TX_PT_100 :
					if ( findAddress(pRequest,ADD_LOW_TEMP_TRIGGER,&usIndexLowTemp) && findAddress(pRequest,ADD_HIGH_TEMP_TRIGGER,&usIndexHighTemp)
						&& findAddress(pRequest,ADD_TEMP_SAMPLING_PERIOD,&usIndexTemperatureSamplingPeriod) && findAddress(pRequest,ADD_TWU_UPDATE_PERIOD,&usIndexTwuUpdatePeriod)
						&& findAddress(pRequest,ADD_TWU,&usIndexTwu) && findAddress(pRequest,ADD_RBE,&usIndexRbe) && findAddress(pRequest,ADD_TRANSMIT_INTERVAL,&usIndexTransmitInterval))
					{
						USHORT usCount =0;
						for(USHORT i= 0; i < pRequest->usNumberOfData; i++ )
						{
							if(pRequest->sObject[i].usState == DEVIO_TEMPORIZE)
								usCount++;
						}
						if((usCount == 0)&&(pRequest->sObject[usIndexTransmitInterval].sValue.us == 0))	
							return "";
						
						BOOL Twu = pRequest->sObject[usIndexTwu].sValue.b;
						BOOL Rbe = pRequest->sObject[usIndexRbe].sValue.b;

						if((pRequest->sObject[usIndexLowTemp].usState == DEVIO_TEMPORIZE) || (pRequest->sObject[usIndexHighTemp].usState == DEVIO_TEMPORIZE)
							|| (pRequest->sObject[usIndexTemperatureSamplingPeriod].usState == DEVIO_TEMPORIZE) ||Rbe)
						{			
							if(!Rbe)
								pRequest->sObject[usIndexRbe].sValue.b =TRUE;

							if((pRequest->sObject[usIndexTwuUpdatePeriod].usState == DEVIO_TEMPORIZE)||Twu)
							{
								if(!Twu)
									pRequest->sObject[usIndexTwu].sValue.b = TRUE;

								ssDevicetype << std::hex << std::setfill('0') 
												<< std::setw(2) << ((devicetype &0x0F) + 0x10 + 0x20);
							}
							else
								ssDevicetype << std::hex << std::setfill('0') 
												<< std::setw(2) << ((devicetype &0x0F) + 0x20);
						}
						else if((pRequest->sObject[usIndexTwuUpdatePeriod].usState == DEVIO_TEMPORIZE)||Twu)
						{
							if(!Twu)
								pRequest->sObject[usIndexTwu].sValue.b = TRUE;

							ssDevicetype << std::hex << std::setfill('0') 
											<< std::setw(2) << ((devicetype &0x0F) + 0x10);
						}
						else
						{
							ssDevicetype << std::hex << std::setfill('0') 
											<< std::setw(2) << (devicetype &0x0F);
						}

						USHORT interval = pRequest->sObject[usIndexTransmitInterval].sValue.us;
						if( (interval > ((23*60)+59))||
							(interval < 1)	)
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: data(%s) invalid value = %d ") % pRequest->sObject[usIndexTransmitInterval].aucAddress % interval;
							pRequest->sObject[usIndexTransmitInterval].usState = DEVIO_ILLEGAL;
							return "";
						}
						USHORT hours = interval/60;
						USHORT minutes = interval%60;

						ssDownlink << ssDevicetype.str()
									<<std::hex << std::setfill('0')
									<< std::setw(2) <<  hours
									<< std::setw(2) <<  minutes;
						
						SHORT LowTemp = pRequest->sObject[usIndexLowTemp].sValue.s;
						SHORT HighTemp = pRequest->sObject[usIndexHighTemp].sValue.s;
						USHORT TemperatureSamplingPeriod = pRequest->sObject[usIndexTemperatureSamplingPeriod].sValue.us;
						USHORT TwuUpdatePeriod = pRequest->sObject[usIndexTwuUpdatePeriod].sValue.us;

						ssDownlink << std::hex << std::setfill('0') 
									<< std::setw(2) << GetTemperatureTrigger(LowTemp)
									<< std::setw(2) << GetTemperatureTrigger(HighTemp) <<"0000"
									<< std::setw(2) << ((TwuUpdatePeriod &0x1F) + ((TemperatureSamplingPeriod <<5) &0xE0));

						setOutputAllDataState(pRequest,DEVIO_OK);
					}
					else
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: not find all Data in Request");
						return "";
					}
				break;
				case TX_TEMP_HUM :
					if(findAddress(pRequest,ADD_LOW_TEMP_TRIGGER,&usIndexLowTemp) && findAddress(pRequest,ADD_HIGH_TEMP_TRIGGER,&usIndexHighTemp)
						&& findAddress(pRequest,ADD_LOW_HUM_TRIGGER,&usIndexLowHum) && findAddress(pRequest,ADD_HIGH_HUM_TRIGGER,&usIndexHigHum)
						&& findAddress(pRequest,ADD_TEMP_SAMPLING_PERIOD,&usIndexTemperatureSamplingPeriod) && findAddress(pRequest,ADD_TWU_UPDATE_PERIOD,&usIndexTwuUpdatePeriod)
						&& findAddress(pRequest,ADD_TWU,&usIndexTwu) && findAddress(pRequest,ADD_RBE,&usIndexRbe) && findAddress(pRequest,ADD_TRANSMIT_INTERVAL,&usIndexTransmitInterval))
					{
						USHORT usCount =0;
						for(USHORT i= 0; i < pRequest->usNumberOfData; i++ )
						{
							if(pRequest->sObject[i].usState == DEVIO_TEMPORIZE)
								usCount++;
						}
						if((usCount == 0)&&(pRequest->sObject[usIndexTransmitInterval].sValue.us == 0))			
							return "";

						BOOL Twu = pRequest->sObject[usIndexTwu].sValue.b;
						BOOL Rbe = pRequest->sObject[usIndexRbe].sValue.b;

						if((pRequest->sObject[usIndexLowTemp].usState == DEVIO_TEMPORIZE) || (pRequest->sObject[usIndexHighTemp].usState == DEVIO_TEMPORIZE)
							|| (pRequest->sObject[usIndexLowHum].usState == DEVIO_TEMPORIZE) || (pRequest->sObject[usIndexHigHum].usState == DEVIO_TEMPORIZE)
							|| (pRequest->sObject[usIndexTemperatureSamplingPeriod].usState == DEVIO_TEMPORIZE) ||Rbe)
						{
							if(!Rbe)
								pRequest->sObject[usIndexRbe].sValue.b =TRUE;

							if((pRequest->sObject[usIndexTwuUpdatePeriod].usState == DEVIO_TEMPORIZE )|| Twu)
							{
								if(!Twu)
									pRequest->sObject[usIndexTwu].sValue.b = TRUE;

								ssDevicetype << std::hex << std::setfill('0') 
												<< std::setw(2) << ((devicetype &0x0F) + 0x10 + 0x20);
							}
							else
								ssDevicetype << std::hex << std::setfill('0') 
												<< std::setw(2) << ((devicetype &0x0F) + 0x20);
						}
						else if((pRequest->sObject[usIndexTwuUpdatePeriod].usState == DEVIO_TEMPORIZE)|| Twu)
						{
							if(!Twu)
								pRequest->sObject[usIndexTwu].sValue.b = TRUE;

							ssDevicetype << std::hex << std::setfill('0') 
											<< std::setw(2) << ((devicetype &0x0F) + 0x10);
						}
						else
						{
							ssDevicetype << std::hex << std::setfill('0') 
											<< std::setw(2) << (devicetype &0x0F);
						}

						USHORT interval = pRequest->sObject[usIndexTransmitInterval].sValue.us;
						if( (interval > ((23*60)+59))||
							(interval < 1)	)
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: data(%s) invalid value = %d ") % pRequest->sObject[usIndexTransmitInterval].aucAddress % interval;
							pRequest->sObject[usIndexTransmitInterval].usState = DEVIO_ILLEGAL;
							return "";
						}
						USHORT hours = interval/60;
						USHORT minutes = interval%60;

						ssDownlink << ssDevicetype.str()
									<< std::hex << std::setfill('0') 
									<< std::setw(2) <<  hours
									<< std::setw(2) <<  minutes;

						SHORT LowTemp = pRequest->sObject[usIndexLowTemp].sValue.s;
						SHORT HighTemp = pRequest->sObject[usIndexHighTemp].sValue.s;
						USHORT LowHum = pRequest->sObject[usIndexLowHum].sValue.us;
						USHORT HigHum = pRequest->sObject[usIndexHigHum].sValue.us;
						USHORT TemperatureSamplingPeriod = pRequest->sObject[usIndexTemperatureSamplingPeriod].sValue.us;
						USHORT TwuUpdatePeriod = pRequest->sObject[usIndexTwuUpdatePeriod].sValue.us;

						ssDownlink << std::hex << std::setfill('0') 
									<< std::setw(2) << GetTemperatureTrigger(LowTemp)
									<< std::setw(2) << GetTemperatureTrigger(HighTemp)
									<< std::setw(2) << LowHum
									<< std::setw(2) << HigHum
									<< std::setw(2) << ((TwuUpdatePeriod &0x1F) + ((TemperatureSamplingPeriod <<5) &0xE0));

						setOutputAllDataState(pRequest,DEVIO_OK);
					}
					else
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: not find all Data in Request");
						return "";
					}
				break;
				case TX_PULSE :
					if(findAddress(pRequest,ADD_LOW_PULSE_TRIGGER,&usIndexLowPulseCount) && findAddress(pRequest,ADD_HIGH_PULSE_TRIGGER,&usIndexHightPulseCount)
						&& findAddress(pRequest,ADD_TRIGGER_PERIOD,&usIndexTriggerPeriod) && findAddress(pRequest,ADD_TWU_UPDATE_PERIOD,&usIndexTwuUpdatePeriod)
						&& findAddress(pRequest,ADD_PERIOD_ZERO_COUNT_ALARM,&usIndexPeriodZeroCount) && findAddress(pRequest,ADD_TWU,&usIndexTwu) && findAddress(pRequest,ADD_RBE,&usIndexRbe)
						&& findAddress(pRequest,ADD_TRANSMIT_INTERVAL,&usIndexTransmitInterval))
					{
						USHORT usCount =0;
						for(USHORT i= 0; i < pRequest->usNumberOfData; i++ )
						{
							if(pRequest->sObject[i].usState == DEVIO_TEMPORIZE)
								usCount++;
						}
						if((usCount == 0)&&(pRequest->sObject[usIndexTransmitInterval].sValue.us == 0))	
							return "";

						BOOL Twu = pRequest->sObject[usIndexTwu].sValue.b;
						BOOL Rbe = pRequest->sObject[usIndexRbe].sValue.b;

						if((pRequest->sObject[usIndexLowPulseCount].usState == DEVIO_TEMPORIZE) || (pRequest->sObject[usIndexHightPulseCount].usState == DEVIO_TEMPORIZE)
							|| (pRequest->sObject[usIndexTriggerPeriod].usState == DEVIO_TEMPORIZE) || Rbe)
						{
							if(!Rbe)
								pRequest->sObject[usIndexRbe].sValue.b =TRUE;

							if((pRequest->sObject[usIndexTwuUpdatePeriod].usState == DEVIO_TEMPORIZE)||Twu)
							{
								if(!Twu)
									pRequest->sObject[usIndexTwu].sValue.b = TRUE;

								ssDevicetype << std::hex << std::setfill('0') 
												<< std::setw(2) << ((devicetype &0x0F) + 0x10 + 0x20);
							}
							else
								ssDevicetype << std::hex << std::setfill('0') 
												<< std::setw(2) << ((devicetype &0x0F) + 0x20);
						}
						else if((pRequest->sObject[usIndexTwuUpdatePeriod].usState == DEVIO_TEMPORIZE)||Twu)
						{
							if(!Twu)
								pRequest->sObject[usIndexTwu].sValue.b = TRUE;

							ssDevicetype << std::hex << std::setfill('0') 
											<< std::setw(2) << ((devicetype &0x0F) + 0x10);
						}
						else
						{
							ssDevicetype << std::hex << std::setfill('0') 
											<< std::setw(2) << (devicetype &0x0F);
						}

						USHORT interval = pRequest->sObject[usIndexTransmitInterval].sValue.us;
						if( (interval > ((23*60)+59))||
							(interval < 1)	)
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: data(%s) invalid value = %d ") % pRequest->sObject[usIndexTransmitInterval].aucAddress % interval;
							pRequest->sObject[usIndexTransmitInterval].usState = DEVIO_ILLEGAL;
							return "";
						}
						USHORT hours = interval/60;
						USHORT minutes = interval%60;

						ssDownlink << ssDevicetype.str()
									<<std::hex << std::setfill('0')
									<< std::setw(2) <<  hours
									<< std::setw(2) <<  minutes;
						
						UINT Lowpulse = pRequest->sObject[usIndexLowPulseCount].sValue.ui;
						UINT HighPulse = pRequest->sObject[usIndexHightPulseCount].sValue.ui;
						USHORT TriggerPeriod = pRequest->sObject[usIndexTriggerPeriod].sValue.us;
						USHORT TwuUpdatePeriod = pRequest->sObject[usIndexTwuUpdatePeriod].sValue.us;
						USHORT PeriodZeroCount = pRequest->sObject[usIndexPeriodZeroCount].sValue.us;

						ssDownlink << std::hex << std::setfill('0') 
									<< std::setw(2) <<  Lowpulse
									<< std::setw(2) <<  HighPulse
									<< std::setw(2) <<  TriggerPeriod
									<< std::setw(2) <<  PeriodZeroCount
									<< std::setw(2) << (TwuUpdatePeriod &0x1F);
					}
					else
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: not find all Data in Request");
						return "";
					}
				break;
				case TX_CONTACT :
					if(findAddress(pRequest,ADD_PERIOD_ZERO_COUNT_ALARM,&usIndexPeriodZeroCount) && findAddress(pRequest,ADD_TWU_UPDATE_PERIOD,&usIndexTwuUpdatePeriod)
						&& findAddress(pRequest,ADD_TWU,&usIndexTwu) && findAddress(pRequest,ADD_TRANSMIT_INTERVAL,&usIndexTransmitInterval))
					{
						USHORT usCount =0;
						for(USHORT i= 0; i < pRequest->usNumberOfData; i++ )
						{
							if(pRequest->sObject[i].usState == DEVIO_TEMPORIZE)
								usCount++;
						}
						if((usCount == 0)&&(pRequest->sObject[usIndexTransmitInterval].sValue.us == 0))	
							return "";

						BOOL Twu = pRequest->sObject[usIndexTwu].sValue.b;
						if((pRequest->sObject[usIndexTwuUpdatePeriod].usState == DEVIO_TEMPORIZE)||Twu)
						{
							if(!Twu)
									pRequest->sObject[usIndexTwu].sValue.b = TRUE;

							ssDevicetype << std::hex << std::setfill('0') 
											<< std::setw(2) << ((devicetype &0x0F) + 0x10);
						}
						else
						{
							ssDevicetype << std::hex << std::setfill('0') 
											<< std::setw(2) << (devicetype &0x0F);
						}

						USHORT interval = pRequest->sObject[usIndexTransmitInterval].sValue.us;
						if( (interval > ((23*60)+59))||
							(interval < 1)	)
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: data(%s) invalid value = %d ") % pRequest->sObject[usIndexTransmitInterval].aucAddress % interval;
							pRequest->sObject[usIndexTransmitInterval].usState = DEVIO_ILLEGAL;
							return "";
						}
						USHORT hours = interval/60;
						USHORT minutes = interval%60;

						ssDownlink << ssDevicetype.str()
									<<std::hex << std::setfill('0')
									<< std::setw(2) <<  hours
									<< std::setw(2) <<  minutes;
						
						USHORT TwuUpdatePeriod = pRequest->sObject[usIndexTwuUpdatePeriod].sValue.us;
						USHORT PeriodZeroCount = pRequest->sObject[usIndexPeriodZeroCount].sValue.us;

						ssDownlink << std::hex << std::setfill('0') << "000000"
									<< std::setw(2) <<  PeriodZeroCount
									<< std::setw(2) << (TwuUpdatePeriod &0x1F);
						
						setOutputAllDataState(pRequest,DEVIO_OK);
					}
					else
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: not find all Data in Request");
						return "";
					}
				break;
				default:
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: not supported CONFIG:%d") % devicetype;
					return "";
					break;
			}
		}
		else if (model.find(MODEL_MCLIMATE_TVALVE) != std::string::npos || model.find(MODEL_MCLIMATE_FLOOD) != std::string::npos)
		{
			return DownlinkEncoderMClimate(Updata, pRequest, model, write);
		}
		else
		{
			int devicetype = 0;
			if(m_interface == "sigfox")
			{
				if(Updata.size() >= 14)
				{
					if(Updata.substr(0,12) == "434f4e464947" )
					{
						devicetype = (int) atoi(Updata.substr(12,2).c_str());
					}
					else
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: Downlink not supported for this Up message:%s ") % Updata;
						//setOutputAllDataState(pRequest,DEVIO_NOT_SUPPORTED);
						return "";
					}
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: Downlink not supported for this Up message:%s ") % Updata;
					//setOutputAllDataState(pRequest,DEVIO_NOT_SUPPORTED);
					return "";
				}
			}
			else
			{
				if(strstr(model.c_str(),MODEL_ENLESS_TEMP))
					devicetype = TX_TEMP;
				else if(strstr(model.c_str(),MODEL_ENLESS_TEMP_PT100))
					devicetype = TX_PT_100;
				else if(strstr(model.c_str(),MODEL_ENLESS_TEMP_HUM))
					devicetype = TX_TEMP_HUM;
				else if(strstr(model.c_str(),MODEL_ENLESS_PULSE))
					devicetype = TX_PULSE;
				else if(strstr(model.c_str(),MODEL_ENLESS_CONTACT))
					devicetype = TX_CONTACT;
				else if(strstr(model.c_str(),MODEL_ENLESS_CO2))
					devicetype = TX_CO2;
				else if(strstr(model.c_str(),MODEL_ENLESS_4_20_MA))
					devicetype = TX_4_TO_20;
				else if(strstr(model.c_str(),MODEL_ENLESS_0_5_V))
					devicetype = TX_0_TO_5;
				else if(strstr(model.c_str(),MODEL_ENLESS_0_10_V))
					devicetype = TX_0_TO_10;
			}

			USHORT usIndexTransmitInterval,usIndexCount1,usIndexCount2,usIndexFETTime;
			DevIOTime now = DevIOTime::now();

			switch(devicetype)
			{
				case TX_TEMP : 
				case TX_TEMP_HUM :
				case TX_PT_100 :
				case TX_CO2 :
					if(findAddress(pRequest,ADD_TRANSMIT_INTERVAL,&usIndexTransmitInterval))
					{
						if((pRequest->sObject[usIndexTransmitInterval].usState == DEVIO_TEMPORIZE)||(pRequest->sObject[usIndexTransmitInterval].sValue.us != 0))
						{
							USHORT interval = pRequest->sObject[usIndexTransmitInterval].sValue.us;
							if( (interval > ((23*60)+59))||
								(interval < 1)	)
							{
								DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: data(%s) invalid value = %d ") % pRequest->sObject[usIndexTransmitInterval].aucAddress % interval;
								pRequest->sObject[usIndexTransmitInterval].usState = DEVIO_ILLEGAL;
								return "";
							}
							USHORT hours = interval/60;
							USHORT minutes = interval%60;

							ssDownlink << std::hex 
										<< std::setfill('0') << std::setw(2) << devicetype
										<< std::setw(2) <<  hours
										<< std::setw(2) <<  minutes
										<< "0000000000";

							setOutputAllDataState(pRequest,DEVIO_OK);
						}
						else
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: data(%s) not write") % pRequest->sObject[usIndexTransmitInterval].aucAddress;
							return "";
						}
					}
					else
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: not find all Data in Request") % pRequest->sObject[usIndexTransmitInterval].aucAddress;
						return "";
					}
				break;
				case TX_PULSE : 
				case TX_CONTACT :
					if(	findAddress(pRequest,ADD_TRANSMIT_INTERVAL,&usIndexTransmitInterval) )
					{
						if((pRequest->sObject[usIndexTransmitInterval].usState == DEVIO_TEMPORIZE)||(pRequest->sObject[usIndexTransmitInterval].sValue.us != 0))
						{
							USHORT interval = pRequest->sObject[usIndexTransmitInterval].sValue.us;
							if( (interval > ((23*60)+59))||
								(interval < 1)	)
							{
								DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: data(%s) invalid value = %d ") % pRequest->sObject[usIndexTransmitInterval].aucAddress % interval;
								pRequest->sObject[usIndexTransmitInterval].usState = DEVIO_ILLEGAL;
								return "";
							}
							USHORT hours = interval/60;
							USHORT minutes = interval%60;

							ssDownlink << std::hex 
										<< std::setfill('0') << std::setw(2) << devicetype
										<< std::setw(2) <<  hours
										<< std::setw(2) <<  minutes;
						}
						else
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: data(%s) not write") % pRequest->sObject[usIndexTransmitInterval].aucAddress;
							return "";
						}
						
						USHORT uscount1 = 0;
						if(findAddress(pRequest,ADD_INIT_COUNT1,&usIndexCount1))
							uscount1 = pRequest->sObject[usIndexCount1].sValue.us;
						USHORT uscount1pF = uscount1/256;
						USHORT uscount1pf = uscount1%256;

						ssDownlink << std::hex << std::setfill('0') 
									<< std::setw(2) <<  uscount1pF
									<< std::setw(2) <<  uscount1pf;
						
						USHORT uscount2 = 0;
						if(findAddress(pRequest,ADD_INIT_COUNT2,&usIndexCount2))
							uscount2 = pRequest->sObject[usIndexCount2].sValue.us;
						USHORT uscount2pF = uscount2/256;
						USHORT uscount2pf = uscount2%256;

						ssDownlink << std::hex << std::setfill('0') 
									<< std::setw(2) <<  uscount2pF
									<< std::setw(2) <<  uscount2pf << "00";
						setOutputAllDataState(pRequest,DEVIO_OK);

					}
					else
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: not find all Data in Request") % pRequest->sObject[usIndexTransmitInterval].aucAddress;
						return "";
					}
				break;
				case TX_4_TO_20 : 
				case TX_0_TO_5 :
				case TX_0_TO_10 :
					if(	findAddress(pRequest,ADD_TRANSMIT_INTERVAL,&usIndexTransmitInterval)&&
						findAddress(pRequest,ADD_FET_TIME,&usIndexFETTime) )
					{
						if((pRequest->sObject[usIndexTransmitInterval].usState == DEVIO_TEMPORIZE)||(pRequest->sObject[usIndexTransmitInterval].sValue.us != 0))
						{
							USHORT interval = pRequest->sObject[usIndexTransmitInterval].sValue.us;
							if( (interval > ((23*60)+59))||
								(interval < 1)	)
							{
								DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: data(%s) invalid value = %d ") % pRequest->sObject[usIndexTransmitInterval].aucAddress % interval;
								pRequest->sObject[usIndexTransmitInterval].usState = DEVIO_ILLEGAL;
								return "";
							}
							USHORT hours = interval/60;
							USHORT minutes = interval%60;

							ssDownlink << std::hex 
										<< std::setfill('0') << std::setw(2) << devicetype
										<< std::setw(2) <<  hours
										<< std::setw(2) <<  minutes;
						}
						else
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: data(%s) not write") % pRequest->sObject[usIndexTransmitInterval].aucAddress;
							return "";
						}
						USHORT usFETTime=0;
						if(findAddress(pRequest,ADD_FET_TIME,&usIndexFETTime))
							usFETTime = pRequest->sObject[usIndexFETTime].sValue.us;
						if(usFETTime > 255)
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: data(%s) invalid value = %d ") % pRequest->sObject[usIndexFETTime].aucAddress % usFETTime;
							pRequest->sObject[usIndexTransmitInterval].usState = DEVIO_ILLEGAL;
							return "";
						}

						ssDownlink << std::hex << std::setfill('0') 
									<< std::setw(2) <<  usFETTime << "00000000";

						setOutputAllDataState(pRequest,DEVIO_OK);
					}
					else
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: not find all Data in Request") % pRequest->sObject[usIndexTransmitInterval].aucAddress;
						return "";
					}
				break;
				default:
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDownlinkEncoder: not supported CONFIG:%d") % devicetype;
					return "";
					break;
			}
		}

		return ssDownlink.str();
	}
}}