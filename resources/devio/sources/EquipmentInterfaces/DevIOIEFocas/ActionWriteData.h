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

#ifndef _focas_ActionWriteData_h_
#define _focas_ActionWriteData_h_

#include "ActionReadWriteData.h"
#if defined(_M_AMD64)
#include <fwlib64.h>
#else
#include <fwlib32.h>
#endif

#include <boost/shared_array.hpp>
namespace DevIO { namespace Focas
{

	class ActionWriteData : public ActionReadWriteData
	{
		public:
			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventFocas & event);

			class WriteJob : public ActionFocas::Job {
			public:
				WriteJob(const std::string &m, int i, DWORD ta, unsigned short h, long t);
				virtual unsigned short getStatus() const { return status; }

				long timeout;
				unsigned short handle;
				unsigned short status;

				boost::shared_ptr<IODBPMC> buffer;
			};

			class WritePMCDataJob : public WriteJob {
			public:
				WritePMCDataJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, DEVIO_SRV_OBJECT& object, short addressType, short dt, short s, short e);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				short length;
				unsigned short status;

				boost::shared_ptr<IODBPMC> buffer;
			};

			class WriteMacroJob : public WriteJob {
			public:
				WriteMacroJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, DEVIO_SRV_OBJECT& object, short n);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				unsigned short status;
				short number;
				long mcr_val;
				short dec_val;
			};

			class WriteToolOffsetJob : public WriteJob {
			public:
				WriteToolOffsetJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, DEVIO_SRV_OBJECT& object, short n, short ty);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				unsigned short status;
				short number;
				short type;
				long tooloffset;
			};

			class WriteWorkZeroOffsetJob : public WriteJob {
			public:
				WriteWorkZeroOffsetJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, DEVIO_SRV_OBJECT& object, short number, short axis);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				unsigned short status;
				IODBZOFS zerooffset;
			};
				
			class WritePiercingDataGroup: public WriteJob 
			{
			public:
			enum {
					PIER_T = offsetof(IODBPIRC,pier_t) / sizeof(short), 
					DEF_POS2 = offsetof(IODBPIRC,def_pos2) / sizeof(short),
					GAP_AXIS = offsetof(IODBPIRC,gap_axis) / sizeof(short)
				};
			 
				template <typename T>
					int ReturnNumber(T& num) ;			
				int digits_after_decimal_point(std::string num);
				template <typename T>
					std::string to_string(T value);
				WritePiercingDataGroup(const std::string &m, DWORD ta, unsigned short h, long t, DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest,short sno, short n);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;	
				short sno;
				short number;
				unsigned short status;
				void addType(short i, short indices,short bit);
				std::vector<std::pair<short,std::pair <short, short> > > indices;
				boost::shared_array<IODBPIRC> pircing;
			};
			void fillpierceDataGroupJob(DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest,short sno, short n);
			boost::shared_ptr<WritePiercingDataGroup> pierceDataGroupJob; 
				
			template <typename T>
				int ReturnNumber(T& num);
			int digits_after_decimal_point(std::string num);
			template <typename T>
				std::string to_string(T value);

			class WriteSettingScreenItem: public WriteJob {
			public:
				enum {
					FEED_R = offsetof(IODBPWRCTL,feed_r) / sizeof(short)
				};
				template <typename T>
					int ReturnNumber(T& num) ;			
				int digits_after_decimal_point(std::string num);
				template <typename T>
					std::string to_string(T value);
										
				WriteSettingScreenItem(const std::string &m,  DWORD ta, unsigned short h, long t, DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest, short sno, short n);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;	
				short sno;
				short number;
				unsigned short status;
				void addType(short i, short indices,short bit);
				std::vector<std::pair<short,std::pair <short, short> > > indices;
				boost::shared_array<IODBPWRCTL> pwrctl;
			};
			boost::shared_ptr<WriteSettingScreenItem> settingScreenItemJob;
			void fillSettingScreenItemJob(DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest,short sno, short n);

			class WriteCuttingDataGroup: public WriteJob   {
			public:
				enum {
					FEED = offsetof(IODBPSCD ,feed) / sizeof(short), 
					SUPPLE =offsetof(IODBPSCD ,supple) / sizeof(short), 
					DISPLACE2 = offsetof(IODBPSCD ,displace2) / sizeof(short), 
					GAP_AXIS= offsetof(IODBPSCD ,gap_axis) / sizeof(short)
				};
				template <typename T>
					int ReturnNumber(T& num) ;			
				int digits_after_decimal_point(std::string num);
				template <typename T>
					std::string to_string(T value);
				WriteCuttingDataGroup(const std::string &m,  DWORD ta, unsigned short h, long t, DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest, short sno, short n);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;	
				short sno;
				short number;
				unsigned short status;				
				void addType(short i, short indices,short bit);
				std::vector<std::pair<short,std::pair <short, short> > > indices;
				boost::shared_array<IODBPSCD> pscd;
			};
			boost::shared_ptr<WriteSettingScreenItem> CuttingDataJob;
			void fillWriteCuttingDataJob(DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest,short sno, short n);
			
	};

} }

#endif // _focas_ActionWriteData_h_
