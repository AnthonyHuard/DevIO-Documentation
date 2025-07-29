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
#ifndef _S7_S7Client_h
#define _S7_S7Client_h

namespace DevIO { namespace S7IE
{
	struct S7Exception : public std::exception
	{
		std::string ExpMsg;
		S7Exception(std::string ErrMsg) : ExpMsg(ErrMsg) {}
		~S7Exception() throw () {} 
		const char* what() const throw() { return ExpMsg.c_str(); }
	};

	class S7Client
	{
		public:
			std::string CliErrorText(int Error);
			USHORT resultCodeToDevIO(uint32_t resultCode);
			bool PLCStatus(S7Object Client) const;
			bool IsConnected(S7Object Client) const;
			std::string IntToString (size_t number);
			std::string AreaIntToString (int Areanumber);
			std::string WLIntToString (int WLnumber);
	};
}}
#endif // s7Client_h