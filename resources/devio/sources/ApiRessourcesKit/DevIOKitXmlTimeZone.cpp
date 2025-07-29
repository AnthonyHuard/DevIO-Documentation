/******************************************************************************/
/**																		     **/
/** NOM DU FICHIER: DevIOKitXmlTimeZone.cpp			V1.0					 **/
/**																		     **/
/**   COMMENTAIRES:														     **/
/**																		     **/
/**   Fichier du Kit de développement pour VISUAL C++ Microsoft WINDOWS		 **/
/**																		     **/
/**   Définition des données et fonctions relatives à l'intègration du       **/
/**   produit DevIO.														 **/
/**																		     **/
/**   LIBRAIRIE:															 **/
/**																			 **/
/**		WINDOWS NT:		DEVIOKIT.lib	DEVIOKIT.DLL						 **/
/**		WINDOWS NT:		DEVIOAPI.lib	DEVIOAPI.DLL						 **/
/**																		     **/
/**   REFERENCES  :														     **/
/**																		     **/
/** (c) Technilog - Gif Sur Yvette -				      2000-2003			 **/
/**--------------------------------------------------------------------------**/	
/**	Historique des évolutions de l'API :									 **/
/**--------------------------------------------------------------------------**/	
/** Propriété de TECHNILOG. Produit déposé APP								 **/
/******************************************************************************/

#define _DEVIO_KIT_


#include "DevIOKitXmlTimeZone.h"
#include <libxml\tree.h>
#include <libxml\xmlmemory.h>

#include <memory>
#include <sstream>

// XML Nodes and properties
//

#define DEVIO_XML_TIME_ZONE_NODE_PLANNINGS					"Plannings"

#define DEVIO_XML_TIME_ZONE_NODE_PLANNING					"Planning"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_PLANNING			"IDPlanning"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_OFF_PERIOD_VALUE		"OffPeriodValue"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_IN_PERIOD_VALUE		"InPeriodValue"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_UNIT					"Unit"

#define DEVIO_XML_TIME_ZONE_NODE_DAYS						"Days"

#define DEVIO_XML_TIME_ZONE_NODE_DAY						"Day"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_DAY					"IDDay"
#define DEVIO_XML_TIME_ZONE_VALUE_MONDAY					"Lundi"
#define DEVIO_XML_TIME_ZONE_VALUE_TUESDAY					"Mardi"
#define DEVIO_XML_TIME_ZONE_VALUE_WEDNESDAY					"Mercredi"
#define DEVIO_XML_TIME_ZONE_VALUE_THURSDAY					"Jeudi"
#define DEVIO_XML_TIME_ZONE_VALUE_FRIDAY					"Vendredi"
#define DEVIO_XML_TIME_ZONE_VALUE_SATURDAY					"Samedi"
#define DEVIO_XML_TIME_ZONE_VALUE_SUNDAY					"Dimanche"
#define DEVIO_XML_TIME_ZONE_VALUE_EVERYDAY					"EveryDay"

#define DEVIO_XML_TIME_ZONE_NODE_TIME_PERIOD				"TimePeriod"
#define DEVIO_XML_TIME_ZONE_NODE_ID_TIME_PERIOD				"IDTimePeriod"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTHOUR				"StartHour"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTMINUTE			"StartMinute"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPHOUR				"StopHour"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPMINUTE				"StopMinute"

#define DEVIO_XML_TIME_ZONE_NODE_EXCEPTIONS					"Exceptions"

#define DEVIO_XML_TIME_ZONE_NODE_EXCEPTION_PERIOD			"ExceptionPeriod"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_EXCEPTION_PERIOD	"IDExceptionPeriod"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTMONTH				"StartMonth"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTDAY				"StartDay"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPMONTH				"StopMonth"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPDAY				"StopDay"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_ACTIVE					"Active"

#define DEVIO_XML_TIME_ZONE_NODE_EXCEPTION_DAY				"ExceptionDay"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_EXCEPTION_DAY		"IDExceptionDay"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_MONTH					"Month"
#define DEVIO_XML_TIME_ZONE_ATTRIBUT_DAY					"Day"



class XmlDocAutoPtr
{
	public:
		explicit XmlDocAutoPtr(xmlDocPtr doc)
			: m_doc(doc) {}

		~XmlDocAutoPtr()
			{ if ( m_doc ) xmlFreeDoc(m_doc); }

		operator xmlDocPtr()
			{ return m_doc; }

	private:
		XmlDocAutoPtr(const XmlDocAutoPtr &); // copie interdite
		XmlDocAutoPtr & operator=(const XmlDocAutoPtr &); // copie interdite
		xmlDocPtr m_doc;
};

DevIO::kit::XmlString DevIO::kit::isolat1ToUTF8(const std::string & text)
{
   int textSize = text.size();
   int utf8BufferSize = textSize * 2 + 1;
   std::auto_ptr<xmlChar> utf8Buffer( new xmlChar[utf8BufferSize] );

   int utf8Size = ::isolat1ToUTF8(
      utf8Buffer.get(),
      &utf8BufferSize,
      reinterpret_cast<const xmlChar *>( text.c_str() ),
      &textSize
      );

   if ( utf8Size < 0 )
      {
      return XmlString( reinterpret_cast<const xmlChar *>(text.c_str()), textSize );
      }
   else
      {
      return XmlString( utf8Buffer.get(), utf8Size );
      }
}

std::string DevIO::kit::UTF8Toisolat1(const DevIO::kit::XmlString & text)
{
   int textSize = text.size();
   int isolat1BufferSize = textSize + 1;
   std::auto_ptr<char> isolat1Buffer( new char[isolat1BufferSize] );

   int isolat1Size = ::UTF8Toisolat1(
      reinterpret_cast<xmlChar *>( isolat1Buffer.get() ),
      &isolat1BufferSize,
      text.c_str(),
      &textSize
      );

   if ( isolat1Size < 0 )
      {
      return std::string( reinterpret_cast<const char *>(text.c_str()), textSize );
      }
   else
      {
      return std::string( isolat1Buffer.get(), isolat1Size );
      }
}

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

USHORT readTimePeriodElement(xmlNodePtr timePeriodElement, PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod)
{
	GET_STRING_ATTRIBUTE(timePeriodElement, DEVIO_XML_TIME_ZONE_NODE_ID_TIME_PERIOD, pTimePeriod->achIDTimePeriod, Optional)
	GET_STRING_ATTRIBUTE(timePeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_NAME, pTimePeriod->achName, Optional)
	GET_INTEGER_ATTRIBUTE(timePeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTHOUR, pTimePeriod->usStartHour, Mandatory)
	GET_INTEGER_ATTRIBUTE(timePeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTMINUTE, pTimePeriod->usStartMinute, Mandatory)
	GET_INTEGER_ATTRIBUTE(timePeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPHOUR, pTimePeriod->usStopHour, Mandatory)
	GET_INTEGER_ATTRIBUTE(timePeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPMINUTE, pTimePeriod->usStopMinute, Mandatory)
	GET_STRING_ATTRIBUTE(timePeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_IN_PERIOD_VALUE, pTimePeriod->achInPeriodValue, Optional)

	return DEVIO_OK;
}

void writeTimePeriodElement(xmlNodePtr timePeriodElement, PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod)
{
	setAttribute(timePeriodElement, DEVIO_XML_TIME_ZONE_NODE_ID_TIME_PERIOD, pTimePeriod->achIDTimePeriod);
	setAttribute(timePeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_NAME, pTimePeriod->achName);
	setAttribute(timePeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTHOUR, pTimePeriod->usStartHour);
	setAttribute(timePeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTMINUTE, pTimePeriod->usStartMinute);
	setAttribute(timePeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPHOUR, pTimePeriod->usStopHour);
	setAttribute(timePeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPMINUTE, pTimePeriod->usStopMinute);
	setAttribute(timePeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_IN_PERIOD_VALUE, pTimePeriod->achInPeriodValue);
}

USHORT readDayElement(xmlNodePtr dayElement, PDEVIO_TIME_ZONE_DAY pDay)
{
	CHAR achIdDay[DEVIO_LEN_OBJECT_NAME];
	memset(achIdDay, 0, DEVIO_LEN_OBJECT_NAME);

	GET_STRING_ATTRIBUTE(dayElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_DAY, achIdDay, Mandatory);

	std::string idDay = achIdDay;

	if ( idDay == DEVIO_XML_TIME_ZONE_VALUE_SUNDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SUNDAY;
	}
	else if ( idDay == DEVIO_XML_TIME_ZONE_VALUE_MONDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_MONDAY;
	}
	else if ( idDay == DEVIO_XML_TIME_ZONE_VALUE_TUESDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_TUESDAY;
	}
	else if ( idDay == DEVIO_XML_TIME_ZONE_VALUE_WEDNESDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY;
	}
	else if ( idDay == DEVIO_XML_TIME_ZONE_VALUE_THURSDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_THURSDAY;
	}
	else if ( idDay == DEVIO_XML_TIME_ZONE_VALUE_FRIDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_FRIDAY;
	}
	else if ( idDay == DEVIO_XML_TIME_ZONE_VALUE_SATURDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SATURDAY;
	}
	else if ( idDay == DEVIO_XML_TIME_ZONE_VALUE_EVERYDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;
	}
	else
	{
		return DEVIO_NO_OK;
	}

	const DevIO::kit::XmlString timePeriodElementName = DevIO::kit::isolat1ToUTF8(DEVIO_XML_TIME_ZONE_NODE_TIME_PERIOD);

	xmlNodePtr childNode = dayElement->children;
	while ( childNode )
	{
		if ( childNode->type == XML_ELEMENT_NODE && childNode->name == timePeriodElementName )
		{
			PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod = DevIOTimeZoneAllocTimePeriod();
			if ( !pTimePeriod )
				return DEVIO_SYSTEM_ERROR;

			DevIOTimeZoneAddDayTimePeriod(pDay, pTimePeriod);

			USHORT usErreur = readTimePeriodElement(childNode, pTimePeriod);
			if ( usErreur != DEVIO_OK )
				return usErreur;
		}

		childNode = childNode->next;
	}

	/*if ( pDay->usNbTimePeriods == 0 )
		return DEVIO_NO_OK;*/

	return DEVIO_OK;
}

void writeDayElement(xmlNodePtr dayElement, PDEVIO_TIME_ZONE_DAY pDay)
{
	std::string idDay;

	switch ( pDay->eIDDay )
	{
		case DEVIO_TIME_ZONE_ID_DAY_SUNDAY: idDay = DEVIO_XML_TIME_ZONE_VALUE_SUNDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_MONDAY: idDay = DEVIO_XML_TIME_ZONE_VALUE_MONDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_TUESDAY: idDay = DEVIO_XML_TIME_ZONE_VALUE_TUESDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY: idDay = DEVIO_XML_TIME_ZONE_VALUE_WEDNESDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_THURSDAY: idDay = DEVIO_XML_TIME_ZONE_VALUE_THURSDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_FRIDAY: idDay = DEVIO_XML_TIME_ZONE_VALUE_FRIDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_SATURDAY: idDay = DEVIO_XML_TIME_ZONE_VALUE_SATURDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_EVERYDAY: idDay = DEVIO_XML_TIME_ZONE_VALUE_EVERYDAY; break;
	}

	setAttribute( dayElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_DAY, idDay.c_str() );

	PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod = pDay->pFirstTimePeriod;

	while ( pTimePeriod )
	{
		xmlNodePtr timePeriodElement = addChildElement(dayElement, DEVIO_XML_TIME_ZONE_NODE_TIME_PERIOD);
		writeTimePeriodElement(timePeriodElement, pTimePeriod);

		pTimePeriod = pTimePeriod->pNextTimePeriod;
	}
}

USHORT readExceptionPeriodElement(xmlNodePtr exceptionPeriodElement, PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod)
{
	CHAR achActive[DEVIO_LEN_ADDRESS + 1];
	memset(achActive,0,DEVIO_LEN_ADDRESS + 1);
	GET_STRING_ATTRIBUTE(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_EXCEPTION_PERIOD, pExceptionPeriod->achIDExceptionPeriod, Optional)
	GET_STRING_ATTRIBUTE(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_NAME, pExceptionPeriod->achName, Optional)
	GET_INTEGER_ATTRIBUTE(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTMONTH, pExceptionPeriod->usStartMonth, Mandatory)
	GET_INTEGER_ATTRIBUTE(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTDAY, pExceptionPeriod->usStartDay, Mandatory)
	GET_INTEGER_ATTRIBUTE_2(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTHOUR, pExceptionPeriod->usStartHour, Optional,0xFFFF)
	GET_INTEGER_ATTRIBUTE_2(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTMINUTE, pExceptionPeriod->usStartMinute, Optional,0xFFFF)

	GET_INTEGER_ATTRIBUTE(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPMONTH, pExceptionPeriod->usStopMonth, Mandatory)
	GET_INTEGER_ATTRIBUTE(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPDAY, pExceptionPeriod->usStopDay, Mandatory)
	GET_INTEGER_ATTRIBUTE_2(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPHOUR, pExceptionPeriod->usStopHour, Optional,0xFFFF)
	GET_INTEGER_ATTRIBUTE_2(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPMINUTE, pExceptionPeriod->usStopMinute, Optional,0xFFFF)
	GET_STRING_ATTRIBUTE(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_ACTIVE,achActive, Optional)

	if(_stricmp(achActive, DEVIO_EXCEPTION_INACTIVE)==0)
		pExceptionPeriod->bActive = FALSE;
	else
		pExceptionPeriod->bActive = TRUE;

	const DevIO::kit::XmlString dayElementName = DevIO::kit::isolat1ToUTF8(DEVIO_XML_TIME_ZONE_NODE_DAY);

	xmlNodePtr childNode = exceptionPeriodElement->children;
	while ( childNode )
	{
		if ( childNode->type == XML_ELEMENT_NODE && childNode->name == dayElementName )
		{
			PDEVIO_TIME_ZONE_DAY pDay = DevIOTimeZoneAllocDay();
			if ( !pDay )
				return DEVIO_SYSTEM_ERROR;

			DevIOTimeZoneAddExceptionPeriodDay(pExceptionPeriod, pDay);

			USHORT usErreur = readDayElement(childNode, pDay);
			if ( usErreur != DEVIO_OK )
				return usErreur;
		}

		childNode = childNode->next;
	}

	/*if ( pExceptionPeriod->usNbDays == 0 )
		return DEVIO_NO_OK;*/

	return DEVIO_OK;
}

void writeExceptionPeriodElement(xmlNodePtr exceptionPeriodElement, PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod)
{
	setAttribute(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_EXCEPTION_PERIOD, pExceptionPeriod->achIDExceptionPeriod);
	setAttribute(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_NAME, pExceptionPeriod->achName);
	setAttribute(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTMONTH, pExceptionPeriod->usStartMonth);
	setAttribute(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTDAY, pExceptionPeriod->usStartDay);

	if ( pExceptionPeriod->usStartHour != 0xFFFF )
		setAttribute(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTHOUR, pExceptionPeriod->usStartHour);
	if ( pExceptionPeriod->usStartMinute != 0xFFFF )
		setAttribute(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STARTMINUTE, pExceptionPeriod->usStartMinute);

	setAttribute(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPMONTH, pExceptionPeriod->usStopMonth);
	setAttribute(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPDAY, pExceptionPeriod->usStopDay);

	if ( pExceptionPeriod->usStopHour != 0xFFFF )
		setAttribute(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPHOUR, pExceptionPeriod->usStopHour);
	if ( pExceptionPeriod->usStopMinute != 0xFFFF )
		setAttribute(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STOPMINUTE, pExceptionPeriod->usStopMinute);


	if( pExceptionPeriod->bActive == TRUE )
	{
		CHAR achActive[DEVIO_LEN_ADDRESS + 1];
		memset(achActive,0,DEVIO_LEN_ADDRESS + 1);
		strcpy(achActive, DEVIO_EXCEPTION_ACTIVE);
		setAttribute(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_ACTIVE, achActive);
	}
	else
	{
		CHAR achActive[DEVIO_LEN_ADDRESS + 1];
		memset(achActive,0,DEVIO_LEN_ADDRESS + 1);
		strcpy(achActive, DEVIO_EXCEPTION_INACTIVE);
		setAttribute(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_ACTIVE, achActive);
	}

	PDEVIO_TIME_ZONE_DAY pDay = pExceptionPeriod->pFirstDay;

	while ( pDay )
	{
		xmlNodePtr dayElement = addChildElement(exceptionPeriodElement, DEVIO_XML_TIME_ZONE_NODE_DAY);
		writeDayElement(dayElement, pDay);

		pDay = pDay->pNextDay;
	}
}

USHORT readPlanningElement(xmlNodePtr planningElement, PDEVIO_TIME_ZONE_PLANNING pPlanning)
{
	// Lire les attributs
	GET_STRING_ATTRIBUTE(planningElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_PLANNING, pPlanning->achIDPlanning, Optional)
	GET_STRING_ATTRIBUTE(planningElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_NAME, pPlanning->achName, Optional)
	GET_STRING_ATTRIBUTE(planningElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_ADDRESS, pPlanning->achAddress, Optional)
	GET_STRING_ATTRIBUTE(planningElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_OFF_PERIOD_VALUE, pPlanning->achOffPeriodValue, Optional)
	GET_STRING_ATTRIBUTE(planningElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_IN_PERIOD_VALUE, pPlanning->achInPeriodValue, Optional)
	GET_STRING_ATTRIBUTE(planningElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_UNIT, pPlanning->achUnit, Optional)

	// Lire les jours
	xmlNodePtr daysElement = getChildElement(planningElement, DEVIO_XML_TIME_ZONE_NODE_DAYS);
	
	if ( daysElement )	
	{
		const DevIO::kit::XmlString dayElementName = DevIO::kit::isolat1ToUTF8(DEVIO_XML_TIME_ZONE_NODE_DAY);

		xmlNodePtr childNode = daysElement->children;
		while ( childNode )
		{
			if ( childNode->type == XML_ELEMENT_NODE && childNode->name == dayElementName )
			{
				PDEVIO_TIME_ZONE_DAY pDay = DevIOTimeZoneAllocDay();
				if ( !pDay )
					return DEVIO_SYSTEM_ERROR;

				DevIOTimeZoneAddPlanningDay(pPlanning, pDay);

				USHORT usErreur = readDayElement(childNode, pDay);
				if ( usErreur != DEVIO_OK )
					return usErreur;
			}

			childNode = childNode->next;
		}
	}

	// Lire les périodes d'exception
	xmlNodePtr exceptionsElement = getChildElement(planningElement, DEVIO_XML_TIME_ZONE_NODE_EXCEPTIONS);

	if ( exceptionsElement )
	{
		const DevIO::kit::XmlString exceptionPeriodElementName = DevIO::kit::isolat1ToUTF8(DEVIO_XML_TIME_ZONE_NODE_EXCEPTION_PERIOD);

		xmlNodePtr childNode = exceptionsElement->children;
		while ( childNode )
		{
			if ( childNode->type == XML_ELEMENT_NODE && childNode->name == exceptionPeriodElementName )
			{
				PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = DevIOTimeZoneAllocExceptionPeriod();
				if ( !pExceptionPeriod )
					return DEVIO_SYSTEM_ERROR;

				DevIOTimeZoneAddExceptionPeriod(pPlanning, pExceptionPeriod);

				USHORT usErreur = readExceptionPeriodElement(childNode, pExceptionPeriod);
				if ( usErreur != DEVIO_OK )
					return usErreur;
			}

			childNode = childNode->next;
		}
	}

	if ( pPlanning->usNbDays == 0 && pPlanning->usNbExceptionPeriods == 0 )
		return DEVIO_NO_OK;

	return DEVIO_OK;
}

void writePlanningElement(xmlNodePtr planningElement, PDEVIO_TIME_ZONE_PLANNING pPlanning)
{
	// Ecrire les attributs
	setAttribute(planningElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_PLANNING, pPlanning->achIDPlanning);
	setAttribute(planningElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_NAME, pPlanning->achName);
	setAttribute(planningElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_ADDRESS, pPlanning->achAddress);
	setAttribute(planningElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_OFF_PERIOD_VALUE, pPlanning->achOffPeriodValue);
	setAttribute(planningElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_IN_PERIOD_VALUE, pPlanning->achInPeriodValue);
	setAttribute(planningElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_UNIT, pPlanning->achUnit);

	// Ecrire les jours
	xmlNodePtr daysElement = addChildElement(planningElement, DEVIO_XML_TIME_ZONE_NODE_DAYS);

	PDEVIO_TIME_ZONE_DAY pDay = pPlanning->pFirstDay;

	while ( pDay )
	{
		xmlNodePtr dayElement = addChildElement(daysElement, DEVIO_XML_TIME_ZONE_NODE_DAY);
		writeDayElement(dayElement, pDay);

		pDay = pDay->pNextDay;
	}

	// Ecrire les périodes d'exception
	xmlNodePtr exceptionsElement = addChildElement(planningElement, DEVIO_XML_TIME_ZONE_NODE_EXCEPTIONS);

	PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = pPlanning->pFirstExceptionPeriod;

	while ( pExceptionPeriod )
	{
		xmlNodePtr exceptionPeriodElement = addChildElement(exceptionsElement, DEVIO_XML_TIME_ZONE_NODE_EXCEPTION_PERIOD);
		writeExceptionPeriodElement(exceptionPeriodElement, pExceptionPeriod);

		pExceptionPeriod = pExceptionPeriod->pNextExceptionPeriod;
	}
}

USHORT readPlanningsElement(xmlNodePtr rootElement, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder)
{
	xmlNodePtr planningsElement = getChildElement(rootElement, DEVIO_XML_TIME_ZONE_NODE_PLANNINGS);
	if ( !planningsElement )
		return DEVIO_OK;

	GET_STRING_ATTRIBUTE(planningsElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_TYPE, pFileOrder->achType, Optional)

	const DevIO::kit::XmlString planningElementName = DevIO::kit::isolat1ToUTF8(DEVIO_XML_TIME_ZONE_NODE_PLANNING);

	xmlNodePtr childNode = planningsElement->children;
	while ( childNode )
	{
		if ( childNode->type == XML_ELEMENT_NODE && childNode->name == planningElementName )
		{
			PDEVIO_TIME_ZONE_PLANNING pPlanning = DevIOTimeZoneAllocPlanning();
			if ( !pPlanning )
				return DEVIO_SYSTEM_ERROR;

			DevIOTimeZoneAddPlanning(pFileOrder, pPlanning);

			USHORT usErreur = readPlanningElement(childNode, pPlanning);
			if ( usErreur != DEVIO_OK )
				return usErreur;
		}

		childNode = childNode->next;
	}

	return DEVIO_OK;
}

void writePlanningsElement(xmlNodePtr rootElement, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder)
{
	xmlNodePtr planningsElement = addChildElement(rootElement, DEVIO_XML_TIME_ZONE_NODE_PLANNINGS);
	if( strlen(pFileOrder->achType))
		setAttribute(planningsElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_TYPE, pFileOrder->achType);

	PDEVIO_TIME_ZONE_PLANNING pPlanning = pFileOrder->pFirstPlanning;

	while ( pPlanning )
	{
		xmlNodePtr planningElement = addChildElement(planningsElement, DEVIO_XML_TIME_ZONE_NODE_PLANNING);
		writePlanningElement(planningElement, pPlanning);

		pPlanning = pPlanning->pNextPlanning;
	}
}

USHORT readExceptionDayElement(xmlNodePtr exceptionDayElement, PDEVIO_TIME_ZONE_EXCEPTION_DAY pExceptionDay)
{
	GET_STRING_ATTRIBUTE(exceptionDayElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_EXCEPTION_DAY, pExceptionDay->achIDExceptionDay, Optional)
	GET_STRING_ATTRIBUTE(exceptionDayElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_NAME, pExceptionDay->achName, Optional)
	GET_INTEGER_ATTRIBUTE(exceptionDayElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_MONTH, pExceptionDay->usMonth, Mandatory)
	GET_INTEGER_ATTRIBUTE(exceptionDayElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_DAY, pExceptionDay->usDay, Mandatory)

	const DevIO::kit::XmlString timePeriodElementName = DevIO::kit::isolat1ToUTF8(DEVIO_XML_TIME_ZONE_NODE_TIME_PERIOD);

	xmlNodePtr childNode = exceptionDayElement->children;
	while ( childNode )
	{
		if ( childNode->type == XML_ELEMENT_NODE && childNode->name == timePeriodElementName )
		{
			PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod = DevIOTimeZoneAllocTimePeriod();
			if ( !pTimePeriod )
				return DEVIO_SYSTEM_ERROR;

			DevIOTimeZoneAddExceptionDayTimePeriod(pExceptionDay, pTimePeriod);

			USHORT usErreur = readTimePeriodElement(childNode, pTimePeriod);
			if ( usErreur != DEVIO_OK )
				return usErreur;
		}

		childNode = childNode->next;
	}

	/*if ( pExceptionDay->usNbTimePeriods == 0 )
		return DEVIO_NO_OK;*/

	return DEVIO_OK;
}

void writeExceptionDayElement(xmlNodePtr exceptionDayElement, PDEVIO_TIME_ZONE_EXCEPTION_DAY pExceptionDay)
{
	setAttribute(exceptionDayElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_ID_EXCEPTION_DAY, pExceptionDay->achIDExceptionDay);
	setAttribute(exceptionDayElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_NAME, pExceptionDay->achName);
	setAttribute(exceptionDayElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_MONTH, pExceptionDay->usMonth);
	setAttribute(exceptionDayElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_DAY, pExceptionDay->usDay);

	PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod = pExceptionDay->pFirstTimePeriod;

	while ( pTimePeriod )
	{
		xmlNodePtr timePeriodElement = addChildElement(exceptionDayElement, DEVIO_XML_TIME_ZONE_NODE_TIME_PERIOD);
		writeTimePeriodElement(timePeriodElement, pTimePeriod);

		pTimePeriod = pTimePeriod->pNextTimePeriod;
	}
}

USHORT readExceptionDaysElement(xmlNodePtr rootElement, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder)
{
	xmlNodePtr exceptionsElement = getChildElement(rootElement, DEVIO_XML_TIME_ZONE_NODE_EXCEPTIONS);
	if ( !exceptionsElement )
		return DEVIO_OK;

	const DevIO::kit::XmlString exceptionDayElementName = DevIO::kit::isolat1ToUTF8(DEVIO_XML_TIME_ZONE_NODE_EXCEPTION_DAY);

	xmlNodePtr childNode = exceptionsElement->children;
	while ( childNode )
	{
		if ( childNode->type == XML_ELEMENT_NODE && childNode->name == exceptionDayElementName )
		{
			PDEVIO_TIME_ZONE_EXCEPTION_DAY pExceptionDay = DevIOTimeZoneAllocExceptionDay();
			if ( !pExceptionDay )
				return DEVIO_SYSTEM_ERROR;

			DevIOTimeZoneAddExceptionDay(pFileOrder, pExceptionDay);

			USHORT usErreur = readExceptionDayElement(childNode, pExceptionDay);
			if ( usErreur != DEVIO_OK )
				return usErreur;
		}

		childNode = childNode->next;
	}

	return DEVIO_OK;
}

void writeExceptionDaysElement(xmlNodePtr rootElement, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder)
{
	PDEVIO_TIME_ZONE_EXCEPTION_DAY pExceptionDay = pFileOrder->pFirstExceptionDay;

	if ( pExceptionDay )
	{
		xmlNodePtr exceptionsElement = addChildElement(rootElement, DEVIO_XML_TIME_ZONE_NODE_EXCEPTIONS);

		while ( pExceptionDay )
		{
			xmlNodePtr exceptionDayElement = addChildElement(exceptionsElement, DEVIO_XML_TIME_ZONE_NODE_EXCEPTION_DAY);
			writeExceptionDayElement(exceptionDayElement, pExceptionDay);

			pExceptionDay = pExceptionDay->pNextExceptionDay;
		}
	}
}

USHORT readFileElement(xmlNodePtr rootElement, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder)
{
	xmlNodePtr fileElement = getChildElement(rootElement, DEVIO_XML_TIME_ZONE_NODE_FILE);
	if ( !fileElement )
		return DEVIO_NO_OK;

	GET_STRING_ATTRIBUTE(fileElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_NAME, pFileOrder->achName, Optional)
	GET_STRING_ATTRIBUTE(fileElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_PATH, pFileOrder->achPath, Optional)
	GET_STRING_ATTRIBUTE(fileElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_EQUIPMENT, pFileOrder->achEquipment, Optional)
	GET_INTEGER_ATTRIBUTE(fileElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_IOCTRL, pFileOrder->usIOControl, Optional)
	GET_INTEGER_ATTRIBUTE(fileElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STATUS, pFileOrder->usStatus, Optional)
	GET_INTEGER_ATTRIBUTE(fileElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_VERSION, pFileOrder->usVersion, Optional )
	

	return DEVIO_OK;
}

void writeFileElement(xmlNodePtr rootElement, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder)
{
	xmlNodePtr fileElement = addChildElement(rootElement, DEVIO_XML_TIME_ZONE_NODE_FILE);

	setAttribute(fileElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_NAME, pFileOrder->achName);
	setAttribute(fileElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_PATH, pFileOrder->achPath);
	setAttribute(fileElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_EQUIPMENT, pFileOrder->achEquipment);
	setAttribute(fileElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_IOCTRL, pFileOrder->usIOControl);
	setAttribute(fileElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_STATUS, pFileOrder->usStatus);
	setAttribute(fileElement, DEVIO_XML_TIME_ZONE_ATTRIBUT_VERSION, pFileOrder->usVersion);
	
}

USHORT DevIOTimeZoneReadFileV2(PCSTR filename, PDEVIO_TIME_ZONE_FILE_ORDER * ppFileOrder, BOOL onlyFileNode,PFCT_DEVIO_TIME_ZONE_READ_PLANNINGS_V2 pFctReadPlanningsV2)
{
	// Ouvrir le fichier XML de programmes horaires
	XmlDocAutoPtr doc( xmlReadFile(filename, 0, XML_PARSE_NONET | XML_PARSE_NOERROR) );
	if ( !doc )
		return DEVIO_NO_OK;

	xmlNodePtr rootElement = xmlDocGetRootElement(doc);
	if ( !rootElement || rootElement->name != DevIO::kit::isolat1ToUTF8(DEVIO_XML_TIME_ZONE_NODE_FILE_ORDER) )
		return DEVIO_NO_OK;

	*ppFileOrder = DevIOTimeZoneAllocFileOrder();
	if ( !*ppFileOrder )
		return DEVIO_SYSTEM_ERROR;

	USHORT usErreur = readFileElement(rootElement, *ppFileOrder);
	if ( usErreur != DEVIO_OK )
		return usErreur;

	if ( !onlyFileNode )
	{
		if(( (*ppFileOrder)->usVersion >= 2)&& pFctReadPlanningsV2)
		{
			usErreur = pFctReadPlanningsV2(rootElement, *ppFileOrder);
			if ( usErreur != DEVIO_OK )
				return usErreur;
		}
		else
		{
			usErreur = readPlanningsElement(rootElement, *ppFileOrder);
			if ( usErreur != DEVIO_OK )
				return usErreur;

			usErreur = readExceptionDaysElement(rootElement, *ppFileOrder);
			if ( usErreur != DEVIO_OK )
				return usErreur;
		}
	}

	return DEVIO_OK;
}
USHORT DevIOTimeZoneReadFile(PCSTR filename, PDEVIO_TIME_ZONE_FILE_ORDER * ppFileOrder, BOOL onlyFileNode)
{
	return DevIOTimeZoneReadFileV2(filename,ppFileOrder,onlyFileNode,NULL);
}

USHORT DevIOTimeZoneWriteFileV2(PCSTR filename, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder,PFCT_DEVIO_TIME_ZONE_WRITE_PLANNINGS_V2 pFctWritePlanningsV2)
{
	// Créer le document en mémoire
	XmlDocAutoPtr doc( xmlNewDoc(BAD_CAST XML_DEFAULT_VERSION) );

	xmlNodePtr rootElement = xmlNewNode( 0, DevIO::kit::isolat1ToUTF8(DEVIO_XML_TIME_ZONE_NODE_FILE_ORDER).c_str() );
	xmlDocSetRootElement(doc, rootElement);

	writeFileElement(rootElement, pFileOrder);

	if( (pFileOrder->usVersion >= 2) && pFctWritePlanningsV2)
	{
		pFctWritePlanningsV2(rootElement, pFileOrder);
	}
	else
	{
		writePlanningsElement(rootElement, pFileOrder);

		writeExceptionDaysElement(rootElement, pFileOrder);
	}
	// Ecrire le fichier XML de programmes horaires
	if ( xmlSaveFormatFile(filename, doc, 1) == -1 )
		return DEVIO_NO_OK;

	return DEVIO_OK;
}
USHORT DevIOTimeZoneWriteFile(PCSTR filename, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder)
{
	return DevIOTimeZoneWriteFileV2(filename,pFileOrder,NULL);
}

#define ALLOC_TIME_ZONE_STRUCT(type) \
	P##type pType = reinterpret_cast<P##type>( DevIOMemAlloc( sizeof(type) ) ); \
	if ( pType ) memset( pType, 0, sizeof(type) ); \
	return pType;

PDEVIO_TIME_ZONE_FILE_ORDER DevIOTimeZoneAllocFileOrder()
{
	ALLOC_TIME_ZONE_STRUCT(DEVIO_TIME_ZONE_FILE_ORDER)
}

PDEVIO_TIME_ZONE_PLANNING DevIOTimeZoneAllocPlanning()
{
	ALLOC_TIME_ZONE_STRUCT(DEVIO_TIME_ZONE_PLANNING)
}

PDEVIO_TIME_ZONE_EXCEPTION_DAY DevIOTimeZoneAllocExceptionDay()
{
	ALLOC_TIME_ZONE_STRUCT(DEVIO_TIME_ZONE_EXCEPTION_DAY)
}

PDEVIO_TIME_ZONE_DAY DevIOTimeZoneAllocDay()
{
	ALLOC_TIME_ZONE_STRUCT(DEVIO_TIME_ZONE_DAY)
}

PDEVIO_TIME_ZONE_EXCEPTION_PERIOD DevIOTimeZoneAllocExceptionPeriod()
{
	PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pType = reinterpret_cast<PDEVIO_TIME_ZONE_EXCEPTION_PERIOD>( DevIOMemAlloc( sizeof(DEVIO_TIME_ZONE_EXCEPTION_PERIOD) ) );
	if ( pType )
	{
		memset( pType, 0, sizeof(DEVIO_TIME_ZONE_EXCEPTION_PERIOD) );
		pType->usStartHour = 0xFFFF; //Non uilisé par défaut
		pType->usStartMinute = 0xFFFF; //Non uilisé par défaut
		pType->usStopHour = 0xFFFF; //Non uilisé par défaut
		pType->usStopMinute = 0xFFFF; //Non uilisé par défaut
	}
	return pType;

}

PDEVIO_TIME_ZONE_TIME_PERIOD DevIOTimeZoneAllocTimePeriod()
{
	ALLOC_TIME_ZONE_STRUCT(DEVIO_TIME_ZONE_TIME_PERIOD)
}

USHORT DevIOTimeZoneFreeFileOrderV2(PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder,PFCT_DEVIO_TIME_ZONE_FREE_PLANNINGS_V2 pFctFreePlanningsV2)
{
	if((pFileOrder->usVersion >= 2)&&(pFctFreePlanningsV2))
	{
		pFctFreePlanningsV2(pFileOrder);
	}
	else
	{
		PDEVIO_TIME_ZONE_PLANNING pPlanning = pFileOrder->pFirstPlanning;
		while ( pPlanning )
		{
			PDEVIO_TIME_ZONE_PLANNING pNextPlanning = pPlanning->pNextPlanning;
			DevIOTimeZoneFreePlanning(pPlanning);
			pPlanning = pNextPlanning;
		}

		PDEVIO_TIME_ZONE_EXCEPTION_DAY pExceptionDay = pFileOrder->pFirstExceptionDay;
		while ( pExceptionDay )
		{
			PDEVIO_TIME_ZONE_EXCEPTION_DAY pNextExceptionDay = pExceptionDay->pNextExceptionDay;
			DevIOTimeZoneFreeExceptionDay(pExceptionDay);
			pExceptionDay = pNextExceptionDay;
		}
	}
	return DevIOMemFree( reinterpret_cast<PCHAR>(pFileOrder) );
}
USHORT DevIOTimeZoneFreeFileOrder(PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder)
{
	//Pour rester compatible avec le template <class T, USHORT (*deallocator)(T *pT)>
	return DevIOTimeZoneFreeFileOrderV2(pFileOrder,NULL);
};

USHORT DevIOTimeZoneFreePlanning(PDEVIO_TIME_ZONE_PLANNING pPlanning)
{
	PDEVIO_TIME_ZONE_DAY pDay = pPlanning->pFirstDay;
	while ( pDay )
	{
		PDEVIO_TIME_ZONE_DAY pNextDay = pDay->pNextDay;
		DevIOTimeZoneFreeDay(pDay);
		pDay = pNextDay;
	}

	PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = pPlanning->pFirstExceptionPeriod;
	while ( pExceptionPeriod )
	{
		PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pNextExceptionPeriod = pExceptionPeriod->pNextExceptionPeriod;
		DevIOTimeZoneFreeExceptionPeriod(pExceptionPeriod);
		pExceptionPeriod = pNextExceptionPeriod;
	}

	return DevIOMemFree( reinterpret_cast<PCHAR>(pPlanning) );
}

USHORT DevIOTimeZoneFreeExceptionDay(PDEVIO_TIME_ZONE_EXCEPTION_DAY pExceptionDay)
{
	PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod = pExceptionDay->pFirstTimePeriod;
	while ( pTimePeriod )
	{
		PDEVIO_TIME_ZONE_TIME_PERIOD pNextTimePeriod = pTimePeriod->pNextTimePeriod;
		DevIOTimeZoneFreeTimePeriod(pTimePeriod);
		pTimePeriod = pNextTimePeriod;
	}

	return DevIOMemFree( reinterpret_cast<PCHAR>(pExceptionDay) );
}

USHORT DevIOTimeZoneFreeDay(PDEVIO_TIME_ZONE_DAY pDay)
{
	PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod = pDay->pFirstTimePeriod;
	while ( pTimePeriod )
	{
		PDEVIO_TIME_ZONE_TIME_PERIOD pNextTimePeriod = pTimePeriod->pNextTimePeriod;
		DevIOTimeZoneFreeTimePeriod(pTimePeriod);
		pTimePeriod = pNextTimePeriod;
	}

	return DevIOMemFree( reinterpret_cast<PCHAR>(pDay) );
}

USHORT DevIOTimeZoneFreeExceptionPeriod(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod)
{
	PDEVIO_TIME_ZONE_DAY pDay = pExceptionPeriod->pFirstDay;
	while ( pDay )
	{
		PDEVIO_TIME_ZONE_DAY pNextDay = pDay->pNextDay;
		DevIOTimeZoneFreeDay(pDay);
		pDay = pNextDay;
	}

	return DevIOMemFree( reinterpret_cast<PCHAR>(pExceptionPeriod) );
}

USHORT DevIOTimeZoneFreeTimePeriod(PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod)
{
	return DevIOMemFree( reinterpret_cast<PCHAR>(pTimePeriod) );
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

VOID DevIOTimeZoneAddPlanning(PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder, PDEVIO_TIME_ZONE_PLANNING pPlanning)
{
	ADD_STRUCT(pFileOrder, Planning)
}

VOID DevIOTimeZoneAddExceptionDay(PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder, PDEVIO_TIME_ZONE_EXCEPTION_DAY pExceptionDay)
{
	ADD_STRUCT(pFileOrder, ExceptionDay)
}

VOID DevIOTimeZoneAddPlanningDay(PDEVIO_TIME_ZONE_PLANNING pPlanning, PDEVIO_TIME_ZONE_DAY pDay)
{
	ADD_STRUCT(pPlanning, Day)
}

VOID DevIOTimeZoneAddExceptionPeriod(PDEVIO_TIME_ZONE_PLANNING pPlanning, PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod)
{
	ADD_STRUCT(pPlanning, ExceptionPeriod)
}

VOID DevIOTimeZoneAddExceptionPeriodDay(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod, PDEVIO_TIME_ZONE_DAY pDay)
{
	ADD_STRUCT(pExceptionPeriod, Day)
}

VOID DevIOTimeZoneAddDayTimePeriod(PDEVIO_TIME_ZONE_DAY pDay, PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod)
{
	ADD_STRUCT(pDay, TimePeriod)
}

VOID DevIOTimeZoneAddExceptionDayTimePeriod(PDEVIO_TIME_ZONE_EXCEPTION_DAY pExceptionDay, PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod)
{
	ADD_STRUCT(pExceptionDay, TimePeriod)
}
