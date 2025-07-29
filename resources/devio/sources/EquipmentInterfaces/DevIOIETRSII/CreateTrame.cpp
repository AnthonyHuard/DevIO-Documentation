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

#pragma warning( disable: 4275 4786 4251)

#include "CreateTrame.h"
#include "AdressTrsii.h"

#include <string>
#include <iostream>
#include <sstream>

using namespace std;

namespace DevIO { namespace TrsIIIE {

CreateTrame::CreateTrame()
	:m_trame("")
{
}

bool CreateTrame::constructTrame(const string &chaine, const string &fin)
{
	string chaine2;
	int ietx=0x03, icr=0x0D, ilf=0x0A;
	string etx, cr, lf; etx=ietx;cr=icr;lf=ilf;

	for(int i=0; i != chaine.size(); ++i)
	{
		m_trame += chaine[i];
		
		if( fin == etx )
		{
			if( etx == (chaine2=chaine[i]) )
			{
				return true;
			}
		}
		else//crlf
		{
			if( lf == (chaine2=chaine[i]) )
			{
				if( m_trame.size() > 0 )
				{
					if( cr == (chaine2=m_trame[m_trame.size()-2]) ) //crlf
					{
						return true;
					}
				}
			}
		}
	}
	return false;
}

bool CreateTrame::verifCheckSum(const string &req, const string &fin)
{
	std::ostringstream oss; 
	oss << req << "=";
	size_t s = m_trame.find(oss.str());
	if( s == std::string::npos)
	{
		s =m_trame.find(ADR_STATUT);
		if ( s == std::string::npos) {return false;}
	}

	m_trame=m_trame.substr(s);

	int icr=0x0D, ietx=0x03; string cr,etx,chaine2;
	cr=icr;etx=ietx;

	USHORT dec=0,dec1=0;
	for(size_t i=0; i < m_trame.size(); ++i)
	{
		if( cr != (chaine2=m_trame[i]) && 
			etx != (chaine2=m_trame[i]) )
		{
			dec1=(USHORT)m_trame[i];
		}
		else
		{
			dec-=dec1;//hors checksum
			break;
		}
		dec+=dec1;
	}

	BYTE by=(BYTE)((64-(dec%64))+64);
	
	if (by == 128) 
		by=64;
	
	int carFin;
	carFin = fin == etx ? 2:3;

	if (by == m_trame[m_trame.size()-carFin])
		return true;
	else
	{
		clear();
		return false;
	}
}

void CreateTrame::suppCarFin(const string &fin)
{
	int ietx=0x03, supCar;
	string etx; etx=ietx;

	supCar = fin == etx ? 2:3;
	m_trame.erase(m_trame.size()-supCar, supCar);
}

void CreateTrame::clear()
{
	m_trame="";
}

}}