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

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "ActionReadPlanning.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"


#define S500_XML_TIME_ZONE_NODE_PLANNINGS					"Plannings"

#define S500_XML_TIME_ZONE_NODE_WEEKLY_PERIOD				"PeriodeHebdomadaire"
#define S500_XML_TIME_ZONE_ATTRIBUT_NUMBER					"n"

#define S500_XML_TIME_ZONE_NODE_DAY							"Jour"
#define S500_XML_TIME_ZONE_ATTRIBUT_NAME					"nom"
#define S500_XML_TIME_ZONE_VALUE_MONDAY						"Lundi"
#define S500_XML_TIME_ZONE_VALUE_TUESDAY					"Mardi"
#define S500_XML_TIME_ZONE_VALUE_WEDNESDAY					"Mercredi"
#define S500_XML_TIME_ZONE_VALUE_THURSDAY					"Jeudi"
#define S500_XML_TIME_ZONE_VALUE_FRIDAY						"Vendredi"
#define S500_XML_TIME_ZONE_VALUE_SATURDAY					"Samedi"
#define S500_XML_TIME_ZONE_VALUE_SUNDAY						"Dimanche"

#define S500_XML_TIME_ZONE_NODE_TIME_TIME_RANGE				"Plage"
#define S500_XML_TIME_ZONE_ATTRIBUT_START					"debut"
#define S500_XML_TIME_ZONE_ATTRIBUT_STOP					"fin"

#define S500_XML_TIME_ZONE_NODE_UNIVERSAL_PERIOD			"PeriodeUniverselle"

#define S500_XML_TIME_ZONE_NODE_DEROGATION					"Derogation"
#define S500_XML_TIME_ZONE_ATTRIBUT_NORMAL					"normal"
#define S500_XML_TIME_ZONE_ATTRIBUT_REPLACEMENT				"remplacement"
#define S500_XML_TIME_ZONE_ATTRIBUT_UNIVERSAL				"universelle"


namespace DevIO { namespace LacbusIE {

xmlNodePtr getChildElement(xmlNodePtr node, const char * name)
{
   DevIO::kit::XmlString searchedName = DevIO::kit::isolat1ToUTF8(name);
   xmlNodePtr childNode = node->children;
   while ( childNode && (childNode->type != XML_ELEMENT_NODE || childNode->name != searchedName) )
      {
      childNode = childNode->next;
      }
   return childNode;
}

xmlNodePtr addChildElement(xmlNodePtr node, const char * name)
{
	return xmlNewChild(node, 0, DevIO::kit::isolat1ToUTF8(name).c_str(), 0);
}

enum AttributePresence { Mandatory, Optional };

USHORT getAttribute(xmlNodePtr node, const char * name, PSTR result, size_t size, AttributePresence presence = Optional)
{
	const xmlChar * value = xmlGetProp( node, DevIO::kit::isolat1ToUTF8(name).c_str() );
	if ( !value )
	{
		if ( presence == Mandatory )
		{
			return DEVIO_NO_OK;
		}
		else
		{
			result[0] = '\0';
			return DEVIO_OK;
		}
	}

	int outlen = size - 1;
	int inlen = strlen( reinterpret_cast<const char *>(value) );

	int ret = UTF8Toisolat1( reinterpret_cast<xmlChar *>(result), &outlen, value, &inlen );
	xmlFree((void*)value);

	if ( ret < 0 )
		return DEVIO_NO_OK;

	return DEVIO_OK;
}

USHORT getAttribute(xmlNodePtr node, const char * name, USHORT & result, AttributePresence presence = Optional, USHORT valinit = 0)
{
	const xmlChar * value = xmlGetProp( node, DevIO::kit::isolat1ToUTF8(name).c_str() );
	if ( !value )
	{
		if ( presence == Mandatory )
		{
			return DEVIO_NO_OK;
		}
		else
		{
			result = valinit;
			return DEVIO_OK;
		}
	}

	std::istringstream iss( (PCSTR)value );
	iss >> result;
	if ( !iss )
	{
		xmlFree((void*)value);
		return DEVIO_NO_OK;
	}
	xmlFree((void*)value);
	return DEVIO_OK;
}

#define GET_STRING_ATTRIBUTE(element, name, result, presence) \
	{ \
	USHORT usErreur = getAttribute(element, name, result, sizeof(result), presence); \
	if ( usErreur != DEVIO_OK ) return usErreur; \
	}

#define GET_INTEGER_ATTRIBUTE(element, name, result, presence) \
	{ \
	USHORT usErreur = getAttribute(element, name, result, presence); \
	if ( usErreur != DEVIO_OK ) return usErreur; \
	}

#define GET_INTEGER_ATTRIBUTE_2(element, name, result, presence, valinit) \
	{ \
	USHORT usErreur = getAttribute(element, name, result, presence, valinit); \
	if ( usErreur != DEVIO_OK ) return usErreur; \
	}

void setAttribute(xmlNodePtr node, const char * name, const char * value)
{
	if ( value[0] )
	{
		xmlNewProp( node, DevIO::kit::isolat1ToUTF8(name).c_str(), DevIO::kit::isolat1ToUTF8(value).c_str() );
	}
}

void setAttribute(xmlNodePtr node, const char * name, USHORT value)
{
	std::ostringstream oss;
	oss << value;

	xmlNewProp( node, DevIO::kit::isolat1ToUTF8(name).c_str(), DevIO::kit::isolat1ToUTF8( oss.str() ).c_str() );
}

#define ALLOC_S500_PH_STRUCT(type) \
	P##type pType = 0 ; \
	pType = reinterpret_cast<P##type>( new type ) ; \
	if ( pType ) memset( pType, 0, sizeof(type) ); \
	return pType;

PS500_TIME_ZONE_PLANNINGS S500AllocPlannings()
{
	ALLOC_S500_PH_STRUCT(S500_TIME_ZONE_PLANNINGS)
}
PS500_TIME_ZONE_WEEKLY_PERIOD S500AllocWeeklyPeriod()
{
	ALLOC_S500_PH_STRUCT(S500_TIME_ZONE_WEEKLY_PERIOD)
}
PS500_TIME_ZONE_DAY	S500AllocDay()
{
	ALLOC_S500_PH_STRUCT(S500_TIME_ZONE_DAY)
}
PS500_TIME_ZONE_TIME_RANGE S500AllocTimeRange()
{
	ALLOC_S500_PH_STRUCT(S500_TIME_ZONE_TIME_RANGE)
}
PS500_TIME_ZONE_UNIVERSAL_PERIOD S500AllocUniversalPeriod()
{
	ALLOC_S500_PH_STRUCT(S500_TIME_ZONE_UNIVERSAL_PERIOD)
}
PS500_TIME_ZONE_DEROGATION S500AllocDerogation()
{
	ALLOC_S500_PH_STRUCT(S500_TIME_ZONE_DEROGATION)
}

#define ADD_STRUCT(pOwner, addedType) \
	++pOwner->usNb##addedType##s; \
	if ( pOwner->pFirst##addedType ) \
	{ \
		pOwner->pLast##addedType->pNext##addedType = p##addedType; \
		pOwner->pLast##addedType = p##addedType; \
	} \
	else \
	{ \
		pOwner->pFirst##addedType = pOwner->pLast##addedType = p##addedType; \
	} \
	p##addedType->pNext##addedType = 0;

VOID S500AddWeeklyPeriod(PS500_TIME_ZONE_PLANNINGS pPlannings, PS500_TIME_ZONE_WEEKLY_PERIOD pWeeklyPeriod)
{
	ADD_STRUCT(pPlannings, WeeklyPeriod)
}
VOID S500AddUniversalPeriod(PS500_TIME_ZONE_PLANNINGS pPlannings, PS500_TIME_ZONE_UNIVERSAL_PERIOD pUniversalPeriod)
{
	ADD_STRUCT(pPlannings, UniversalPeriod)
}
VOID S500AddDerogation(PS500_TIME_ZONE_PLANNINGS pPlannings, PS500_TIME_ZONE_DEROGATION pDerogation)
{
	ADD_STRUCT(pPlannings, Derogation)
}
VOID S500AddWeeklyPeriodDay(PS500_TIME_ZONE_WEEKLY_PERIOD pWeeklyPeriod, PS500_TIME_ZONE_DAY pDay)
{
	ADD_STRUCT(pWeeklyPeriod, Day)
}
VOID S500AddDayTimeRange(PS500_TIME_ZONE_DAY pDay, PS500_TIME_ZONE_TIME_RANGE pTimeRange)
{
	ADD_STRUCT(pDay, TimeRange)
}

USHORT readTwoUshort(PUSHORT pus1, PUSHORT pus2, std::string input, char sep)
{
	if(!input.length())
		return DEVIO_BAD_PARAMETERS;
	size_t found;
	found=input.find(sep);
	if(found==std::string::npos) 
		return DEVIO_BAD_PARAMETERS;
	if((found+1) >= input.length())
		return DEVIO_BAD_PARAMETERS;

	std::string str1,str2;
	str2 = input.substr(found+1);
	str1 = input.erase(found);
	if(!str1.length() || !str2.length())
		return DEVIO_BAD_PARAMETERS;

	std::stringstream stream1,stream2;
	stream1 << str1;
	stream1 >> *pus1;
	stream2 << str2;
	stream2 >> *pus2;

	return DEVIO_OK;
}

USHORT readTime(PUSHORT pusHour, PUSHORT pusMinute, std::string time)
{
	return readTwoUshort(pusHour,pusMinute,time,':');
}

USHORT readDate(PUSHORT pusDay, PUSHORT pusMonth, std::string date)
{
	return readTwoUshort(pusDay,pusMonth,date,'/');
}

USHORT readDateTime(PUSHORT pusDay, PUSHORT pusMonth,PUSHORT pusHour,PUSHORT pusMinute, std::string datetime)
{
	if(!datetime.length())
		return DEVIO_BAD_PARAMETERS;

	size_t found;
	found=datetime.find(' ');
	if(found==std::string::npos) 
		return DEVIO_BAD_PARAMETERS;
	if((found+1) >= datetime.length())
		return DEVIO_BAD_PARAMETERS;

	std::string str1,str2;
	str2 = datetime.substr(found+1);
	str1 = datetime.erase(found);
	if(!str1.length() || !str2.length())
		return DEVIO_BAD_PARAMETERS;

	if(readDate(pusDay,pusMonth,str1))
		return DEVIO_BAD_PARAMETERS;
	return readTime(pusHour,pusMinute,str2);

}

USHORT readTimeRangeElement(xmlNodePtr instantElement, PS500_TIME_ZONE_TIME_RANGE pTimeRange)
{
	
	GET_INTEGER_ATTRIBUTE(instantElement, S500_XML_TIME_ZONE_ATTRIBUT_NUMBER, pTimeRange->usNumber, Mandatory);
	
	CHAR achStartHour[DEVIO_LEN_ADDRESS + 1];
	memset(achStartHour,0,DEVIO_LEN_ADDRESS + 1); 
	GET_STRING_ATTRIBUTE(instantElement, S500_XML_TIME_ZONE_ATTRIBUT_START, achStartHour, Mandatory);
	if(readTime(&(pTimeRange->usStartHour),&(pTimeRange->usStartMinute),std::string(achStartHour)))
		return DEVIO_BAD_PARAMETERS;
	
	CHAR achStopHour[DEVIO_LEN_ADDRESS + 1];
	memset(achStopHour,0,DEVIO_LEN_ADDRESS + 1);
	GET_STRING_ATTRIBUTE(instantElement, S500_XML_TIME_ZONE_ATTRIBUT_STOP, achStopHour, Mandatory);
	if(readTime(&(pTimeRange->usStopHour),&(pTimeRange->usStopMinute),std::string(achStopHour)))
		return DEVIO_BAD_PARAMETERS;
	
	return DEVIO_OK;
}

USHORT readDayElement(xmlNodePtr dayElement, PS500_TIME_ZONE_DAY pDay)
{
	CHAR achIdDay[DEVIO_LEN_OBJECT_NAME];
	memset(achIdDay, 0, DEVIO_LEN_OBJECT_NAME);

	GET_STRING_ATTRIBUTE(dayElement, S500_XML_TIME_ZONE_ATTRIBUT_NAME, achIdDay, Mandatory);

	std::string idDay = achIdDay;

	if ( idDay == S500_XML_TIME_ZONE_VALUE_SUNDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SUNDAY;
	}
	else if ( idDay == S500_XML_TIME_ZONE_VALUE_MONDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_MONDAY;
	}
	else if ( idDay == S500_XML_TIME_ZONE_VALUE_TUESDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_TUESDAY;
	}
	else if ( idDay == S500_XML_TIME_ZONE_VALUE_WEDNESDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY;
	}
	else if ( idDay == S500_XML_TIME_ZONE_VALUE_THURSDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_THURSDAY;
	}
	else if ( idDay == S500_XML_TIME_ZONE_VALUE_FRIDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_FRIDAY;
	}
	else if ( idDay == S500_XML_TIME_ZONE_VALUE_SATURDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SATURDAY;
	}
	else
	{
		return DEVIO_NO_OK;
	}

	const DevIO::kit::XmlString timePeriodElementName = DevIO::kit::isolat1ToUTF8(S500_XML_TIME_ZONE_NODE_TIME_TIME_RANGE);

	xmlNodePtr childNode = dayElement->children;
	while ( childNode )
	{
		if ( childNode->type == XML_ELEMENT_NODE && childNode->name == timePeriodElementName )
		{
			PS500_TIME_ZONE_TIME_RANGE pTimeRange = S500AllocTimeRange();
			if ( !pTimeRange )
				return DEVIO_SYSTEM_ERROR;

			S500AddDayTimeRange(pDay, pTimeRange);

			USHORT usErreur = readTimeRangeElement(childNode, pTimeRange);
			if ( usErreur != DEVIO_OK )
				return usErreur;
		}
		childNode = childNode->next;
	}
	return DEVIO_OK;
}

USHORT readWeeklyPeriodElement(xmlNodePtr weeklyPeriodElement, PS500_TIME_ZONE_WEEKLY_PERIOD pWeeklyPeriod)
{
	// Lire les attributs
	GET_INTEGER_ATTRIBUTE(weeklyPeriodElement, S500_XML_TIME_ZONE_ATTRIBUT_NUMBER, pWeeklyPeriod->usNumber, Mandatory)
	
	const DevIO::kit::XmlString dayElementName = DevIO::kit::isolat1ToUTF8(S500_XML_TIME_ZONE_NODE_DAY);

	xmlNodePtr childNode = weeklyPeriodElement->children;
	while ( childNode )
	{
		if ( childNode->type == XML_ELEMENT_NODE && childNode->name == dayElementName )
		{
			PS500_TIME_ZONE_DAY pDay = S500AllocDay();
			if ( !pDay )
				return DEVIO_SYSTEM_ERROR;

			S500AddWeeklyPeriodDay(pWeeklyPeriod, pDay);

			USHORT usErreur = readDayElement(childNode, pDay);
			if ( usErreur != DEVIO_OK )
				return usErreur;
		}

		childNode = childNode->next;
	}
	return DEVIO_OK;
}

USHORT readUniversalPeriodElement(xmlNodePtr UniversalPeriodElement, PS500_TIME_ZONE_UNIVERSAL_PERIOD pUniversalPeriod)
{
	// Lire les attributs
	GET_INTEGER_ATTRIBUTE(UniversalPeriodElement, S500_XML_TIME_ZONE_ATTRIBUT_NUMBER, pUniversalPeriod->usNumber, Mandatory)
	CHAR achStart[DEVIO_LEN_ADDRESS + 1];
	memset(achStart,0,DEVIO_LEN_ADDRESS + 1); 
	GET_STRING_ATTRIBUTE(UniversalPeriodElement, S500_XML_TIME_ZONE_ATTRIBUT_START, achStart, Mandatory);
	if(readDateTime(&(pUniversalPeriod->usStartDay),
					&(pUniversalPeriod->usStartMonth),
					&(pUniversalPeriod->usStartHour),
					&(pUniversalPeriod->usStartMinute),
					std::string(achStart)))
		return DEVIO_BAD_PARAMETERS;

	CHAR achStop[DEVIO_LEN_ADDRESS + 1];
	memset(achStop,0,DEVIO_LEN_ADDRESS + 1); 
	GET_STRING_ATTRIBUTE(UniversalPeriodElement, S500_XML_TIME_ZONE_ATTRIBUT_STOP, achStop, Mandatory);
	return readDateTime(&(pUniversalPeriod->usStopDay),
					&(pUniversalPeriod->usStopMonth),
					&(pUniversalPeriod->usStopHour),
					&(pUniversalPeriod->usStopMinute),
					std::string(achStop));
		
}

USHORT readDerogationElement(xmlNodePtr DerogationElement, PS500_TIME_ZONE_DEROGATION pDerogation)
{
	// Lire les attributs
	GET_INTEGER_ATTRIBUTE(DerogationElement, S500_XML_TIME_ZONE_ATTRIBUT_NUMBER, pDerogation->usNumber, Mandatory);
	GET_INTEGER_ATTRIBUTE(DerogationElement, S500_XML_TIME_ZONE_ATTRIBUT_NORMAL, pDerogation->usNormal, Mandatory);
	GET_INTEGER_ATTRIBUTE(DerogationElement, S500_XML_TIME_ZONE_ATTRIBUT_UNIVERSAL, pDerogation->usUniversal, Mandatory);
	CHAR achReplacement[DEVIO_LEN_ADDRESS + 1];
	memset(achReplacement,0,DEVIO_LEN_ADDRESS + 1); 
	GET_STRING_ATTRIBUTE(DerogationElement, S500_XML_TIME_ZONE_ATTRIBUT_REPLACEMENT, achReplacement, Mandatory);
	std::string Replacement = std::string(achReplacement);
	if(Replacement == "jamais")
		pDerogation->usReplacement = 65535;
	else if(Replacement == "toujours")
		pDerogation->usReplacement = 0;
	else
	{
		std::stringstream stream;
		stream << Replacement;
		stream >> pDerogation->usReplacement;
	}
	return DEVIO_OK;
}

USHORT ReadPhV2(xmlNodePtr rootElement, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder)
{
	PS500_TIME_ZONE_PLANNINGS pPlannings = (PS500_TIME_ZONE_PLANNINGS) pFileOrder->pPlanningsV2;

	pPlannings = S500AllocPlannings();
	if ( !pPlannings )
		return DEVIO_SYSTEM_ERROR;
	pFileOrder->pPlanningsV2 = pPlannings;

	xmlNodePtr planningsElement = getChildElement(rootElement, S500_XML_TIME_ZONE_NODE_PLANNINGS);
	if ( !planningsElement )
		return DEVIO_BAD_PARAMETERS;

	const DevIO::kit::XmlString WeeklyPeriodElementName = DevIO::kit::isolat1ToUTF8(S500_XML_TIME_ZONE_NODE_WEEKLY_PERIOD);
	const DevIO::kit::XmlString UniversalPeriodElementName = DevIO::kit::isolat1ToUTF8(S500_XML_TIME_ZONE_NODE_UNIVERSAL_PERIOD);
	const DevIO::kit::XmlString DerogationElementName = DevIO::kit::isolat1ToUTF8(S500_XML_TIME_ZONE_NODE_DEROGATION);

	
	xmlNodePtr childNode = planningsElement->children;
	while ( childNode )
	{
		if ( childNode->type == XML_ELEMENT_NODE)
		{
			if(childNode->name == WeeklyPeriodElementName )
			{
				PS500_TIME_ZONE_WEEKLY_PERIOD pWeeklyPeriod = S500AllocWeeklyPeriod();
				if ( !pWeeklyPeriod )
					return DEVIO_SYSTEM_ERROR;

				S500AddWeeklyPeriod(pPlannings, pWeeklyPeriod);

				USHORT usErreur = readWeeklyPeriodElement(childNode, pWeeklyPeriod);
				if ( usErreur != DEVIO_OK )
					return usErreur;
			}
			else if(childNode->name == UniversalPeriodElementName )
			{
				PS500_TIME_ZONE_UNIVERSAL_PERIOD pUniversalPeriod = S500AllocUniversalPeriod();
				if ( !pUniversalPeriod )
					return DEVIO_SYSTEM_ERROR;

				S500AddUniversalPeriod(pPlannings, pUniversalPeriod);

				USHORT usErreur = readUniversalPeriodElement(childNode, pUniversalPeriod);
				if ( usErreur != DEVIO_OK )
					return usErreur;
			}
			else if(childNode->name == DerogationElementName )
			{
				PS500_TIME_ZONE_DEROGATION pDerogation = S500AllocDerogation();
				if ( !pDerogation )
					return DEVIO_SYSTEM_ERROR;

				S500AddDerogation(pPlannings, pDerogation);

				USHORT usErreur = readDerogationElement(childNode, pDerogation);
				if ( usErreur != DEVIO_OK )
					return usErreur;
			}
		}

		childNode = childNode->next;
	}
	return DEVIO_OK;
}

void writeTimeRangeElement(xmlNodePtr TimeRangeElement, PS500_TIME_ZONE_TIME_RANGE pTimeRange)
{
	setAttribute(TimeRangeElement, S500_XML_TIME_ZONE_ATTRIBUT_NUMBER, pTimeRange->usNumber);

	std::stringstream debut;
	debut << std::setfill('0')
		  << std::setw(2) << pTimeRange->usStartHour << std::string(":") << std::setw(2) << pTimeRange->usStartMinute;
	setAttribute(TimeRangeElement, S500_XML_TIME_ZONE_ATTRIBUT_START,debut.str().c_str());

	std::stringstream fin;
	fin << std::setfill('0')
		<< std::setw(2) << pTimeRange->usStopHour << std::string(":") << std::setw(2) << pTimeRange->usStopMinute;
	setAttribute(TimeRangeElement, S500_XML_TIME_ZONE_ATTRIBUT_STOP,fin.str().c_str());

}

void writeDayElement(xmlNodePtr dayElement, PS500_TIME_ZONE_DAY pDay)
{
	std::string idDay;

	switch ( pDay->eIDDay )
	{
		case DEVIO_TIME_ZONE_ID_DAY_SUNDAY: idDay = S500_XML_TIME_ZONE_VALUE_SUNDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_MONDAY: idDay = S500_XML_TIME_ZONE_VALUE_MONDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_TUESDAY: idDay = S500_XML_TIME_ZONE_VALUE_TUESDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY: idDay = S500_XML_TIME_ZONE_VALUE_WEDNESDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_THURSDAY: idDay = S500_XML_TIME_ZONE_VALUE_THURSDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_FRIDAY: idDay = S500_XML_TIME_ZONE_VALUE_FRIDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_SATURDAY: idDay = S500_XML_TIME_ZONE_VALUE_SATURDAY; break;
	}

	setAttribute( dayElement, S500_XML_TIME_ZONE_ATTRIBUT_NAME, idDay.c_str() );

	PS500_TIME_ZONE_TIME_RANGE pTimeRange = pDay->pFirstTimeRange;
	while ( pTimeRange )
	{
		xmlNodePtr TimeRangeElement = addChildElement(dayElement, S500_XML_TIME_ZONE_NODE_TIME_TIME_RANGE);
		writeTimeRangeElement(TimeRangeElement, pTimeRange);
		pTimeRange = pTimeRange->pNextTimeRange;
	}
}

void writeWeeklyPeriodElement(xmlNodePtr WeeklyPeriodElement, PS500_TIME_ZONE_WEEKLY_PERIOD pWeeklyPeriod)
{
	// Ecrire les attributs
	setAttribute(WeeklyPeriodElement, S500_XML_TIME_ZONE_ATTRIBUT_NUMBER, pWeeklyPeriod->usNumber);

	PS500_TIME_ZONE_DAY pDay = pWeeklyPeriod->pFirstDay;
	while ( pDay )
	{
		xmlNodePtr dayElement = addChildElement(WeeklyPeriodElement, S500_XML_TIME_ZONE_NODE_DAY);
		writeDayElement(dayElement, pDay);
		pDay = pDay->pNextDay;
	}
}

void writeUniversalPeriodElement(xmlNodePtr UniversalPeriodElement, PS500_TIME_ZONE_UNIVERSAL_PERIOD pUniversalPeriod)
{
	// Ecrire les attributs
	setAttribute(UniversalPeriodElement, S500_XML_TIME_ZONE_ATTRIBUT_NUMBER, pUniversalPeriod->usNumber);

	std::stringstream debut;
	debut << std::setfill('0') 
		  << std::setw(2) << pUniversalPeriod->usStartDay << std::string("/") << std::setw(2) << pUniversalPeriod->usStartMonth
		  << std::string(" ") 
		  << std::setw(2) << pUniversalPeriod->usStartHour << std::string(":") << std::setw(2) << pUniversalPeriod->usStartMinute;
	setAttribute(UniversalPeriodElement, S500_XML_TIME_ZONE_ATTRIBUT_START,debut.str().c_str());

	std::stringstream fin;
	fin << std::setfill('0') 
		  << std::setw(2) << pUniversalPeriod->usStopDay << std::string("/") << std::setw(2) << pUniversalPeriod->usStopMonth
		  << std::string(" ") 
		  << std::setw(2) << pUniversalPeriod->usStopHour << std::string(":") << std::setw(2) << pUniversalPeriod->usStopMinute;
	setAttribute(UniversalPeriodElement, S500_XML_TIME_ZONE_ATTRIBUT_STOP,fin.str().c_str());

}

void writeDerogationElement(xmlNodePtr DerogationElement, PS500_TIME_ZONE_DEROGATION pDerogation)
{
	// Ecrire les attributs
	setAttribute(DerogationElement, S500_XML_TIME_ZONE_ATTRIBUT_NUMBER, pDerogation->usNumber);
	setAttribute(DerogationElement, S500_XML_TIME_ZONE_ATTRIBUT_NORMAL, pDerogation->usNormal);
	if(pDerogation->usReplacement == 65535)
		setAttribute(DerogationElement, S500_XML_TIME_ZONE_ATTRIBUT_REPLACEMENT, std::string("jamais").c_str());
	else if(pDerogation->usReplacement == 0)
		setAttribute(DerogationElement, S500_XML_TIME_ZONE_ATTRIBUT_REPLACEMENT, std::string("toujours").c_str());
	else
		setAttribute(DerogationElement, S500_XML_TIME_ZONE_ATTRIBUT_REPLACEMENT, pDerogation->usReplacement);
	setAttribute(DerogationElement, S500_XML_TIME_ZONE_ATTRIBUT_UNIVERSAL, pDerogation->usUniversal);
}

void WritePhV2(xmlNodePtr rootElement, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder)
{
	xmlNodePtr planningsElement = addChildElement(rootElement, S500_XML_TIME_ZONE_NODE_PLANNINGS);
	
	PS500_TIME_ZONE_PLANNINGS pPlannings = (PS500_TIME_ZONE_PLANNINGS) pFileOrder->pPlanningsV2;
	PS500_TIME_ZONE_WEEKLY_PERIOD pWeeklyPeriod = pPlannings->pFirstWeeklyPeriod;
	while ( pWeeklyPeriod )
	{
		xmlNodePtr WeeklyPeriodElement = addChildElement(planningsElement, S500_XML_TIME_ZONE_NODE_WEEKLY_PERIOD);
		writeWeeklyPeriodElement(WeeklyPeriodElement, pWeeklyPeriod);
		pWeeklyPeriod = pWeeklyPeriod->pNextWeeklyPeriod;
	}
	PS500_TIME_ZONE_UNIVERSAL_PERIOD pUniversalPeriod = pPlannings->pFirstUniversalPeriod;
	while ( pUniversalPeriod )
	{
		xmlNodePtr UniversalPeriodElement = addChildElement(planningsElement, S500_XML_TIME_ZONE_NODE_UNIVERSAL_PERIOD);
		writeUniversalPeriodElement(UniversalPeriodElement, pUniversalPeriod);
		pUniversalPeriod = pUniversalPeriod->pNextUniversalPeriod;
	}
	PS500_TIME_ZONE_DEROGATION pDerogation = pPlannings->pFirstDerogation;
	while ( pDerogation )
	{
		xmlNodePtr DerogationElement = addChildElement(planningsElement, S500_XML_TIME_ZONE_NODE_DEROGATION);
		writeDerogationElement(DerogationElement, pDerogation);
		pDerogation = pDerogation->pNextDerogation;
	}

}

VOID S500FreeDay(PS500_TIME_ZONE_DAY pDay)
{
	PS500_TIME_ZONE_TIME_RANGE pTimeRange = pDay->pFirstTimeRange;
	while ( pTimeRange )
	{
		PS500_TIME_ZONE_TIME_RANGE pNextTimeRange = pTimeRange->pNextTimeRange;
		delete pTimeRange;
		pTimeRange = pNextTimeRange;
	}
	delete pDay;
}

VOID S500FreeWeeklyPeriod(PS500_TIME_ZONE_WEEKLY_PERIOD pWeeklyPeriod)
{
	PS500_TIME_ZONE_DAY pDay = pWeeklyPeriod->pFirstDay;
	while ( pDay )
	{
		PS500_TIME_ZONE_DAY pNextDay = pDay->pNextDay;
		S500FreeDay(pDay);
		pDay = pNextDay;
	}
	delete pWeeklyPeriod;
}

USHORT freePhV2(PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder)
{
	PS500_TIME_ZONE_PLANNINGS pPlannings = (PS500_TIME_ZONE_PLANNINGS) pFileOrder->pPlanningsV2;
	if(!pPlannings)
		return DEVIO_NO_OK;
	PS500_TIME_ZONE_WEEKLY_PERIOD pWeeklyPeriod = pPlannings->pFirstWeeklyPeriod;
	while ( pWeeklyPeriod )
	{
		PS500_TIME_ZONE_WEEKLY_PERIOD pNextWeeklyPeriod = pWeeklyPeriod->pNextWeeklyPeriod;
		S500FreeWeeklyPeriod(pWeeklyPeriod);
		pWeeklyPeriod = pNextWeeklyPeriod;
	}
	PS500_TIME_ZONE_UNIVERSAL_PERIOD pUniversalPeriod = pPlannings->pFirstUniversalPeriod;
	while ( pUniversalPeriod )
	{
		PS500_TIME_ZONE_UNIVERSAL_PERIOD pNextUniversalPeriod = pUniversalPeriod->pNextUniversalPeriod;
		delete pUniversalPeriod;
		pUniversalPeriod = pNextUniversalPeriod;
	}
	PS500_TIME_ZONE_DEROGATION pDerogation = pPlannings->pFirstDerogation;
	while ( pDerogation )
	{
		PS500_TIME_ZONE_DEROGATION pNextDerogation = pDerogation->pNextDerogation;
		delete pDerogation;
		pDerogation = pNextDerogation;
	}

	delete pPlannings;
	
	return DEVIO_OK;
}

}}