#define _DEVIO_KIT_
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOIdParameters.h"
#include "DevIOKitXmlTimeZone.h"
#include "DevioIETrendPhV2.h"
#include <memory>
#include <sstream>
#include <sys\types.h>
#include <sys\stat.h>
using namespace cli;

#define TREND_XML_TIME_ZONE_NODE_PLANNINGS					"Plannings"
#define TREND_XML_TIME_ZONE_NODE_PLANNING					"Planning"
#define TREND_XML_TIME_ZONE_ATTRIBUT_ID						"id"
#define TREND_XML_TIME_ZONE_ATTRIBUT_NAME					"nom"
#define TREND_XML_TIME_ZONE_ATTRIBUT_CURRENT_VALUE			"valeur_actuelle"
#define TREND_XML_TIME_ZONE_NODE_DAYS						"Journees"

#define TREND_XML_TIME_ZONE_NODE_DAY						"Journee"
#define TREND_XML_TIME_ZONE_VALUE_MONDAY					"Lundi"
#define TREND_XML_TIME_ZONE_VALUE_TUESDAY					"Mardi"
#define TREND_XML_TIME_ZONE_VALUE_WEDNESDAY					"Mercredi"
#define TREND_XML_TIME_ZONE_VALUE_THURSDAY					"Jeudi"
#define TREND_XML_TIME_ZONE_VALUE_FRIDAY					"Vendredi"
#define TREND_XML_TIME_ZONE_VALUE_SATURDAY					"Samedi"
#define TREND_XML_TIME_ZONE_VALUE_SUNDAY					"Dimanche"
#define TREND_XML_TIME_ZONE_VALUE_EVERYDAY					"EveryDay"

#define TREND_XML_TIME_ZONE_NODE_TIME_INSTANT				"Instant"
#define TREND_XML_TIME_ZONE_ATTRIBUT_HOUR					"heure"
#define TREND_XML_TIME_ZONE_ATTRIBUT_VALUE					"valeur"
#define TREND_XML_TIME_ZONE_ATTRIBUT_ACTION					"action"

#define TREND_XML_TIME_ZONE_NODE_EXCEPTIONS					"Exceptions"
#define TREND_XML_TIME_ZONE_NODE_EXCEPTION_PERIOD			"PeriodeExceptionnelle"
#define TREND_XML_TIME_ZONE_ATTRIBUT_START					"debut"
#define TREND_XML_TIME_ZONE_ATTRIBUT_STOP					"fin"
#define TREND_XML_TIME_ZONE_ATTRIBUT_USE					"use"
#define TREND_XML_TIME_ZONE_ATTRIBUT_PRIORITY				"priorite"

typedef std::basic_string<xmlChar> XmlString;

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

XmlString isolat1ToUTF8(const std::string & text)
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

std::string UTF8Toisolat1(const XmlString & text)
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
   XmlString searchedName = isolat1ToUTF8(name);
   xmlNodePtr childNode = node->children;
   while ( childNode && (childNode->type != XML_ELEMENT_NODE || childNode->name != searchedName) )
      {
      childNode = childNode->next;
      }
   return childNode;
}

xmlNodePtr addChildElement(xmlNodePtr node, const char * name)
{
	return xmlNewChild(node, 0, isolat1ToUTF8(name).c_str(), 0);
}

enum AttributePresence { Mandatory, Optional };

USHORT getAttributeUTF8(xmlNodePtr node, const char * name, PSTR result, size_t size, AttributePresence presence = Optional)
{
	const xmlChar * value = xmlGetProp( node, isolat1ToUTF8(name).c_str() );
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
	memcpy(result,reinterpret_cast<const char *>(value),min(inlen,outlen));
	return DEVIO_OK;
}

USHORT getAttribute(xmlNodePtr node, const char * name, PSTR result, size_t size, AttributePresence presence = Optional)
{
	const xmlChar * value = xmlGetProp( node, isolat1ToUTF8(name).c_str() );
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
	if ( UTF8Toisolat1( reinterpret_cast<xmlChar *>(result), &outlen, value, &inlen ) < 0 )
		return DEVIO_NO_OK;

	return DEVIO_OK;
}

USHORT getAttribute(xmlNodePtr node, const char * name, USHORT & result, AttributePresence presence = Optional, USHORT valinit = 0)
{
	const xmlChar * value = xmlGetProp( node, isolat1ToUTF8(name).c_str() );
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
		return DEVIO_NO_OK;
	return DEVIO_OK;
}

#define GET_STRING_ATTRIBUTEUTF8(element, name, result, presence) \
	{ \
	USHORT usErreur = getAttributeUTF8(element, name, result, sizeof(result), presence); \
	if ( usErreur != DEVIO_OK ) return usErreur; \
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

void setAttributeUTF8(xmlNodePtr node, const char * name, const char * value)
{
	if ( value[0] )
	{
		xmlNewProp( node, isolat1ToUTF8(name).c_str(), reinterpret_cast<xmlChar *>( (char *) value ) );
	}
}
void setAttribute(xmlNodePtr node, const char * name, const char * value)
{
	if ( value[0] )
	{
		xmlNewProp( node, isolat1ToUTF8(name).c_str(), isolat1ToUTF8(value).c_str() );
	}
}

void setAttribute(xmlNodePtr node, const char * name, USHORT value)
{
	std::ostringstream oss;
	oss << value;
	xmlNewProp( node, isolat1ToUTF8(name).c_str(), isolat1ToUTF8( oss.str() ).c_str() );
}

#define ALLOC_TREND_PH_STRUCT(type) \
	P##type pType = reinterpret_cast<P##type>( new type ) ; \
	if ( pType ) memset( pType, 0, sizeof(type) ); \
	return pType;

PIQ3_TIME_ZONE_PLANNINGS IQ3AllocPlannings()
{
	ALLOC_TREND_PH_STRUCT(IQ3_TIME_ZONE_PLANNINGS)
}

PIQ3_TIME_ZONE_PLANNING IQ3AllocPlanning()
{
	ALLOC_TREND_PH_STRUCT(IQ3_TIME_ZONE_PLANNING)
}

PIQ3_TIME_ZONE_DAY IQ3AllocDay()
{
	ALLOC_TREND_PH_STRUCT(IQ3_TIME_ZONE_DAY)
}

PIQ3_TIME_ZONE_INSTANT IQ3AllocInstant()
{
	ALLOC_TREND_PH_STRUCT(IQ3_TIME_ZONE_INSTANT)
}

PIQ3_TIME_ZONE_EXCEPTION_PERIOD IQ3AllocExceptionPeriod()
{
	ALLOC_TREND_PH_STRUCT(IQ3_TIME_ZONE_EXCEPTION_PERIOD)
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

VOID IQ3AddPlanning(PIQ3_TIME_ZONE_PLANNINGS pPlannings, PIQ3_TIME_ZONE_PLANNING pPlanning)
{
	ADD_STRUCT(pPlannings, Planning)
}

VOID IQ3AddPlanningDay(PIQ3_TIME_ZONE_PLANNING pPlanning, PIQ3_TIME_ZONE_DAY pDay)
{
	ADD_STRUCT(pPlanning, Day)
}
VOID IQ3AddDayInstant(PIQ3_TIME_ZONE_DAY pDay, PIQ3_TIME_ZONE_INSTANT pInstant)
{
	ADD_STRUCT(pDay, Instant)
}

VOID IQ3AddExceptionPeriod(PIQ3_TIME_ZONE_PLANNING pPlanning, PIQ3_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod)
{
	ADD_STRUCT(pPlanning, ExceptionPeriod)
}

VOID IQ3AddExceptionPeriodDay(PIQ3_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod, PIQ3_TIME_ZONE_DAY pDay)
{
	ADD_STRUCT(pExceptionPeriod, Day)
}

USHORT readInstantElement(xmlNodePtr instantElement, PIQ3_TIME_ZONE_INSTANT pInstant)
{	
	GET_STRING_ATTRIBUTE(instantElement, TREND_XML_TIME_ZONE_ATTRIBUT_ID, pInstant->achIDInstant, Mandatory);	
	CHAR achHour[DEVIO_LEN_ADDRESS + 1];
	memset(achHour,0,DEVIO_LEN_ADDRESS + 1); 
	GET_STRING_ATTRIBUTE(instantElement, TREND_XML_TIME_ZONE_ATTRIBUT_HOUR, achHour, Mandatory)	
	System::String ^aHour = gcnew System::String(achHour);
	if(System::String::IsNullOrEmpty(aHour))
		return DEVIO_NO_OK;
	array<System::Char>^ChampsSep = {':'};
	cli::array<System::String^,1> ^ArrayChamps = aHour->Split(ChampsSep,System::StringSplitOptions::RemoveEmptyEntries);
	if( ArrayChamps->Length < 2)
		return DEVIO_NO_OK;
	try{
		pInstant->usHour = System::Convert::ToInt16(ArrayChamps[0]);
		pInstant->usMinute = System::Convert::ToInt16(ArrayChamps[1]);
	}
	catch(System::Exception^ )
	{
		return DEVIO_NO_OK;
	}
	GET_STRING_ATTRIBUTE(instantElement, TREND_XML_TIME_ZONE_ATTRIBUT_VALUE, pInstant->achValue, Mandatory)
	GET_STRING_ATTRIBUTE(instantElement, TREND_XML_TIME_ZONE_ATTRIBUT_ACTION, pInstant->achAction, Optional)

	return DEVIO_OK;
}

USHORT readDayElement(xmlNodePtr dayElement, PIQ3_TIME_ZONE_DAY pDay)
{
	CHAR achIdDay[DEVIO_LEN_OBJECT_NAME];
	memset(achIdDay, 0, DEVIO_LEN_OBJECT_NAME);
	GET_STRING_ATTRIBUTE(dayElement, TREND_XML_TIME_ZONE_ATTRIBUT_ID, achIdDay, Mandatory);
	std::string idDay = achIdDay;
	if ( idDay == TREND_XML_TIME_ZONE_VALUE_SUNDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SUNDAY;
	}
	else if ( idDay == TREND_XML_TIME_ZONE_VALUE_MONDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_MONDAY;
	}
	else if ( idDay == TREND_XML_TIME_ZONE_VALUE_TUESDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_TUESDAY;
	}
	else if ( idDay == TREND_XML_TIME_ZONE_VALUE_WEDNESDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY;
	}
	else if ( idDay == TREND_XML_TIME_ZONE_VALUE_THURSDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_THURSDAY;
	}
	else if ( idDay == TREND_XML_TIME_ZONE_VALUE_FRIDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_FRIDAY;
	}
	else if ( idDay == TREND_XML_TIME_ZONE_VALUE_SATURDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SATURDAY;
	}
	else if ( idDay == TREND_XML_TIME_ZONE_VALUE_EVERYDAY )
	{
		pDay->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;
	}
	else
	{
		return DEVIO_NO_OK;
	}
	const XmlString timePeriodElementName = isolat1ToUTF8(TREND_XML_TIME_ZONE_NODE_TIME_INSTANT);
	xmlNodePtr childNode = dayElement->children;
	while ( childNode )
	{
		if ( childNode->type == XML_ELEMENT_NODE && childNode->name == timePeriodElementName )
		{
			PIQ3_TIME_ZONE_INSTANT pInstant = IQ3AllocInstant();
			if ( !pInstant )
				return DEVIO_SYSTEM_ERROR;
			IQ3AddDayInstant(pDay, pInstant);
			USHORT usErreur = readInstantElement(childNode, pInstant);
			if ( usErreur != DEVIO_OK )
				return usErreur;
		}
		childNode = childNode->next;
	}
	return DEVIO_OK;
}

USHORT readExceptionPeriodElement(xmlNodePtr exceptionPeriodElement, PIQ3_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod)
{
	GET_STRING_ATTRIBUTE(exceptionPeriodElement, TREND_XML_TIME_ZONE_ATTRIBUT_ID, pExceptionPeriod->achIDExceptionPeriod, Mandatory)
	GET_STRING_ATTRIBUTEUTF8(exceptionPeriodElement, TREND_XML_TIME_ZONE_ATTRIBUT_NAME, pExceptionPeriod->achName, Optional)
	CHAR achStart[DEVIO_LEN_ADDRESS + 1];
	memset(achStart,0,DEVIO_LEN_ADDRESS + 1);
	GET_STRING_ATTRIBUTE(exceptionPeriodElement, TREND_XML_TIME_ZONE_ATTRIBUT_START, achStart, Mandatory)
	System::String ^aStart = gcnew System::String(achStart);
	if(System::String::IsNullOrEmpty(aStart))
		return DEVIO_NO_OK;
	array<System::Char>^ChampsSep = {'/'};
	cli::array<System::String^,1> ^ArrayChamps = aStart->Split(ChampsSep,System::StringSplitOptions::RemoveEmptyEntries);
	if( ArrayChamps->Length < 2)
		return DEVIO_NO_OK;
	try{
		pExceptionPeriod->usStartDay = System::Convert::ToInt16(ArrayChamps[0]);
		pExceptionPeriod->usStartMonth = System::Convert::ToInt16(ArrayChamps[1]);
	}
	catch(System::Exception^ )
	{
		return DEVIO_NO_OK;
	}
	CHAR achStop[DEVIO_LEN_ADDRESS + 1];
	memset(achStop,0,DEVIO_LEN_ADDRESS + 1);
	GET_STRING_ATTRIBUTE(exceptionPeriodElement, TREND_XML_TIME_ZONE_ATTRIBUT_STOP, achStop, Mandatory)
	System::String ^aStop = gcnew System::String(achStop);
	if(System::String::IsNullOrEmpty(aStop))
		return DEVIO_NO_OK;
	ArrayChamps = aStop->Split(ChampsSep,System::StringSplitOptions::RemoveEmptyEntries);
	if( ArrayChamps->Length < 2)
		return DEVIO_NO_OK;
	try{
		pExceptionPeriod->usStopDay = System::Convert::ToInt16(ArrayChamps[0]);
		pExceptionPeriod->usStopMonth = System::Convert::ToInt16(ArrayChamps[1]);
	}
	catch(System::Exception^ )
	{
		return DEVIO_NO_OK;
	}
	GET_STRING_ATTRIBUTE(exceptionPeriodElement,TREND_XML_TIME_ZONE_ATTRIBUT_USE,pExceptionPeriod->achUse,Optional)
	GET_INTEGER_ATTRIBUTE_2(exceptionPeriodElement, TREND_XML_TIME_ZONE_ATTRIBUT_PRIORITY, pExceptionPeriod->usPriority, Optional,1)
	GET_STRING_ATTRIBUTE(exceptionPeriodElement, TREND_XML_TIME_ZONE_ATTRIBUT_ACTION, pExceptionPeriod->achAction, Optional)
	const XmlString dayElementName = isolat1ToUTF8(TREND_XML_TIME_ZONE_NODE_DAY);
	xmlNodePtr childNode = exceptionPeriodElement->children;
	while ( childNode )
	{
		if ( childNode->type == XML_ELEMENT_NODE && childNode->name == dayElementName )
		{
			PIQ3_TIME_ZONE_DAY pDay = IQ3AllocDay();
			if ( !pDay )
				return DEVIO_SYSTEM_ERROR;
			IQ3AddExceptionPeriodDay(pExceptionPeriod, pDay);
			USHORT usErreur = readDayElement(childNode, pDay);
			if ( usErreur != DEVIO_OK )
				return usErreur;
		}
		childNode = childNode->next;
	}
	return DEVIO_OK;
}

USHORT readPlanningElement(xmlNodePtr planningElement, PIQ3_TIME_ZONE_PLANNING pPlanning)
{
	// Lire les attributs
	GET_STRING_ATTRIBUTE(planningElement, TREND_XML_TIME_ZONE_ATTRIBUT_ID, pPlanning->achIDPlanning, Optional)
	GET_STRING_ATTRIBUTEUTF8(planningElement, TREND_XML_TIME_ZONE_ATTRIBUT_NAME, pPlanning->achName, Optional)
	GET_STRING_ATTRIBUTE(planningElement, TREND_XML_TIME_ZONE_ATTRIBUT_CURRENT_VALUE, pPlanning->achCurrentValue, Optional)
	// Lire les jours
	xmlNodePtr daysElement = getChildElement(planningElement, TREND_XML_TIME_ZONE_NODE_DAYS);	
	if ( daysElement )	
	{
		const XmlString dayElementName = isolat1ToUTF8(TREND_XML_TIME_ZONE_NODE_DAY);
		xmlNodePtr childNode = daysElement->children;
		while ( childNode )
		{
			if ( childNode->type == XML_ELEMENT_NODE && childNode->name == dayElementName )
			{
				PIQ3_TIME_ZONE_DAY pDay = IQ3AllocDay();
				if ( !pDay )
					return DEVIO_SYSTEM_ERROR;
				IQ3AddPlanningDay(pPlanning, pDay);
				USHORT usErreur = readDayElement(childNode, pDay);
				if ( usErreur != DEVIO_OK )
					return usErreur;
			}
			childNode = childNode->next;
		}
	}
	// Lire les périodes d'exception
	xmlNodePtr exceptionsElement = getChildElement(planningElement, TREND_XML_TIME_ZONE_NODE_EXCEPTIONS);
	if ( exceptionsElement )
	{
		const XmlString exceptionPeriodElementName = isolat1ToUTF8(TREND_XML_TIME_ZONE_NODE_EXCEPTION_PERIOD);
		xmlNodePtr childNode = exceptionsElement->children;
		while ( childNode )
		{
			if ( childNode->type == XML_ELEMENT_NODE && childNode->name == exceptionPeriodElementName )
			{
				PIQ3_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = IQ3AllocExceptionPeriod();
				if ( !pExceptionPeriod )
					return DEVIO_SYSTEM_ERROR;
				IQ3AddExceptionPeriod(pPlanning, pExceptionPeriod);
				USHORT usErreur = readExceptionPeriodElement(childNode, pExceptionPeriod);
				if ( usErreur != DEVIO_OK )
					return usErreur;
			}
			childNode = childNode->next;
		}
	}
	return DEVIO_OK;
}

USHORT TrendReadPhV2(xmlNodePtr rootElement, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder)
{
	PIQ3_TIME_ZONE_PLANNINGS pPlannings = (PIQ3_TIME_ZONE_PLANNINGS) pFileOrder->pPlanningsV2;
	pPlannings = IQ3AllocPlannings();
	if ( !pPlannings )
		return DEVIO_SYSTEM_ERROR;
	pFileOrder->pPlanningsV2 = pPlannings;
	xmlNodePtr planningsElement = getChildElement(rootElement, TREND_XML_TIME_ZONE_NODE_PLANNINGS);
	if ( !planningsElement )
		return DEVIO_OK;
	const XmlString planningElementName = isolat1ToUTF8(TREND_XML_TIME_ZONE_NODE_PLANNING);
	xmlNodePtr childNode = planningsElement->children;
	while ( childNode )
	{
		if ( childNode->type == XML_ELEMENT_NODE && childNode->name == planningElementName )
		{
			PIQ3_TIME_ZONE_PLANNING pPlanning = IQ3AllocPlanning();
			if ( !pPlanning )
				return DEVIO_SYSTEM_ERROR;
			IQ3AddPlanning(pPlannings, pPlanning);
			USHORT usErreur = readPlanningElement(childNode, pPlanning);
			if ( usErreur != DEVIO_OK )
				return usErreur;
		}
		childNode = childNode->next;
	}
	return DEVIO_OK;


	

	return DEVIO_OK;
}
void writeInstantElement(xmlNodePtr InstantElement, PIQ3_TIME_ZONE_INSTANT pInstant)
{
	setAttribute(InstantElement, TREND_XML_TIME_ZONE_ATTRIBUT_ID, pInstant->achIDInstant);
	System::String ^Hour;
	Hour = System::Int16(pInstant->usHour).ToString("00") + ":" + System::Int16(pInstant->usMinute).ToString("00");
	CHAR achHour[DEVIO_LEN_ADDRESS + 1];
	memset((PSZ)achHour , 0, DEVIO_LEN_ADDRESS + 1);
	sprintf((PSZ) achHour, "%s", (char*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(Hour).ToPointer());
	setAttribute(InstantElement, TREND_XML_TIME_ZONE_ATTRIBUT_HOUR,achHour);
	setAttribute(InstantElement, TREND_XML_TIME_ZONE_ATTRIBUT_VALUE, pInstant->achValue);
	setAttribute(InstantElement, TREND_XML_TIME_ZONE_ATTRIBUT_ACTION, "modif");
}
void writeDayElement(xmlNodePtr dayElement, PIQ3_TIME_ZONE_DAY pDay)
{
	std::string idDay;
	switch ( pDay->eIDDay )
	{
		case DEVIO_TIME_ZONE_ID_DAY_SUNDAY: idDay = TREND_XML_TIME_ZONE_VALUE_SUNDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_MONDAY: idDay = TREND_XML_TIME_ZONE_VALUE_MONDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_TUESDAY: idDay = TREND_XML_TIME_ZONE_VALUE_TUESDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY: idDay = TREND_XML_TIME_ZONE_VALUE_WEDNESDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_THURSDAY: idDay = TREND_XML_TIME_ZONE_VALUE_THURSDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_FRIDAY: idDay = TREND_XML_TIME_ZONE_VALUE_FRIDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_SATURDAY: idDay = TREND_XML_TIME_ZONE_VALUE_SATURDAY; break;
		case DEVIO_TIME_ZONE_ID_DAY_EVERYDAY: idDay = TREND_XML_TIME_ZONE_VALUE_EVERYDAY; break;
	}
	setAttribute( dayElement, TREND_XML_TIME_ZONE_ATTRIBUT_ID, idDay.c_str() );
	PIQ3_TIME_ZONE_INSTANT pInstant = pDay->pFirstInstant;
	while ( pInstant )
	{
		xmlNodePtr InstantElement = addChildElement(dayElement, TREND_XML_TIME_ZONE_NODE_TIME_INSTANT);
		writeInstantElement(InstantElement, pInstant);
		pInstant = pInstant->pNextInstant;
	}
}

void writeExceptionPeriodElement(xmlNodePtr exceptionPeriodElement, PIQ3_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod )
{
	setAttribute(exceptionPeriodElement, TREND_XML_TIME_ZONE_ATTRIBUT_ID, pExceptionPeriod->achIDExceptionPeriod);
	setAttributeUTF8(exceptionPeriodElement, TREND_XML_TIME_ZONE_ATTRIBUT_NAME, pExceptionPeriod->achName);
	//debut
	System::String ^Date;
	Date = System::Int16(pExceptionPeriod->usStartDay).ToString("00") + "/" + System::Int16(pExceptionPeriod->usStartMonth).ToString("00");
	CHAR achDate[DEVIO_LEN_ADDRESS + 1];
	memset((PSZ)achDate , 0, DEVIO_LEN_ADDRESS + 1);
	sprintf((PSZ) achDate, "%s", (char*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(Date).ToPointer());
	setAttribute(exceptionPeriodElement, TREND_XML_TIME_ZONE_ATTRIBUT_START, achDate);
	//fin
	memset((PSZ)achDate , 0, DEVIO_LEN_ADDRESS + 1);
	Date = System::Int16(pExceptionPeriod->usStopDay).ToString("00") + "/" + System::Int16(pExceptionPeriod->usStopMonth).ToString("00");
	sprintf((PSZ) achDate, "%s", (char*)System::Runtime::InteropServices::Marshal::StringToHGlobalAnsi(Date).ToPointer());
	setAttribute(exceptionPeriodElement, TREND_XML_TIME_ZONE_ATTRIBUT_STOP, achDate);
	setAttribute(exceptionPeriodElement, TREND_XML_TIME_ZONE_ATTRIBUT_USE, pExceptionPeriod->achUse);
	setAttribute(exceptionPeriodElement, TREND_XML_TIME_ZONE_ATTRIBUT_PRIORITY, pExceptionPeriod->usPriority);
	setAttribute(exceptionPeriodElement, TREND_XML_TIME_ZONE_ATTRIBUT_ACTION, "modif");
	PIQ3_TIME_ZONE_DAY pDay = pExceptionPeriod->pFirstDay;
	while ( pDay )
	{
		xmlNodePtr dayElement = addChildElement(exceptionPeriodElement, TREND_XML_TIME_ZONE_NODE_DAY);
		writeDayElement(dayElement, pDay);
		pDay = pDay->pNextDay;
	}
}

void writePlanningElement(xmlNodePtr planningElement, PIQ3_TIME_ZONE_PLANNING pPlanning)
{
	// Ecrire les attributs
	setAttribute(planningElement, TREND_XML_TIME_ZONE_ATTRIBUT_ID, pPlanning->achIDPlanning);
	setAttributeUTF8(planningElement, TREND_XML_TIME_ZONE_ATTRIBUT_NAME, pPlanning->achName);
	setAttribute(planningElement, TREND_XML_TIME_ZONE_ATTRIBUT_CURRENT_VALUE, pPlanning->achCurrentValue);
	// Ecrire les jours
	xmlNodePtr daysElement = addChildElement(planningElement, TREND_XML_TIME_ZONE_NODE_DAYS);
	PIQ3_TIME_ZONE_DAY pDay = pPlanning->pFirstDay;
	while ( pDay )
	{
		xmlNodePtr dayElement = addChildElement(daysElement, TREND_XML_TIME_ZONE_NODE_DAY);
		writeDayElement(dayElement, pDay);
		pDay = pDay->pNextDay;
	}
	// Ecrire les périodes d'exception
	xmlNodePtr exceptionsElement = addChildElement(planningElement, TREND_XML_TIME_ZONE_NODE_EXCEPTIONS);
	PIQ3_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = pPlanning->pFirstExceptionPeriod;
	while ( pExceptionPeriod )
	{
		xmlNodePtr exceptionPeriodElement = addChildElement(exceptionsElement, TREND_XML_TIME_ZONE_NODE_EXCEPTION_PERIOD);
		writeExceptionPeriodElement(exceptionPeriodElement, pExceptionPeriod);
		pExceptionPeriod = pExceptionPeriod->pNextExceptionPeriod;
	}
}

void TrendWritePhV2(xmlNodePtr rootElement, PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder)
{
	xmlNodePtr planningsElement = addChildElement(rootElement, TREND_XML_TIME_ZONE_NODE_PLANNINGS);
	PIQ3_TIME_ZONE_PLANNINGS pPlannings = (PIQ3_TIME_ZONE_PLANNINGS) pFileOrder->pPlanningsV2;
	PIQ3_TIME_ZONE_PLANNING pPlanning = pPlannings->pFirstPlanning;
	while ( pPlanning )
	{
		xmlNodePtr planningElement = addChildElement(planningsElement, TREND_XML_TIME_ZONE_NODE_PLANNING);
		writePlanningElement(planningElement, pPlanning);
		pPlanning = pPlanning->pNextPlanning;
	}
}

VOID IQ3FreeInstant(PIQ3_TIME_ZONE_INSTANT pInstant)
{
	delete pInstant;
}

VOID IQ3FreeDay(PIQ3_TIME_ZONE_DAY pDay)
{
	PIQ3_TIME_ZONE_INSTANT pInstant = pDay->pFirstInstant;
	while ( pInstant )
	{
		PIQ3_TIME_ZONE_INSTANT pNextInstant = pInstant->pNextInstant;
		IQ3FreeInstant(pInstant);
		pInstant = pNextInstant;
	}
	delete pDay;
}

VOID IQ3FreeExceptionPeriod(PIQ3_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod)
{
	PIQ3_TIME_ZONE_DAY pDay = pExceptionPeriod->pFirstDay;
	while ( pDay )
	{
		PIQ3_TIME_ZONE_DAY pNextDay = pDay->pNextDay;
		IQ3FreeDay(pDay);
		pDay = pNextDay;
	}
	delete pExceptionPeriod;
}
VOID IQ3FreePlanning(PIQ3_TIME_ZONE_PLANNING pPlanning)
{
	PIQ3_TIME_ZONE_DAY pDay = pPlanning->pFirstDay;
	while ( pDay )
	{
		PIQ3_TIME_ZONE_DAY pNextDay = pDay->pNextDay;
		IQ3FreeDay(pDay);
		pDay = pNextDay;
	}
	PIQ3_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = pPlanning->pFirstExceptionPeriod;
	while ( pExceptionPeriod )
	{
		PIQ3_TIME_ZONE_EXCEPTION_PERIOD pNextExceptionPeriod = pExceptionPeriod->pNextExceptionPeriod;
		IQ3FreeExceptionPeriod(pExceptionPeriod);
		pExceptionPeriod = pNextExceptionPeriod;
	}
	delete pPlanning;
}

USHORT TrendFreePhV2(PDEVIO_TIME_ZONE_FILE_ORDER pFileOrder)
{
	PIQ3_TIME_ZONE_PLANNINGS pPlannings = (PIQ3_TIME_ZONE_PLANNINGS) pFileOrder->pPlanningsV2;
	if(!pPlannings)
		return DEVIO_NO_OK;
	PIQ3_TIME_ZONE_PLANNING pPlanning = pPlannings->pFirstPlanning;
	while ( pPlanning )
	{
		PIQ3_TIME_ZONE_PLANNING pNextPlanning = pPlanning->pNextPlanning;
		IQ3FreePlanning(pPlanning);
		pPlanning = pNextPlanning;
	}
	delete pPlannings;
	return DEVIO_OK;
}