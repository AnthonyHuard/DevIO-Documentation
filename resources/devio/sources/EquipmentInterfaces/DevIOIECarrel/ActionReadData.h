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

#ifndef _carelie_ActionReadData_h_
#define _carelie_ActionReadData_h_

#include "ActionReadWriteData.h"
#include "ActionHttp.h"

namespace DevIO { namespace CarelIE
{
	class ActionReadStatistics;
	

	class ActionReadData : public ActionReadWriteData
	{
		public:
			//parametersList
			struct Variable
			{
				std::string name;
				std::string value;
				std::string type;
				std::string idvar;
				std::string islogic;
				std::string readwrite;
				std::string minvalue;
				std::string maxvalue;
				std::string shortdescr;
				std::string longdescr;
			};
			typedef std::map<std::string,Variable>::iterator iVariables;
			typedef std::pair<std::string,Variable> Variables_Pair;
			typedef std::map<std::string,Variable> Variables;
			struct ParserParameters
			{
				 std::string type;
				 std::string deviceName;
				 std::string iddevice;
				 Variables Variables;
			};

			//VL2
			struct vr
			{
				std::string uuid;
				std::string v;
			};
			typedef std::map<std::string,vr>::iterator iVrs;
			typedef std::pair<std::string,vr> Vrs_Pair;
			typedef std::map<std::string,vr> Vrs;
			struct dv
			{
				std::string did;
				std::string st;
				std::string en;
			};
			typedef std::map<std::string,dv>::iterator iDevices;
			typedef std::pair<std::string,dv> Devices_Pair;
			typedef std::map<std::string,dv> Devices;
			struct ParserVL2
			{
				std::string type;
				std::string t;
				Devices devices;
				Vrs vrs; 
			};

			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result subActionHttpParameterList(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpVL2(Result subActionResult, ActionHttp & subAction);
			virtual Result subActionReadStatisticsCompleted(Result subActionResult, ActionReadStatistics & subAction);
			bool ParametersDecoder(std::string xmldata);
			bool VL2Decoder(std::string xmldata);
			ParserParameters m_response;
			ParserVL2		 m_response2;

	};

} }

#endif
