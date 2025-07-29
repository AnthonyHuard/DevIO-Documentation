//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "ActionWriteData.h"   
#include "EventFocas.h"
#include "Equipment.h"
#include "Interface.h"
#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

#define MS_2_S(ms) ((ms + 500) / 1000)
#define JOB_COMMON_BLOC_PARAMS m_equipment.id.equipmentAddress, m_equipment.getThreadAffinity(), m_equipment.getHandle(), MS_2_S(m_equipment.timeout())
#define JOB_COMMON_PARAMS(a) m_equipment.id.equipmentAddress, a, m_equipment.getThreadAffinity(), m_equipment.getHandle(), MS_2_S(m_equipment.timeout())
namespace DevIO { namespace Focas {


// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

Action::Result ActionWriteData::start()
{
	boost::shared_ptr<WritePiercingDataGroup> pierceDataGroupJob;  
	bool done = false;	bool error = false; short sno;
	//long no,rep; short ty,searchType;
	short number;
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if ( (m_readWriteRequest->aucBlocAddress[0] == '\0' && m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT) ||
		(m_readWriteRequest->aucBlocAddress[0] != '\0' && m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	if ( !setup() ) return Failed;

	if ( m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT )
	{
		// Un input/output périodique ne fait que du read
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	if ( m_readWriteRequest->usNumberOfData == 0 )
		return Failed;

	if(decodePiercingData(m_readWriteRequest->aucBlocAddress,sno))
	{
		ActionFocas::Job::Ptr job;
		number=returnMaxDataSizeOfBloc(m_readWriteRequest);
		fillpierceDataGroupJob(m_readWriteRequest, sno,number);
		job.reset(new WritePiercingDataGroup(JOB_COMMON_BLOC_PARAMS ,m_readWriteRequest,sno, number));
		submitJob(job);
		done=true;
	}
	
	if (decodeSettingScreenItem(m_readWriteRequest->aucBlocAddress,sno))
	{
		ActionFocas::Job::Ptr job;
		number=returnMaxDataSizeOfBloc(m_readWriteRequest);
		fillSettingScreenItemJob(m_readWriteRequest, sno,number);
		job.reset(new WriteSettingScreenItem(JOB_COMMON_BLOC_PARAMS ,m_readWriteRequest,sno, number));
		submitJob(job);
		done=true;
	}	
	//WriteCuttingDataGroup
	if (decodeSettingScreenItem(m_readWriteRequest->aucBlocAddress,sno))
	{
		ActionFocas::Job::Ptr job;
		number=returnMaxDataSizeOfBloc(m_readWriteRequest);
		fillWriteCuttingDataJob(m_readWriteRequest, sno,number);
		job.reset(new WriteCuttingDataGroup(JOB_COMMON_BLOC_PARAMS ,m_readWriteRequest,sno, number));
		submitJob(job);
		done=true;
	}
	for (int i = 0; !done && i < m_readWriteRequest->usNumberOfData; ++i)
	{
		ActionFocas::Job::Ptr job;	
		short addressType, dataType, start, end, type, axis, bit = -1;
		if (decodeAddressPMC( m_readWriteRequest->sObject[i], addressType, dataType, start, end, bit))
		{
			if (bit != -1)
			{
				error = true;
				break;
			}
			job.reset( new WritePMCDataJob(m_equipment.id.equipmentAddress, i, m_equipment.getThreadAffinity(), m_equipment.getHandle(), (m_equipment.timeout() + 500) / 1000, m_readWriteRequest->sObject[i], addressType, dataType, start, end) );
		}
		else if (decodeAddressMacro(m_readWriteRequest->sObject[i], number))
		{
			job.reset( new WriteMacroJob(m_equipment.id.equipmentAddress, i, m_equipment.getThreadAffinity(), m_equipment.getHandle(), (m_equipment.timeout() + 500) / 1000, m_readWriteRequest->sObject[i], number) );
		}
		else if (decodeAddressToolOffset(m_readWriteRequest->sObject[i], number, type))
		{
			job.reset( new WriteToolOffsetJob(m_equipment.id.equipmentAddress, i, m_equipment.getThreadAffinity(), m_equipment.getHandle(), (m_equipment.timeout() + 500) / 1000, m_readWriteRequest->sObject[i], number, type) );
		}
		else if (decodeAddressWorkZeroOffset(m_readWriteRequest->sObject[i], number, axis))
		{
			job.reset( new WriteWorkZeroOffsetJob(m_equipment.id.equipmentAddress, i, m_equipment.getThreadAffinity(), m_equipment.getHandle(), (m_equipment.timeout() + 500) / 1000, m_readWriteRequest->sObject[i], number, axis) );
		}
		else
		{
			error = true;
			break;
		}
		if (job->getStatus() != DEVIO_OK)
		{
			error = true;
			break;
		}

		submitJob(job);
	}
	if (error)
	{
		rollbackJobs();
		setAllDataState( DEVIO_BAD_CONFIG );
		return Failed;
	}

	if (!hasJobs())
	{
		setAllDataState( DEVIO_BAD_CONFIG );
		return Failed;
	}

	commitJobs();

	startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionWriteData::processEvent(const EventFocas & event)
{
	if (event.result == EW_SOCKET)
	{
		stopTimer();

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) disconnected" ) % m_equipment.id;

		m_equipment.wantToStop();

		DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
									DEVIO_RID_UNSOLLICITED_DISCONNECTION, 
									"",
									"",
									(PSZ)m_equipment.id.equipmentAddress.c_str(),
									"" );
		setAllDataState( DEVIO_NO_OK );
		return Failed;
	}

	m_readWriteRequest->sObject[event.job->index].usState = event.result == EW_OK ? DEVIO_OK : DEVIO_NO_OK;
	m_readWriteRequest->sObject[event.job->index].sTime = DevIOTime::now();

	return jobEnded(event.job) ? (stopTimer(), Completed) : StillActive;
}

///////----------------------------------------------------

ActionWriteData::WriteJob::WriteJob(const std::string &m, int i, DWORD ta, unsigned short h, long t)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, status(DEVIO_OK)
{
}

///////----------------------------------------------------

#define SCR_COLOR(r) ((r) == EW_OK ? DEVIO_SCR_BLUE : DEVIO_SCR_RED)

ActionWriteData::WritePMCDataJob::WritePMCDataJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, DEVIO_SRV_OBJECT& object, short addressType, short dt, short s, short e)
	: WriteJob(m, i, ta, h, t)
	, length((e - s + 1) * (1 << dt))
{
	buffer.reset(reinterpret_cast<IODBPMC*>(new char[8 + length]));
	buffer->type_a = addressType;
	buffer->type_d = dt;
	buffer->datano_s = s;
	buffer->datano_e = e;
	DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
	if (dt == 0)
	{
		std::vector<char> data;
		status = devioValue >> data;
		if (status != DEVIO_OK)
			return;
		if (data.size() != length)
		{
			status = DEVIO_BAD_CONFIG;
			return;
		}
		std::copy(data.begin(), data.end(), buffer->u.cdata);
	}
	else if (dt == 1)
	{
		std::vector<short> data;
		status = devioValue >> data;
		if (status != DEVIO_OK)
			return;
		if (data.size() != length * 2)
		{
			status = DEVIO_BAD_CONFIG;
			return;
		}
		std::copy(data.begin(), data.end(), buffer->u.idata);
	}
	else if (dt == 2)
	{
		std::vector<long> data;
		status = devioValue >> data;
		if (status != DEVIO_OK)
			return;
		if (data.size() != length * 4)
		{
			status = DEVIO_BAD_CONFIG;
			return;
		}
		std::copy(data.begin(), data.end(), buffer->u.ldata);
	}
	else
		status = DEVIO_BAD_CONFIG;
}

void ActionWriteData::WritePMCDataJob::process(ActionFocas::Job::Ptr self)
{
	short res = pmc_wrpmcrng(handle, 8 + length, buffer.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : pmc_wrpmcrng(%s, %s, %s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % buffer->type_a % buffer->type_d % buffer->datano_s % buffer->datano_e % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionWriteData::WriteMacroJob::WriteMacroJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, DEVIO_SRV_OBJECT& object, short n)
	: WriteJob(m, i, ta, h, t)
	, number(n)
{
	DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
	double data;
	status = devioValue >> data;
	if (status != DEVIO_OK)
		return;

	bool binary = Interface::global().parameters[Interface::ParamEsBinaryMacro].in((PSZ)object.aucParameters).isSet();

	double exponent = 0.;
	double tmpData = fabs(data);
	bool negative = data != tmpData;
	while (floor(tmpData) > 999999999. && exponent < 127.)
	{
		tmpData /= (binary ? 2. : 10.);
		exponent += 1.;
	}
	while (floor(tmpData) <= 100000000. && exponent > -127.)
	{
		tmpData *= (binary ? 2. : 10.);
		exponent -= 1.;
	}
	mcr_val = long(negative ? -tmpData : tmpData);
	dec_val = short(exponent);
}

void ActionWriteData::WriteMacroJob::process(ActionFocas::Job::Ptr self)
{
	short res = cnc_wrmacro(handle, number, 10, mcr_val, dec_val);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_wrmacro(%s, %s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % number % mcr_val % dec_val % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionWriteData::WriteToolOffsetJob::WriteToolOffsetJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, DEVIO_SRV_OBJECT& object, short n, short ty)
	: WriteJob(m, i, ta, h, t)
	, number(n)
	, type(ty)
{
	DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
	status = devioValue >> tooloffset;
}

void ActionWriteData::WriteToolOffsetJob::process(ActionFocas::Job::Ptr self)
{
	short res = cnc_wrtofs(handle, number, type, 8, tooloffset);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_wrtofs(%s, %s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % number % type % tooloffset % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionWriteData::WriteWorkZeroOffsetJob::WriteWorkZeroOffsetJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, DEVIO_SRV_OBJECT& object, short number, short axis)
	: WriteJob(m, i, ta, h, t)
{
	zerooffset.datano = number;
	zerooffset.type = axis;
	DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
	if (axis == -1)
	{
		std::vector<long> data;
		status = devioValue >> data;
		size_t i = 0;
		for (; i < data.size() && i < MAX_AXIS; ++i)
			zerooffset.data[i] = data[i];
		for (; i < MAX_AXIS; ++i)
			zerooffset.data[i] = 0;
	}
	else
		status = devioValue >> zerooffset.data[0];
}

void ActionWriteData::WriteWorkZeroOffsetJob::process(ActionFocas::Job::Ptr self)
{
	short res = cnc_wrzofs(handle, zerooffset.type == -1 ? sizeof zerooffset : 8, &zerooffset);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_wrzofs(%s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % zerooffset.datano % zerooffset.type % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

/////////////////////////////////////////////////////////////////////////////////////////////////
ActionWriteData::WritePiercingDataGroup::WritePiercingDataGroup(const std::string &m,  DWORD ta, unsigned short h, long t, DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest, short sno, short n)
	: WriteJob(m, -1, ta, h, t)
	, sno(sno)
	, number(n)
{	
	pircing.reset(reinterpret_cast<IODBPIRC *>(new IODBPIRC[number]));
	for (int i = 0; i <number; ++i)
	{
		for (int j = 0; j <indices.size(); ++j)
		{
			int indexOfPair = indices[j].second.first;
			int bitOfPair = indices[j].second.second;
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[i].usType), m_readWriteRequest->sObject[i].sValue );
			if ((pircing)[i].slct & (1<<bitOfPair))  
			{					
				switch(indexOfPair)
				{						
				case WritePiercingDataGroup::PIER_T:
					{
						std::vector<long> ldata;
						status = devioValue >> ldata;
						if (status != DEVIO_OK)
							return;
						if (ldata.size() != sizeof(long))
						{
							status = DEVIO_BAD_CONFIG;
							return;
						}
						std::copy(ldata.begin(), ldata.end(), &(pircing)[j].pier_t);
						pircing[i].slct = pircing[i].slct | (1 << bitOfPair);
						pircing[j].pier_t = ldata[j];
						break;
					}
				case WritePiercingDataGroup::DEF_POS2:
					{
						std::vector<double> ddata;
						status = devioValue >> ddata;
						if (status != DEVIO_OK)
							return;
						if (ddata.size() != sizeof(double))
						{
							status = DEVIO_BAD_CONFIG;
							return;
						}
						std::copy(ddata.begin(), ddata.end(), &(pircing)[j].def_pos2);
						pircing[i].slct = pircing[i].def_pos2 | (1 << bitOfPair);
						pircing[j].def_pos2 = ddata[j];
						break;	
					}				
				case WritePiercingDataGroup::GAP_AXIS:
					{
						std::vector<char> cdata;
						status = devioValue >> cdata;
						if (status != DEVIO_OK)
							return;
						if (cdata.size() != sizeof(char))
						{
							status = DEVIO_BAD_CONFIG;
							return;
						}
						std::copy(cdata.begin(), cdata.end(), &(pircing)[j].gap_axis);
						pircing[i].slct = pircing[i].gap_axis | (1 << bitOfPair);
						pircing[j].gap_axis = cdata[j];
						break;
					}
				default :
					{
						std::vector<short> sdata;
						status = devioValue >> sdata;
						if (status != DEVIO_OK)
							return;
						if (sdata.size() != sizeof(short))
						{
							status = DEVIO_BAD_CONFIG;
							return;
						}
						std::copy(sdata.begin(), sdata.end(), &(reinterpret_cast<short*>(&(pircing)[j])[indexOfPair]));
						pircing[i].slct = (reinterpret_cast<short*>(&(pircing)[i])[indexOfPair]) | (1 << bitOfPair);
						(reinterpret_cast<short*>(&(pircing)[j])[indexOfPair]) = sdata[j];
						break;
					}
				}
			}
		}
	}
}
void ActionWriteData::WritePiercingDataGroup::addType(short i, short index, short bit)
{
	indices.push_back(std::make_pair(i, std::make_pair(index,bit)));
}
void ActionWriteData::WritePiercingDataGroup::process(ActionFocas::Job::Ptr self)
{
	pircing.reset(new IODBPIRC [number]);
	short res = cnc_wrpscdpirc(handle,sno,&number,pircing.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_wrpscdpirc(%s, %s , %s) = %s - %s") % machine % GetCurrentThreadId() % handle  %sno %number % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res));	
}
void ActionWriteData::fillpierceDataGroupJob(DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest,short sno, short n)
{
	int index,bit;
	for (int j = 0; j < m_readWriteRequest->usNumberOfData; ++j)
	{	
		if ((m_equipment.cncType() == '1' + 256 * '6' || m_equipment.cncType() == '1' + 256 * '8') && m_equipment.iseries()) // Series 16i/18i-L
		{		
			if (decodePiercingData16_18_i(m_readWriteRequest->sObject[j].aucAddress, index, bit))
			{
				pierceDataGroupJob->addType(j,index,bit);
			}
		}
		else
		{
			if (decodePiercingData30_31_i(m_readWriteRequest->sObject[j].aucAddress, index, bit))
			{
				pierceDataGroupJob->addType(j,index,bit);
			}
		}
	}
}
///////////////////////////////////////////////////////////////////////////
ActionWriteData::WriteSettingScreenItem::WriteSettingScreenItem(const std::string &m,  DWORD ta, unsigned short h, long t, DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest, short sno, short n)
	: WriteJob(m, -1, ta, h, t)
	, sno(sno)
	, number(n)
{	
	pwrctl.reset(reinterpret_cast<IODBPWRCTL*>(new IODBPWRCTL[number]));
	for (int i = 0; i <number; ++i)
	{
		for (int j = 0; j <indices.size(); ++j)
		{
			int indexOfPair = indices[j].second.first;
			int bitOfPair = indices[j].second.second;
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[i].usType), m_readWriteRequest->sObject[i].sValue );
			if ((pwrctl)[i].slct & (1<<bitOfPair))  
			{					
				switch(indexOfPair)
				{						
					case WriteSettingScreenItem::FEED_R:
					{
						std::vector<long> ldata;
						status = devioValue >> ldata;
						if (status != DEVIO_OK)
							return;
						if (ldata.size() != sizeof(long))
						{
							status = DEVIO_BAD_CONFIG;
							return;
						}
						std::copy(ldata.begin(), ldata.end(), &(pwrctl)[j].feed_r);
						pwrctl[i].slct = pwrctl[i].slct | (1 << bitOfPair);
						pwrctl[j].feed_r = ldata[j];
						break;
					}
					default :
					{
						std::vector<short> sdata;
						status = devioValue >> sdata;
						if (status != DEVIO_OK)
							return;
						if (sdata.size() != sizeof(short))
						{
							status = DEVIO_BAD_CONFIG;
							return;
						}
						std::copy(sdata.begin(), sdata.end(), &(reinterpret_cast<short*>(&(pwrctl)[j])[indexOfPair]));
						pwrctl[i].slct = (reinterpret_cast<short*>(&(pwrctl)[i])[indexOfPair]) | (1 << bitOfPair);
						(reinterpret_cast<short*>(&(pwrctl)[j])[indexOfPair]) = sdata[j];
						break;
					}
					
				}
			}
		}
	}
}
void ActionWriteData::WriteSettingScreenItem::process(ActionFocas::Job::Ptr self)
{
	pwrctl.reset(new IODBPWRCTL[number]);
	short res = cnc_wrlpscdpwrctl(handle,sno,&number,pwrctl.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdlpscdpwrctl(%s, %s , %s) = %s - %s") % machine % GetCurrentThreadId() % handle  %sno %number % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res));	
}
void ActionWriteData::WriteSettingScreenItem::addType(short i, short index, short bit)
{
	indices.push_back(std::make_pair(i, std::make_pair(index,bit)));
}
void ActionWriteData::fillSettingScreenItemJob(DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest,short sno, short n)
{
	int index,bit;
	for (int j = 0; j < m_readWriteRequest->usNumberOfData; ++j)
	{			
		if (decodeDataGroupPowerControl(m_readWriteRequest->sObject[j].aucAddress, index, bit))
		{
			settingScreenItemJob->addType(j,index,bit);
		}
		
	}
}
///////////////////////////////////////////////////////////////////////////
ActionWriteData::WriteCuttingDataGroup::WriteCuttingDataGroup(const std::string &m,  DWORD ta, unsigned short h, long t, DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest, short sno, short n)
	: WriteJob(m, -1, ta, h, t)
	, sno(sno)
	, number(n)
{	
	pscd.reset(reinterpret_cast<IODBPSCD *>(new IODBPSCD[number]));
	for (int i = 0; i <number; ++i)
	{
		for (int j = 0; j <indices.size(); ++j)
		{
			int indexOfPair = indices[j].second.first;
			int bitOfPair = indices[j].second.second;
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[i].usType), m_readWriteRequest->sObject[i].sValue );
			if ((pscd)[i].slct & (1<<bitOfPair))  
			{					
				switch(indexOfPair)
				{						
				case WriteCuttingDataGroup::FEED:
					{
						std::vector<long> ldata;
						status = devioValue >> ldata;
						if (status != DEVIO_OK)
							return;
						if (ldata.size() != sizeof(long))
						{
							status = DEVIO_BAD_CONFIG;
							return;
						}
						std::copy(ldata.begin(), ldata.end(), &(pscd)[j].feed);
						pscd[i].slct = pscd[i].slct | (1 << bitOfPair);
						pscd[j].feed = ldata[j];
						break;
					}
				case WriteCuttingDataGroup::SUPPLE:
					{
						std::vector<long> ldata;
						status = devioValue >> ldata;
						if (status != DEVIO_OK)
							return;
						if (ldata.size() != sizeof(long))
						{
							status = DEVIO_BAD_CONFIG;
							return;
						}
						std::copy(ldata.begin(), ldata.end(), &(pscd)[j].supple);
						pscd[i].slct = pscd[i].slct | (1 << bitOfPair);
						pscd[j].supple = ldata[j];
						break;
					}
				default :
					{
						std::vector<short> sdata;
						status = devioValue >> sdata;
						if (status != DEVIO_OK)
							return;
						if (sdata.size() != sizeof(short))
						{
							status = DEVIO_BAD_CONFIG;
							return;
						}
						std::copy(sdata.begin(), sdata.end(), &(reinterpret_cast<short*>(&(pscd)[j])[indexOfPair]));
						pscd[i].slct = (reinterpret_cast<short*>(&(pscd)[i])[indexOfPair]) | (1 << bitOfPair);
						(reinterpret_cast<short*>(&(pscd)[j])[indexOfPair]) = sdata[j];
						break;
					}
				}
			}
		}
	}

}
void ActionWriteData::WriteCuttingDataGroup::addType(short i, short index, short bit)
{
	indices.push_back(std::make_pair(i, std::make_pair(index,bit)));
}
void ActionWriteData::WriteCuttingDataGroup::process(ActionFocas::Job::Ptr self)
{
	pscd.reset(new IODBPSCD[number]);
	short res = cnc_wrpscdproc(handle,sno,&number,pscd.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_wrpscdproc(%s, %s , %s) = %s - %s") % machine % GetCurrentThreadId() % handle  %sno %number  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res));	
}
void ActionWriteData::fillWriteCuttingDataJob(DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest,short sno, short n)
{
	int index,bit;
	for (int j = 0; j < m_readWriteRequest->usNumberOfData; ++j)
	{	if ((m_equipment.cncType() == '1' + 256 * '6' || m_equipment.cncType() == '1' + 256 * '8') && m_equipment.iseries()) // Series 16i/18i-L
		{		
			if (decodeCuttingDataGroup16_18_i(m_readWriteRequest->sObject[j].aucAddress, index, bit))
			{
				CuttingDataJob->addType(j,index,bit);
			}
		}
	    else
		{
			if (decodeCuttingDataGroup30_31_i(m_readWriteRequest->sObject[j].aucAddress, index, bit))
			{
				CuttingDataJob->addType(j,index,bit);
			}
		}		
	}
}
/////////////////////////////////////////////////////////////////////////////////
template <typename T>
int ActionWriteData::ReturnNumber(T& num)
{
	int numOfDecimalDigits = 0;
	bool ifItsNegative=(num<0) ? true:false;
	num= abs(num); //to avoid the -ve for calculations, we will put it at last
	//num= floor(abs(num));
	numOfDecimalDigits=digits_after_decimal_point(to_string(num));
	for(int i=0;i<numOfDecimalDigits;i++)
		num = num * 10;
	if(ifItsNegative){num=num*(-1);}
	return numOfDecimalDigits;
}

int ActionWriteData::digits_after_decimal_point(std::string num)
{
	int i = 0;//integer part
	int digitAfterDecimal = 0;//fractional part
	for(;i<num.length() && num[i]!='.'; i ++);
	digitAfterDecimal = num.length() - i - 1;
	if(i == num.length())
		digitAfterDecimal = 0;
	return digitAfterDecimal;
}
template <typename T>
std::string ActionWriteData::to_string(T value)
{
	std::ostringstream os ;
	os << value ;
	return os.str() ;
}
} }
