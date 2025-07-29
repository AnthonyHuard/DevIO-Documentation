//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef DevIOIEVTActionFileProtight_h
#define DevIOIEVTActionFileProtight_h

#include "DevIOIEVTAction.h"
#include "libxml/tree.h"

#include <string>

namespace DevIO { namespace IEVT {

class ActionFileProtight : public DevIOIEVTAction
{
	public:
		ActionFileProtight(const std::string& file, const std::string& equipmentAddress);
		virtual BOOL active();
		virtual VOID start( DevIOIEVTEquipment & equipment );
		virtual VOID processEvent( DevIOIEVTEquipment & equipment );

		static void renameFile(const std::string& file, const std::string& extension);

	protected:
		bool m_active;
		std::string m_file;
		std::string m_equipmentAddress;

		USHORT xmlParseProtight(DevIOIEVTEquipment & equipment, xmlNode *pXmlNode);
		USHORT xmlParseProtightTighteningResult(DevIOIEVTEquipment & equipment, xmlNode *pXmlNode);
		USHORT xmlParseProtightTighteningCycleResult(DevIOIEVTEquipment & equipment, xmlNode *pXmlNode, const std::string& machine = std::string(), const std::string& area = std::string(), const std::string& jrid = std::string(), const std::string& wo = std::string(), const std::string& sn = std::string());
		USHORT xmlParseProtightRundownResults(DevIOIEVTEquipment & equipment, xmlNode *pXmlNode, const std::string& machine, const std::string& area, const std::string& jrid, const std::string& wo, const std::string& sn, const std::string& angleTorqueResult);
		void sendDataTighteningJobResults(const std::string& jobName, xmlChar* propFinished, xmlChar* propTighteningResultFileName, xmlChar* propTimeStampStart, xmlChar* propTimeStampStop);

		USHORT xmlParseProtight2(DevIOIEVTEquipment & equipment, xmlNode *pXmlNode, const std::string& machine, const std::string& area);
		USHORT xmlParseProtight2TighteningCycleResult(DevIOIEVTEquipment & equipment, xmlNode *pXmlNode);
		void sendDataTighteningJobResults2(const std::string& machine, const std::string& area, const std::string& jrid, const std::string& wo, const std::string& sn, const std::string& datetimeStart, const std::string& datetimeStop, const std::string& finished);


		VOID convertTimestamp( const char* horo, DevIOTime& time);
		void renameFile(const std::string& extension) { renameFile( m_file, extension); }


		int m_localTimeOffsetSeconds;
};

}}

#endif