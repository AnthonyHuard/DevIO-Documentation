//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef ActionHistorical_h
#define ActionHistorical_h

#include "DevIoKitAutoRequest.h"
#include "Action.h"

namespace DevIO { namespace IESQL {

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture d'historique
class ActionHistorical : public Action
{
	public:
		ActionHistorical(Equipment & equipment,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest );
		~ActionHistorical();
		virtual std::string traceName() const;
		virtual VOID clean();
		virtual Result start();
	
	protected:
		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;

	private:
		VOID setState( USHORT usState );
		USHORT m_numberOfHistoricalRecord;
		HANDLE m_historicalHandle;
		bool m_udcnxHistorical;
		typedef std::map<std::string, std::pair<int,std::string> > MapAddressHisto;
		MapAddressHisto m_addressHisto;

		USHORT proceedHisto(const std::string& formatCmd,const std::string& idName,const std::string& mode);
		VOID proceedHoro( std::string horo, time_t &ulTime );
		string proceedHoroSecondToDate(ULONG horo);
		string proceedHoroDevioToSQLDate(const std::string& date);
		string getCmd(const string& mode,const std::string& tableName, const string& id);

		bool convertToDate(const std::string& date,std::string& convertDate);
		std::string sDate(struct tm *ltm);

		bool m_localTime;

	
};
}}

#endif // ActionHistorical_h