//----------------------------------------------------------------------------+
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
//----------------------------------------------------------------------------+

#ifndef _focas_ActionReadData_h_
#define _focas_ActionReadData_h_

#include "ActionReadWriteData.h"

#include <boost/shared_array.hpp>
#if defined(_M_AMD64)
#include <fwlib64.h>
#else
#include <fwlib32.h>
#endif

#include <vector>

//#undef MAX_AXIS
//#undef MAX_SPINDLES


namespace DevIO { namespace Focas
{

	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventFocas & event);

			class ReadPMCDataJob : public ActionFocas::Job {
			public:
				typedef boost::shared_ptr<ReadPMCDataJob> Ptr;
				ReadPMCDataJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short at, short dt, short s, short e);
				void process(ActionFocas::Job::Ptr self);
				short length() const { return (end - start + 1); }

				long timeout;
				unsigned short handle;
				short addressType;
				short dataType;
				short start;
				short end;

				boost::shared_ptr<IODBPMC> buffer;
				class DataReq {
				public:
					DataReq() : index(0xffff), start(0), end(0), bit(0) {}
					DataReq(unsigned short i, short s, short e, short b) : index(i), start(s), end(e), bit(b) {}
					unsigned short index;
					short start;
					short end;
					short bit;
				};
				std::vector<DataReq> indices;
			};

			typedef ReadPMCDataJob::Ptr ReadPMCDataJobPtr;

			class CompareReadPMCDataJob {
			public:
				bool operator()(const ReadPMCDataJobPtr& lhs, const ReadPMCDataJobPtr& rhs) const;
			};

			typedef std::set<ReadPMCDataJob::Ptr, CompareReadPMCDataJob> PMCReadJobs;

			void optimize(PMCReadJobs& pmcReadJobs);

			class ReadMacroJob : public ActionFocas::Job {
			public:
				ReadMacroJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				short number;
				ODBM macro;
			};

			class ReadProgramJob : public ActionFocas::Job {
			public:
				ReadProgramJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, int n = -1);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				ODBEXEPRG exeprg;
				int name;
			};

			class ReadProgramNumberJob : public ActionFocas::Job {
			public:
				ReadProgramNumberJob(const std::string &m, int i, DWORD ta, unsigned short h, long t);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				ODBPRO prgnum;
			};

			class ReadProgramNumber8DigitsJob : public ActionFocas::Job {
			public:
				ReadProgramNumber8DigitsJob(const std::string &m, int i, DWORD ta, unsigned short h, long t);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				ODBPROO8 prgnum;
			};

			class ReadSeqNumJob : public ActionFocas::Job {
			public:
				ReadSeqNumJob(const std::string &m, int i, DWORD ta, unsigned short h, long t);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				ODBSEQ seqnum;
			};

			typedef struct odbst {
				short dummy[2];     /* dummy                    */
				short aut;          /* selected automatic mode  */
				short manual;       /* selected manual mode     */
				short run;          /* running status           */
				short edit;         /* editting status          */
				short motion;       /* axis, dwell status       */
				short mstb;         /* m, s, t, b status        */
				short emergency;    /* emergency stop status    */
				short write;        /* writting status          */
				short labelskip;    /* label skip status        */
				short alarm;        /* alarm status             */
				short warning;      /* warning status           */
				short battery;      /* battery status           */
			} ODBST_FS15D;

			class ReadStatInfoJobFS15B : public ActionFocas::Job {
			public:
				ReadStatInfoJobFS15B(const std::string &m, DWORD ta, unsigned short h, long t);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;
				ODBST_FS15D statinfo;
			};

			class ReadStatInfoJob : public ActionFocas::Job {
			public:
				ReadStatInfoJob(const std::string &m, DWORD ta, unsigned short h, long t);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;
				ODBST statinfo;
			};

			class ReadToolOffsetJob : public ActionFocas::Job {
			public:
				ReadToolOffsetJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n, short ty);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				short number;
				short type;
				ODBTOFS tooloffset;
			};

			class ReadWorkZeroOffsetJob : public ActionFocas::Job {
			public:
				ReadWorkZeroOffsetJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n, short a);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				short number;
				short axis;

				boost::shared_ptr<IODBZOFS> zerooffset;
			};

			class ReadSerialSpindleLoadJob : public ActionFocas::Job {
			public:
				ReadSerialSpindleLoadJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n, short ns);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				short number;
				short nb_spindles;
				boost::shared_ptr<ODBSPN> serialspindle;
			};
	
			class ReadAbsolutePositionJob : public ActionFocas::Job {
			public:
				ReadAbsolutePositionJob(const std::string &m, int i, DWORD ta, unsigned short h, long t,  short a);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				short axis;
				boost::shared_ptr<ODBAXIS> absolute;
			};

			class ReadActualRotationSpeed : public ActionFocas::Job {
			public:
				ReadActualRotationSpeed(const std::string &m, int i, DWORD ta, unsigned short h, long t);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;
				ODBACT  actualfeed;
			};

			class ReadRelativePositionJob : public ActionFocas::Job {
			public:
				ReadRelativePositionJob(const std::string &m, int i, DWORD ta, unsigned short h, long t,  short a);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				short axis;
				boost::shared_ptr<ODBAXIS> relative;
			};

			class ReadActualFeedRate : public ActionFocas::Job {
			public:
				ReadActualFeedRate(const std::string &m, int i, DWORD ta, unsigned short h, long t);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;
				ODBACT  actualfeed;
			};

			class ReadMachinePositionJob : public ActionFocas::Job {
			public:
				ReadMachinePositionJob(const std::string &m, int i, DWORD ta, unsigned short h, long t,  short a);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				short axis;
				boost::shared_ptr<ODBAXIS> machines;
			};

			class ReadAccelerationDecelerationDelay : public ActionFocas::Job {
			public:
				ReadAccelerationDecelerationDelay(const std::string &m, int i, DWORD ta, unsigned short h, long t,  short a);
				void process(ActionFocas::Job::Ptr self);

				long timeout;
				unsigned short handle;
				short axis;
				boost::shared_ptr<ODBAXIS> accdecdly;
			};

			class ReadToolGroupNumJob : public ActionFocas::Job {
			public:
				ReadToolGroupNumJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;
				short number;
				ODBTLIFE1 grpid;
			};

			class ReadAlarmStatus : public ActionFocas::Job {
			public:
				ReadAlarmStatus(const std::string &m, int i, DWORD ta, unsigned short h, long t);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;
				ODBALM  alarm;
			};

			class ReadOperatorMessage : public ActionFocas::Job {
			public:
				enum { MessageNumOffset = 1000 };
				ReadOperatorMessage(const std::string &m, int i, DWORD ta, unsigned short h,long t, short ty, bool f );
				void process(ActionFocas::Job::Ptr self);
				void addType(short i, short ty);
				long timeout;
				unsigned short handle;
				short msg_size;
				short length;

				boost::shared_ptr<OPMSG> opmsg;
				std::vector<std::pair<short, short> > indices;
			};

			class ReadServoAdjustmentLoopGain : public ActionFocas::Job {
			public:
				ReadServoAdjustmentLoopGain(const std::string &m, int i, DWORD ta, unsigned short h, long t, short a, short na);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;

				short axis;
				boost::shared_array<long> gain;
			};

			class ReadServoAdjustmentRealCurrent : public ActionFocas::Job {
			public:
				ReadServoAdjustmentRealCurrent(const std::string &m, int i, DWORD ta, unsigned short h, long t, short a, short na);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;

				short axis;
				boost::shared_array<short> current;
			};

			class ReadServoAdjustmentRealSpeed : public ActionFocas::Job {
			public:
				ReadServoAdjustmentRealSpeed(const std::string &m, int i, DWORD ta, unsigned short h, long t, short a, short na);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;

				short axis;
				boost::shared_array<long> speed;
			};
	
			class ReadNumberOfSpindle : public ActionFocas::Job {
			public:
				ReadNumberOfSpindle(const std::string &m, int i, DWORD ta, unsigned short h, long t);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;

				short spdl;
			};
	
			class ReadSpindleAjustementOperationMode : public ActionFocas::Job {
			public:
				ReadSpindleAjustementOperationMode(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n, short ns);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;

				short spindle;
				boost::shared_array<short> mode;
			};
	
			class ReadSpindlePositionDeflection : public ActionFocas::Job {
			public:
				ReadSpindlePositionDeflection(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n, short ns);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;

				short spindle;
				boost::shared_array<long> poserr;
			};

			class ReadSpindlePositionDeflectionS1S2 : public ActionFocas::Job {
			public:
				ReadSpindlePositionDeflectionS1S2(const std::string &m, int i, DWORD ta, unsigned short h, long t);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;

				ODBPSER pser;
			};

			class ReadSpindlePositionDeflectionZ : public ActionFocas::Job {
			public:
				ReadSpindlePositionDeflectionZ(const std::string &m, int i, DWORD ta, unsigned short h, long t);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;

				long poserrz;
			};

			class ReadSpindlePositionAdjustmentError: public ActionFocas::Job {
			public:
				ReadSpindlePositionAdjustmentError(const std::string &m, int i, DWORD ta, unsigned short h, long t);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;
				long synerr;
			};

			class ReadSpindlePositionAdjustmentErrorRigidTappingMode: public ActionFocas::Job {
			public:
				ReadSpindlePositionAdjustmentErrorRigidTappingMode(const std::string &m, int i, DWORD ta, unsigned short h, long t);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;
				long synerr;
			};

			class ReadSpindleAlarmNumber: public ActionFocas::Job {
			public:
				ReadSpindleAlarmNumber(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n, short ns);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;

				short spindle;
				boost::shared_array<char> alm_no;
			};

			class ReadSpindleInputSignal: public ActionFocas::Job {
			public:
				ReadSpindleInputSignal(const std::string &m, int i, DWORD ta, unsigned short h, long t, short ns);
				void process(ActionFocas::Job::Ptr self);
				void addBit(short i, short ty, short s) { indices.push_back(std::make_pair(i,std::make_pair(ty,s))); }
				long timeout;
				unsigned short handle;

				boost::shared_array<ODBSPDI> spdi;
				std::vector<std::pair<short, std::pair<short, short> > > indices;
			};

			class ReadSpindleOutputSignal: public ActionFocas::Job {
			public:
				ReadSpindleOutputSignal(const std::string &m, int i, DWORD ta, unsigned short h, long t, short ns);
				void process(ActionFocas::Job::Ptr self);
				void addBit(short i, short ty, short s) { indices.push_back(std::make_pair(i,std::make_pair(ty,s))); }
				long timeout;
				unsigned short handle;

				boost::shared_array<ODBSPDO> spdo;
				std::vector<std::pair<short, std::pair<short, short> > > indices;
			};

			class ReadServoID : public ActionFocas::Job {
			public:
				ReadServoID(const std::string &m, DWORD ta, unsigned short h, long t, short n);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;
				short number;
				ODBCSVID2 servoid;
			};

			class ReadSpindleID : public ActionFocas::Job {
			public:
				ReadSpindleID(const std::string &m, DWORD ta, unsigned short h, long t, short n);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;
				short number;
				ODBCSPID2 spindleid;
			};

			class ReadSpindleLoadMeter: public ActionFocas::Job {
			public:
				enum { LoadMeterData = 0, MotorSpeedData = 1 };
				ReadSpindleLoadMeter(const std::string &m, DWORD ta, unsigned short h, long t, short ty, short n);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;
				short type;
				short number;
				boost::shared_array<ODBSPLOAD> loadmeter;
			};

			class ReadAxisData: public ActionFocas::Job {
			public:
				enum {PositionValue = 1, Servo = 2, Spindle = 3, SelectedSpindle = 4, Speed = 5 };
				ReadAxisData(const std::string &m, DWORD ta, unsigned short h, long t, short cls, short n, short l, short* ty, short* ind);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;
				short cls;
				short type[4];
				short indices[4];
				short num;
				short len;
				boost::shared_array<ODBAXDT> axdata;
			};
			bool createReadAxisDataJob(int cls, bool (*decodeFct)(PUCHAR address, int& index), bool& error);

			class ReadAbsolutePositionOfToolTip : public ActionFocas::Job {
			public:
				ReadAbsolutePositionOfToolTip(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;
				short num;
				ODB3DHDL tooltip[2];
			};

			class ReadToolNum : public ActionFocas::Job {
			public:
				ReadToolNum(const std::string &m, int i, DWORD ta, unsigned short h, long t, short g, short n);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;

				short grp_num;
				short tuse_num;
				ODBTLIFE4 toolnum;
			};

			class ReadPeriodicMaintenanceMachineItem : public ActionFocas::Job {
			public:
				ReadPeriodicMaintenanceMachineItem(const std::string &m, int i, DWORD ta, unsigned short h, long t, short s);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;

				short number;
				short count;
				CHAR name[62];
			};

			class ReadParameterJob : public ActionFocas::Job {
			public:
				ReadParameterJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short dt, short s, short e, short a, short ma);
				void process(ActionFocas::Job::Ptr self);
				short length() const { return (end - start + 1); }
				short struct_length() const { return 4 + sizeof(REALPRM) * max_axis; }
				short real_length() const { return (real_end - real_start + 1); }
				short datano(short i) const;
				short type(short i) const;
				char* cdatas(short i) const;
				short* idatas(short i) const;
				long* ldatas(short i) const;
				REALPRM* rdatas(short i) const;

				long timeout;
				unsigned short handle;
				short dataType;
				short start;
				short end;
				short real_start;
				short real_end;
				short axis;
				short max_axis;

				boost::shared_ptr<IODBPSD> buffer;
				std::vector<std::pair<short, short> > indices;

			private:
				short offsetOfType(short i) const;
			};

			class ReadParameterJobWeakPtr {
			public:
				ReadParameterJobWeakPtr(ReadParameterJob* j) : m_job(j) {}
				bool operator<(const ReadParameterJobWeakPtr& rhs) const;
				ReadParameterJob* job() const { return m_job; }
			private:
				ReadParameterJob* m_job;
			};

			class ReadDiagnosisJob : public ActionFocas::Job {
			public:
				ReadDiagnosisJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short dt,short a, short ma,short n);
				void process(ActionFocas::Job::Ptr self);
				short struct_length() const { return 4 + sizeof(REALDGN) * max_axis; }
				short datano(short i) const;
				short type(short i) const;
				char* cdatas(short i) const;
				short* idatas(short i) const;
				long* ldatas(short i) const;
				REALDGN * rdatas(short i) const;

				long timeout;
				unsigned short handle;
				short dataType;
				short axis;
				short max_axis;
				short number;

				boost::shared_ptr<ODBDGN> buffer;
				std::vector<std::pair<short, short> > indices;

			private:
				short offsetOfType(short i) const;
			};

			class ReadDiagnosisJobWeakPtr {
			public:
				ReadDiagnosisJobWeakPtr(ReadDiagnosisJob* j) : m_job(j) {}

				bool operator<(const ReadDiagnosisJobWeakPtr& rhs) const;
				ReadDiagnosisJob* job() const { return m_job; }

			private:
				ReadDiagnosisJob* m_job;
			};

			class ReadActiveCutPierceSlope : public ActionFocas::Job {
			public:
				enum {
					Cutting = 0,
					Piercing = 1, 
					Slope = 2
				};
				ReadActiveCutPierceSlope(const std::string &m, int i, DWORD ta, unsigned short h, long t, short ty);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				void addType(short i, short ty);
				unsigned short handle;
				std::vector<std::pair<short, short> > indices;
				ODBLACTN  actno;
			};	
		class ReadCuttingDataGroup : public ActionFocas::Job {
			public:
				enum {
					FEED = offsetof(IODBPSCD ,feed) / sizeof(short), 
					SUPPLE =offsetof(IODBPSCD ,supple) / sizeof(short), 
					DISPLACE2 = offsetof(IODBPSCD ,displace2) / sizeof(short), 
					GAP_AXIS= offsetof(IODBPSCD ,gap_axis) / sizeof(short)
				};
				ReadCuttingDataGroup(const std::string &m, DWORD ta, unsigned short h, long t,short sno,short n);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;	
				short sno;
				short number;
				boost::shared_array<IODBPSCD> pscd;
			};

		class ReadSettingScreenItem : public ActionFocas::Job {
			public:
				enum {
					FEED_R = offsetof(IODBPWRCTL,feed_r) / sizeof(short)
				};
				ReadSettingScreenItem(const std::string &m, DWORD ta, unsigned short h, long t,short sno,short n);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;	
				short sno;
				short number;
				boost::shared_array<IODBPWRCTL> pwrctl;
			};
		class ReadPiercingDataGroup: public ActionFocas::Job {
			public:
				enum {
					PIER_T = offsetof(IODBPIRC,pier_t) / sizeof(short), 
					DEF_POS2 = offsetof(IODBPIRC,def_pos2) / sizeof(short),
					GAP_AXIS = offsetof(IODBPIRC,gap_axis) / sizeof(short)
				};
				ReadPiercingDataGroup(const std::string &m, DWORD ta, unsigned short h, long t,short sno,short n);
				void process(ActionFocas::Job::Ptr self);
				long timeout;
				unsigned short handle;	
				short sno;
				short number;
				boost::shared_array<IODBPIRC> pircing;
			};
	};

} }

#endif // _focas_ActionReadData_h_
