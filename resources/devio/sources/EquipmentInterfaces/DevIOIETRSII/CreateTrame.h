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

#ifndef _trsiiie_createtrame_h_
#define _trsiiie_createtrame_h_

#include <windows.h>	      

#include "string"

using namespace std;

namespace DevIO { namespace TrsIIIE {

class CreateTrame {

	public:
		CreateTrame();

		bool constructTrame(const string &chaine, const string &fin);
		void clear();
		bool verifCheckSum(const string &req, const string &fin);
		string getTrame(){return m_trame;}
		void suppCarFin(const string &fin);

	private:	
		string m_trame;
};

} }

#endif
