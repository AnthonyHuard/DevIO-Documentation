//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2008					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------


#ifndef DevIOKitDiscovery_h
#define DevIOKitDiscovery_h

#include "DevIOKit.h"
#include <map>
#include <vector>
#include <string>

namespace DevIO { namespace kit
{

	class DEVIO_KIT DiscoveryResult
	{
		public:
			DiscoveryResult(USHORT value = DEVIO_OK);
			DiscoveryResult & operator|=(USHORT rhs);

			operator const USHORT &() const;

		private:
			USHORT m_value;
	};

	class DEVIO_KIT DiscoveredEntity
	{
		public:
			DiscoveredEntity();
			DiscoveredEntity( const DiscoveredEntity &rhs );
			~DiscoveredEntity();

			DiscoveredEntity &operator=( const DiscoveredEntity &rhs );

			void setState(_DEVIO_STATE usState);
			_DEVIO_STATE getState() const;

			void setFreeCodification(INT iFreeCodification);
			INT getFreeCodification() const;

			std::string & operator[](e_DevioIdParameters idParameter);

		protected:
			USHORT startDiscovery(	DEVIO_DISCOVERY_OBJECT_HANDLE parentHandle,
									e_DEVIO_Objects usObjectType,
									const _DEVIO_PSTRUCT & sDevIODBStruct,
									DEVIO_DISCOVERY_OBJECT_HANDLE & handle,
									ULONG ulInfoFlags) const;

			USHORT stopDiscovery(	DEVIO_DISCOVERY_OBJECT_HANDLE handle ) const;

			_DEVIO_STATE m_usState;
			INT m_iFreeCodification;

			typedef std::map<e_DevioIdParameters, std::string> OthersParameters;
			OthersParameters othersParameters;
	};

	class DiscoveredBloc;
	class DiscoveredData;
	class DiscoveredTimeData;
	class DiscoveredHistorical;
	class DiscoveredFile;

	class DEVIO_KIT DiscoveredEquipment : public DiscoveredEntity, public _DEVIO_EQUIPMENT
	{
		public:
			DiscoveredEquipment();

			void setName(const std::string & name);
			void add(const DiscoveredBloc & bloc);
			void add(const DiscoveredData & data);
			void add(const DiscoveredTimeData & timeData);
			void add(const DiscoveredHistorical & historical);
			void add(const DiscoveredFile & file);

			USHORT apply(PDEVIO_SRV_EQUIPMENT_DISCOVERY pDiscoveryRequest) const;

		private:
			typedef std::vector<DiscoveredBloc> Blocs;
			Blocs m_blocs;

			typedef std::vector<DiscoveredData> Datas;
			Datas m_datas;

			typedef std::vector<DiscoveredTimeData> TimeDatas;
			TimeDatas m_timeDatas;

			typedef std::vector<DiscoveredHistorical> Historicals;
			Historicals m_historicals;

			typedef std::vector<DiscoveredFile> Files;
			Files m_files;
	};

	class DEVIO_KIT DiscoveredBloc : public DiscoveredEntity, public _DEVIO_BLOC
	{
		public:
			DiscoveredBloc();
			DiscoveredBloc(const ULONG ulInfoFlags);

			void setAddress(const std::string & address);
			void setParameters(const std::string & parameters);
			void add(const DiscoveredData & data);
			void add(const DiscoveredFile & file);
			bool empty() const;
			void setInfoFlags(const ULONG ulInfoFlags){ m_infoFlags = ulInfoFlags; };

			USHORT apply(DEVIO_DISCOVERY_OBJECT_HANDLE parentHandle) const;

		private:
			typedef std::vector<DiscoveredData> Datas;
			Datas m_datas;

			typedef std::vector<DiscoveredFile> Files;
			Files m_files;

			ULONG m_infoFlags;
	};

	class DEVIO_KIT DiscoveredData : public DiscoveredEntity, public _DEVIO_DATA
	{
		public:
			DiscoveredData();
			DiscoveredData(const ULONG ulInfoFlags);

			void setType(e_DEVIO_Objects type);
			e_DEVIO_Objects getType() const;

			void eraseAddress();
			void setAddress(const std::string & address);
			void setParameters(const std::string & parameters);
			void setInfoFlags(const ULONG ulInfoFlags){ m_infoFlags = ulInfoFlags;};
			ULONG getInfoFlags(){return m_infoFlags;};

			USHORT apply(DEVIO_DISCOVERY_OBJECT_HANDLE parentHandle) const;

		private:
			e_DEVIO_Objects m_type;
			ULONG m_infoFlags;
	};

	class DEVIO_KIT DiscoveredTimeData : public DiscoveredEntity, public _DEVIO_DAY_TIME_DATA
	{
		public:
			DiscoveredTimeData();

			void setName(const std::string & name);
			void setAddress(const std::string & address);
			void setParameters(const std::string & parameters);

			USHORT apply(DEVIO_DISCOVERY_OBJECT_HANDLE parentHandle) const;
	};

	class DiscoveredHistoricalLink;

	class DEVIO_KIT DiscoveredHistorical : public DiscoveredEntity, public _DEVIO_HISTORICAL_DATA
	{
		public:
			DiscoveredHistorical();

			void setName(const std::string & name);
			void setAddress(const std::string & address);
			void setParameters(const std::string & parameters);
			void add(const DiscoveredHistoricalLink & link);
			bool empty() const;

			USHORT apply(DEVIO_DISCOVERY_OBJECT_HANDLE parentHandle) const;

		private:
			typedef std::vector<DiscoveredHistoricalLink> Links;
			Links m_links;
	};

	class DEVIO_KIT DiscoveredHistoricalLink : public DiscoveredEntity, public _DEVIO_HISTORICAL_LINK
	{
		public:
			DiscoveredHistoricalLink();

			void setBlocAddress(const std::string & address);
			void setDataAddress(const std::string & address);
			void setDataLinkAddress(const std::string & lnkaddress);
			void setInfoFlags(const ULONG ulInfoFlags){ m_infoFlags = ulInfoFlags;};
			ULONG getInfoFlags(){return m_infoFlags;};
			USHORT apply(DEVIO_DISCOVERY_OBJECT_HANDLE parentHandle) const;
		private:
			ULONG m_infoFlags;
	};

	class DEVIO_KIT DiscoveredFile : public DiscoveredEntity, public _DEVIO_FILE_DATA
	{
		public:
			DiscoveredFile();

			void setName(const std::string & name);
			void setAddress(const std::string & address);
			void setParameters(const std::string & parameters);

			USHORT apply(DEVIO_DISCOVERY_OBJECT_HANDLE parentHandle) const;
	};

} }

#endif // DevIOKitDiscovery_h
