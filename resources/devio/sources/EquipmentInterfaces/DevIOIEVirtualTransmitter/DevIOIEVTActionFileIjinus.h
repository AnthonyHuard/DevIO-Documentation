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

#ifndef DevIOIEVTActionFileIjinus_h
#define DevIOIEVTActionFileIjinus_h

#include "DevIOIEVTAction.h"
#include "DevIOKitAutoRequest.h"
#include "DevIOKitTrace.h"
#include "DevIOIEVT.h"
#include "DevIOIEVTEvents.h"
#include "DevIO.h"
#include "DevIOKit.h"
#include <fstream>


namespace DevIO { namespace IEVT {
//-----------------------------------------------------------------------------
/// @brief Représente une action de décodage du fichier Ijinus
class DevIOIEVTActionFileIjinus : public DevIOIEVTAction
{
	public:
		DevIOIEVTActionFileIjinus(std::string ijinusFile, std::string &equipmentAdresse);
		DevIOIEVTActionFileIjinus(std::map<std::string, std::string> query);
		virtual BOOL active();
		virtual VOID start( DevIOIEVTEquipment & equipment );
		virtual VOID processEvent( DevIOIEVTEquipment & equipment );

		std::string getPduFromeFile();
		void unsolicitedSend();
		void unsolicitedSendHistory();
		void renameFile(std::string extension);
		void trace();
		void traceVal(USHORT &devioTypeBrut, _DEVIO_VALUE &val, USHORT &valId, int numVoie);
		void unsolicitedWrite();

	private:
		BOOL						m_active;
		bool						m_http;
		HTTP_REQUEST_ID				m_requestId;
		unsigned short				m_idFile;
		unsigned long				m_nbrData;
		unsigned long				m_delai;
		unsigned long				m_nbrMaxReleve;
		unsigned long				m_nbrReleve;
		unsigned long				m_indiceReleve;
		unsigned long				m_decalageReleve;
		unsigned long				m_dateFile;
		std::string					m_ijinusFile;
		std::string					m_equipmentAdress;
		std::string					m_idPeriph;
		std::vector<USHORT>			m_idVal;
		std::vector<USHORT>			m_tailleValId;
		std::vector<USHORT>			m_nVoie;
		std::vector<ULONG>			m_timeVal;
		std::vector<USHORT>			m_devioTypeBrut;
		std::vector<USHORT>			m_devioType;
		std::vector<_DEVIO_VALUE>	m_valueBrut;
		std::vector<_DEVIO_VALUE>	m_valueCalcule;

		PduIterator pdu;
		PDEVIO_SRV_READ m_unsolicitedData;
		
		std::map<std::string, std::string> m_query;

};
}}
#endif // DevIOIEVTActionConnect_h
