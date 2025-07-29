//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4251 )
#endif

#define _DEVIO_KIT_

#include "DevIOKitDiscovery.h"
#include "DevIOIdParameters.h"


namespace DevIO { namespace kit
{


//-----------------------------------------------------------------------------
// fonctions génériques

template <class Container>
USHORT applyAll(const Container & container, DEVIO_DISCOVERY_OBJECT_HANDLE parentHandle)
{
	DiscoveryResult result;

	for ( Container::const_iterator it = container.begin(); it != container.end(); ++it )
	{
		result |= it->apply( parentHandle );
	}

	return result;
}


//-----------------------------------------------------------------------------
// class DiscoveryResult

DiscoveryResult::DiscoveryResult(USHORT value)
	: m_value( value )
{
}

DiscoveryResult & DiscoveryResult::operator|=(USHORT rhs)
{
	if ( m_value == DEVIO_OK )
	{
		m_value = rhs;
	}

	return *this;
}

DiscoveryResult::operator const USHORT &() const
{
	return m_value;
}


//-----------------------------------------------------------------------------
// class DiscoveredEntity

DiscoveredEntity::DiscoveredEntity()
	: m_usState( DEVIO_OK )
	, m_iFreeCodification( 0 )
{
}

DiscoveredEntity::DiscoveredEntity( const DiscoveredEntity &rhs )
	: m_usState( rhs.m_usState )
	, m_iFreeCodification( rhs.m_iFreeCodification )
	, othersParameters( rhs.othersParameters )
{
}

DiscoveredEntity::~DiscoveredEntity()
{
}

DiscoveredEntity &DiscoveredEntity::operator=( const DiscoveredEntity &rhs )
{
	m_usState = rhs.m_usState;
	m_iFreeCodification = rhs.m_iFreeCodification;
	othersParameters = rhs.othersParameters;
	return *this;
}

void DiscoveredEntity::setState(_DEVIO_STATE usState)
{
	m_usState = usState;
}

_DEVIO_STATE DiscoveredEntity::getState() const
{
	return m_usState;
}

void DiscoveredEntity::setFreeCodification(INT iFreeCodification)
{
	m_iFreeCodification = iFreeCodification;
}

INT DiscoveredEntity::getFreeCodification() const
{
	return m_iFreeCodification;
}

std::string & DiscoveredEntity::operator[](e_DevioIdParameters idParameter)
{
	return othersParameters[ idParameter ];
}

USHORT DiscoveredEntity::startDiscovery(DEVIO_DISCOVERY_OBJECT_HANDLE parentHandle,
										e_DEVIO_Objects usObjectType,
										const _DEVIO_PSTRUCT & sDevIODBStruct,
										DEVIO_DISCOVERY_OBJECT_HANDLE & handle,
										ULONG	ulInfoFlags) const
{
	typedef std::vector<DEVIO_DISCOVERY_OTHERS_PARAMETERS> OthersParametersVector;
	OthersParametersVector othersParametersVector;

	PDEVIO_DISCOVERY_OTHERS_PARAMETERS psOthersParameters = 0;

	if ( !othersParameters.empty() )
	{
		othersParametersVector.reserve( othersParameters.size() );

		for ( OthersParameters::const_iterator it = othersParameters.begin(); it != othersParameters.end(); ++it )
		{
			DEVIO_DISCOVERY_OTHERS_PARAMETERS otherParameter;
			otherParameter.usID = it->first;
			otherParameter.pszValue = it->second.c_str();
			othersParametersVector.push_back( otherParameter );
		}

		psOthersParameters = &othersParametersVector[0];
	}

	return DevIOStartDiscovery( parentHandle,
		usObjectType,
		sDevIODBStruct,
		(USHORT)othersParameters.size(),
		psOthersParameters,
		& handle ,
		ulInfoFlags);
}

USHORT DiscoveredEntity::stopDiscovery( DEVIO_DISCOVERY_OBJECT_HANDLE handle ) const
{
	return DevIOStopDiscovery( handle, m_usState, m_iFreeCodification );
}


//-----------------------------------------------------------------------------
// class DiscoveredEquipment

DiscoveredEquipment::DiscoveredEquipment()
{
	memset( static_cast<_DEVIO_EQUIPMENT *>(this), 0, sizeof(_DEVIO_EQUIPMENT) );
}

void DiscoveredEquipment::setName(const std::string & name)
{
	name.copy( (PSZ) sHeader.aucName, DEVIO_LEN_OBJECT_NAME );
}

void DiscoveredEquipment::add(const DiscoveredBloc & bloc)
{
	m_blocs.push_back( bloc );
}

void DiscoveredEquipment::add(const DiscoveredData & data)
{
	m_datas.push_back( data );
}

void DiscoveredEquipment::add(const DiscoveredTimeData & timeData)
{
	m_timeDatas.push_back( timeData );
}

void DiscoveredEquipment::add(const DiscoveredHistorical & historical)
{
	m_historicals.push_back( historical );
}

void DiscoveredEquipment::add(const DiscoveredFile & file)
{
	m_files.push_back( file );
}

USHORT DiscoveredEquipment::apply(PDEVIO_SRV_EQUIPMENT_DISCOVERY pDiscoveryRequest) const
{
	_DEVIO_PSTRUCT pStruct;
	pStruct.psEquipment = const_cast<DiscoveredEquipment *>(this);

	DEVIO_DISCOVERY_OBJECT_HANDLE handle;

	DiscoveryResult result = startDiscovery( pDiscoveryRequest, DEVIO_EQUIPMENT, pStruct, handle, DEVIO_NO_FLAG);
	if ( result != DEVIO_OK ) return result;

	result |= applyAll( m_blocs, handle );
	result |= applyAll( m_datas, handle );
	result |= applyAll( m_timeDatas, handle );
	result |= applyAll( m_historicals, handle );
	result |= applyAll( m_files, handle );

	result |= stopDiscovery( handle );
	return result;
}


//-----------------------------------------------------------------------------
// class DiscoveredBloc

DiscoveredBloc::DiscoveredBloc()
	: m_infoFlags(DEVIO_NO_FLAG)
{
	memset( static_cast<_DEVIO_BLOC *>(this), 0, sizeof(_DEVIO_BLOC) );
}
DiscoveredBloc::DiscoveredBloc(const ULONG ulInfoFlags)
	: m_infoFlags(ulInfoFlags)
{
	memset( static_cast<_DEVIO_BLOC *>(this), 0, sizeof(_DEVIO_BLOC) );
}

void DiscoveredBloc::setAddress(const std::string & address)
{
	address.copy( (PSZ) sHeaderIO.aucAddress, DEVIO_LEN_ADDRESS );
}

void DiscoveredBloc::setParameters(const std::string & parameters)
{
	parameters.copy( (PSZ) sHeaderIO.aucParameters, DEVIO_LEN_OBJECT_PARAMETERS );
}

void DiscoveredBloc::add(const DiscoveredData & data)
{
	m_datas.push_back( data );
}

void DiscoveredBloc::add(const DiscoveredFile & file)
{
	m_files.push_back( file );
}

bool DiscoveredBloc::empty() const
{
	return m_datas.empty();
}

USHORT DiscoveredBloc::apply(DEVIO_DISCOVERY_OBJECT_HANDLE parentHandle) const
{
	_DEVIO_PSTRUCT pStruct;
	pStruct.psBloc = const_cast<DiscoveredBloc *>(this);

	DEVIO_DISCOVERY_OBJECT_HANDLE handle;

	DiscoveryResult result = startDiscovery( parentHandle, DEVIO_BLOC, pStruct, handle ,m_infoFlags);
	if ( result != DEVIO_OK ) return result;

	result |= applyAll( m_datas, handle );
	result |= applyAll( m_files, handle );

	result |= stopDiscovery( handle );
	return result;
}


//-----------------------------------------------------------------------------
// class DiscoveredData

DiscoveredData::DiscoveredData()
	: m_type( DEVIO_MAX_OBJECTS )
	, m_infoFlags(DEVIO_NO_FLAG)
{
	memset( static_cast<_DEVIO_DATA *>(this), 0, sizeof(_DEVIO_DATA) );
}
DiscoveredData::DiscoveredData(const ULONG ulInfoFlags)
	: m_type( DEVIO_MAX_OBJECTS )
	, m_infoFlags(ulInfoFlags)
{
	memset( static_cast<_DEVIO_DATA *>(this), 0, sizeof(_DEVIO_DATA) );
}

void DiscoveredData::setType(e_DEVIO_Objects type)
{
	m_type = type;
}

e_DEVIO_Objects DiscoveredData::getType() const
{
	return m_type;
}

void DiscoveredData::eraseAddress()
{
	memset( (PSZ) sHeaderIO.aucAddress,0, DEVIO_LEN_ADDRESS+1 );
}

void DiscoveredData::setAddress(const std::string & address)
{
	address.copy( (PSZ) sHeaderIO.aucAddress, DEVIO_LEN_ADDRESS );
}

void DiscoveredData::setParameters(const std::string & parameters)
{
	parameters.copy( (PSZ) sHeaderIO.aucParameters, DEVIO_LEN_OBJECT_PARAMETERS );
}

USHORT DiscoveredData::apply(DEVIO_DISCOVERY_OBJECT_HANDLE parentHandle) const
{
	_DEVIO_PSTRUCT pStruct;
	pStruct.psData = const_cast<DiscoveredData *>(this);

	DEVIO_DISCOVERY_OBJECT_HANDLE handle;

	DiscoveryResult result = startDiscovery( parentHandle, m_type, pStruct, handle, m_infoFlags );
	if ( result != DEVIO_OK ) return result;

	result |= stopDiscovery( handle );
	return result;
}


//-----------------------------------------------------------------------------
// class DiscoveredTimeData

DiscoveredTimeData::DiscoveredTimeData()
{
	memset( static_cast<_DEVIO_DAY_TIME_DATA *>(this), 0, sizeof(_DEVIO_DAY_TIME_DATA) );
}

void DiscoveredTimeData::setName(const std::string & name)
{
	name.copy( (PSZ) sHeader.aucName, DEVIO_LEN_OBJECT_NAME );
}

void DiscoveredTimeData::setAddress(const std::string & address)
{
	address.copy( (PSZ) sHeaderIO.aucAddress, DEVIO_LEN_ADDRESS );
}

void DiscoveredTimeData::setParameters(const std::string & parameters)
{
	parameters.copy( (PSZ) sHeaderIO.aucParameters, DEVIO_LEN_OBJECT_PARAMETERS );
}

USHORT DiscoveredTimeData::apply(DEVIO_DISCOVERY_OBJECT_HANDLE parentHandle) const
{
	_DEVIO_PSTRUCT pStruct;
	pStruct.psDayTime = const_cast<DiscoveredTimeData *>(this);

	DEVIO_DISCOVERY_OBJECT_HANDLE handle;

	DiscoveryResult result = startDiscovery( parentHandle, DEVIO_DATA_DAY_TIME, pStruct, handle, DEVIO_NO_FLAG );
	if ( result != DEVIO_OK ) return result;

	result |= stopDiscovery( handle );
	return result;
}


//-----------------------------------------------------------------------------
// class DiscoveredHistorical

DiscoveredHistorical::DiscoveredHistorical()
{
	memset( static_cast<_DEVIO_HISTORICAL_DATA *>(this), 0, sizeof(_DEVIO_HISTORICAL_DATA) );
}

void DiscoveredHistorical::setName(const std::string & name)
{
	name.copy( (PSZ) sHeader.aucName, DEVIO_LEN_OBJECT_NAME );
}

void DiscoveredHistorical::setAddress(const std::string & address)
{
	address.copy( (PSZ) sHeaderIO.aucAddress, DEVIO_LEN_ADDRESS );
}

void DiscoveredHistorical::setParameters(const std::string & parameters)
{
	parameters.copy( (PSZ) sHeaderIO.aucParameters, DEVIO_LEN_OBJECT_PARAMETERS );
}

void DiscoveredHistorical::add(const DiscoveredHistoricalLink & link)
{
	m_links.push_back( link );
}

bool DiscoveredHistorical::empty() const
{
	return m_links.empty();
}

USHORT DiscoveredHistorical::apply(DEVIO_DISCOVERY_OBJECT_HANDLE parentHandle) const
{
	_DEVIO_PSTRUCT pStruct;
	pStruct.psHistorical = const_cast<DiscoveredHistorical *>(this);

	DEVIO_DISCOVERY_OBJECT_HANDLE handle;

	DiscoveryResult result = startDiscovery( parentHandle, DEVIO_DATA_HISTORICAL, pStruct, handle, DEVIO_NO_FLAG );
	if ( result != DEVIO_OK ) return result;

	result |= applyAll( m_links, handle );

	result |= stopDiscovery( handle );
	return result;
}


//-----------------------------------------------------------------------------
// class DiscoveredHistoricalLink

DiscoveredHistoricalLink::DiscoveredHistoricalLink()
	: m_infoFlags(DEVIO_NO_FLAG)
{
	memset( static_cast<_DEVIO_HISTORICAL_LINK *>(this), 0, sizeof(_DEVIO_HISTORICAL_LINK) );
}

void DiscoveredHistoricalLink::setBlocAddress(const std::string & address)
{
	address.copy( (PSZ) aucBlocAddress, DEVIO_LEN_ADDRESS );
}

void DiscoveredHistoricalLink::setDataAddress(const std::string & address)
{
	address.copy( (PSZ) aucDataAddress, DEVIO_LEN_ADDRESS );
}
void DiscoveredHistoricalLink::setDataLinkAddress(const std::string & lnkaddress)
{
	lnkaddress.copy( (PSZ) aucLinkAddress, DEVIO_LEN_ADDRESS );
}

USHORT DiscoveredHistoricalLink::apply(DEVIO_DISCOVERY_OBJECT_HANDLE parentHandle) const
{
	_DEVIO_PSTRUCT pStruct;
	pStruct.psHistoricalLink = const_cast<DiscoveredHistoricalLink *>(this);

	DEVIO_DISCOVERY_OBJECT_HANDLE handle;

	DiscoveryResult result = startDiscovery( parentHandle, DEVIO_LINK_HISTORICAL, pStruct, handle, m_infoFlags );
	if ( result != DEVIO_OK ) return result;

	result |= stopDiscovery( handle );
	return result;
}


//-----------------------------------------------------------------------------
// class DiscoveredFile

DiscoveredFile::DiscoveredFile()
{
	memset( static_cast<_DEVIO_FILE_DATA *>(this), 0, sizeof(_DEVIO_FILE_DATA) );
}

void DiscoveredFile::setName(const std::string & name)
{
	name.copy( (PSZ) sHeader.aucName, DEVIO_LEN_OBJECT_NAME );
}

void DiscoveredFile::setAddress(const std::string & address)
{
	address.copy( (PSZ) sHeaderIO.aucAddress, DEVIO_LEN_ADDRESS );
}

void DiscoveredFile::setParameters(const std::string & parameters)
{
	parameters.copy( (PSZ) sHeaderIO.aucParameters, DEVIO_LEN_OBJECT_PARAMETERS );
}

USHORT DiscoveredFile::apply(DEVIO_DISCOVERY_OBJECT_HANDLE parentHandle) const
{
	_DEVIO_PSTRUCT pStruct;
	pStruct.psFile = const_cast<DiscoveredFile *>(this);

	DEVIO_DISCOVERY_OBJECT_HANDLE handle;

	DiscoveryResult result = startDiscovery( parentHandle, DEVIO_DATA_FILE, pStruct, handle,DEVIO_NO_FLAG );
	if ( result != DEVIO_OK ) return result;

	result |= stopDiscovery( handle );
	return result;
}


} /* namespace kit */ } /* namespace DevIO */
