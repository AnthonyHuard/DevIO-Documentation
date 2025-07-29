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

#include "ActionReadData.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventFocas.h"
#include <DevIOKitTrace.h>
#include <DevIOKitTime.h>
#include <DevIOKitValue.h>

#include <vector>

#define MS_2_S(ms) ((ms + 500) / 1000)
#define JOB_COMMON_PARAMS(a) m_equipment.id.equipmentAddress, a, m_equipment.getThreadAffinity(), m_equipment.getHandle(), MS_2_S(m_equipment.timeout())
#define JOB_COMMON_BLOC_PARAMS m_equipment.id.equipmentAddress, m_equipment.getThreadAffinity(), m_equipment.getHandle(), MS_2_S(m_equipment.timeout())



namespace DevIO { namespace Focas {

// class ActionReadData

static double Fanuc2IEEE(const REALPRM& fanuc)
{
	return double(fanuc.prm_val) * pow(10.0, -fanuc.dec_val);
}

static double Fanuc2IEEEForDiagnosis(const REALDGN& fanuc)
{
	return double(fanuc.dgn_val) * pow(10.0, -fanuc.dec_val);
}

ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
}

bool ActionReadData::createReadAxisDataJob(int cls, bool (*decodeFct)(PUCHAR address, int& index), bool& error)
{
	short number = m_readWriteRequest->usNumberOfData; 
	int t, nb = 0;
	short type[4];
	short indices[4];
	for (int i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		if (decodeFct(m_readWriteRequest->sObject[i].aucAddress, t))
		{
			type[nb] = t;
			indices[nb] = i;
			++nb;
			if (nb == 4)
			{
				Job::Ptr job( new ReadAxisData(JOB_COMMON_BLOC_PARAMS, cls, nb, m_equipment.controlledAxisCount(), type, indices));
				submitJob(job);
				nb = 0;
			}
		}
		else
		{
			error = true;
		}
	}

	if (!error && nb > 0)
	{
		Job::Ptr job( new ReadAxisData(JOB_COMMON_BLOC_PARAMS, cls, nb, m_equipment.controlledAxisCount(), type, indices));
		submitJob(job);
	}
	return true;
}

Action::Result ActionReadData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_MAX_ECHANGES );
		return Failed;
	}

	if ( (m_readWriteRequest->aucBlocAddress[0] == '\0' && m_readWriteRequest->sObject[0].usTypeIO == DEVIO_OUTPUT) ||
		(m_readWriteRequest->aucBlocAddress[0] != '\0' && m_readWriteRequest->usBlocTypeIO == DEVIO_OUTPUT) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	if ( !setup() ) return Failed;
// pour gestion  des junctions
	PMCReadJobs pmcReadJobs;
	typedef std::set<ReadParameterJobWeakPtr> ReadParameterJobs;
	typedef std::set<ReadDiagnosisJobWeakPtr> ReadDiagnosisJobs;
	ReadParameterJobs readParameterJobs;
	ReadDiagnosisJobs  readDiagnosisJobs;
	boost::shared_ptr<ReadOperatorMessage> opMsgJob; 
	boost::shared_ptr<ReadActiveCutPierceSlope> cutPierceSlopeJob;                                     
	boost::shared_ptr<ReadSpindleInputSignal> spindleInputJob;
	boost::shared_ptr<ReadSpindleOutputSignal> spindleOutputJob;
	bool error = false;
	bool done = false;
	short axis, number,sno;
	if (decodeAddressProgramBloc(m_readWriteRequest->aucBlocAddress))
	{
		Job::Ptr job( new ReadProgramJob(JOB_COMMON_PARAMS(-1)) );
		submitJob(job);
		done = true;
	}
	else if (decodeAddressStatinfoBloc(m_readWriteRequest->aucBlocAddress))
	{
		Job::Ptr job;
		if (m_equipment.cncType() == '1' + 256 * '5') // 15/15i
			job.reset( new ReadStatInfoJobFS15B(JOB_COMMON_BLOC_PARAMS) );
		else
			job.reset( new ReadStatInfoJob(JOB_COMMON_BLOC_PARAMS) );
		submitJob(job);
		done = true;
	}
    else if (decodeSpindleSpeedMeterBloc(m_readWriteRequest->aucBlocAddress))
	{
		Job::Ptr job( new ReadSpindleLoadMeter(JOB_COMMON_BLOC_PARAMS, ReadSpindleLoadMeter::MotorSpeedData, m_equipment.spindleCount()));
		submitJob(job);
		done=true;	
	}
	else if (decodeSpindleLoadMeterBloc(m_readWriteRequest->aucBlocAddress))
	{
		Job::Ptr job( new ReadSpindleLoadMeter(JOB_COMMON_BLOC_PARAMS, ReadSpindleLoadMeter::LoadMeterData, m_equipment.spindleCount()));
		submitJob(job);
		done=true;
	}
	else if (decodeAxisDataPosValue(m_readWriteRequest->aucBlocAddress))
	{   
		done = createReadAxisDataJob(ReadAxisData::PositionValue, &decodePosition, error);
	}
	else if (decodeAxisServo(m_readWriteRequest->aucBlocAddress))
	{      
		done = createReadAxisDataJob(ReadAxisData::Servo, &decodeServo, error);
	}
	else if (decodeAxisSpindle(m_readWriteRequest->aucBlocAddress))
	{    
		done = createReadAxisDataJob(ReadAxisData::Spindle, &decodeSpindle, error);
	}
	else if (decodeAxisSelectedSpindle(m_readWriteRequest->aucBlocAddress))
	{      
		done = createReadAxisDataJob(ReadAxisData::SelectedSpindle, &decodeSpindle, error);
	}
	else if (decodeAxisSpeed(m_readWriteRequest->aucBlocAddress))
	{     
		done = createReadAxisDataJob(ReadAxisData::Speed, &decodeSpeed, error);
	}
	else if (decodeServoID(m_readWriteRequest->aucBlocAddress, axis))
	{
		Job::Ptr job( new ReadServoID(JOB_COMMON_BLOC_PARAMS, axis));
		submitJob(job);
		done = true;
	}
	else if (decodeSpindleID(m_readWriteRequest->aucBlocAddress, number))
	{
		Job::Ptr job( new ReadSpindleID(JOB_COMMON_BLOC_PARAMS, number));
		submitJob(job);
		done = true;
	}
	

	for (int i = 0; !done && i < m_readWriteRequest->usNumberOfData; ++i)
	{
		short addressType, dataType, start, end, number, type, axis, bit = -1;
		bool name; 
		if (decodeAddressPMC( m_readWriteRequest->sObject[i], addressType, dataType, start, end, bit))
		{
			ReadPMCDataJob::Ptr job(new ReadPMCDataJob(JOB_COMMON_PARAMS(i), addressType, dataType, start, end));

			PMCReadJobs::iterator ii = pmcReadJobs.find(job);
			if (ii == pmcReadJobs.end())
			{
				job->indices.push_back(ReadPMCDataJob::DataReq(i, start, end, bit));
				pmcReadJobs.insert(job);
				continue;
			}
			(*ii)->indices.push_back(ReadPMCDataJob::DataReq(i, start, end, bit));
		}
		else if (decodeAddressMacro(m_readWriteRequest->sObject[i], number))
		{
			Job::Ptr job( new ReadMacroJob(JOB_COMMON_PARAMS(i), number) );
			submitJob(job);
		}
		else if (decodeAddressProgram(m_readWriteRequest->sObject[i], name))
		{
			Job::Ptr job;
			if (name == 0 && m_equipment.cncType() == '1' + 256 * '5') // 15/15i
				job.reset( new ReadProgramNumber8DigitsJob(JOB_COMMON_PARAMS(i)) );
			else if (name == 0)
				job.reset( new ReadProgramNumberJob(JOB_COMMON_PARAMS(i)) );
			else
				job.reset( new ReadProgramJob(JOB_COMMON_PARAMS(i), name ? 1 : 0) );
			submitJob(job);
		}
		else if (decodeAddressSeqNum(m_readWriteRequest->sObject[i]))
		{
			Job::Ptr job( new ReadSeqNumJob(JOB_COMMON_PARAMS(i)) );
			submitJob(job);
		}
		else if (decodeAddressToolOffset(m_readWriteRequest->sObject[i], number, type))
		{
			Job::Ptr job( new ReadToolOffsetJob(JOB_COMMON_PARAMS(i), number, type) );
			submitJob(job);
		}
		else if (decodeAddressWorkZeroOffset(m_readWriteRequest->sObject[i], number, axis))
		{
			Job::Ptr job( new ReadWorkZeroOffsetJob(JOB_COMMON_PARAMS(i), number, axis == -1 ? -m_equipment.axisCount() : axis) );
			submitJob(job);
		}
		else if (decodeAddressSerialSpindleLoad(m_readWriteRequest->sObject[i], number))
		{
			Job::Ptr job( new ReadSerialSpindleLoadJob(JOB_COMMON_PARAMS(i), number, m_equipment.spindleCount()) );
			submitJob(job);
		}
		else if (decodeAddressAbsolutePosition(m_readWriteRequest->sObject[i], axis))
		{
			Job::Ptr job( new ReadAbsolutePositionJob(JOB_COMMON_PARAMS(i),  axis == -1 ? -m_equipment.axisCount() : axis) );
	    	submitJob(job);
		}
		else if(decodeActualRotationSpeed(m_readWriteRequest->sObject[i]))
		{
			Job::Ptr job( new ReadActualRotationSpeed(JOB_COMMON_PARAMS(i)) );
			submitJob(job);
		}
		else if (decodeAddressRelativePosition(m_readWriteRequest->sObject[i], axis))
		{
			Job::Ptr job( new ReadRelativePositionJob(JOB_COMMON_PARAMS(i),  axis == -1 ? -m_equipment.axisCount() : axis) );
	    	submitJob(job);
		}
		else if(decodeActualFeedRate(m_readWriteRequest->sObject[i]))
		{
			Job::Ptr job( new ReadActualFeedRate(JOB_COMMON_PARAMS(i)) );
			submitJob(job);
		}	
		else if (decodeMachinePosition(m_readWriteRequest->sObject[i], axis))
		{
			Job::Ptr job( new ReadMachinePositionJob(JOB_COMMON_PARAMS(i),  axis == -1 ? -m_equipment.axisCount() : axis) );
	    	submitJob(job);
		}
		else if (decodeAccelerationDecelerationDelay(m_readWriteRequest->sObject[i],  axis))
		{
			Job::Ptr job( new ReadAccelerationDecelerationDelay(JOB_COMMON_PARAMS(i),  axis == -1 ? -m_equipment.axisCount() : axis) );
	    	submitJob(job);
		}	
		else if (decodeToolGroupNum(m_readWriteRequest->sObject[i], number))
		{
			Job::Ptr job( new ReadToolGroupNumJob(JOB_COMMON_PARAMS(i), number) );
			submitJob(job);
		}
		else if(decodeAlarmStatus(m_readWriteRequest->sObject[i]))
		{
			Job::Ptr job( new ReadAlarmStatus(JOB_COMMON_PARAMS(i)) );
			submitJob(job);
		}
		else if(decodeOperatorMessage(m_readWriteRequest->sObject[i], type))
		{
			if (opMsgJob.get() == 0)
			{
				opMsgJob.reset( new ReadOperatorMessage(JOB_COMMON_PARAMS(i), type, m_equipment.cncType() == '1' + 256 * '5') );
				submitJob(opMsgJob);
			}
			else
				opMsgJob->addType(i, type);
		}	
		else if(decodeOperatorMessageNum(m_readWriteRequest->sObject[i], type))
		{
			if (opMsgJob.get() == 0)
			{
				opMsgJob.reset( new ReadOperatorMessage(JOB_COMMON_PARAMS(i), 1000 + type, m_equipment.cncType() == '1' + 256 * '5') );
				submitJob(opMsgJob);
			}
			else
				opMsgJob->addType(i, ReadOperatorMessage::MessageNumOffset + type);
		}	
		else if(decodeServoAdjustmentLoopGain(m_readWriteRequest->sObject[i], axis))
		{
			Job::Ptr job( new ReadServoAdjustmentLoopGain(JOB_COMMON_PARAMS(i), axis, m_equipment.axisCount()) );
			submitJob(job);
		}
		else if(decodeServoAdjustmentRealCurrent(m_readWriteRequest->sObject[i], axis))
		{
			Job::Ptr job( new ReadServoAdjustmentRealCurrent(JOB_COMMON_PARAMS(i), axis, m_equipment.axisCount()) );
			submitJob(job);
		}
		else if(decodeServoAdjustmentRealSpeed(m_readWriteRequest->sObject[i], axis))
		{
			Job::Ptr job( new ReadServoAdjustmentRealSpeed(JOB_COMMON_PARAMS(i), axis, m_equipment.axisCount()) );
			submitJob(job);
		} 
		else if(decodeNumberOfSpindle(m_readWriteRequest->sObject[i]))
		{
			Job::Ptr job( new ReadNumberOfSpindle(JOB_COMMON_PARAMS(i)) );
			submitJob(job);
		} 
		else if(decodeSpindleAjustementOperationMode(m_readWriteRequest->sObject[i], number))
		{
			Job::Ptr job( new ReadSpindleAjustementOperationMode(JOB_COMMON_PARAMS(i), number, m_equipment.spindleCount()) );
			submitJob(job);
		} 
		else if(decodeSpindlePositionDeflection(m_readWriteRequest->sObject[i], number))
		{
			Job::Ptr job( new ReadSpindlePositionDeflection(JOB_COMMON_PARAMS(i), number, m_equipment.spindleCount()) );
			submitJob(job);
		} 
		else if(decodeSpindlePositionDeflectionS1S2(m_readWriteRequest->sObject[i]))
		{
			Job::Ptr job( new ReadSpindlePositionDeflectionS1S2(JOB_COMMON_PARAMS(i)) );
			submitJob(job);
		} 
		else if(decodeSpindlePositionDeflectionZ(m_readWriteRequest->sObject[i]))
		{
			Job::Ptr job( new ReadSpindlePositionDeflectionZ(JOB_COMMON_PARAMS(i)) );
			submitJob(job);
		} 
		else if(decodeSpindlePositionAdjustmentErrorSynMode(m_readWriteRequest->sObject[i]))
		{
			Job::Ptr job( new ReadSpindlePositionAdjustmentError(JOB_COMMON_PARAMS(i)) );
			submitJob(job);
		} 
		else if(decodeSpindlePositionAdjustmentErrorRigidTappingMode(m_readWriteRequest->sObject[i]))
		{
			Job::Ptr job( new ReadSpindlePositionAdjustmentErrorRigidTappingMode(JOB_COMMON_PARAMS(i)) );
			submitJob(job);
		} 
		else if(decodeSpindleAlarmNumber(m_readWriteRequest->sObject[i], number))
		{
			Job::Ptr job( new ReadSpindleAlarmNumber(JOB_COMMON_PARAMS(i), number, m_equipment.spindleCount()) );
			submitJob(job);
		} 
		else if(decodeSpindleInputSignal(m_readWriteRequest->sObject[i], number, bit))
		{
			if (spindleInputJob.get() == 0)
			{
				spindleInputJob.reset( new ReadSpindleInputSignal(JOB_COMMON_PARAMS(i), m_equipment.spindleCount()) );
				spindleInputJob->addBit(i, bit, number);
				submitJob(spindleInputJob);
			}
			else
				spindleInputJob->addBit(i, bit, number);
		} 
		else if(decodeSpindleOutputSignal(m_readWriteRequest->sObject[i], number, bit))
		{
			if (spindleOutputJob.get() == 0)
			{
				spindleOutputJob.reset( new ReadSpindleOutputSignal(JOB_COMMON_PARAMS(i), m_equipment.spindleCount()) );
				spindleOutputJob->addBit(i, bit, number);
				submitJob(spindleOutputJob);
			}
			else
				spindleOutputJob->addBit(i, bit, number);
		}	
		else if (decodeToolTipAbsPos(m_readWriteRequest->sObject[i], number))
		{      
			Job::Ptr job( new ReadAbsolutePositionOfToolTip(JOB_COMMON_PARAMS(i), number) );
			submitJob(job);
		}
		else if (decodeToolNumber(m_readWriteRequest->sObject[i], axis /*group*/, number))
		{      
			Job::Ptr job( new ReadToolNum(JOB_COMMON_PARAMS(i), axis /*group*/, number) );
			submitJob(job);
		}
		else if (decodePeriodicMaintenanceMachineItem( m_readWriteRequest->sObject[i], start))
		{				
			Job::Ptr job( new ReadPeriodicMaintenanceMachineItem(JOB_COMMON_PARAMS(i), start));
			submitJob(job);			
		}
		else if (decodeParameter( m_readWriteRequest->sObject[i], dataType, start, end, bit, axis))
		{				
			ReadParameterJob* j = new ReadParameterJob(JOB_COMMON_PARAMS(i), dataType, start, end, axis, m_equipment.axisCount());
			Job::Ptr job0(j);

			ReadParameterJobs::iterator ii = readParameterJobs.find(j);
			if (ii == readParameterJobs.end())
			{
				j->indices.push_back(std::make_pair(i, bit));
				readParameterJobs.insert(j);
				submitJob(job0);
				continue;
			}

			j = ii->job(); // job va rendre la mémoire
			j->indices.push_back(std::make_pair(i, bit));
		}		
		else if (decodeDiagnosis( m_readWriteRequest->sObject[i], dataType,number,bit, axis))
		{				
			ReadDiagnosisJob* j = new ReadDiagnosisJob(JOB_COMMON_PARAMS(i),dataType,axis, m_equipment.axisCount(),number);
			Job::Ptr job(j);

			ReadDiagnosisJobs::iterator ii = readDiagnosisJobs.find(j);
			if (ii == readDiagnosisJobs.end())
			{
				j->indices.push_back(std::make_pair(i, bit));
				readDiagnosisJobs.insert(j);
				submitJob(job);
				continue;
			}
			j = ii->job(); 
			j->indices.push_back(std::make_pair(i, bit));
		}	
		else if(decodeActiveCutting(m_readWriteRequest->sObject[i]))
		{
			if (cutPierceSlopeJob.get() == 0)
			{
				cutPierceSlopeJob.reset( new ReadActiveCutPierceSlope(JOB_COMMON_PARAMS(i), ReadActiveCutPierceSlope::Cutting));
				submitJob(cutPierceSlopeJob);
			}
			else
				cutPierceSlopeJob->addType(i,ReadActiveCutPierceSlope::Cutting);
		}
		else if(decodeActivePiercing(m_readWriteRequest->sObject[i]))
		{
			if (cutPierceSlopeJob.get() == 0)
			{
				cutPierceSlopeJob.reset( new ReadActiveCutPierceSlope(JOB_COMMON_PARAMS(i), ReadActiveCutPierceSlope::Piercing) );
				submitJob(cutPierceSlopeJob);
			}
			else
				cutPierceSlopeJob->addType(i, ReadActiveCutPierceSlope::Piercing);
		}
		else if(decodeActiveSlope(m_readWriteRequest->sObject[i]))
		{
			if (cutPierceSlopeJob.get() == 0)
			{
				cutPierceSlopeJob.reset( new ReadActiveCutPierceSlope(JOB_COMMON_PARAMS(i),ReadActiveCutPierceSlope::Slope) );
				submitJob(cutPierceSlopeJob);
			}
			else
				cutPierceSlopeJob->addType(i, ReadActiveCutPierceSlope::Slope);
		}
		else if (decodeCuttingData(m_readWriteRequest->aucBlocAddress,sno))
		{
			Job::Ptr job;					
			job.reset( new ReadCuttingDataGroup(JOB_COMMON_BLOC_PARAMS,sno,returnMaxDataSizeOfBloc(m_readWriteRequest)));
			submitJob(job);
			done = true;
		}		
		else if (decodeSettingScreenItem(m_readWriteRequest->aucBlocAddress,sno))
		{
			Job::Ptr job;					
			job.reset( new ReadSettingScreenItem(JOB_COMMON_BLOC_PARAMS,sno,returnMaxDataSizeOfBloc(m_readWriteRequest)) );
			submitJob(job);
			done = true;
		}
		else if (decodePiercingData(m_readWriteRequest->aucBlocAddress,sno))
		{
			Job::Ptr job;
			job.reset( new ReadPiercingDataGroup(JOB_COMMON_BLOC_PARAMS,sno,returnMaxDataSizeOfBloc(m_readWriteRequest)) );
			submitJob(job);
			done = true;
		}
		else
		{
			error = true;
			break;
		}	
	}

	optimize(pmcReadJobs);

	// Libération des jobs uniques éventuels
	opMsgJob.reset();
	spindleInputJob.reset();
	spindleOutputJob.reset();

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

	if (!Interface::global().simulate())
		startTimer(m_equipment.timeout());

	return StillActive;
}

void ActionReadData::optimize(PMCReadJobs& pmcReadJobs)
{
	// Rien pour l'instant
//	for (PMCReadJobs::iterator itn = pmcReadJobs.begin(); itn != pmcReadJobs.end(); ++itn)
//		submitJob(*itn);

//	pmcReadJobs.clear();
//	return;

	// enlever ce qui précède pour optimiser
	PMCReadJobs::iterator it0 = pmcReadJobs.end();
	PMCReadJobs::iterator it1 = pmcReadJobs.end();
	PMCReadJobs::iterator it = pmcReadJobs.begin();
	for (; it != pmcReadJobs.end(); ++it)
	{
		if (it0 == pmcReadJobs.end())
		{
			it0 = it;
			it1 = pmcReadJobs.end();
			continue;
		}

		short addressType0 = (*it0)->addressType,
			addressType = (*it)->addressType,
			dataType0 = (*it0)->dataType,
			dataType = (*it)->dataType;
		if (addressType0 != addressType || dataType0 != dataType)
		{
			if (it1 == pmcReadJobs.end())
			{
				submitJob(*it0);
			}
			else
			{
				short start = (*it0)->start,
					end = (*it1)->end;
				ReadPMCDataJob::Ptr job(new ReadPMCDataJob(JOB_COMMON_PARAMS(-1), (*it0)->addressType, (*it0)->dataType, start, end));

				// concatenation de tous les index
				for (PMCReadJobs::iterator tit = it0; tit != it; ++tit)
				{
					//DEBUG
					/*for (std::vector<ReadPMCDataJob::DataReq>::iterator ii = (*tit)->indices.begin(); ii != (*tit)->indices.end(); ++ii)
					{
						ReadPMCDataJob::DataReq& dr = *ii;
						job->indices.push_back(dr);
					}
					*/
					//END DEBUG : 
					job->indices.insert(job->indices.end(), (*tit)->indices.begin(), (*tit)->indices.end());
				}

				submitJob(job);
				it1 = pmcReadJobs.end();
			}
			it0 = it;
			continue;
		}

		it1 = it;
	}

	if (it0 != pmcReadJobs.end())
	{
		if (it1 == pmcReadJobs.end())
		{
			submitJob(*it0);
		}
		else
		{
			short start = (*it0)->start,
				end = (*it1)->end;
			ReadPMCDataJob::Ptr job(new ReadPMCDataJob(JOB_COMMON_PARAMS(-1), (*it0)->addressType, (*it0)->dataType, start, end));

			// concatenation de tous les index
			for (PMCReadJobs::iterator tit = it0; tit != it; ++tit)
			{
				//DEBUG
				/*for (std::vector<ReadPMCDataJob::DataReq>::iterator ii = (*tit)->indices.begin(); ii != (*tit)->indices.end(); ++ii)
				{
					ReadPMCDataJob::DataReq& dr = *ii;
					job->indices.push_back(dr);
				}
				*/
				//END DEBUG : 
				job->indices.insert(job->indices.end(), (*tit)->indices.begin(), (*tit)->indices.end());
			}

			submitJob(job);
			it1 = pmcReadJobs.end();
		}
	}
	pmcReadJobs.clear();
}

Action::Result ActionReadData::processEvent(const EventFocas & event)
{
	if (Interface::global().simulate() && dynamic_cast<ReadPMCDataJob*>(event.job.get()) == 0)
	{
		if (jobEnded(event.job))
		{
			stopTimer();

			setAllDataState(DEVIO_NO_BD_REFRESH);
			return Completed;
		}
		else
			return StillActive;
	}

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
		setAllDataState( resultCodeToDevIO(event.result) );
		return Failed;
	}

	if (dynamic_cast<ReadPMCDataJob*>(event.job.get()))
	{
		ReadPMCDataJob* pmcDataJob = dynamic_cast<ReadPMCDataJob*>(event.job.get());

		DevIOTime now = DevIOTime::now();
		for (size_t i = 0; i < pmcDataJob->indices.size(); ++i)
		{
			short index = pmcDataJob->indices[i].index;
			short start = pmcDataJob->indices[i].start;
			short end = pmcDataJob->indices[i].end;
			short bit = pmcDataJob->indices[i].bit;

			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[index].usType), m_readWriteRequest->sObject[index].sValue );

			if (event.result == EW_OK)
			{
				if (pmcDataJob->dataType == 0 && bit == -1)
				{
					m_readWriteRequest->sObject[index].usState = devioValue << std::vector<char>(&pmcDataJob->buffer->u.cdata[start - pmcDataJob->start], &pmcDataJob->buffer->u.cdata[end - pmcDataJob->start + 1]);
				}
				else if (pmcDataJob->dataType == 0)
				{
					m_readWriteRequest->sObject[index].usState = devioValue << ((pmcDataJob->buffer->u.cdata[start - pmcDataJob->start] & (1 << bit)) ? 1 : 0);
				}
				else if (pmcDataJob->dataType == 1)
				{
					m_readWriteRequest->sObject[index].usState = devioValue << std::vector<short>(&pmcDataJob->buffer->u.idata[(start - pmcDataJob->start) / 2], &pmcDataJob->buffer->u.idata[(end - pmcDataJob->start + 1) / 2]);
				}
				else if (pmcDataJob->dataType == 2)
				{
					m_readWriteRequest->sObject[index].usState = devioValue << std::vector<long>(&pmcDataJob->buffer->u.ldata[(start - pmcDataJob->start) / 4], &pmcDataJob->buffer->u.ldata[(end - pmcDataJob->start + 1) / 4]);
				}
			}
			else
			{
				m_readWriteRequest->sObject[index].usState = resultCodeToDevIO(event.result);
			}
			m_readWriteRequest->sObject[index].sTime = now;
		}
	}
	else if (dynamic_cast<ReadMacroJob*>(event.job.get()))
	{
		ReadMacroJob* macroJob = dynamic_cast<ReadMacroJob*>(event.job.get());

		if (event.result == EW_OK)
		{
			bool binary = m_equipment.binaryMacroType();
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[macroJob->index].usType), m_readWriteRequest->sObject[macroJob->index].sValue );
			double value;
			if (binary && macroJob->macro.dec_val >= 0)
				value = double(macroJob->macro.mcr_val) / double(1 << macroJob->macro.dec_val);
			else if (binary)
				value = double(macroJob->macro.mcr_val) * double(1 << -macroJob->macro.dec_val);
			else
				value = double(macroJob->macro.mcr_val) / pow(10.0, double(macroJob->macro.dec_val));

			m_readWriteRequest->sObject[macroJob->index].usState = devioValue << value;
		}
		else
		{
			m_readWriteRequest->sObject[macroJob->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[macroJob->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadProgramJob*>(event.job.get()))
	{
		ReadProgramJob* programJob = dynamic_cast<ReadProgramJob*>(event.job.get());
		if (programJob->name == -1)
		{
			bool error = event.result != EW_OK;
			for (int i = 0; !error && i < m_readWriteRequest->usNumberOfData; ++i)
			{
				bool name;
				if (decodeAddressProgram(m_readWriteRequest->sObject[i], name))
				{
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[i].usType), m_readWriteRequest->sObject[i].sValue );
					if (name == 1)
						m_readWriteRequest->sObject[i].usState = devioValue << programJob->exeprg.name;
					else
						m_readWriteRequest->sObject[i].usState = devioValue << programJob->exeprg.o_num;
					m_readWriteRequest->sObject[i].sTime = DevIOTime::now();
				}
				else
				{
					setAllDataState( resultCodeToDevIO(event.result) );
					error = true;
					break;
				}
			}
		}
		else
		{
			if (event.result == EW_OK)
			{
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[programJob->index].usType), m_readWriteRequest->sObject[programJob->index].sValue );
				if (programJob->name == 1)
					m_readWriteRequest->sObject[programJob->index].usState = devioValue << programJob->exeprg.name;
				else
					m_readWriteRequest->sObject[programJob->index].usState = devioValue << programJob->exeprg.o_num;
			}
			else
			{
				m_readWriteRequest->sObject[programJob->index].usState = resultCodeToDevIO(event.result);
			}
			m_readWriteRequest->sObject[programJob->index].sTime = DevIOTime::now();
		}
	}
	else if (dynamic_cast<ReadProgramNumberJob*>(event.job.get()))
	{
		ReadProgramNumberJob* programJob = dynamic_cast<ReadProgramNumberJob*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[programJob->index].usType), m_readWriteRequest->sObject[programJob->index].sValue );
			m_readWriteRequest->sObject[programJob->index].usState = devioValue << programJob->prgnum.data;
		}
		else
		{
			m_readWriteRequest->sObject[programJob->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[programJob->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadProgramNumber8DigitsJob*>(event.job.get()))
	{
		ReadProgramNumber8DigitsJob* programJob = dynamic_cast<ReadProgramNumber8DigitsJob*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[programJob->index].usType), m_readWriteRequest->sObject[programJob->index].sValue );
			m_readWriteRequest->sObject[programJob->index].usState = devioValue << programJob->prgnum.data;
		}
		else
		{
			m_readWriteRequest->sObject[programJob->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[programJob->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadSeqNumJob*>(event.job.get()))
	{
		ReadSeqNumJob* seqNumJob = dynamic_cast<ReadSeqNumJob*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[seqNumJob->index].usType), m_readWriteRequest->sObject[seqNumJob->index].sValue );
			m_readWriteRequest->sObject[seqNumJob->index].usState = devioValue << seqNumJob->seqnum.data;
		}
		else
		{
			m_readWriteRequest->sObject[seqNumJob->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[seqNumJob->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadStatInfoJob*>(event.job.get()))
	{
		// Sanity check
		char testODBST[1 - (sizeof(ODBST) != 9*sizeof(short))]; // produit une erreur de compilation si la structure ne contient pas 13 shorts
		testODBST[0] = 0; // Suppression d'un warning

		if (event.result != EW_OK)
		{
			setAllDataState( resultCodeToDevIO(event.result) );
		}
		else
		{
			ReadStatInfoJob* statInfoJob = dynamic_cast<ReadStatInfoJob*>(event.job.get());
			DevIOTime now = DevIOTime::now();
			bool error = false;
			for (int i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
			{
				int index;
				if (decodeAddressStatinfoField(m_readWriteRequest->sObject[i].aucAddress, index))
				{
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[i].usType), m_readWriteRequest->sObject[i].sValue );
					m_readWriteRequest->sObject[i].usState = devioValue << reinterpret_cast<short*>(&statInfoJob->statinfo)[index]; // Ici, on traite la structure statinfo comme un tableau de shorts
					m_readWriteRequest->sObject[i].sTime = now;
				}
				else
				{
					setAllDataState( resultCodeToDevIO(event.result) );
					error = true;
					break;
				}
			}
		}
	}
	else if (dynamic_cast<ReadStatInfoJobFS15B*>(event.job.get()))
	{
		if (event.result != EW_OK)
		{
			setAllDataState( resultCodeToDevIO(event.result) );
		}
		else
		{
			ReadStatInfoJobFS15B* statInfoJob = dynamic_cast<ReadStatInfoJobFS15B*>(event.job.get());
			DevIOTime now = DevIOTime::now();
			bool error = false;
			for (int i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
			{
				int index;
				if (decodeAddressStatinfoFS15BField(m_readWriteRequest->sObject[i].aucAddress, index))
				{
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[i].usType), m_readWriteRequest->sObject[i].sValue );
					m_readWriteRequest->sObject[i].usState = devioValue << reinterpret_cast<short*>(&statInfoJob->statinfo)[index]; // Ici, on traite la structure statinfo comme un tableau de shorts
					m_readWriteRequest->sObject[i].sTime = now;
				}
				else
				{
					setAllDataState( resultCodeToDevIO(event.result) );
					error = true;
					break;
				}
			}
		}
	}
	else if (dynamic_cast<ReadToolOffsetJob*>(event.job.get()))
	{
		ReadToolOffsetJob* toolOffsetJob = dynamic_cast<ReadToolOffsetJob*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[toolOffsetJob->index].usType), m_readWriteRequest->sObject[toolOffsetJob->index].sValue );
			m_readWriteRequest->sObject[toolOffsetJob->index].usState = devioValue << toolOffsetJob->tooloffset.data;
		}
		else
		{
			m_readWriteRequest->sObject[toolOffsetJob->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[toolOffsetJob->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadWorkZeroOffsetJob*>(event.job.get()))
	{
		ReadWorkZeroOffsetJob* workZeroOffsetJob = dynamic_cast<ReadWorkZeroOffsetJob*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[workZeroOffsetJob->index].usType), m_readWriteRequest->sObject[workZeroOffsetJob->index].sValue );
			if (workZeroOffsetJob->axis < 0)
				m_readWriteRequest->sObject[workZeroOffsetJob->index].usState = devioValue << std::vector<long>(&workZeroOffsetJob->zerooffset->data[0], &workZeroOffsetJob->zerooffset->data[-workZeroOffsetJob->axis]);
			else
				m_readWriteRequest->sObject[workZeroOffsetJob->index].usState = devioValue << workZeroOffsetJob->zerooffset->data[0];
		}
		else
		{
			m_readWriteRequest->sObject[workZeroOffsetJob->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[workZeroOffsetJob->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadSerialSpindleLoadJob*>(event.job.get()))
	{
		ReadSerialSpindleLoadJob* serialSpindleLoadJob = dynamic_cast<ReadSerialSpindleLoadJob*>(event.job.get());

		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[serialSpindleLoadJob->index].usType), m_readWriteRequest->sObject[serialSpindleLoadJob->index].sValue );
			if (serialSpindleLoadJob->number <= 0)
			{
				m_readWriteRequest->sObject[serialSpindleLoadJob->index].usState = devioValue << std::vector<short>(&serialSpindleLoadJob->serialspindle->data[0], &serialSpindleLoadJob->serialspindle->data[m_equipment.controlledSpindleCount()]);
			}
			else
			{
				m_readWriteRequest->sObject[serialSpindleLoadJob->index].usState = devioValue << serialSpindleLoadJob->serialspindle->data[0];
			}
		}
		else
		{
			m_readWriteRequest->sObject[serialSpindleLoadJob->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[serialSpindleLoadJob->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadAbsolutePositionJob*>(event.job.get()))
	{
		ReadAbsolutePositionJob* absolutePositionLoadJob = dynamic_cast<ReadAbsolutePositionJob*>(event.job.get());

		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[absolutePositionLoadJob->index].usType), m_readWriteRequest->sObject[absolutePositionLoadJob->index].sValue );
			if (absolutePositionLoadJob->axis < 0)
			{
				m_readWriteRequest->sObject[absolutePositionLoadJob->index].usState = devioValue<< std::vector<long>(&absolutePositionLoadJob->absolute->data[0], &absolutePositionLoadJob->absolute->data[m_equipment.controlledAxisCount()]);
			}
			else
			{
				m_readWriteRequest->sObject[absolutePositionLoadJob->index].usState = devioValue << absolutePositionLoadJob->absolute->data[0];
			}
		}
		else
		{
			m_readWriteRequest->sObject[absolutePositionLoadJob->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[absolutePositionLoadJob->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadActualRotationSpeed*>(event.job.get()))
	{
		ReadActualRotationSpeed* actualRotationSpeed = dynamic_cast<ReadActualRotationSpeed*>(event.job.get());

		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[actualRotationSpeed->index].usType), m_readWriteRequest->sObject[actualRotationSpeed->index].sValue );

			m_readWriteRequest->sObject[actualRotationSpeed->index].usState = devioValue << actualRotationSpeed->actualfeed.data;
		}
		else
		{
			m_readWriteRequest->sObject[actualRotationSpeed->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[actualRotationSpeed->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadRelativePositionJob*>(event.job.get()))
	{
		ReadRelativePositionJob* relativePositionLoadJob = dynamic_cast<ReadRelativePositionJob*>(event.job.get());

		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[relativePositionLoadJob->index].usType), m_readWriteRequest->sObject[relativePositionLoadJob->index].sValue );
			if (relativePositionLoadJob->axis < 0)
			{
				m_readWriteRequest->sObject[relativePositionLoadJob->index].usState = devioValue<< std::vector<long>(&relativePositionLoadJob->relative->data[0], &relativePositionLoadJob->relative->data[m_equipment.controlledAxisCount()]);
			}
			else
			{
				m_readWriteRequest->sObject[relativePositionLoadJob->index].usState = devioValue << relativePositionLoadJob->relative->data[0];
			}
		}
		else
		{
			m_readWriteRequest->sObject[relativePositionLoadJob->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[relativePositionLoadJob->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadActualFeedRate*>(event.job.get()))
	{
		ReadActualFeedRate* actualFeedRate = dynamic_cast<ReadActualFeedRate*>(event.job.get());

		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[actualFeedRate->index].usType), m_readWriteRequest->sObject[actualFeedRate->index].sValue );

			m_readWriteRequest->sObject[actualFeedRate->index].usState = devioValue << actualFeedRate->actualfeed.data;
		}
		else
		{
			m_readWriteRequest->sObject[actualFeedRate->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[actualFeedRate->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadMachinePositionJob*>(event.job.get()))
	{
		ReadMachinePositionJob* machinePositionJob = dynamic_cast<ReadMachinePositionJob*>(event.job.get());

		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[machinePositionJob->index].usType), m_readWriteRequest->sObject[machinePositionJob->index].sValue );
			if (machinePositionJob->axis < 0)
			{
				m_readWriteRequest->sObject[machinePositionJob->index].usState = devioValue<< std::vector<long>(&machinePositionJob->machines->data[0], &machinePositionJob->machines->data[m_equipment.controlledAxisCount()]);
			}
			else
			{
				m_readWriteRequest->sObject[machinePositionJob->index].usState = devioValue << machinePositionJob->machines->data[0];
			}
		}
		else
		{
			m_readWriteRequest->sObject[machinePositionJob->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[machinePositionJob->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadAccelerationDecelerationDelay*>(event.job.get()))
	{
		ReadAccelerationDecelerationDelay* accelerationDeaccJob = dynamic_cast<ReadAccelerationDecelerationDelay*>(event.job.get());

		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[accelerationDeaccJob->index].usType), m_readWriteRequest->sObject[accelerationDeaccJob->index].sValue );
			if (accelerationDeaccJob->axis < 0)
			{
				m_readWriteRequest->sObject[accelerationDeaccJob->index].usState = devioValue<< std::vector<long>(&accelerationDeaccJob->accdecdly->data[0], &accelerationDeaccJob->accdecdly->data[m_equipment.controlledAxisCount()]);
			}
			else
			{
				m_readWriteRequest->sObject[accelerationDeaccJob->index].usState = devioValue << accelerationDeaccJob->accdecdly->data[0];
			}
		}
		else
		{
			m_readWriteRequest->sObject[accelerationDeaccJob->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[accelerationDeaccJob->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadToolGroupNumJob*>(event.job.get()))
	{
		ReadToolGroupNumJob* rdToolGrpNum = dynamic_cast<ReadToolGroupNumJob*>(event.job.get());

		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[rdToolGrpNum->index].usType), m_readWriteRequest->sObject[rdToolGrpNum->index].sValue );
			m_readWriteRequest->sObject[rdToolGrpNum->index].usState = devioValue << rdToolGrpNum->grpid.data;
		}
		else
		{
			m_readWriteRequest->sObject[rdToolGrpNum->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[rdToolGrpNum->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadAlarmStatus*>(event.job.get()))
	{
		ReadAlarmStatus* alarmStatus = dynamic_cast<ReadAlarmStatus*>(event.job.get());

		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[alarmStatus->index].usType), m_readWriteRequest->sObject[alarmStatus->index].sValue );

			m_readWriteRequest->sObject[alarmStatus->index].usState = devioValue << alarmStatus->alarm.data;
		}
		else
		{
			m_readWriteRequest->sObject[alarmStatus->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[alarmStatus->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadOperatorMessage*>(event.job.get()))
	{
		ReadOperatorMessage* operatorMessage = dynamic_cast<ReadOperatorMessage*>(event.job.get());
		DevIOTime now = DevIOTime::now();
		char *ptr = (char*)(operatorMessage->opmsg.get());
		for (int i = 0; i < operatorMessage->indices.size(); ++i)
		{
			short index = operatorMessage->indices[i].first;
			short type = operatorMessage->indices[i].second;
			bool num = type >= ReadOperatorMessage::MessageNumOffset;
			if (num)
				type -= ReadOperatorMessage::MessageNumOffset;

			if (event.result == EW_OK)
			{
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[index].usType), m_readWriteRequest->sObject[index].sValue );

				if (operatorMessage->indices.size() == 1)
				{
					if (num)
						m_readWriteRequest->sObject[index].usState = devioValue << operatorMessage->opmsg->datano;
					else if (operatorMessage->opmsg->datano == -1)
						m_readWriteRequest->sObject[index].usState = devioValue << std::string();
					else
						m_readWriteRequest->sObject[index].usState = devioValue << std::string(&operatorMessage->opmsg->data[0], &operatorMessage->opmsg->data[operatorMessage->opmsg->char_num]);
				}
				else
				{
					OPMSG* opMsgPtr = (OPMSG *)(ptr + type * operatorMessage->length);
					if (num)
						m_readWriteRequest->sObject[index].usState = devioValue << opMsgPtr->datano;
					else if (opMsgPtr->datano == -1)
						m_readWriteRequest->sObject[index].usState = devioValue << std::string();
					else
						m_readWriteRequest->sObject[index].usState = devioValue << std::string(&opMsgPtr->data[0], &opMsgPtr->data[opMsgPtr->char_num]);
				}
			}
			else
			{
				m_readWriteRequest->sObject[index].usState = resultCodeToDevIO(event.result);
			}
			m_readWriteRequest->sObject[index].sTime = now;
		}
	}
	else if (dynamic_cast<ReadServoAdjustmentLoopGain*>(event.job.get()))
	{
		ReadServoAdjustmentLoopGain* servoAdjustmentLoopGain = dynamic_cast<ReadServoAdjustmentLoopGain*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[servoAdjustmentLoopGain->index].usType), m_readWriteRequest->sObject[servoAdjustmentLoopGain->index].sValue );

			if (servoAdjustmentLoopGain->axis < 0)
				m_readWriteRequest->sObject[servoAdjustmentLoopGain->index].usState = devioValue << std::vector<long>(&servoAdjustmentLoopGain->gain[0], &servoAdjustmentLoopGain->gain[m_equipment.controlledAxisCount()]);
			else if (servoAdjustmentLoopGain->axis > 0 && servoAdjustmentLoopGain->axis <= m_equipment.controlledAxisCount())
				m_readWriteRequest->sObject[servoAdjustmentLoopGain->index].usState = devioValue << servoAdjustmentLoopGain->gain[servoAdjustmentLoopGain->axis - 1];
			else
				m_readWriteRequest->sObject[servoAdjustmentLoopGain->index].usState = DEVIO_BAD_PARAMETERS;
		}
		else
		{
			m_readWriteRequest->sObject[servoAdjustmentLoopGain->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[servoAdjustmentLoopGain->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadServoAdjustmentRealCurrent*>(event.job.get()))
	{
		ReadServoAdjustmentRealCurrent* servoAdjustmentRealCurrent = dynamic_cast<ReadServoAdjustmentRealCurrent*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[servoAdjustmentRealCurrent->index].usType), m_readWriteRequest->sObject[servoAdjustmentRealCurrent->index].sValue );

			if (servoAdjustmentRealCurrent->axis < 0)
				m_readWriteRequest->sObject[servoAdjustmentRealCurrent->index].usState = devioValue << std::vector<short>(&servoAdjustmentRealCurrent->current[0], &servoAdjustmentRealCurrent->current[m_equipment.controlledAxisCount()]);
			else if (servoAdjustmentRealCurrent->axis > 0 && servoAdjustmentRealCurrent->axis <= m_equipment.controlledAxisCount())
				m_readWriteRequest->sObject[servoAdjustmentRealCurrent->index].usState = devioValue << servoAdjustmentRealCurrent->current[servoAdjustmentRealCurrent->axis - 1];
			else
				m_readWriteRequest->sObject[servoAdjustmentRealCurrent->index].usState = DEVIO_BAD_PARAMETERS;
		}
		else
		{
			m_readWriteRequest->sObject[servoAdjustmentRealCurrent->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[servoAdjustmentRealCurrent->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadServoAdjustmentRealSpeed*>(event.job.get()))
	{
		ReadServoAdjustmentRealSpeed* servoAdjustmentRealCurrent = dynamic_cast<ReadServoAdjustmentRealSpeed*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[servoAdjustmentRealCurrent->index].usType), m_readWriteRequest->sObject[servoAdjustmentRealCurrent->index].sValue );

			if (servoAdjustmentRealCurrent->axis < 0)
				m_readWriteRequest->sObject[servoAdjustmentRealCurrent->index].usState = devioValue << std::vector<long>(&servoAdjustmentRealCurrent->speed[0], &servoAdjustmentRealCurrent->speed[m_equipment.controlledAxisCount()]);
			else if (servoAdjustmentRealCurrent->axis > 0 && servoAdjustmentRealCurrent->axis <= m_equipment.controlledAxisCount())
				m_readWriteRequest->sObject[servoAdjustmentRealCurrent->index].usState = devioValue << servoAdjustmentRealCurrent->speed[servoAdjustmentRealCurrent->axis - 1];
			else
				m_readWriteRequest->sObject[servoAdjustmentRealCurrent->index].usState = DEVIO_BAD_PARAMETERS;
		}
		else
		{
			m_readWriteRequest->sObject[servoAdjustmentRealCurrent->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[servoAdjustmentRealCurrent->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadNumberOfSpindle*>(event.job.get()))
	{
		ReadNumberOfSpindle* numberOfSpindle = dynamic_cast<ReadNumberOfSpindle*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[numberOfSpindle->index].usType), m_readWriteRequest->sObject[numberOfSpindle->index].sValue );
			m_readWriteRequest->sObject[numberOfSpindle->index].usState = devioValue << numberOfSpindle->spdl;
		}
		else
		{
			m_readWriteRequest->sObject[numberOfSpindle->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[numberOfSpindle->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadSpindleAjustementOperationMode*>(event.job.get()))
	{
		ReadSpindleAjustementOperationMode* spindleAjustement = dynamic_cast<ReadSpindleAjustementOperationMode*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[spindleAjustement->index].usType), m_readWriteRequest->sObject[spindleAjustement->index].sValue );

			if (spindleAjustement->spindle < 0)
				m_readWriteRequest->sObject[spindleAjustement->index].usState = devioValue << std::vector<short>(&spindleAjustement->mode[0], &spindleAjustement->mode[m_equipment.controlledSpindleCount()]);
			else if (spindleAjustement->spindle > 0 && spindleAjustement->spindle <= m_equipment.controlledSpindleCount())
				m_readWriteRequest->sObject[spindleAjustement->index].usState = devioValue << spindleAjustement->mode[spindleAjustement->spindle - 1];
			else
				m_readWriteRequest->sObject[spindleAjustement->index].usState = DEVIO_BAD_PARAMETERS;
		}
		else
		{
			m_readWriteRequest->sObject[spindleAjustement->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[spindleAjustement->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadSpindlePositionDeflection*>(event.job.get()))
	{
		ReadSpindlePositionDeflection* spindlePositionDeflection = dynamic_cast<ReadSpindlePositionDeflection*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[spindlePositionDeflection->index].usType), m_readWriteRequest->sObject[spindlePositionDeflection->index].sValue );

			if (spindlePositionDeflection->spindle < 0)
				m_readWriteRequest->sObject[spindlePositionDeflection->index].usState = devioValue << std::vector<long>(&spindlePositionDeflection->poserr[0], &spindlePositionDeflection->poserr[m_equipment.controlledSpindleCount()]);
			else if (spindlePositionDeflection->spindle > 0 && spindlePositionDeflection->spindle <= m_equipment.controlledSpindleCount())
				m_readWriteRequest->sObject[spindlePositionDeflection->index].usState = devioValue << spindlePositionDeflection->poserr[spindlePositionDeflection->spindle - 1];
			else
				m_readWriteRequest->sObject[spindlePositionDeflection->index].usState = DEVIO_BAD_PARAMETERS;
		}
		else
		{
			m_readWriteRequest->sObject[spindlePositionDeflection->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[spindlePositionDeflection->index].sTime = DevIOTime::now();
	}
	else if(dynamic_cast<ReadSpindlePositionDeflectionS1S2*>(event.job.get()))
	{
		ReadSpindlePositionDeflectionS1S2* spindlePositionDeflectionS1S2 = dynamic_cast<ReadSpindlePositionDeflectionS1S2*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[spindlePositionDeflectionS1S2->index].usType), m_readWriteRequest->sObject[spindlePositionDeflectionS1S2->index].sValue );
			std::vector<long> data;
			data.push_back(spindlePositionDeflectionS1S2->pser.poserr1);
			data.push_back(spindlePositionDeflectionS1S2->pser.poserr2);
			m_readWriteRequest->sObject[spindlePositionDeflectionS1S2->index].usState = devioValue << data;
		}
		else
		{
			m_readWriteRequest->sObject[spindlePositionDeflectionS1S2->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[spindlePositionDeflectionS1S2->index].sTime = DevIOTime::now();
	}
	else if(dynamic_cast<ReadSpindlePositionDeflectionZ*>(event.job.get()))
	{
		ReadSpindlePositionDeflectionZ* spindlePositionDeflectionZ = dynamic_cast<ReadSpindlePositionDeflectionZ*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[spindlePositionDeflectionZ->index].usType), m_readWriteRequest->sObject[spindlePositionDeflectionZ->index].sValue );
			m_readWriteRequest->sObject[spindlePositionDeflectionZ->index].usState = devioValue << spindlePositionDeflectionZ->poserrz;
		}
		else
		{
			m_readWriteRequest->sObject[spindlePositionDeflectionZ->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[spindlePositionDeflectionZ->index].sTime = DevIOTime::now();
	}
	else if(dynamic_cast<ReadSpindlePositionAdjustmentError*>(event.job.get()))
	{
		ReadSpindlePositionAdjustmentError* spindlePositionAdjustmentError = dynamic_cast<ReadSpindlePositionAdjustmentError*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[spindlePositionAdjustmentError->index].usType), m_readWriteRequest->sObject[spindlePositionAdjustmentError->index].sValue );
			m_readWriteRequest->sObject[spindlePositionAdjustmentError->index].usState = devioValue <<spindlePositionAdjustmentError->synerr;
		}
		else
		{
			m_readWriteRequest->sObject[spindlePositionAdjustmentError->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[spindlePositionAdjustmentError->index].sTime = DevIOTime::now();
	}
	else if(dynamic_cast<ReadSpindlePositionAdjustmentErrorRigidTappingMode*>(event.job.get()))
	{
		ReadSpindlePositionAdjustmentErrorRigidTappingMode* spindlePositionAdjustmentErrorRigidTagMode = dynamic_cast<ReadSpindlePositionAdjustmentErrorRigidTappingMode*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[spindlePositionAdjustmentErrorRigidTagMode->index].usType), m_readWriteRequest->sObject[spindlePositionAdjustmentErrorRigidTagMode->index].sValue );
			m_readWriteRequest->sObject[spindlePositionAdjustmentErrorRigidTagMode->index].usState = devioValue <<spindlePositionAdjustmentErrorRigidTagMode->synerr;
		}
		else
		{
			m_readWriteRequest->sObject[spindlePositionAdjustmentErrorRigidTagMode->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[spindlePositionAdjustmentErrorRigidTagMode->index].sTime = DevIOTime::now();
	}
	else if(dynamic_cast<ReadSpindleAlarmNumber*>(event.job.get()))
	{
		ReadSpindleAlarmNumber* spindleAlarmNumber = dynamic_cast<ReadSpindleAlarmNumber*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[spindleAlarmNumber->index].usType), m_readWriteRequest->sObject[spindleAlarmNumber->index].sValue );

			if (spindleAlarmNumber->spindle < 0)
				m_readWriteRequest->sObject[spindleAlarmNumber->index].usState = devioValue << std::vector<char>(&spindleAlarmNumber->alm_no[0], &spindleAlarmNumber->alm_no[m_equipment.controlledSpindleCount()]);
			else if (spindleAlarmNumber->spindle > 0 && spindleAlarmNumber->spindle <= m_equipment.controlledSpindleCount())
				m_readWriteRequest->sObject[spindleAlarmNumber->index].usState = devioValue << spindleAlarmNumber->alm_no[spindleAlarmNumber->spindle - 1];
			else
				m_readWriteRequest->sObject[spindleAlarmNumber->index].usState = DEVIO_BAD_PARAMETERS;
		}
		else
		{
			m_readWriteRequest->sObject[spindleAlarmNumber->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[spindleAlarmNumber->index].sTime = DevIOTime::now();
	}
	else if(dynamic_cast<ReadSpindleInputSignal*>(event.job.get()))
	{
		ReadSpindleInputSignal* spindleInputSignal = dynamic_cast<ReadSpindleInputSignal*>(event.job.get());

		DevIOTime now = DevIOTime::now();
		for (int i = 0; i < spindleInputSignal->indices.size(); ++i)
		{
			short index = spindleInputSignal->indices[i].first;
			short bit = spindleInputSignal->indices[i].second.first;
			short spindle = spindleInputSignal->indices[i].second.second;

			if (event.result == EW_OK)
			{
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[index].usType), m_readWriteRequest->sObject[index].sValue );

				if (spindle == -1)
				{
					std::vector<short> values;
					for (int j = 0; j < m_equipment.controlledSpindleCount(); ++j)
					{
						char data = (&spindleInputSignal->spdi[j].sgnl1)[bit >> 3];
						values.push_back( (data & (1 << (bit & 0x7))) == 0 ? 0 : 1 );
					}
					m_readWriteRequest->sObject[index].usState = devioValue << values;
				}
				else
				{
					char data = (&spindleInputSignal->spdi[spindle].sgnl1)[bit >> 3];
					m_readWriteRequest->sObject[index].usState = devioValue << ( (data & (1 << (bit & 0x7))) == 0 ? false : true );
				}
			}
			else
			{
				m_readWriteRequest->sObject[index].usState = resultCodeToDevIO(event.result);
			}
			m_readWriteRequest->sObject[index].sTime = now;
		}
	}
	else if(dynamic_cast<ReadSpindleOutputSignal*>(event.job.get()))
	{
		ReadSpindleOutputSignal* spindleOutputSignal = dynamic_cast<ReadSpindleOutputSignal*>(event.job.get());

		DevIOTime now = DevIOTime::now();
		for (int i = 0; i < spindleOutputSignal->indices.size(); ++i)
		{
			short index = spindleOutputSignal->indices[i].first;
			short bit = spindleOutputSignal->indices[i].second.first;
			short spindle = spindleOutputSignal->indices[i].second.second;

			if (event.result == EW_OK)
			{
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[index].usType), m_readWriteRequest->sObject[index].sValue );

				if (spindle == -1)
				{
					std::vector<short> values;
					for (int j = 0; j < m_equipment.controlledSpindleCount(); ++j)
					{
						char data = (&spindleOutputSignal->spdo[j].sgnl1)[bit >> 3];
						values.push_back( (data & (1 << (bit & 0x7))) == 0 ? 0 : 1 );
					}
					m_readWriteRequest->sObject[index].usState = devioValue << values;
				}
				else
				{
					char data = (&spindleOutputSignal->spdo[spindle].sgnl1)[bit >> 3];
					m_readWriteRequest->sObject[index].usState = devioValue << ( (data & (1 << (bit & 0x7))) == 0 ? false : true );
				}
			}
			else
			{
				m_readWriteRequest->sObject[index].usState = resultCodeToDevIO(event.result);
			}
			m_readWriteRequest->sObject[index].sTime = now;
		}
	}	
	else if(dynamic_cast<ReadServoID*>(event.job.get()))
	{
		if (event.result != EW_OK)
		{
			setAllDataState( resultCodeToDevIO(event.result) );
		}
		else
		{
			ReadServoID* readServoID = dynamic_cast<ReadServoID*>(event.job.get());

			DevIOTime now = DevIOTime::now();
			bool error = false;
			for (int i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
			{
				short pos;
				if (decodeServoIDField(m_readWriteRequest->sObject[i].aucAddress, pos))
				{
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[i].usType), m_readWriteRequest->sObject[i].sValue );		
					m_readWriteRequest->sObject[i].usState = devioValue << std::string(&reinterpret_cast<char*>(&readServoID->servoid)[pos]);
					m_readWriteRequest->sObject[i].sTime = now;
				}
				else
				{
					setAllDataState( DEVIO_BAD_PARAMETERS );
					error = true;
					break;
				}
			}
		}
	}	
	else if(dynamic_cast<ReadSpindleID*>(event.job.get()))
	{
		if (event.result != EW_OK)
		{
			setAllDataState( resultCodeToDevIO(event.result) );
		}
		else
		{
			ReadSpindleID* readSpindleID = dynamic_cast<ReadSpindleID*>(event.job.get());

			DevIOTime now = DevIOTime::now();
			bool error = false;
			for (int i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
			{
				short pos;
				if (decodeSpindleIDField(m_readWriteRequest->sObject[i].aucAddress, pos))
				{
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[i].usType), m_readWriteRequest->sObject[i].sValue );		
					m_readWriteRequest->sObject[i].usState = devioValue << std::string(&reinterpret_cast<char*>(&readSpindleID->spindleid)[pos]);
					m_readWriteRequest->sObject[i].sTime = now;
				}
				else
				{
					setAllDataState( DEVIO_BAD_PARAMETERS );
					error = true;
					break;
				}
			}
		}
	}	
	else if(dynamic_cast<ReadSpindleLoadMeter*>(event.job.get()))
	{
		if (event.result != EW_OK)
		{
			setAllDataState( resultCodeToDevIO(event.result) );
		}
		else
		{
			ReadSpindleLoadMeter* spindleLoadMeter = dynamic_cast<ReadSpindleLoadMeter*>(event.job.get());

			DevIOTime now = DevIOTime::now();
			bool error = false;
			for (int i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
			{	
				int index;
				if (decodeSpindleLoadMeterAndSpeedMeter(m_readWriteRequest->sObject[i].aucAddress, index))
				{	
					DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[i].usType), m_readWriteRequest->sObject[i].sValue );		
					if (index == 0) //value
					{
						short maxSpindleNum = m_equipment.controlledSpindleCount();
						std::vector<double> arrayValue;
						for (int j = 0; j < maxSpindleNum; ++j)
						{
							LOADELM &loadElem = (spindleLoadMeter->type == ReadSpindleLoadMeter::LoadMeterData ? spindleLoadMeter->loadmeter[j].spload : spindleLoadMeter->loadmeter[j].spspeed);
							double value = double(loadElem.data) * pow(10.0, -loadElem.dec);
							arrayValue.push_back(value);
						}
						m_readWriteRequest->sObject[i].usState = devioValue << arrayValue; 						
					}
					else if (index == 1)//unit
					{		
						short maxSpindleNum = m_equipment.controlledSpindleCount();
						std::vector<short> arrayUnit;
						for (int j = 0; j < maxSpindleNum; ++j)
						{
							LOADELM &loadElem = (spindleLoadMeter->type == ReadSpindleLoadMeter::LoadMeterData ? spindleLoadMeter->loadmeter[j].spload : spindleLoadMeter->loadmeter[j].spspeed);
							arrayUnit.push_back(loadElem.unit);
						}
						m_readWriteRequest->sObject[i].usState = devioValue << arrayUnit; 
					}
					else if (index == 2)//name
					{
						short maxSpindleNum = m_equipment.controlledSpindleCount();
						std::vector<char> arrayName;
						for (int j = 0; j < maxSpindleNum; ++j)
						{
							LOADELM &loadElem = (spindleLoadMeter->type == ReadSpindleLoadMeter::LoadMeterData ? spindleLoadMeter->loadmeter[j].spload : spindleLoadMeter->loadmeter[j].spspeed);
							arrayName.push_back(loadElem.name);
						}
						m_readWriteRequest->sObject[i].usState = devioValue << arrayName; 
					}
					else if(index == 3)//nbspindles
					{		
						m_readWriteRequest->sObject[i].usState = devioValue << spindleLoadMeter->number; 
					}
					else if (index == 4)//suff1
					{
						short maxSpindleNum = m_equipment.controlledSpindleCount();
						std::vector<char> arrayName;
						for (int j = 0; j < maxSpindleNum; ++j)
						{
							LOADELM &loadElem = (spindleLoadMeter->type == ReadSpindleLoadMeter::LoadMeterData ? spindleLoadMeter->loadmeter[j].spload : spindleLoadMeter->loadmeter[j].spspeed);
							arrayName.push_back(loadElem.suff1);
						}
						m_readWriteRequest->sObject[i].usState = devioValue << arrayName; 
					}
					else if (index == 5)//suff2
					{
						short maxSpindleNum = m_equipment.controlledSpindleCount();
						std::vector<char> arrayName;
						for (int j = 0; j < maxSpindleNum; ++j)
						{
							LOADELM &loadElem = (spindleLoadMeter->type == ReadSpindleLoadMeter::LoadMeterData ? spindleLoadMeter->loadmeter[j].spload : spindleLoadMeter->loadmeter[j].spspeed);
							arrayName.push_back(loadElem.suff2);
						}
						m_readWriteRequest->sObject[i].usState = devioValue << arrayName; 
					}
					m_readWriteRequest->sObject[i].sTime = now;
				}
				else
				{
					setAllDataState( DEVIO_BAD_PARAMETERS );
					error = true;
					break;
				}
			}
		}
	}
	else if(dynamic_cast<ReadAxisData*>(event.job.get()))
	{
		if (event.result != EW_OK)
		{
			setAllDataState( resultCodeToDevIO(event.result) );
		}
		else
		{
			ReadAxisData* axisData = dynamic_cast<ReadAxisData*>(event.job.get());

			DevIOTime now = DevIOTime::now();
			bool error = false;
			for (int i = 0; i < axisData->num; ++i)
			{
				short index = axisData->indices[i];
					
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[index].usType), m_readWriteRequest->sObject[index].sValue );
				std::vector<double> arrayData;
				for (int j = 0; j < axisData->len; ++j)
				{
					ODBAXDT& axdata = axisData->axdata[i * m_equipment.controlledAxisCount() + j];
					double value = double(axdata.data) * pow(10.0, -axdata.dec);
					arrayData.push_back(value);
				}						
				m_readWriteRequest->sObject[i].usState = devioValue << arrayData; 
				m_readWriteRequest->sObject[i].sTime = now;
			}
		}
	}
	else if (dynamic_cast<ReadAbsolutePositionOfToolTip*>(event.job.get()))
	{
		ReadAbsolutePositionOfToolTip* absolutePositionOfToolTip = dynamic_cast<ReadAbsolutePositionOfToolTip*>(event.job.get());

		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[absolutePositionOfToolTip->index].usType), m_readWriteRequest->sObject[absolutePositionOfToolTip->index].sValue );

			short num = absolutePositionOfToolTip->num;
			m_readWriteRequest->sObject[absolutePositionOfToolTip->index].usState = devioValue << std::vector<long>(&absolutePositionOfToolTip->tooltip[num].data[0], &absolutePositionOfToolTip->tooltip[num].data[m_equipment.controlledAxisCount()]);
		}
		else
		{
			m_readWriteRequest->sObject[absolutePositionOfToolTip->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[absolutePositionOfToolTip->index].sTime = DevIOTime::now();
	}
	else if (dynamic_cast<ReadToolNum*>(event.job.get()))
	{
		ReadToolNum* readToolNum = dynamic_cast<ReadToolNum*>(event.job.get());

		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[readToolNum->index].usType), m_readWriteRequest->sObject[readToolNum->index].sValue );

			m_readWriteRequest->sObject[readToolNum->index].usState = devioValue << readToolNum->toolnum.data;
		}
		else
		{
			m_readWriteRequest->sObject[readToolNum->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[readToolNum->index].sTime = DevIOTime::now();
	}
	else if(dynamic_cast<ReadPeriodicMaintenanceMachineItem*>(event.job.get())) 
	{
		ReadPeriodicMaintenanceMachineItem* machineSpecified = dynamic_cast<ReadPeriodicMaintenanceMachineItem*>(event.job.get());
		if (event.result == EW_OK)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[machineSpecified->index].usType), m_readWriteRequest->sObject[machineSpecified->index].sValue );

			if (machineSpecified->count == 1)
			{
				m_readWriteRequest->sObject[machineSpecified->index].usState = devioValue << std::string(machineSpecified->name);
			}
			else
				m_readWriteRequest->sObject[machineSpecified->index].usState = DEVIO_NO_DATA;
		}
		else
		{
			m_readWriteRequest->sObject[machineSpecified->index].usState = resultCodeToDevIO(event.result);
		}
		m_readWriteRequest->sObject[machineSpecified->index].sTime = DevIOTime::now();
	}
    else if(dynamic_cast<ReadParameterJob*>(event.job.get())) 
	{
		ReadParameterJob* readParameterJob = dynamic_cast<ReadParameterJob*>(event.job.get());

		DevIOTime now = DevIOTime::now();
		for (int i = 0; i < readParameterJob->indices.size(); ++i)
		{
			short index = readParameterJob->indices[i].first;
			short bit = readParameterJob->indices[i].second;

			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[index].usType), m_readWriteRequest->sObject[index].sValue );

			if (event.result == EW_OK)
			{
				if ((readParameterJob->type(0) & 0xff) == 0xff && readParameterJob->real_length() > 1)
				{
					m_readWriteRequest->sObject[index].usState = DEVIO_BAD_CONFIG;
					break;
				}
				if (readParameterJob->real_length() > 1)
				{
					short dt = readParameterJob->type(0) >> 8;
					short idx2 = 1;
					for (; idx2 < readParameterJob->real_length(); ++idx2)
					{
						if (dt != (readParameterJob->type(idx2) >> 8))
							break;
					}
					if (idx2 < readParameterJob->real_length())
					{
						m_readWriteRequest->sObject[index].usState = DEVIO_BAD_CONFIG;
						break;
					}
				}
				if ((readParameterJob->type(0) >> 8) != (readParameterJob->dataType % 10))
				{
					m_readWriteRequest->sObject[index].usState = DEVIO_BAD_CONFIG;
					break;
				}

				std::vector<char> bdatas;
				std::vector<char> cdatas;
				std::vector<short> idatas;
				std::vector<long> ldatas;
				std::vector<double> rdatas;
				for (short idx1 = 0; idx1 < readParameterJob->real_length(); ++idx1)
				{
					if ((readParameterJob->type(idx1) & 0xff) == 0xff && idx1 == 0)
					{
						switch(readParameterJob->type(idx1) >> 8)
						{
						case 1:
							m_readWriteRequest->sObject[index].usState = devioValue << std::vector<char>(&readParameterJob->cdatas(idx1)[0], &readParameterJob->cdatas(idx1)[m_equipment.controlledAxisCount()]);
							break;
						case 2:
							m_readWriteRequest->sObject[index].usState = devioValue << std::vector<short>(&readParameterJob->idatas(idx1)[0], &readParameterJob->idatas(idx1)[m_equipment.controlledAxisCount()]);
							break;
						case 3:
							m_readWriteRequest->sObject[index].usState = devioValue << std::vector<long>(&readParameterJob->ldatas(idx1)[0], &readParameterJob->ldatas(idx1)[m_equipment.controlledAxisCount()]);
							break;
						case 4:
							for (int idx2 = 0; idx2 < m_equipment.controlledAxisCount(); ++idx2)
								rdatas.push_back(Fanuc2IEEE(readParameterJob->rdatas(idx1)[idx2]));

							m_readWriteRequest->sObject[index].usState = devioValue << rdatas;
							break;
						}
					}
					else
					{
						switch(readParameterJob->type(idx1) >> 8)
						{
						case 0:
							bdatas.push_back((readParameterJob->cdatas(idx1)[0] & (2 << bit)) != 0 ? 1 : 0);
							break;
						case 1:
							cdatas.push_back(readParameterJob->cdatas(idx1)[0]);
							break;
						case 2:
							idatas.push_back(readParameterJob->idatas(idx1)[0]);
							break;
						case 3:
							ldatas.push_back(readParameterJob->ldatas(idx1)[0]);
							break;
						case 4:
							rdatas.push_back(Fanuc2IEEE(readParameterJob->rdatas(idx1)[0]));
							break;
						}
					}
				}

				switch( readParameterJob->dataType % 10 )
				{
				case 0:
					m_readWriteRequest->sObject[index].usState = devioValue << bdatas;
					break;
				case 1:
					m_readWriteRequest->sObject[index].usState = devioValue << cdatas;
					break;
				case 2:
					m_readWriteRequest->sObject[index].usState = devioValue << idatas;
					break;
				case 3:
					m_readWriteRequest->sObject[index].usState = devioValue << ldatas;
					break;
				case 4:
					m_readWriteRequest->sObject[index].usState = devioValue << rdatas;
					break;
				}

			}
			else
			{
				m_readWriteRequest->sObject[index].usState = resultCodeToDevIO(event.result);
			}
			m_readWriteRequest->sObject[index].sTime = now;
		}
	}
	else if(dynamic_cast<ReadDiagnosisJob*>(event.job.get())) 
	{
		ReadDiagnosisJob* readDiagnosisJob = dynamic_cast<ReadDiagnosisJob*>(event.job.get());
		DevIOTime now = DevIOTime::now();
		for (int i = 0; i < readDiagnosisJob->indices.size(); ++i)
		{
			short index = readDiagnosisJob->indices[i].first;
			short bit = readDiagnosisJob->indices[i].second;
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[index].usType), m_readWriteRequest->sObject[index].sValue );
			if (event.result == EW_OK)
			{
				if ((readDiagnosisJob->type(0) & 0xff) == 0xff )
				{
					m_readWriteRequest->sObject[index].usState = DEVIO_BAD_CONFIG;
					break;
				}
				std::vector<char> bdatas;
				std::vector<char> cdatas;
				std::vector<short> idatas;
				std::vector<long> ldatas;
				std::vector<double> rdatas;
				if ((readDiagnosisJob->type(0) & 0xff) == 0xff)
				{
					switch(readDiagnosisJob->type(0) >> 8)
					{
						case 1:
							m_readWriteRequest->sObject[index].usState = devioValue << std::vector<char>(&readDiagnosisJob->cdatas(0)[0], &readDiagnosisJob->cdatas(0)[m_equipment.controlledAxisCount()]);
							break;
						case 2:
							m_readWriteRequest->sObject[index].usState = devioValue << std::vector<short>(&readDiagnosisJob->idatas(0)[0], &readDiagnosisJob->idatas(0)[m_equipment.controlledAxisCount()]);
							break;
						case 3:
							m_readWriteRequest->sObject[index].usState = devioValue << std::vector<long>(&readDiagnosisJob->ldatas(0)[0], &readDiagnosisJob->ldatas(0)[m_equipment.controlledAxisCount()]);
							break;
						case 4:
							for (int idx2 = 0; idx2 < m_equipment.controlledAxisCount(); ++idx2)
								rdatas.push_back(Fanuc2IEEEForDiagnosis(readDiagnosisJob->rdatas(0)[idx2]));

							m_readWriteRequest->sObject[index].usState = devioValue << rdatas;
							break;
					}
				}
				else
				{
						switch(readDiagnosisJob->type(0) >> 8)
						{
						case 0:
							bdatas.push_back((readDiagnosisJob->cdatas(0)[0] & (2 << bit)) != 0 ? 1 : 0);
							break;
						case 1:
							cdatas.push_back(readDiagnosisJob->cdatas(0)[0]);
							break;
						case 2:
							idatas.push_back(readDiagnosisJob->idatas(0)[0]);
							break;
						case 3:
							ldatas.push_back(readDiagnosisJob->ldatas(0)[0]);
							break;
						case 4:
							rdatas.push_back(Fanuc2IEEEForDiagnosis(readDiagnosisJob->rdatas(0)[0]));
							break;
						}
				}
				switch( readDiagnosisJob->dataType % 10 )
				{
					case 0:
						m_readWriteRequest->sObject[index].usState = devioValue << bdatas;
						break;		
					case 1:
						m_readWriteRequest->sObject[index].usState = devioValue << cdatas;
						break;
					case 2:
						m_readWriteRequest->sObject[index].usState = devioValue << idatas;
						break;
					case 3:		
						m_readWriteRequest->sObject[index].usState = devioValue << ldatas;
						break;
					case 4:
						m_readWriteRequest->sObject[index].usState = devioValue << rdatas;
						break;
				}
			}
			else
			{		
				m_readWriteRequest->sObject[index].usState = resultCodeToDevIO(event.result);
			}
			m_readWriteRequest->sObject[index].sTime = now;
		}
	}
	else if (dynamic_cast<ReadActiveCutPierceSlope*>(event.job.get()))
	{
		ReadActiveCutPierceSlope* readActiveCutPierceSlope = dynamic_cast<ReadActiveCutPierceSlope*>(event.job.get());
		DevIOTime now = DevIOTime::now();
		for (int i = 0; i < readActiveCutPierceSlope->indices.size(); ++i)
		{
			short index = readActiveCutPierceSlope->indices[i].first;
			short type = readActiveCutPierceSlope->indices[i].second;		
			if (event.result == EW_OK)
			{
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[index].usType), m_readWriteRequest->sObject[index].sValue );
				if((readActiveCutPierceSlope->actno.slct & (1 << type)) != 0)
				{
					switch(type)
					{			
						case ReadActiveCutPierceSlope::Cutting :
						{
							m_readWriteRequest->sObject[index].usState = devioValue << readActiveCutPierceSlope->actno.act_proc;
							break;
						}

						case ReadActiveCutPierceSlope::Piercing :
						{
							m_readWriteRequest->sObject[index].usState = devioValue << readActiveCutPierceSlope->actno.act_pirce;
							break;
						}
							
						case ReadActiveCutPierceSlope::Slope :
						{
							m_readWriteRequest->sObject[index].usState = devioValue << readActiveCutPierceSlope->actno.act_slop;
							break;
						}
					}
				}
				else
				{
					m_readWriteRequest->sObject[index].usState = DEVIO_NO_DATA;
				}
			}
			else
			{
				m_readWriteRequest->sObject[index].usState = resultCodeToDevIO(event.result);
			}
			m_readWriteRequest->sObject[index].sTime = now;
		}
	}
	else if (dynamic_cast<ReadCuttingDataGroup*>(event.job.get()))
	{
		if (event.result != EW_OK)
		{
			setAllDataState( resultCodeToDevIO(event.result) );
		}
		else
		{		 
			ReadCuttingDataGroup*  readCDataGroup = dynamic_cast<ReadCuttingDataGroup*>(event.job.get());
			DevIOTime now = DevIOTime::now();
			bool error = false; int index;	int bit=-1;
			for (int i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
			{
				//ddata.push_back(double(readCDataGroup->pircing.def_pos2) * pow(10.0, -readCDataGroup->pircing.def_pos2_dec));
				std::vector<short> sdata;
				std::vector<long> ldata;
				std::vector<char> cdata;
				std::vector<double> ddata; 
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[i].usType), m_readWriteRequest->sObject[i].sValue );
				for (int j = 0; j < readCDataGroup->number; ++j)
				{
					if ((m_equipment.cncType() == '1' + 256 * '6' || m_equipment.cncType() == '1' + 256 * '8') && m_equipment.iseries()) // Series 16i/18i-L
					{
						if (decodeCuttingDataGroup16_18_i(m_readWriteRequest->sObject[i].aucAddress, index, bit))
						{
							if (readCDataGroup->pscd[j].slct & (1<<bit))
							{						
								switch(index)
								{
								case ReadCuttingDataGroup::FEED:  		
									ldata.push_back(readCDataGroup->pscd[j].feed);
									break;	
								case ReadCuttingDataGroup::SUPPLE:  
									ldata.push_back(readCDataGroup->pscd[j].supple);
									break;
								default:
									sdata.push_back(reinterpret_cast<short*>(&readCDataGroup->pscd[j])[index]);
									break;
								}
							}
							else
							{
								m_readWriteRequest->sObject[index].usState = DEVIO_NO_DATA;
							}
							m_readWriteRequest->sObject[index].sTime = now;
						}
						else  
						{
							setAllDataState( resultCodeToDevIO(event.result) );
							error = true;
							break;
						}
					} 
					else//Series 30i/31i-LB
					{
						if (decodeCuttingDataGroup30_31_i(m_readWriteRequest->sObject[i].aucAddress, index,bit))
						{
							m_readWriteRequest->sObject[i].usState = devioValue << reinterpret_cast<short*>(&readCDataGroup->pscd)[index];
							m_readWriteRequest->sObject[i].sTime = DevIOTime::now();
							if (readCDataGroup->pscd[j].slct & (1<<bit))
							{
								switch(index)
								{
								case ReadCuttingDataGroup::FEED:  
									ddata.push_back(double(readCDataGroup->pscd[j].feed) * pow(10.0, -readCDataGroup->pscd[j].feed));
									break;	
								case ReadCuttingDataGroup::SUPPLE:  
									ddata.push_back(double(readCDataGroup->pscd[j].supple) * pow(10.0, -readCDataGroup->pscd[j].supple));
									break;
								case ReadCuttingDataGroup::GAP_AXIS:  
									cdata.push_back(readCDataGroup->pscd[j].feed);
									break;	
								case ReadCuttingDataGroup::DISPLACE2:  
									ddata.push_back(double(readCDataGroup->pscd[j].displace2) * pow(10.0, -readCDataGroup->pscd[j].displace2));
									break;
								default:
									sdata.push_back(reinterpret_cast<short*>(&readCDataGroup->pscd[j])[index]);
									break;
								}
							}
							else
							{
								m_readWriteRequest->sObject[index].usState = DEVIO_NO_DATA;
							}
							m_readWriteRequest->sObject[index].sTime = now;
						}
						else
						{
							setAllDataState( resultCodeToDevIO(event.result) );
							error = true;
							break;
						}
					}
				}			
/* FIXME		if(	error)
				{
				 ;
				}
				else if(!sdata.empty())
				{
					m_readWriteRequest->sObject[index].usState = devioValue << sdata;
				}
				else if(!cdata.empty())
				{
					m_readWriteRequest->sObject[index].usState = devioValue << cdata;
				}
				else 
				{
					m_readWriteRequest->sObject[index].usState = devioValue << ddata;	
				}
*/
			}
		}
	}	
	else if (dynamic_cast<ReadSettingScreenItem*>(event.job.get()))
	{
		if (event.result != EW_OK)
		{
			setAllDataState( resultCodeToDevIO(event.result) );
		}
		else
		{
			ReadSettingScreenItem*  readScreenItem = dynamic_cast<ReadSettingScreenItem*>(event.job.get());
			bool error = false; int index;	int bit=-1;
			for (int i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
			{
				std::vector<short> sdata;
				std::vector<double> ddata; 
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[i].usType), m_readWriteRequest->sObject[i].sValue );
				for (int j = 0; j < readScreenItem->number; ++j)
				{
					if (decodeDataGroupPowerControl(m_readWriteRequest->sObject[i].aucAddress, index,bit))
					{
						if (readScreenItem->pwrctl[j].slct & (1<<bit))
						{
							switch(index)
							{
							case ReadSettingScreenItem::FEED_R:  
								ddata.push_back(double(readScreenItem->pwrctl[j].feed_r) * pow(10.0, -readScreenItem->pwrctl[j].feed_r));
								break;						
							default:
								sdata.push_back(reinterpret_cast<short*>(&readScreenItem->pwrctl[j])[index]);
								break;
							}
						}
						else
						{
							m_readWriteRequest->sObject[index].usState = DEVIO_NO_DATA;
						}
						m_readWriteRequest->sObject[i].sTime = DevIOTime::now();
					}
					else  
					{
						setAllDataState( resultCodeToDevIO(event.result) );
						error = true;
						break;
					}	
				}
				if(	error)
				{
				 ;
				}
				else if(!sdata.empty())
				{
					m_readWriteRequest->sObject[index].usState = devioValue << sdata;
				}
				else 
				{
					m_readWriteRequest->sObject[index].usState = devioValue << ddata;	
				}			
			}
		}
	}
	else if (dynamic_cast<ReadPiercingDataGroup*>(event.job.get()))
	{
		if (event.result != EW_OK)
		{
			setAllDataState( resultCodeToDevIO(event.result) );
		}
		else
		{
			ReadPiercingDataGroup*  readCDataGroup = dynamic_cast<ReadPiercingDataGroup*>(event.job.get());
			bool error = false; int index;	int bit=-1;
			for (int i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
			{
				std::vector<short> sdata;
				std::vector<char> cdata;
				std::vector<long> ldata;  
				std::vector<double> ddata;  
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[i].usType), m_readWriteRequest->sObject[i].sValue );
				for (int j = 0; j < readCDataGroup->number; ++j)
				{
					if ((m_equipment.cncType() == '1' + 256 * '6' || m_equipment.cncType() == '1' + 256 * '8') && m_equipment.iseries()) // Series 16i/18i-L
					{
						if (decodePiercingData16_18_i(m_readWriteRequest->sObject[i].aucAddress, index,bit))
						{
							if (readCDataGroup->pircing[j].slct & (1<<bit))
							{
								switch(index)
								{
								case ReadPiercingDataGroup::PIER_T:  
									ldata.push_back(readCDataGroup->pircing[j].pier_t);
									break;	
								default:
									sdata.push_back(reinterpret_cast<short*>(&readCDataGroup->pircing[j])[index]);
									break;
								}
							}
							else
							{
								m_readWriteRequest->sObject[index].usState = DEVIO_NO_DATA;
							}
							m_readWriteRequest->sObject[i].sTime = DevIOTime::now();
						}
						else  
						{
							setAllDataState( resultCodeToDevIO(event.result) );
							error = true;
							break;
						}
					} 
					else//Series 30i/31i-LB
					{
						if (decodePiercingData30_31_i(m_readWriteRequest->sObject[i].aucAddress, index, bit))
						{
							if (readCDataGroup->pircing[j].slct & (1<<bit))
							{
								switch(index)
								{
								case ReadPiercingDataGroup::PIER_T:
									ldata.push_back(readCDataGroup->pircing[j].pier_t);
									break;	
								case ReadPiercingDataGroup::DEF_POS2:
									ddata.push_back(double(readCDataGroup->pircing[j].def_pos2) * pow(10.0, -readCDataGroup->pircing[j].def_pos2_dec));
									break;
								case ReadPiercingDataGroup::GAP_AXIS:
									cdata.push_back(readCDataGroup->pircing[j].gap_axis);
									break;
								default :
									sdata.push_back(reinterpret_cast<short*>(&readCDataGroup->pircing[j])[index]);
									break;	
								}
							}
							else
							{
								m_readWriteRequest->sObject[index].usState = DEVIO_NO_DATA;
							}
							m_readWriteRequest->sObject[i].sTime = DevIOTime::now();
						}
						else
						{
							setAllDataState( resultCodeToDevIO(event.result) );
							error = true;
							break;
						}
					}
				}
				if(	error)
				{
				 ;
				}
				else if(!sdata.empty())
				{
					m_readWriteRequest->sObject[index].usState = devioValue << sdata;
				}
				else if(!cdata.empty())
				{
					m_readWriteRequest->sObject[index].usState = devioValue << cdata;
				}
				else if(!ldata.empty())
				{
					m_readWriteRequest->sObject[index].usState = devioValue << ldata;	
				}
				else
				{
					m_readWriteRequest->sObject[index].usState = devioValue << ddata;
				}				
			}
		}
	}
	return jobEnded(event.job) ? (stopTimer(), Completed) : StillActive;
}
	

///////----------------------------------------------------

#define SCR_COLOR(r) ((r) == EW_OK ? DEVIO_SCR_BLUE : DEVIO_SCR_RED)

ActionReadData::ReadPMCDataJob::ReadPMCDataJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short at, short dt, short s, short e)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, addressType(at)
	, dataType(dt)
	, start(s)
	, end(e)
{
}
void ActionReadData::ReadPMCDataJob::process(ActionFocas::Job::Ptr self)
{
	buffer.reset(reinterpret_cast<IODBPMC*>(new char[8 + length()]));
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : pmc_rdpmcrng(%s, %s, %s, %s, %s) = %s") % machine % GetCurrentThreadId() % handle % addressType % dataType % start % end % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
//static int cnt = 0;
//
//	if (++cnt == 10)
//	{
//		short res = 0;
//		machine = ", ";
//		DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : pmc_rdpmcrng(%s, %s, %s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % addressType % dataType % start % end % res % resultCodeToText(res);
//		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
//		cnt = 0;
//		return;
//	}

	short res = pmc_rdpmcrng(handle, addressType, dataType, start, end, 8 + length(), buffer.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : pmc_rdpmcrng(%s, %s, %s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % addressType % dataType % start % end % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

bool ActionReadData::CompareReadPMCDataJob::operator()(const ReadPMCDataJob::Ptr& lhs, const ReadPMCDataJob::Ptr& rhs) const {
	if ( lhs->addressType != rhs->addressType )
		return lhs->addressType < rhs->addressType;

	if ( lhs->dataType != rhs->dataType )
		return lhs->dataType < rhs->dataType;

	if ( lhs->start != rhs->start )
		return lhs->start < rhs->start;

	return lhs->end < rhs->end;
}

///////----------------------------------------------------

ActionReadData::ReadMacroJob::ReadMacroJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, number(n)
{
}

void ActionReadData::ReadMacroJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdmacro(%s, %s) = %s") % machine % GetCurrentThreadId() % handle % number % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdmacro(handle, number, sizeof macro, &macro);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdmacro(%s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % number % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadProgramJob::ReadProgramJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, int n)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, name(n)
{
}

void ActionReadData::ReadProgramJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_exeprgname(%s) = %s") % machine % GetCurrentThreadId() % handle  % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_exeprgname(handle, &exeprg);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_exeprgname(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadProgramNumberJob::ReadProgramNumberJob(const std::string &m, int i, DWORD ta, unsigned short h, long t)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
{
}

void ActionReadData::ReadProgramNumberJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdprgnum(%s) = %s") % machine % GetCurrentThreadId() % handle  % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdprgnum(handle, &prgnum);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdprgnum(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadProgramNumber8DigitsJob::ReadProgramNumber8DigitsJob(const std::string &m, int i, DWORD ta, unsigned short h, long t)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
{
}

void ActionReadData::ReadProgramNumber8DigitsJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdprgnum(%s) = %s") % machine % GetCurrentThreadId() % handle  % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdprgnumo8(handle, &prgnum);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdprgnumo8(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadSeqNumJob::ReadSeqNumJob(const std::string &m, int i, DWORD ta, unsigned short h, long t)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
{
}

void ActionReadData::ReadSeqNumJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdseqnum(%s) = %s") % machine % GetCurrentThreadId() % handle  % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdseqnum(handle, &seqnum);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdseqnum(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadStatInfoJobFS15B::ReadStatInfoJobFS15B(const std::string &m, DWORD ta, unsigned short h, long t)
	: ActionFocas::Job(m, -1, ta)
	, handle(h)
	, timeout(t)
{
}

void ActionReadData::ReadStatInfoJobFS15B::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_statinfo(%s) = %s") % machine % GetCurrentThreadId() % handle  % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_statinfo(handle, reinterpret_cast<ODBST*>(&statinfo));
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_statinfo{FS15D}(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadStatInfoJob::ReadStatInfoJob(const std::string &m, DWORD ta, unsigned short h, long t)
	: ActionFocas::Job(m, -1, ta)
	, handle(h)
	, timeout(t)
{
}

void ActionReadData::ReadStatInfoJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_statinfo(%s) = %s") % machine % GetCurrentThreadId() % handle  % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_statinfo(handle, &statinfo);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_statinfo(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadToolOffsetJob::ReadToolOffsetJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n, short ty)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, number(n)
	, type(ty)
{
}

void ActionReadData::ReadToolOffsetJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdtofs(%s, %s, %s) = %s") % machine % GetCurrentThreadId() % handle % number % type % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdtofs(handle, number, type, sizeof tooloffset, &tooloffset);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdtofs(%s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % number % type % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadWorkZeroOffsetJob::ReadWorkZeroOffsetJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n, short a)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, number(n)
	, axis(a)
{
}

void ActionReadData::ReadWorkZeroOffsetJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdzofs(%s, %s, %s) = %s") % machine % GetCurrentThreadId() % handle % number % axis % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}

	short length = offsetof(IODBZOFS,data) + sizeof(long) * (axis < 0 ? -axis : 1);
	zerooffset.reset(reinterpret_cast<IODBZOFS*>(new char[length]));

	short res = cnc_rdzofs(handle, number, axis < 0 ? -1 : axis, length, zerooffset.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdzofs(%s, %s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % number % axis % length % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadSerialSpindleLoadJob::ReadSerialSpindleLoadJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n, short ns)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, number(n)
	, nb_spindles(ns)
{
}

void ActionReadData::ReadSerialSpindleLoadJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdspload(%s, %s) = %s") % machine % GetCurrentThreadId() % handle % number % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	serialspindle.reset( reinterpret_cast<ODBSPN*>( new char[ offsetof(ODBSPN,data) + nb_spindles * sizeof(short) ] ) );
	short res = cnc_rdspload(handle, number == 0 ? ALL_SPINDLES : number, serialspindle.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdspload(%s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % number % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadAbsolutePositionJob::ReadAbsolutePositionJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short a)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, axis(a)
{
}

void ActionReadData::ReadAbsolutePositionJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_absolute(%s, %s) = %s") % machine % GetCurrentThreadId() % handle % (axis < 0 ? ALL_AXES : axis) % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}

	short length = offsetof(ODBAXIS,data) + sizeof(long) * (axis < 0 ? -axis : 1);
	absolute.reset(reinterpret_cast<ODBAXIS *>(new char[length]));

	short res = cnc_absolute(handle, axis < 0 ? ALL_AXES : axis, length, absolute.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_absolute(%s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle  % axis % length % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadActualRotationSpeed::ReadActualRotationSpeed(const std::string &m, int i, DWORD ta, unsigned short h, long t)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
{
}
void ActionReadData::ReadActualRotationSpeed::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_acts(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_acts(handle,&actualfeed);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_acts(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadRelativePositionJob::ReadRelativePositionJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short a)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, axis(a)
{
}

void ActionReadData::ReadRelativePositionJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_relative(%s, %s) = %s") % machine % GetCurrentThreadId() % handle % axis % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}

	short length = offsetof(ODBAXIS ,data) + sizeof(long) * (axis < 0 ? -axis : 1);
	relative.reset(reinterpret_cast<ODBAXIS *>(new char[length]));

	short res = cnc_relative(handle, axis < 0 ? ALL_AXES : axis, length, relative.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_relative(%s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % axis % length % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadActualFeedRate::ReadActualFeedRate(const std::string &m, int i, DWORD ta, unsigned short h, long t)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
{
}

void ActionReadData::ReadActualFeedRate::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_actf(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_actf(handle,&actualfeed);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_actf(%s) = %s - %s") % machine % GetCurrentThreadId() % handle % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadMachinePositionJob::ReadMachinePositionJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short a)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, axis(a)
{
}

void ActionReadData::ReadMachinePositionJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_machine(%s, %s) = %s") % machine % GetCurrentThreadId() % handle % axis % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}

	short length = offsetof(ODBAXIS ,data) + sizeof(long) * (axis < 0 ? -axis : 1);
	machines.reset(reinterpret_cast<ODBAXIS *>(new char[length]));

	short res = cnc_machine(handle, axis < 0 ? ALL_AXES : axis, length, machines.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_machine(%s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % axis % length % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadAccelerationDecelerationDelay::ReadAccelerationDecelerationDelay(const std::string &m, int i, DWORD ta, unsigned short h, long t, short a)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, axis(a)
{
}

void ActionReadData::ReadAccelerationDecelerationDelay::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_accdecdly(%s, %s) = %s") % machine % GetCurrentThreadId() % handle % axis % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}

	short length = offsetof(ODBAXIS ,data) + sizeof(long) * (axis < 0 ? -axis : 1);
	accdecdly.reset(reinterpret_cast<ODBAXIS *>(new char[length]));

	short res = cnc_accdecdly(handle, axis < 0 ? ALL_AXES : axis, length, accdecdly.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_accdecdly(%s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % axis % length % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadToolGroupNumJob::ReadToolGroupNumJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, number(n)
{
}

void ActionReadData::ReadToolGroupNumJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdgrpid(%s, %s) = %s") % machine % GetCurrentThreadId() % handle % number % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdgrpid(handle, number, &grpid);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdgrpid(%s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % number % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadAlarmStatus::ReadAlarmStatus(const std::string &m, int i, DWORD ta, unsigned short h, long t)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
{
}

void ActionReadData::ReadAlarmStatus::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_alarm(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_alarm(handle,&alarm);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_alarm(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadOperatorMessage::ReadOperatorMessage(const std::string &m, int i, DWORD ta, unsigned short h, long t, short ty, bool f)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, msg_size(f ? 129 : 256)
{
	length = offsetof(OPMSG, data) + msg_size;
	indices.push_back(std::make_pair(i, ty));
}

void ActionReadData::ReadOperatorMessage::addType(short i, short ty)
{
	indices.push_back(std::make_pair(i, ty));
}

void ActionReadData::ReadOperatorMessage::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdopmsg(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short type = -1;
	if (indices.size() == 1)
		type = indices[0].second;

	opmsg.reset( reinterpret_cast<OPMSG*>(new char[length * (type == -1 ? 5 : 1)]) );
	short res = cnc_rdopmsg(handle, type >= ReadOperatorMessage::MessageNumOffset ? type - ReadOperatorMessage::MessageNumOffset : type, length * (type == -1 ? 5 : 1), opmsg.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdopmsg(%s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % type % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadServoAdjustmentLoopGain::ReadServoAdjustmentLoopGain(const std::string &m, int i, DWORD ta, unsigned short h, long t, short a, short na)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, axis(a)
{
	gain.reset(new long[na]);
}

void ActionReadData::ReadServoAdjustmentLoopGain::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdloopgain(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdloopgain(handle, gain.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdloopgain(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadServoAdjustmentRealCurrent::ReadServoAdjustmentRealCurrent(const std::string &m, int i, DWORD ta, unsigned short h, long t, short a, short na)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, axis(a)
{
	current.reset(new short[na]);
}

void ActionReadData::ReadServoAdjustmentRealCurrent::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdcurrent(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdcurrent(handle, current.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdcurrent(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadServoAdjustmentRealSpeed::ReadServoAdjustmentRealSpeed(const std::string &m, int i, DWORD ta, unsigned short h, long t, short a, short na)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, axis(a)
{
	speed.reset(new long[na]);
}

void ActionReadData::ReadServoAdjustmentRealSpeed::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdsrvspeed(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdsrvspeed(handle, speed.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdsrvspeed(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadNumberOfSpindle::ReadNumberOfSpindle(const std::string &m, int i, DWORD ta, unsigned short h, long t)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
{
}

void ActionReadData::ReadNumberOfSpindle::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdnspdl(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdnspdl(handle, &spdl);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdnspdl(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadSpindleAjustementOperationMode::ReadSpindleAjustementOperationMode(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n, short ns)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, spindle(n)
{
	mode.reset(new short[ns]);
}

void ActionReadData::ReadSpindleAjustementOperationMode::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdopmode(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdopmode(handle, mode.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdopmode(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadSpindlePositionDeflection::ReadSpindlePositionDeflection(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n, short ns)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, spindle(n)
{
	poserr.reset(new long[ns]);
}

void ActionReadData::ReadSpindlePositionDeflection::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdposerrs(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}

	short res = cnc_rdposerrs(handle, poserr.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdposerrs(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadSpindlePositionDeflectionS1S2::ReadSpindlePositionDeflectionS1S2(const std::string &m, int i, DWORD ta, unsigned short h, long t)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
{
}

void ActionReadData::ReadSpindlePositionDeflectionS1S2::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdposerrs2(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdposerrs2(handle, &pser);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdposerrs2(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadSpindlePositionDeflectionZ::ReadSpindlePositionDeflectionZ(const std::string &m, int i, DWORD ta, unsigned short h, long t)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
{
}

void ActionReadData::ReadSpindlePositionDeflectionZ::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdposerrz(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdposerrz(handle, &poserrz);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdposerrz(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadSpindlePositionAdjustmentError::ReadSpindlePositionAdjustmentError(const std::string &m, int i, DWORD ta, unsigned short h, long t)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
{
}

void ActionReadData::ReadSpindlePositionAdjustmentError::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdsynerrsy(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdsynerrsy(handle, &synerr);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdsynerrsy(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadSpindlePositionAdjustmentErrorRigidTappingMode::ReadSpindlePositionAdjustmentErrorRigidTappingMode(const std::string &m, int i, DWORD ta, unsigned short h, long t)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
{
}

void ActionReadData::ReadSpindlePositionAdjustmentErrorRigidTappingMode::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdsynerrrg(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdsynerrrg(handle, &synerr);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdsynerrrg(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadSpindleAlarmNumber::ReadSpindleAlarmNumber(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n, short ns)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, spindle(n)
{
	alm_no.reset(new char[ns]);
}
void ActionReadData::ReadSpindleAlarmNumber::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdspdlalm(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdspdlalm(handle, alm_no.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdspdlalm(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadSpindleInputSignal::ReadSpindleInputSignal(const std::string &m, int i, DWORD ta, unsigned short h, long t, short ns)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
{
	spdi.reset(new ODBSPDI[ns]);
}

void ActionReadData::ReadSpindleInputSignal::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdctrldi(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}

	short res = cnc_rdctrldi(handle, spdi.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdctrldi(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadSpindleOutputSignal::ReadSpindleOutputSignal(const std::string &m, int i, DWORD ta, unsigned short h, long t, short ns)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
{
	spdo.reset(new ODBSPDO[ns]);
}

void ActionReadData::ReadSpindleOutputSignal::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdctrldo(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdctrldo(handle, spdo.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdctrldo(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------
													
ActionReadData::ReadServoID::ReadServoID(const std::string &m, DWORD ta, unsigned short h, long t, short n)
	: ActionFocas::Job(m, -1, ta)
	, handle(h)
	, timeout(t)
	, number(n)
{
}

void ActionReadData::ReadServoID::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdservoid2(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdservoid2(handle, number, -1, &servoid);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdservoid2(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

bool ActionReadWriteData::decodeServoIDField(PUCHAR address, short& pos)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	if (address_up == "MT_SPC")        { pos = offsetof(ODBCSVID2, mt_spc) ; return true; }
	if (address_up == "MT_SRN")        { pos = offsetof(ODBCSVID2, mt_srn) ; return true; }
	if (address_up == "PLC_SPC")       { pos = offsetof(ODBCSVID2, plc_spc); return true; }
	if (address_up == "PLC_SRN")       { pos = offsetof(ODBCSVID2, plc_srn); return true; }
	if (address_up == "SVM_SPC")       { pos = offsetof(ODBCSVID2, svm_spc); return true; }
	if (address_up == "SVM_SRN")       { pos = offsetof(ODBCSVID2, svm_srn); return true; }
	if (address_up == "PSM_SPC")       { pos = offsetof(ODBCSVID2, psm_spc); return true; }
	if (address_up == "PSM_SRN")       { pos = offsetof(ODBCSVID2, psm_srn); return true; }
	if (address_up == "SVS_SEE")       { pos = offsetof(ODBCSVID2, svs_see); return true; }
	if (address_up == "PSS_SEE")       { pos = offsetof(ODBCSVID2, pss_see); return true; }
	if (address_up == "PM1_SPC")       { pos = offsetof(ODBCSVID2, pm1_spc); return true; }
	if (address_up == "PM1_SRN")       { pos = offsetof(ODBCSVID2, pm1_srn); return true; }
	if (address_up == "PM2_SPC")       { pos = offsetof(ODBCSVID2, pm2_spc); return true; }
	if (address_up == "PM2_SRN")       { pos = offsetof(ODBCSVID2, pm2_srn); return true; }
	return false;
}

///////----------------------------------------------------
													
ActionReadData::ReadSpindleID::ReadSpindleID(const std::string &m, DWORD ta, unsigned short h, long t, short n)
	: ActionFocas::Job(m, -1, ta)
	, handle(h)
	, timeout(t)
	, number(n)
{
}
void ActionReadData::ReadSpindleID::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdspindleid2(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdspindleid2(handle, number, -1, &spindleid);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdspindleid2(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

bool ActionReadWriteData::decodeSpindleIDField(PUCHAR address, short& pos)
{
	std::string address_up = (PSZ)address;
	std::transform(address_up.begin(), address_up.end(), address_up.begin(), ::toupper );
	if (address_up == "MT_SPC")        { pos = offsetof(ODBCSPID2, mt_spc) ; return true;   }
	if (address_up == "MT_SRN")        { pos = offsetof(ODBCSPID2, mt_srn) ; return true;   }
	if (address_up == "SBMT_SPC")      { pos = offsetof(ODBCSPID2, sbmt_spc) ; return true; }
	if (address_up == "SBMT_SRN")      { pos = offsetof(ODBCSPID2, sbmt_srn) ; return true; }
	if (address_up == "SPM_SPC")       { pos = offsetof(ODBCSPID2, spm_spc) ; return true;  }
	if (address_up == "SPM_SRN")       { pos = offsetof(ODBCSPID2, spm_srn) ; return true;  }
	if (address_up == "PSM_SPC")       { pos = offsetof(ODBCSPID2, psm_spc) ; return true;  }
	if (address_up == "PSM_SRN")       { pos = offsetof(ODBCSPID2, psm_srn) ; return true;  }
	if (address_up == "PSS_SEE")       { pos = offsetof(ODBCSPID2, pss_see) ; return true;  }
	return false;
}

///////----------------------------------------------------
													
ActionReadData::ReadSpindleLoadMeter::ReadSpindleLoadMeter(const std::string &m, DWORD ta, unsigned short h, long t, short ty, short n)
	: ActionFocas::Job(m, -1, ta)
	, handle(h)
	, timeout(t)
	, type(ty)
	, number(n)
{
	loadmeter.reset( new ODBSPLOAD[n] );
}

void ActionReadData::ReadSpindleLoadMeter::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdspmeter(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdspmeter(handle, type, &number, loadmeter.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdspmeter(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------
											
ActionReadData::ReadAxisData::ReadAxisData(const std::string &m, DWORD ta, unsigned short h, long t, short cls, short n, short l, short* ty, short* ind)
	: ActionFocas::Job(m, -1, ta)
	, handle(h)
	, timeout(t)
	, cls(cls)
	, num(n)	
	, len(l)
{
	memcpy(type, ty, n * sizeof type[0]);
	memcpy(indices, ind, n * sizeof indices[0]);
	axdata.reset( new ODBAXDT[4 * l] );
}

void ActionReadData::ReadAxisData::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdaxisdata(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short  res = cnc_rdaxisdata(handle, cls, type, num, &len, axdata.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdaxisdata(%s, %s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % cls % num % len % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadAbsolutePositionOfToolTip::ReadAbsolutePositionOfToolTip(const std::string &m, int i, DWORD ta, unsigned short h, long t, short n)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, num(n)
{
}

void ActionReadData::ReadAbsolutePositionOfToolTip::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rd3dtooltip(%s) = %s") % machine % GetCurrentThreadId() % handle  % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}

	short res = cnc_rd3dtooltip(handle, tooltip);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rd3dtooltip(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadToolNum::ReadToolNum(const std::string &m, int i, DWORD ta, unsigned short h, long t, short g, short n)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, grp_num(g)
	, tuse_num(n)
{
}

void ActionReadData::ReadToolNum::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_toolnum(%s) = %s") % machine % GetCurrentThreadId() % handle  % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}

	short res = cnc_toolnum(handle, grp_num, tuse_num, &toolnum); 
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_toolnum(%s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % grp_num % tuse_num % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadPeriodicMaintenanceMachineItem::ReadPeriodicMaintenanceMachineItem(const std::string &m, int i, DWORD ta, unsigned short h, long t, short s)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, number(s)
	, count(1)
{
}

void ActionReadData::ReadPeriodicMaintenanceMachineItem::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdpm_mcnitem(%s) = %s") % machine % GetCurrentThreadId() % handle  % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}

	short res = cnc_rdpm_mcnitem(handle, number, &count, &name);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdpm_mcnitem(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadParameterJob::ReadParameterJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short dt, short s, short e, short a, short ma)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, dataType(dt)
	, start(s)
	, end(e)
	, real_start(s)
	, real_end(e)
	, axis(a)
	, max_axis(ma)
{
}

void ActionReadData::ReadParameterJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdparar(%s, %s, %s, %s) = %s") % machine % GetCurrentThreadId() % handle % real_start % axis % real_end % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short bufferLg = 4 + ((struct_length() - 4) * length());
	buffer.reset(reinterpret_cast<IODBPSD*>(new char[bufferLg]));

	short res = cnc_rdparar(handle, &real_start, axis, &real_end, &bufferLg, buffer.get());
	if (res == EW_ATTRIB && axis == 0)
	{
		axis = ALL_AXES;
		res = cnc_rdparar(handle, &real_start, axis, &real_end, &bufferLg, buffer.get());
	}
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdparar(%s, %s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % real_start % axis % real_end % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

///////----------------------------------------------------

ActionReadData::ReadDiagnosisJob::ReadDiagnosisJob(const std::string &m, int i, DWORD ta, unsigned short h, long t, short dt,short a, short ma,short n)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
	, dataType(dt)
	, axis(a)
	, max_axis(ma)
	, number(n)
{
}

void ActionReadData::ReadDiagnosisJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_diagnoss(%s, %s, %s) = %s") % machine % GetCurrentThreadId() % handle % axis % dataType % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short bufferLg = struct_length();
	buffer.reset(reinterpret_cast<ODBDGN*>(new char[bufferLg]));
	short res = cnc_diagnoss(handle, number, axis, bufferLg, buffer.get());
	if (res == EW_ATTRIB && axis == 0)
	{
		axis = ALL_AXES;
		res = cnc_diagnoss(handle, number, axis, bufferLg, buffer.get());
	}
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_diagnoss(%s, %s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % number % axis  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}
///////----------------------------------------------------

ActionReadData::ReadActiveCutPierceSlope::ReadActiveCutPierceSlope(const std::string &m, int i, DWORD ta, unsigned short h, long t,short ty)
	: ActionFocas::Job(m, i, ta)
	, handle(h)
	, timeout(t)
{
		indices.push_back(std::make_pair(i, ty));
}
void ActionReadData::ReadActiveCutPierceSlope::addType(short i, short ty)
{
	indices.push_back(std::make_pair(i, ty));
}
void ActionReadData::ReadActiveCutPierceSlope::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdlactnum(%s) = %s") % machine % GetCurrentThreadId() % handle % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_rdlactnum(handle, &actno);
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdlactnum(%s) = %s - %s") % machine % GetCurrentThreadId() % handle  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}
////////												                
ActionReadData::ReadCuttingDataGroup::ReadCuttingDataGroup(const std::string &m, DWORD ta, unsigned short h, long t,short sno, short n)
	: ActionFocas::Job(m, -1, ta)
	, handle(h)
	, timeout(t)
	, sno(sno)
	, number(n)
{
}
void ActionReadData::ReadCuttingDataGroup::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdpscdproc(%s, %s , %s) = %s") % machine % GetCurrentThreadId() % handle  %sno %number % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	pscd.reset(new IODBPSCD[number]);
	short res = cnc_rdpscdproc(handle,sno,&number,pscd.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdpscdproc(%s, %s , %s) = %s - %s") % machine % GetCurrentThreadId() % handle  %sno %number  % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res));	
}
//////////////////
ActionReadData::ReadSettingScreenItem::ReadSettingScreenItem(const std::string &m, DWORD ta, unsigned short h, long t,short sno, short n)
	: ActionFocas::Job(m, -1, ta)
	, handle(h)
	, timeout(t)
	, sno(sno)
	, number(n)
{
}
void ActionReadData::ReadSettingScreenItem::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdlpscdpwrctl(%s, %s , %s) = %s") % machine % GetCurrentThreadId() % handle  %sno %number  % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	pwrctl.reset(new IODBPWRCTL[number]);
	short res = cnc_rdlpscdpwrctl(handle,sno,&number, pwrctl.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdlpscdpwrctl(%s, %s , %s) = %s - %s") % machine % GetCurrentThreadId() % handle  %sno %number % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );	
}
///////////////////									                
ActionReadData::ReadPiercingDataGroup::ReadPiercingDataGroup(const std::string &m, DWORD ta, unsigned short h, long t,short sno, short n)
	: ActionFocas::Job(m, -1, ta)
	, handle(h)
	, timeout(t)
	, sno(sno)
	, number(n)
{
}
void ActionReadData::ReadPiercingDataGroup::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_rdpscdpirc(%s, %s , %s) = %s") % machine % GetCurrentThreadId() % handle %sno %number % res;
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	pircing.reset(new IODBPIRC[number]);
	short res = cnc_rdpscdpirc(handle,sno,&number, pircing.get());
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_rdpscdpirc(%s , %s , %s) = %s - %s") % machine % GetCurrentThreadId() % handle % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
	
}
template <class T> 
static short sizeofDataType(short dt)
{
	switch (dt % 10)
	{
	case 0:
	case 1:
		return sizeof(char);
	case 2:
		return sizeof(short);
	case 3:
		return sizeof(long);
	case 4:
	default:
		return sizeof(T);
	}
}

short ActionReadData::ReadParameterJob::offsetOfType(short i) const
{
	char *pt = (char*)buffer.get();
	short offset = offsetof(IODBPSD,type);
	for (int idx = 0; idx < i; ++idx)
	{
		short type = *(short*)&pt[offset];
		if ((type & 0xff) == 0xff)
			offset += (4 + max_axis * sizeofDataType<REALPRM>(type >> 8));
		else
			offset += ((type >> 8) == 4 ? 12 : 8 );
	}
	return offset;
}

short ActionReadData::ReadParameterJob::datano(short i) const
{
	char *pt = (char*)buffer.get();
	return *(short*)&pt[offsetOfType(i) - 2];
}

short ActionReadData::ReadParameterJob::type(short i) const
{
	char *pt = (char*)buffer.get();
	return *(short*)&pt[offsetOfType(i)];
}

char* ActionReadData::ReadParameterJob::cdatas(short i) const
{
	char *pt = (char*)buffer.get();
	return &pt[offsetOfType(i) + 2];
}

short* ActionReadData::ReadParameterJob::idatas(short i) const
{
	char *pt = (char*)buffer.get();
	return (short*)&pt[offsetOfType(i) + 2];
}

long* ActionReadData::ReadParameterJob::ldatas(short i) const
{
	char *pt = (char*)buffer.get();
	return (long*)&pt[offsetOfType(i) + 2];
}

REALPRM* ActionReadData::ReadParameterJob::rdatas(short i) const
{
	char *pt = (char*)buffer.get();
	return (REALPRM*)&pt[offsetOfType(i) + 2];
}

bool ActionReadData::ReadParameterJobWeakPtr::operator<(const ReadParameterJobWeakPtr& rhs) const {
	if ( m_job->axis != rhs.m_job->axis )
		return m_job->axis < rhs.m_job->axis;

	if ( m_job->dataType != rhs.m_job->dataType )
		return m_job->dataType < rhs.m_job->dataType;

	if ( m_job->start != rhs.m_job->start )
		return m_job->start < rhs.m_job->start;

	return m_job->end < rhs.m_job->end;
}


bool ActionReadData::ReadDiagnosisJobWeakPtr::operator<(const ReadDiagnosisJobWeakPtr& rhs) const {
	if ( m_job->axis != rhs.m_job->axis )
		return m_job->axis < rhs.m_job->axis;

	if ( m_job->dataType != rhs.m_job->dataType )
		return m_job->dataType < rhs.m_job->dataType;
	return true; //put true at the moment for testing
}
short ActionReadData::ReadDiagnosisJob::offsetOfType(short i) const
{
	char *pt = (char*)buffer.get();
	short offset = offsetof(ODBDGN,type);
	for (int idx = 0; idx < i; ++idx)
	{
		short type = *(short*)&pt[offset];
		if ((type & 0xff) == 0xff)
			offset += (4 + max_axis * sizeofDataType<REALDGN>(type >> 8));
		else
			offset += ((type >> 8) == 4 ? 12 : 8 );
	}

	return offset;
}
short ActionReadData::ReadDiagnosisJob::type(short i) const
{
	char *pt = (char*)buffer.get();
	return *(short*)&pt[offsetOfType(i)];
}
char* ActionReadData::ReadDiagnosisJob::cdatas(short i) const
{
	char *pt = (char*)buffer.get();
	return &pt[offsetOfType(i) + 2];
}

short* ActionReadData::ReadDiagnosisJob::idatas(short i) const
{
	char *pt = (char*)buffer.get();
	return (short*)&pt[offsetOfType(i) + 2];
}

long* ActionReadData::ReadDiagnosisJob::ldatas(short i) const
{
	char *pt = (char*)buffer.get();
	return (long*)&pt[offsetOfType(i) + 2];
}

REALDGN * ActionReadData::ReadDiagnosisJob::rdatas(short i) const
{
	char *pt = (char*)buffer.get();
	return (REALDGN *)&pt[offsetOfType(i) + 2];
}
}
}
