//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifndef _IESMS_ActionSendSms_h
#define _IESMS_ActionSendSms_h

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "EventTimerEquipment.h"



namespace DevIO { namespace IESMS
{
	class ActionSendSms : public Action
	{
		public:
			ActionSendSms(Equipment & equipment, std::string &sms);

		protected:
			virtual std::string traceName() const;
			Action::Result processEvent(const EventTimerEquipment & event);
			Action::Result processEvent(const EventChannel & event);


			virtual void clean();
			virtual Result start();
			void decodeSms( unsigned short const constructeur, PduIterator &pduTmp, std::string callAdr);
			bool rechercheNextSms(std::map<std::string, waitSMS> &waitSmsMap, USHORT kind);
			void decodeSmsAndWaitNext(waitSMS &waitSms, PduIterator &pdu);
			void saveSmsForWaiting(waitSMS &waitSms);
			void saveSms(infosSMS &infos, std::string const &pdu, std::string callAdr, unsigned short const &m_numSite, 
						unsigned short const &m_numSms, time_t const &m_timeNow);


		private:
			std::string m_smsPdu;
			std::string m_smsHex;
			void getConstructeur(const std::string &strPdu);
			unsigned short m_constructeur;
			unsigned short m_numSms;
			unsigned short m_numSite;
			time_t m_timeNow;
	};

} }

#endif 
