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

#ifndef _opcclient_eventEventUnsollicitedDatadata_h
#define _opcclient_eventEventUnsollicitedDatadata_h

#include "EventReadWriteData.h"
#include "DevIOKit.h"
#include "DevIoKitAutoRequest.h"
#include "OverLoad.h"

namespace DevIO { namespace IEOpcClient
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de lecture/écriture de données
	class EventUnsollicitedRead : public Event,
									public ItemInfos
	{
		public:
			EventUnsollicitedRead(const ItemInfos& item);
			void sendElementArray(DEVIO_SRV_OBJECT& object, int index, const std::string &dataAddress, USHORT devioTypeIO);
			VOID setPvData(DEVIO_SRV_OBJECT& object, PCHAR data);

		protected:
			virtual void clean();
			virtual void process();

		private:
	};

} }

#endif
