#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4091)
#endif


#define INCL_BASE
#include <windows.h>	       

#include <direct.h>

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>

#include <sys\types.h>
#include <sys\stat.h>
 
#include "DevIO.h"
#include "DevIoKit.h"

#include "DevIODbManagement.h"

#include "DevIOIdParameters.h"

#include "libxml/parser.h"
#include "libxml/tree.h"
#include <libxml/xmlreader.h>

#include "TelyoXmlDiscoveryImportSetupDll.h"

#include <map>
#include <string>
#include <set>
#include <sstream>

#define MAX_TBOX_REFERENCES 15
#define MAX_SIZE_PARAMETERS_VALUE	256
#define TCOMM_IO_DIGITAL_MAX_LEN    1600
#define TCOMM_IO_ANALOG16_MAX_LEN   125
#define TCOMM_IO_ANALOG32_MAX_LEN   62

#include "twinsoft.tlh"
// twinsoft.tlh et twinsoft.tli incorporent la librairie de l'activeX Twinsoft
// Ils peuvent être regénérer avec la ligne suivante aprés avoir installer L'outil Twinsoft de SEMAPHORE dans le repertoire par défaut  
//#import "C:\\Program Files\\Techno Trade\\TWinSoft\\twinsoft.exe"
using namespace TWinSoft;

#ifdef __cplusplus
extern "C" {
#endif

extern  USHORT DevIODiscoveryObject(HANDLE psHandle, // Handle du contexte de découverte
				   PSZ    pszEquipmentInterface,
				   USHORT usStartStop, // début ou fin de découverte de l'objet (ex un bloc)
				   USHORT usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
				   PVOID  psDBStruct, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
				   USHORT usNumberOfOthersParameters,
				   PDEVIO_DISCOVERY_OTHERS_PARAMETERS psParameters, // paramètres suplémentaire associé à l'objet.
				   USHORT usStatus,ULONG  ulInfoFlag); // status OK ou non de la découverte..
extern USHORT  DevIODiscoveryStop(HANDLE psHandle, _DEVIO_EQUIPMENT sDevioEquipment,
								USHORT usStatus);

extern DEVIO_API USHORT DevIOGetPassport(PSZ pszName,
										 _DEVIO_OBJECT_HANDLE hDevIOHandle,
										 _PDEVIO_PASSPORT psPassport) ;

#ifdef __cplusplus
}
#endif

int iNbAlarm;

typedef std::pair <long, ITagnamePtr> IntTag_Pair;
typedef std::pair <long, IChronoPtr> IntChrono_Pair;
typedef std::pair <long, ISamplingPtr> IntSampling_Pair;
typedef std::pair <long, IAlarmPtr> IntAlarm_Pair;
typedef std::pair <std::string,_DEVIO_DATA> NameData_Pair;
typedef std::pair <int,_DEVIO_DATA> IntData_Pair;


std::map<long,IChronoPtr> DigitalChronos;
std::map<long,IChronoPtr> AnalogChronos;
std::map<long,ISamplingPtr> Samplings;
std::map<long,IAlarmPtr> Alarms;

std::map<long,ITagnamePtr> DigitalIOs;
std::map<long,ITagnamePtr> Analog16IOs;
std::map<long,ITagnamePtr> Analog32IOs;
std::map<long,ITagnamePtr> FloatIOs;
std::map<long,ITagnamePtr> TextIOs;
std::map <std::string,_DEVIO_DATA>    devioIOs;
std::map <int,_DEVIO_DATA>    alarmLinkIOs;


bool b32bits; //RTU Tbox 32 bit
static bool bNewHistoLink; //Nouvelle variabel pour le lien de l'hisotrique
static bool bUseDesc; // utilisé la description de la donnée


bool operator<(const _DEVIO_DATA &lhs,const _DEVIO_DATA &rhs)
{
	return true;
}

void GetInfoBloc(std::map<long,ITagnamePtr> Map ,std::map <long, ITagnamePtr>::iterator Iter,int iOffset,long lMaxLen,bool* pbBloc,bool* pbNew,bool* pbLast,PLONG plNumBloc,PLONG plNbDataBloc)
{

	*pbBloc = false;
	*pbLast = false;
	*pbNew = false;
	if((	Map.find(Iter->first + iOffset) != Map.end())&&
	  (	Map.find(Iter->first - iOffset) != Map.end())		)
	{
		(*plNbDataBloc)++;
		*pbBloc = true;
	}
	else if(Map.find(Iter->first + iOffset) != Map.end())
	{
		(*plNbDataBloc)=1;
		*pbBloc = true;
		*pbNew =  true;
		(*plNumBloc)++;
	}
	else if(Map.find(Iter->first - iOffset ) != Map.end())
	{
		(*plNbDataBloc)++;
		*pbBloc = true;
		*pbLast = true;
	}
	else
	{
		(*plNbDataBloc) = 0;
	}
	if((*plNbDataBloc) == lMaxLen)
	{
		*pbLast = true;
	}
	if((*plNbDataBloc) > lMaxLen)
	{
		*pbNew =  true;
		(*plNumBloc)++;
		(*plNbDataBloc) = 1;
	}

}
void FlushTboxFloatIOs(PTELYO_XML_DEVICE_REQUEST psDevice)
{

	std::map <long, ITagnamePtr>::iterator Iter;
 
	long lNumBloc=0;
	long lNbDataBloc=0;
	bool bBloc;
	bool bLast;
	bool bNew;

	for(Iter = FloatIOs.begin( ); Iter != FloatIOs.end( ); Iter++ )
	{	
		USHORT usErreur;
		_DEVIO_BLOC sBloc;
		_DEVIO_DATA sData;
		USHORT usNumberOfParameters = 0 ;
		DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_TBOX_REFERENCES];
		CHAR achParametersValue[MAX_TBOX_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
		memset(&sData,0,sizeof(sData));
		memset(&sBloc,0,sizeof(sBloc));
		int iOffset=2;
		GetInfoBloc(FloatIOs,Iter,iOffset,TCOMM_IO_ANALOG32_MAX_LEN,&bBloc,&bNew,&bLast,&lNumBloc,&lNbDataBloc);
		if(bBloc && bNew)
		{
			sprintf( (PSZ)sBloc.sHeader.aucName,"BLOC_FLOAT_%d",lNumBloc);
			sprintf( (PSZ)sBloc.sHeaderIO.aucAddress,"ANA32");
			sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			sBloc.sHeaderIO.ulPeriodicity = 1000;
			sprintf( (PSZ) sBloc.sHeaderIO.aucParameters,"-SINGLEWRITE");
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									 DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 0, // pas de paramètres
									 NULL, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK,DEVIO_NO_FLAG ); // status OK ou non de la découverte..
		}

		ITagnamePtr tag = Iter->second;

		memcpy(sData.sHeader.aucName,(char*) tag->Name,min((DEVIO_LEN_OBJECT_NAME+1),tag->Name.length()));
		try
		{
			sprintf((PCHAR) sData.sHeaderIO.aucAddress,"ANA32(%d)",tag->ModbusAddress);
		}
		catch(_com_error &)
		{
			sprintf((PCHAR) sData.sHeaderIO.aucAddress,"ANA32(%d)",tag->Address);
		}
		try{
			if(tag->WriteAllowed == VARIANT_TRUE)
				sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT ;
			else
				sData.sHeaderIO.usIOType = DEVIO_INPUT ;
		}
		catch(_com_error &)
		{
			sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT ;
		}

		if(!bBloc)
		{
			sData.sHeaderIO.ulPeriodicity = 1000;
		}
		if(bUseDesc && tag->Comment.length())
		{
			asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
			memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
			memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Comment,min(tag->Comment.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
			usNumberOfParameters++;
		}
		else
		{
			asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
			memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
			memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Name,min(tag->Name.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
			usNumberOfParameters++;
		}

		try
		{
			if(tag->AnalogUnit.length())
			{
				asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_UNIT;
				asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
				memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
				memcpy(achParametersValue[usNumberOfParameters], (char*) tag->AnalogUnit,min(tag->AnalogUnit.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
				usNumberOfParameters++;
			}
		}
		catch(_com_error &)
		{
		}

		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									 DEVIO_DATA_FLOAT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 usNumberOfParameters, // pas de paramètres
									 asParameters, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK ,DEVIO_NO_FLAG); // status OK ou non de la découverte..
		if(!usErreur)
		{
			devioIOs.insert(NameData_Pair(std::string((char*)tag->Name),sData));
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
										   psDevice->achInterfaceEquipment,
										   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
										   DEVIO_DATA_FLOAT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											&sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											usNumberOfParameters, // pas de paramètres
											asParameters, // paramètres suplémentaire associé à l'objet.
											DEVIO_OK ,DEVIO_NO_FLAG); // status OK ou non de la découverte..
		}
		if(bBloc && bLast)
		{
			sprintf( (PSZ)sBloc.sHeader.aucName,"BLOC_FLOAT_%d",lNumBloc);
			sprintf( (PSZ)sBloc.sHeaderIO.aucAddress,"ANA32");
			sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			sBloc.sHeaderIO.ulPeriodicity = 1000;
			sprintf( (PSZ) sBloc.sHeaderIO.aucParameters,"-SINGLEWRITE");
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
									 DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 0, // pas de paramètres
									 NULL, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK ,DEVIO_NO_FLAG); // status OK ou non de la découverte..
		}		
	}
}

void FlushTboxAnalog32IOs(PTELYO_XML_DEVICE_REQUEST psDevice)
{

	std::map <long, ITagnamePtr>::iterator Iter;
 
	long lNumBloc=0;
	long lNbDataBloc=0;
	bool bBloc;
	bool bLast;
	bool bNew;
	USHORT usObjectType;

	
	for(Iter = Analog32IOs.begin( ); Iter != Analog32IOs.end( ); Iter++ )
	{	
		USHORT usErreur;
		_DEVIO_BLOC sBloc;
		_DEVIO_DATA sData;
		USHORT usNumberOfParameters = 0 ;
		DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_TBOX_REFERENCES];
		CHAR achParametersValue[MAX_TBOX_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
		memset(&sData,0,sizeof(sData));
		memset(&sBloc,0,sizeof(sBloc));
		int iOffset=2;
		GetInfoBloc(Analog32IOs,Iter,iOffset,TCOMM_IO_ANALOG32_MAX_LEN,&bBloc,&bNew,&bLast,&lNumBloc,&lNbDataBloc);
		if(bBloc && bNew)
		{
			sprintf( (PSZ)sBloc.sHeader.aucName,"BLOC_ANA32_%d",lNumBloc);
			sprintf( (PSZ)sBloc.sHeaderIO.aucAddress,"ANA32");
			sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			sBloc.sHeaderIO.ulPeriodicity = 1000;
			sprintf( (PSZ) sBloc.sHeaderIO.aucParameters,"-SINGLEWRITE");
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									 DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 0, // pas de paramètres
									 NULL, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK ,DEVIO_NO_FLAG); // status OK ou non de la découverte..
		}

		ITagnamePtr tag = Iter->second;

		memcpy(sData.sHeader.aucName,(char*) tag->Name,min((DEVIO_LEN_OBJECT_NAME+1),tag->Name.length()));
		try
		{
			sprintf((PCHAR) sData.sHeaderIO.aucAddress,"ANA32(%d)",tag->ModbusAddress);
		}
		catch(_com_error &)
		{
			sprintf((PCHAR) sData.sHeaderIO.aucAddress,"ANA32(%d)",tag->Address);
		}
		try{
			if(tag->WriteAllowed == VARIANT_TRUE)
				sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT ;
			else
				sData.sHeaderIO.usIOType = DEVIO_INPUT ;
		}
		catch(_com_error &)
		{
			sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT ;
		}

		usObjectType = DEVIO_DATA_ULONG;
		if(tag->Format == TagFormatByte)
		{
			if(tag->Signed == VARIANT_TRUE)
				usObjectType = DEVIO_DATA_CHAR;
			else
				usObjectType = DEVIO_DATA_BYTE;
		}
		else if(tag->Format == TagFormatWord)
		{
			if(tag->Signed == VARIANT_TRUE)
				usObjectType = DEVIO_DATA_SHORT;
			else
				usObjectType = DEVIO_DATA_USHORT;
		}
		else if(tag->Format == TagFormatLong)
		{
			if(tag->Signed == VARIANT_TRUE)
				usObjectType = DEVIO_DATA_LONG;
			else
				usObjectType = DEVIO_DATA_ULONG;
		}
		else if(tag->Format == TagFormatFloat)
		{
			usObjectType = DEVIO_DATA_FLOAT;
		}

		if(!bBloc)
		{
			sData.sHeaderIO.ulPeriodicity = 1000;
		}
		
		if(bUseDesc && tag->Comment.length())
		{
			asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
			memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
			memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Comment,min(tag->Comment.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
			usNumberOfParameters++;
		}
		else
		{
			asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
			memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
			memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Name,min(tag->Name.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
			usNumberOfParameters++;
		}
		try
		{
			if(tag->AnalogUnit.length())
			{
				asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_UNIT;
				asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
				memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
				memcpy(achParametersValue[usNumberOfParameters], (char*) tag->AnalogUnit,min(tag->AnalogUnit.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
				usNumberOfParameters++;
			}
		}
		catch(_com_error &)
		{
		}

		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									 usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 usNumberOfParameters, // pas de paramètres
									 asParameters, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK ,DEVIO_NO_FLAG); // status OK ou non de la découverte..
		if(!usErreur)
		{
			devioIOs.insert(NameData_Pair(std::string((char*)tag->Name),sData));
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
										   psDevice->achInterfaceEquipment,
										   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
										   usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											&sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											usNumberOfParameters, // pas de paramètres
											asParameters, // paramètres suplémentaire associé à l'objet.
											DEVIO_OK ,DEVIO_NO_FLAG); // status OK ou non de la découverte..
		}
		if(bBloc && bLast)
		{
			sprintf( (PSZ)sBloc.sHeader.aucName,"BLOC_ANA32_%d",lNumBloc);
			sprintf( (PSZ)sBloc.sHeaderIO.aucAddress,"ANA32");
			sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			sBloc.sHeaderIO.ulPeriodicity = 1000;
			sprintf( (PSZ) sBloc.sHeaderIO.aucParameters,"-SINGLEWRITE");
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
									 DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 0, // pas de paramètres
									 NULL, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK,DEVIO_NO_FLAG ); // status OK ou non de la découverte..
		}		
	}
}

void FlushTboxAnalog16IOs(PTELYO_XML_DEVICE_REQUEST psDevice)
{

	std::map <long, ITagnamePtr>::iterator Iter;
 
	long lNumBloc=0;
	long lNbDataBloc=0;
	bool bBloc;
	bool bLast;
	bool bNew;
	USHORT usObjectType;

	
	for(Iter = Analog16IOs.begin( ); Iter != Analog16IOs.end( ); Iter++ )
	{	
		USHORT usErreur;
		_DEVIO_BLOC sBloc;
		_DEVIO_DATA sData;
		USHORT usNumberOfParameters = 0 ;
		DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_TBOX_REFERENCES];
		CHAR achParametersValue[MAX_TBOX_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
		memset(&sData,0,sizeof(sData));
		memset(&sBloc,0,sizeof(sBloc));
		GetInfoBloc(Analog16IOs,Iter,1,TCOMM_IO_ANALOG16_MAX_LEN,&bBloc,&bNew,&bLast,&lNumBloc,&lNbDataBloc);
		if(bBloc && bNew)
		{
			sprintf( (PSZ)sBloc.sHeader.aucName,"BLOC_ANA16_%d",lNumBloc);
			sprintf( (PSZ)sBloc.sHeaderIO.aucAddress,"ANA16%i",(int) Iter->first);
			sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			sBloc.sHeaderIO.ulPeriodicity = 1000;
			sprintf( (PSZ) sBloc.sHeaderIO.aucParameters,"-SINGLEWRITE");
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									 DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 0, // pas de paramètres
									 NULL, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK,DEVIO_NO_FLAG ); // status OK ou non de la découverte..
		}

		ITagnamePtr tag = Iter->second;

		memcpy(sData.sHeader.aucName,(char*) tag->Name,min((DEVIO_LEN_OBJECT_NAME+1),tag->Name.length()));
		try{
			sprintf((PCHAR) sData.sHeaderIO.aucAddress,"ANA16(%d)",tag->ModbusAddress);
		}
		catch(_com_error &)
		{
			sprintf((PCHAR) sData.sHeaderIO.aucAddress,"ANA16(%d)",tag->Address);
		}
		try{
			if(tag->WriteAllowed == VARIANT_TRUE)
				sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT ;
			else
				sData.sHeaderIO.usIOType = DEVIO_INPUT ;
		}
		catch(_com_error &)
		{
			sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT ;
		}

		usObjectType = DEVIO_DATA_USHORT;
		if(tag->Format == TagFormatByte)
		{
			if(tag->Signed == VARIANT_TRUE)
				usObjectType = DEVIO_DATA_CHAR;
			else
				usObjectType = DEVIO_DATA_BYTE;
		}
		else if(tag->Format == TagFormatWord)
		{
			if(tag->Signed == VARIANT_TRUE)
				usObjectType = DEVIO_DATA_SHORT;
			else
				usObjectType = DEVIO_DATA_USHORT;
		}

		if(!bBloc)
		{
			sData.sHeaderIO.ulPeriodicity = 1000;
		}
		
		if(bUseDesc && tag->Comment.length())
		{
			asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
			memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
			memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Comment,min(tag->Comment.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
			usNumberOfParameters++;
		}
		else
		{
			asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
			memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
			memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Name,min(tag->Name.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
			usNumberOfParameters++;
		}
		try
		{
			if(tag->AnalogUnit.length())
			{
				asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_UNIT;
				asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
				memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
				memcpy(achParametersValue[usNumberOfParameters], (char*) tag->AnalogUnit,min(tag->AnalogUnit.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
				usNumberOfParameters++;
			}
		}
		catch(_com_error &)
		{
		}
		
		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									 usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 usNumberOfParameters, // pas de paramètres
									 asParameters, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK ,DEVIO_NO_FLAG); // status OK ou non de la découverte..
		if(!usErreur)
		{
			devioIOs.insert(NameData_Pair(std::string((char*)tag->Name),sData));
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
										   psDevice->achInterfaceEquipment,
										   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
										   usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											&sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											usNumberOfParameters, // pas de paramètres
											asParameters, // paramètres suplémentaire associé à l'objet.
											DEVIO_OK ,DEVIO_NO_FLAG); // status OK ou non de la découverte..
		}
		if(bBloc && bLast)
		{
			sprintf( (PSZ)sBloc.sHeader.aucName,"BLOC_ANA16_%d",lNumBloc);
			sprintf( (PSZ)sBloc.sHeaderIO.aucAddress,"ANA16(%d)",(int) Iter->first);
			sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			sBloc.sHeaderIO.ulPeriodicity = 1000;
			sprintf( (PSZ) sBloc.sHeaderIO.aucParameters,"-SINGLEWRITE");
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
									 DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 0, // pas de paramètres
									 NULL, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK,DEVIO_NO_FLAG ); // status OK ou non de la découverte..
		}		
	}
}

void FlushTboxDigitalIOs(PTELYO_XML_DEVICE_REQUEST psDevice)
{

	std::map <long, ITagnamePtr>::iterator Iter;
 
	long lNumBloc=0;
	long lNbDataBloc=0;
	bool bBloc;
	bool bLast;
	bool bNew;

	
	for(Iter = DigitalIOs.begin( ); Iter != DigitalIOs.end( ); Iter++ )
	{	
		USHORT usErreur;
		_DEVIO_BLOC sBloc;
		_DEVIO_DATA sData;
		USHORT usNumberOfParameters = 0 ;
		DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_TBOX_REFERENCES];
		CHAR achParametersValue[MAX_TBOX_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
		memset(&sData,0,sizeof(sData));
		memset(&sBloc,0,sizeof(sBloc));
		GetInfoBloc(DigitalIOs,Iter,1,TCOMM_IO_DIGITAL_MAX_LEN,&bBloc,&bNew,&bLast,&lNumBloc,&lNbDataBloc);
		if(bBloc && bNew)
		{
			sprintf( (PSZ)sBloc.sHeader.aucName,"BLOC_DIG_%d",lNumBloc);
			sprintf( (PSZ)sBloc.sHeaderIO.aucAddress,"DIG");
			sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			sBloc.sHeaderIO.ulPeriodicity = 1000;
			sprintf( (PSZ) sBloc.sHeaderIO.aucParameters,"-SINGLEWRITE");
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									 DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 0, // pas de paramètres
									 NULL, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK,DEVIO_NO_FLAG ); // status OK ou non de la découverte..
		}

		ITagnamePtr tag = Iter->second;

		memcpy(sData.sHeader.aucName,(char*) tag->Name,min((DEVIO_LEN_OBJECT_NAME+1),tag->Name.length()));
		try
		{
			sprintf((PCHAR) sData.sHeaderIO.aucAddress,"DIG(%d)",tag->ModbusAddress);
		} 
		catch(_com_error &)
		{
			sprintf((PCHAR) sData.sHeaderIO.aucAddress,"DIG(%d)",tag->Address);
		}
		try{
			if(tag->WriteAllowed == VARIANT_TRUE)
				sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT ;
			else
				sData.sHeaderIO.usIOType = DEVIO_INPUT ;
		}
		catch(_com_error &)
		{
			sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT ;
		}

		if(!bBloc)
		{
			sData.sHeaderIO.ulPeriodicity = 1000;
		}		
		if(bUseDesc && tag->Comment.length())
		{
			asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
			memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
			memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Comment,min(tag->Comment.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
			usNumberOfParameters++;
		}
		else
		{
			asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
			memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
			memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Name,min(tag->Name.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
			usNumberOfParameters++;
		}
		try
		{
			if(tag->DigitalStateOn.length())
			{
				asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_HIGHT_STATE;
				asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
				memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
				memcpy(achParametersValue[usNumberOfParameters], (char*) tag->DigitalStateOn,min(tag->DigitalStateOn.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
				usNumberOfParameters++;
			}
			if(tag->DigitalStateOff.length())
			{
				asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_LOW_STATE;
				asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
				memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
				memcpy(achParametersValue[usNumberOfParameters], (char*) tag->DigitalStateOff,min(tag->DigitalStateOff.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
				usNumberOfParameters++;
			}
		}
		catch(_com_error &)
		{
		}
		

		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									 DEVIO_DATA_BOOL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 usNumberOfParameters, // pas de paramètres
									 asParameters, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK, DEVIO_NO_FLAG ); // status OK ou non de la découverte..
		if(!usErreur)
		{
			devioIOs.insert(NameData_Pair(std::string((char*)tag->Name),sData));
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
										   psDevice->achInterfaceEquipment,
										   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
										   DEVIO_DATA_BOOL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											&sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											usNumberOfParameters, // pas de paramètres
											asParameters, // paramètres suplémentaire associé à l'objet.
											DEVIO_OK, DEVIO_NO_FLAG ); // status OK ou non de la découverte..
		}
		if(bBloc && bLast)
		{
			sprintf( (PSZ)sBloc.sHeader.aucName,"BLOC_DIG_%d",lNumBloc);
			sprintf( (PSZ)sBloc.sHeaderIO.aucAddress,"DIG");
			sBloc.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			sBloc.sHeaderIO.ulPeriodicity = 1000;
			sprintf( (PSZ) sBloc.sHeaderIO.aucParameters,"-SINGLEWRITE");
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
									 DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 0, // pas de paramètres
									 NULL, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK,DEVIO_NO_FLAG ); // status OK ou non de la découverte..
		}		
	}
}


void FlushTboxTextIOs(PTELYO_XML_DEVICE_REQUEST psDevice)
{
	std::map <long, ITagnamePtr>::iterator Iter;
	for(Iter = TextIOs.begin( ); Iter != TextIOs.end( ); Iter++ )
	{
		USHORT usErreur;
		_DEVIO_DATA sData;
		USHORT usNumberOfParameters = 0 ;
		DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_TBOX_REFERENCES];
		CHAR achParametersValue[MAX_TBOX_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
		memset(&sData,0,sizeof(sData));

		ITagnamePtr tag = Iter->second;

		memcpy(sData.sHeader.aucName,(char*) tag->Name,min((DEVIO_LEN_OBJECT_NAME+1),tag->Name.length()));
		try
		{
			sprintf((PCHAR) sData.sHeaderIO.aucAddress,"TEXT(%d)",tag->ModbusAddress);
		}
		catch(_com_error &)
		{
			sprintf((PCHAR) sData.sHeaderIO.aucAddress,"TEXT(%d)",tag->Address);
		}
		try{
			if(tag->WriteAllowed == VARIANT_TRUE)
				sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT ;
			else
				sData.sHeaderIO.usIOType = DEVIO_INPUT ;
		}
		catch(_com_error &)
		{
			sData.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT ;
		}
		sData.sHeaderIO.ulPeriodicity = 1000;
		sData.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		sData.sElectricalValue.sBuffer.usLengthMax = (USHORT) (tag->TextSize*2);
		if(bUseDesc && tag->Comment.length())
		{
			asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
			memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
			memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Comment,min(tag->Comment.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
			usNumberOfParameters++;
		}
		else
		{
			asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
			memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
			memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Name,min(tag->Name.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
			usNumberOfParameters++;
		}

		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									 DEVIO_DATA_STRING, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 usNumberOfParameters, // pas de paramètres
									 asParameters, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK , DEVIO_NO_FLAG); // status OK ou non de la découverte..

		if(!usErreur)
		{
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
										   psDevice->achInterfaceEquipment,
										   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
										   DEVIO_DATA_STRING, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											&sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											usNumberOfParameters, // pas de paramètres
											asParameters, // paramètres suplémentaire associé à l'objet.
											DEVIO_OK , DEVIO_NO_FLAG); // status OK ou non de la découverte..
		}
	}

}
void createChronoLink(PTELYO_XML_DEVICE_REQUEST psDevice,ITagnamePtr tag)
{
	std::string Name = std::string("CHRO_");

	std::string NameLink = std::string((char*)tag->Name);
	std::map<std::string,_DEVIO_DATA>::iterator It;
	It = devioIOs.find(NameLink);
	if(It != devioIOs.end())
	{
		Name+= NameLink;
		if(devioIOs.find(Name)==devioIOs.end())
		{

			_DEVIO_DATA sdata = It->second;
			std::string dataAdd;
			dataAdd = std::string("H_");
			dataAdd += (char*) sdata.sHeaderIO.aucAddress;
			memset(sdata.sHeaderIO.aucAddress,0,DEVIO_LEN_ADDRESS+1);
			memcpy(sdata.sHeaderIO.aucAddress, (char*) dataAdd.c_str(),min(dataAdd.length(),DEVIO_LEN_ADDRESS+1) ) ;
			

			USHORT usObjectType = DEVIO_DATA_ULONG;
		
			if(tag->Format == TagFormatDigital)
			{
				usObjectType = DEVIO_DATA_BOOL;
			}
			else if(tag->Format == TagFormatByte)
			{
				if(tag->Signed == VARIANT_TRUE)
					usObjectType = DEVIO_DATA_CHAR;
				else
					usObjectType = DEVIO_DATA_UCHAR;
			}
			else if(tag->Format == TagFormatWord)
			{
				if(tag->Signed == VARIANT_TRUE)
					usObjectType = DEVIO_DATA_SHORT;
				else
					usObjectType = DEVIO_DATA_USHORT;
			}
			else if(tag->Format == TagFormatLong)
			{
				if(tag->Signed == VARIANT_TRUE)
					usObjectType = DEVIO_DATA_LONG;
				else
					usObjectType = DEVIO_DATA_ULONG;
			}
			else if(tag->Format == TagFormatFloat)
			{
				usObjectType = DEVIO_DATA_FLOAT;
			}
			sdata.sHeaderIO.ulPeriodicity = 0; 
			sdata.sHeaderIO.usIOType = DEVIO_INPUT ;
			
			
			USHORT usNumberOfParameters = 0 ;
			DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_TBOX_REFERENCES];
			CHAR achParametersValue[MAX_TBOX_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
			if(bUseDesc && tag->Comment.length())
			{
				asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
				asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
				memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
				memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Comment,min(tag->Comment.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
				usNumberOfParameters++;
			}
			else
			{
				asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
				asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
				memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
				memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Name,min(tag->Name.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
				usNumberOfParameters++;
			}
			USHORT usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											 psDevice->achInterfaceEquipment,
											 DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
											 usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											 &sdata, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											 usNumberOfParameters, // pas de paramètres
											 asParameters, // paramètres suplémentaire associé à l'objet.
											 DEVIO_OK,DEVIO_FLAG_HISTORICAL ); // status OK ou non de la découverte..
			if(!usErreur)
			{
				devioIOs.insert(NameData_Pair(Name,sdata));
				usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
											   usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
												&sdata, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
												usNumberOfParameters, // pas de paramètres
												asParameters, // paramètres suplémentaire associé à l'objet.
												DEVIO_OK,DEVIO_FLAG_HISTORICAL ); // status OK ou non de la découverte..
			}
		}
	}

}

void FlushTboxChroAna(PTELYO_XML_DEVICE_REQUEST psDevice)
{
	USHORT	usErreur;
	_DEVIO_HISTORICAL_DATA	sHisto;
	memset(&sHisto,0,sizeof(sHisto));
	strcpy((PSZ)sHisto.sHeader.aucName,"CHRO_ANA");
	strcpy((PSZ)sHisto.sHeaderIO.aucAddress,"CHRO_ANA");

	std::map <long, IChronoPtr>::iterator Iter;
	if(bNewHistoLink)
	{
		for(Iter = AnalogChronos.begin( ); Iter != AnalogChronos.end( ); Iter++ )
		{
			IChronoPtr chrono = Iter->second;
			ITagnamePtr tag = chrono->Tagname;
			createChronoLink(psDevice,tag);
		}
	}

	usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									   psDevice->achInterfaceEquipment,
									   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									   0, // pas de paramètres
									   NULL, // paramètres suplémentaire associé à l'objet.
									   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..

	
	for(Iter = AnalogChronos.begin( ); Iter != AnalogChronos.end( ); Iter++ )
	{
		IChronoPtr chrono = Iter->second;
		ITagnamePtr tag = chrono->Tagname;
		_DEVIO_HISTORICAL_LINK	sHistoLink;
		memset(&sHistoLink,0,sizeof(sHistoLink));
		sHistoLink.bLongName = FALSE;
		sHistoLink.hData = NULL;
		std::string dataname = std::string((char* )tag->Name);

		
		bool bFound=false;
		if(!Analog16IOs.empty())
		{
			std::map <long, ITagnamePtr>::iterator It;
			try{
				It = Analog16IOs.find(tag->ModbusAddress);
			}
			catch(_com_error &)
			{
				It = Analog16IOs.find(tag->Address);
			}
			if(It != Analog16IOs.end())
			{
				bool bBloc,bNew,bLast;
				long lNumBloc=0;
				long lNbDataBloc;
				GetInfoBloc(Analog16IOs,It,1,TCOMM_IO_ANALOG16_MAX_LEN,&bBloc,&bNew,&bLast,&lNumBloc,&lNbDataBloc);
				if((bBloc)&&(!bNewHistoLink))
					strcpy((PSZ)sHistoLink.aucBlocAddress,"ANA16");//"?");
				try{
					if(bNewHistoLink)
						sprintf((PSZ) sHistoLink.aucDataAddress,"H_ANA16(%d)",tag->ModbusAddress);
					else
						sprintf((PSZ) sHistoLink.aucDataAddress,"ANA16(%d)",tag->ModbusAddress);//"?");
				}
				catch(_com_error &)
				{
					if(bNewHistoLink)
						sprintf((PSZ) sHistoLink.aucDataAddress,"H_ANA16(%d)",tag->Address);
					else
						sprintf((PSZ) sHistoLink.aucDataAddress,"ANA16(%d)",tag->Address);//"?");
				}
				bFound = true;										
			}
		}
		if(!bFound && !Analog32IOs.empty())
		{
			std::map <long, ITagnamePtr>::iterator It;
			try{
				It = Analog32IOs.find(tag->ModbusAddress);
			}
			catch(_com_error &)
			{
				It = Analog32IOs.find(tag->Address);
			}
			if(It != Analog32IOs.end())
			{
				bool bBloc,bNew,bLast;
				long lNumBloc=0;
				long lNbDataBloc;
				int iOffset=2;
				GetInfoBloc(Analog32IOs,It,iOffset,TCOMM_IO_ANALOG32_MAX_LEN,&bBloc,&bNew,&bLast,&lNumBloc,&lNbDataBloc);
				if((bBloc)&&(!bNewHistoLink))
					strcpy((PSZ)sHistoLink.aucBlocAddress,"ANA32");//"?");
				try
				{
					if(bNewHistoLink)
						sprintf((PSZ) sHistoLink.aucDataAddress,"H_ANA32(%d)",tag->ModbusAddress);
					else
						sprintf((PSZ) sHistoLink.aucDataAddress,"ANA32(%d)",tag->ModbusAddress);//"?");
				}
				catch(_com_error &)
				{
					if(bNewHistoLink)
						sprintf((PSZ) sHistoLink.aucDataAddress,"H_ANA32(%d)",tag->Address);
					else
						sprintf((PSZ) sHistoLink.aucDataAddress,"ANA32(%d)",tag->Address);//"?");
				}
				bFound = true;										
			}

		}
		if(!bFound && !FloatIOs.empty())
		{
			std::map <long, ITagnamePtr>::iterator It;
			try{
				It = FloatIOs.find(tag->ModbusAddress);
			}
			catch(_com_error &)
			{
				It = FloatIOs.find(tag->Address);
			}
			if(It != FloatIOs.end())
			{
				bool bBloc,bNew,bLast;
				long lNumBloc=0;
				long lNbDataBloc;
				int iOffset=2;
				
				GetInfoBloc(FloatIOs,It,iOffset,TCOMM_IO_ANALOG32_MAX_LEN,&bBloc,&bNew,&bLast,&lNumBloc,&lNbDataBloc);
				if((bBloc)&&(!bNewHistoLink))
					strcpy((PSZ)sHistoLink.aucBlocAddress,"ANA32");//"?");
				try
				{
					if(bNewHistoLink)
						sprintf((PSZ) sHistoLink.aucDataAddress,"H_ANA32(%d)",tag->ModbusAddress);
					else
						sprintf((PSZ) sHistoLink.aucDataAddress,"ANA32(%d)",tag->ModbusAddress);//"?");
				}
				catch(_com_error &)
				{
					if(bNewHistoLink)
						sprintf((PSZ) sHistoLink.aucDataAddress,"H_ANA32(%d)",tag->Address);
					else
						sprintf((PSZ) sHistoLink.aucDataAddress,"ANA32(%d)",tag->Address);//"?");
				}
				bFound = true;										
			}

		}
		strcpy((PSZ)sHistoLink.aucLinkAddress,(PSZ)sHistoLink.aucDataAddress);
		USHORT usNumberOfParameters = 0 ;
		DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_TBOX_REFERENCES];
		CHAR achParametersValue[MAX_TBOX_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
		if(bUseDesc && tag->Comment.length())
		{
			asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
			memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
			memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Comment,min(tag->Comment.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
			usNumberOfParameters++;
		}
		else
		{
			asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
			memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
			memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Name,min(tag->Name.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
			usNumberOfParameters++;
		}

		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
											   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   usNumberOfParameters, // pas de paramètres
											   asParameters, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK, // status OK ou non de la découverte..
											   bNewHistoLink ? DEVIO_FLAG_HISTORICAL : DEVIO_NO_FLAG);

		if(!usErreur)
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
										   psDevice->achInterfaceEquipment,
										   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
										   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
										   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
										   usNumberOfParameters, // pas de paramètres
										   asParameters, // paramètres suplémentaire associé à l'objet.
										   DEVIO_OK, // status OK ou non de la découverte..
										   bNewHistoLink ? DEVIO_FLAG_HISTORICAL : DEVIO_NO_FLAG);

	}



	usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									   psDevice->achInterfaceEquipment,
									   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
									   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									   0, // pas de paramètres
									   NULL, // paramètres suplémentaire associé à l'objet.
									   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..



}
void FlushTboxChroDigi(PTELYO_XML_DEVICE_REQUEST psDevice)
{
	USHORT	usErreur;
	_DEVIO_HISTORICAL_DATA	sHisto;
	memset(&sHisto,0,sizeof(sHisto));
	strcpy((PSZ)sHisto.sHeader.aucName,"CHRO_DIG");
	strcpy((PSZ)sHisto.sHeaderIO.aucAddress,"CHRO_DIG");
	
	std::map <long, IChronoPtr>::iterator Iter;
	if(bNewHistoLink)
	{
		for(Iter = DigitalChronos.begin( ); Iter != DigitalChronos.end( ); Iter++ )
		{
			IChronoPtr chrono = Iter->second;
			ITagnamePtr tag = chrono->Tagname;
			createChronoLink(psDevice,tag);
		}
	}

	usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									   psDevice->achInterfaceEquipment,
									   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									   0, // pas de paramètres
									   NULL, // paramètres suplémentaire associé à l'objet.
									   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..

	
	for(Iter = DigitalChronos.begin( ); Iter != DigitalChronos.end( ); Iter++ )
	{
		IChronoPtr chrono = Iter->second;
		ITagnamePtr tag = chrono->Tagname;
		_DEVIO_HISTORICAL_LINK	sHistoLink;
		memset(&sHistoLink,0,sizeof(sHistoLink));
		sHistoLink.bLongName = FALSE ;
		sHistoLink.hData = NULL;
		

		
		if(!DigitalIOs.empty())
		{
			std::map <long, ITagnamePtr>::iterator It;
			try{
				It = DigitalIOs.find(tag->ModbusAddress);
			}
			catch(_com_error &)
			{
				It = DigitalIOs.find(tag->Address);
			}
			if(It != DigitalIOs.end())
			{
				bool bBloc,bNew,bLast;
				long lNumBloc=0;
				long lNbDataBloc;
				GetInfoBloc(DigitalIOs,It,1,TCOMM_IO_DIGITAL_MAX_LEN,&bBloc,&bNew,&bLast,&lNumBloc,&lNbDataBloc);
				if((bBloc)&&(!bNewHistoLink))
					strcpy((PSZ)sHistoLink.aucBlocAddress,"DIG");//"?");
				try
				{
					if(bNewHistoLink)
						sprintf((PSZ) sHistoLink.aucDataAddress,"H_DIG(%d)",tag->ModbusAddress);
					else
						sprintf((PSZ) sHistoLink.aucDataAddress,"DIG(%d)",tag->ModbusAddress);//"?");
				}
				catch(_com_error &)
				{
					if(bNewHistoLink)
						sprintf((PSZ) sHistoLink.aucDataAddress,"H_DIG(%d)",tag->Address);
					else
						sprintf((PSZ) sHistoLink.aucDataAddress,"DIG(%d)",tag->Address);//"?");
				}
													
			}
		}
		strcpy((PSZ)sHistoLink.aucLinkAddress,(PSZ)sHistoLink.aucDataAddress);
		USHORT usNumberOfParameters = 0 ;
		DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_TBOX_REFERENCES];
		CHAR achParametersValue[MAX_TBOX_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
		if(bUseDesc && tag->Comment.length())
		{
			asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
			memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
			memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Comment,min(tag->Comment.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
			usNumberOfParameters++;
		}
		else
		{
			asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
			memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
			memcpy(achParametersValue[usNumberOfParameters], (char*) tag->Name,min(tag->Name.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
			usNumberOfParameters++;
		}

		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
											   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   usNumberOfParameters, // pas de paramètres
											   asParameters, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK, // status OK ou non de la découverte..
											   bNewHistoLink ? DEVIO_FLAG_HISTORICAL : DEVIO_NO_FLAG);
		if(!usErreur)
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
										   psDevice->achInterfaceEquipment,
										   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
										   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
										   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
										   usNumberOfParameters, // pas de paramètres
										   asParameters, // paramètres suplémentaire associé à l'objet.
										   DEVIO_OK, // status OK ou non de la découverte..
										   bNewHistoLink ? DEVIO_FLAG_HISTORICAL : DEVIO_NO_FLAG);
	}



	usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									   psDevice->achInterfaceEquipment,
									   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
									   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									   0, // pas de paramètres
									   NULL, // paramètres suplémentaire associé à l'objet.
									   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..



}

std::string createSampleLink(PTELYO_XML_DEVICE_REQUEST psDevice,SAMPLING_TYPE Type,ITagnamePtr tag)
{
	std::string Ret;
	std::string Add;

	std::string NameLink = std::string((char*)tag->Name);

	std::map<std::string,_DEVIO_DATA>::iterator It;
	It = devioIOs.find(NameLink);
	if(It == devioIOs.end())
		return Ret; //PB! 

	std::string descriptionSuffix;
	switch(Type)
	{
		case SamplingMinimum:
			Ret = std::string("MIN_");
			Add = std::string("MIN");
			descriptionSuffix = std::string("_SMin");
			break;
		case SamplingMaximum:
			Ret = std::string("MAX_");
			Add = std::string("MAX");
			descriptionSuffix = std::string("_SMax");
			break; 
		case SamplingMean:
			Ret = std::string("MEAN_");
			Add = std::string("MEAN");
			descriptionSuffix = std::string("_SMean");
			break; 
		case SamplingIncremental:
			Ret = std::string("INCR_");
			Add = std::string("INCR");
			descriptionSuffix = std::string("_SIncr");
			break; 
		case SamplingInstantaneous:
			Ret = std::string("INST_");
			Add = std::string("INST");
			descriptionSuffix = std::string("_SInst");
			break; 
		default:
			return Ret;
		break;
	}
	Ret += NameLink;


	if(devioIOs.find(Ret)!=devioIOs.end()) 
		return Ret; //le lien existe déja
	
	_DEVIO_DATA sdata = It->second;
	USHORT usObjectType = DEVIO_DATA_ULONG;
	
	if(tag->Format == TagFormatDigital)
	{
		usObjectType = DEVIO_DATA_BOOL;
	}
	else if(tag->Format == TagFormatByte)
	{
		if(tag->Signed == VARIANT_TRUE)
			usObjectType = DEVIO_DATA_CHAR;
		else
			usObjectType = DEVIO_DATA_UCHAR;
	}
	else if(tag->Format == TagFormatWord)
	{
		if(tag->Signed == VARIANT_TRUE)
			usObjectType = DEVIO_DATA_SHORT;
		else
			usObjectType = DEVIO_DATA_USHORT;
	}
	else if(tag->Format == TagFormatLong)
	{
		if(tag->Signed == VARIANT_TRUE)
			usObjectType = DEVIO_DATA_LONG;
		else
			usObjectType = DEVIO_DATA_ULONG;
	}
	else if(tag->Format == TagFormatFloat)
	{
		usObjectType = DEVIO_DATA_FLOAT;
	}

	sdata.sHeaderIO.ulPeriodicity = 0; 
	sdata.sHeaderIO.usIOType = DEVIO_INPUT ;
	memcpy(sdata.sHeader.aucName,Ret.c_str(),Ret.length());
	strcpy((PSZ) sdata.sHeaderIO.aucAddress,Add.c_str());
	USHORT usNumberOfParameters = 0 ;
	DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_TBOX_REFERENCES];
	CHAR achParametersValue[MAX_TBOX_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];

	std::string description;

	if(bUseDesc && tag->Comment.length())
		description = std::string((char*) tag->Comment);
	else
		description = std::string((char*) tag->Name);
	
	description += descriptionSuffix;
	asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
	asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
	memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
	memcpy(achParametersValue[usNumberOfParameters], (char*) description.c_str(),min(description.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
	usNumberOfParameters++;
	USHORT	usErreur;

	usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									 usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sdata, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 usNumberOfParameters, // pas de paramètres
									 asParameters, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK , // status OK ou non de la découverte..
									 bNewHistoLink ? DEVIO_FLAG_HISTORICAL : DEVIO_NO_FLAG);
	if(!usErreur)
	{
		devioIOs.insert(NameData_Pair(Ret,sdata));
		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									   psDevice->achInterfaceEquipment,
									   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
									   usObjectType, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
										&sdata, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
										usNumberOfParameters, // pas de paramètres
										asParameters, // paramètres suplémentaire associé à l'objet.
										DEVIO_OK , // status OK ou non de la découverte..
										bNewHistoLink ? DEVIO_FLAG_HISTORICAL : DEVIO_NO_FLAG);
	}
	return Ret;
}

void FlushTboxSamplings(PTELYO_XML_DEVICE_REQUEST psDevice)
{
	
	_DEVIO_HISTORICAL_DATA	sHisto;
	memset(&sHisto,0,sizeof(sHisto));
	std::map <long, ISamplingPtr>::iterator Iter;
	for(Iter = Samplings.begin( ); Iter != Samplings.end( ); Iter++ )
	{
		ISamplingPtr sample = Iter->second;	
		ITagnamePtr tag = sample->Tagname;

		std::string Name;
		if((sample->Type != SamplingInstantaneous)||(bNewHistoLink))
		{
			Name = createSampleLink(psDevice,sample->Type,tag);
		}
		else
		{
			Name = std::string((char*)tag->Name);
		}
		if(!Name.empty())
		{
			USHORT	usErreur;
			_DEVIO_HISTORICAL_DATA	sHisto;
			memset(&sHisto,0,sizeof(sHisto));
			sprintf((PSZ)sHisto.sHeader.aucName,"SAMPLING%d",(Iter->first+1));
			sprintf((PSZ)sHisto.sHeaderIO.aucAddress,"SAMPLING(%d)",(Iter->first+1));

			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
											   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   0, // pas de paramètres
											   NULL, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
			if(!usErreur)
			{
				_DEVIO_HISTORICAL_LINK	sHistoLink;
				memset(&sHistoLink,0,sizeof(sHistoLink));
				sHistoLink.bLongName = FALSE ;
				sHistoLink.hData = NULL;

				std::string descriptionSuffix;
				switch((SAMPLING_TYPE) sample->Type)
				{			
					case SamplingMinimum:
						sprintf((PSZ) sHistoLink.aucDataAddress,"MIN");
						descriptionSuffix = std::string("_SMin");
						break;
					case SamplingMaximum:
						sprintf((PSZ) sHistoLink.aucDataAddress,"MAX");
						descriptionSuffix = std::string("_SMax");
						break; 
					case SamplingMean:
						sprintf((PSZ) sHistoLink.aucDataAddress,"MEAN");
						descriptionSuffix = std::string("_SMean");
						break; 
					case SamplingInstantaneous:
						sprintf((PSZ) sHistoLink.aucDataAddress,"INST");
						descriptionSuffix = std::string("_SInst");
						break;
					case SamplingIncremental:
						sprintf((PSZ) sHistoLink.aucDataAddress,"INCR");
						descriptionSuffix = std::string("_SIncr");
					default:
						break;
					
				}
				strcpy((PSZ) sHistoLink.aucLinkAddress,(PSZ) sHistoLink.aucDataAddress);
				USHORT usNumberOfParameters = 0 ;
				DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_TBOX_REFERENCES];
				CHAR achParametersValue[MAX_TBOX_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];

				std::string description;

				if(bUseDesc && tag->Comment.length())
					description = std::string((char*) tag->Comment);
				else
					description = std::string((char*) tag->Name);
				
				if((sample->Type != SamplingInstantaneous)||(bNewHistoLink))
					description += descriptionSuffix;
				asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
				asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
				memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
				memcpy(achParametersValue[usNumberOfParameters], (char*) description.c_str(),min(description.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
				usNumberOfParameters++;

				usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
											   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   usNumberOfParameters, // pas de paramètres
											   asParameters, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK, // status OK ou non de la découverte..
											   bNewHistoLink ? DEVIO_FLAG_HISTORICAL : DEVIO_NO_FLAG);

				if(!usErreur)
					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
												   psDevice->achInterfaceEquipment,
												   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
												   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
												   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
												   usNumberOfParameters, // pas de paramètres
												   asParameters, // paramètres suplémentaire associé à l'objet.
												   DEVIO_OK, // status OK ou non de la découverte..
												   bNewHistoLink ? DEVIO_FLAG_HISTORICAL : DEVIO_NO_FLAG);

				DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
											   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   0, // pas de paramètres
											   NULL, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
			}
		}
	}
}
enum AlarmSystem
{
    POWER_UP,
	RESET,
	POWERFAIL,
	BATTERY_FAIL,
	LADDER_ALARM,
	DEBUG,
	LOGON,
	LOGOFF,
	NEW_PROGRAM,
	AI_POWER_FAILURE,
	BLACKLIST_NUMBER,
	MAX_ALARMS
};


void createAlarmLink(PTELYO_XML_DEVICE_REQUEST psDevice)
{
	_DEVIO_BLOC sBloc;
	memset(&sBloc,0,sizeof(sBloc));
	sprintf( (PSZ)sBloc.sHeader.aucName,"BLOC_ALARMS");
	sprintf( (PSZ)sBloc.sHeaderIO.aucAddress,"BLOC_ALARMS");
	sBloc.sHeaderIO.usIOType = DEVIO_INPUT;
	USHORT usErreur;

	usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									 DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 0, // pas de paramètres
									 NULL, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK ,DEVIO_NO_FLAG); // status OK ou non de la découverte..
	if(!usErreur)
	{
			
		USHORT usAlSystem=0;
		while(usAlSystem < MAX_ALARMS)
		{
			_DEVIO_DATA sData;
			memset(&sData,0,sizeof(sData));
			switch(usAlSystem)
			{
				case POWER_UP:
					sprintf((PCHAR) sData.sHeader.aucName,"");
					sprintf((PCHAR) sData.sHeaderIO.aucAddress,"POWER_UP");
					break;
				case RESET:
					sprintf((PCHAR) sData.sHeader.aucName,"");
					sprintf((PCHAR) sData.sHeaderIO.aucAddress,"RESET");
					break;
				case POWERFAIL:
					sprintf((PCHAR) sData.sHeader.aucName,"POWERFAIL");
					sprintf((PCHAR) sData.sHeaderIO.aucAddress,"POWERFAIL");
					break;
				case BATTERY_FAIL:
					sprintf((PCHAR) sData.sHeader.aucName,"");
					sprintf((PCHAR) sData.sHeaderIO.aucAddress,"BATTERY_FAIL");
					break;
				case LADDER_ALARM:
					sprintf((PCHAR) sData.sHeader.aucName,"");
					sprintf((PCHAR) sData.sHeaderIO.aucAddress,"LADDER_ALARM");
					break;
				case LOGON:
					sprintf((PCHAR) sData.sHeader.aucName,"");
					sprintf((PCHAR) sData.sHeaderIO.aucAddress,"LOGON");
					break;
				case LOGOFF:
					sprintf((PCHAR) sData.sHeader.aucName,"");
					sprintf((PCHAR) sData.sHeaderIO.aucAddress,"LOGOFF");
					break;
				case NEW_PROGRAM:
					sprintf((PCHAR) sData.sHeader.aucName,"");
					sprintf((PCHAR) sData.sHeaderIO.aucAddress,"NEW_PROGRAM");
					break;
				case AI_POWER_FAILURE:
					sprintf((PCHAR) sData.sHeader.aucName,"");
					sprintf((PCHAR) sData.sHeaderIO.aucAddress,"AI_POWER_FAILURE");
					break;
				case BLACKLIST_NUMBER:
					sprintf((PCHAR) sData.sHeader.aucName,"");
					sprintf((PCHAR) sData.sHeaderIO.aucAddress,"BLACKLIST_NUMBER");
					break;
				default:
					break;
			}
			if(strcmp( (char*)sData.sHeaderIO.aucAddress,"")!= 0)
			{
				sData.sHeaderIO.usIOType = DEVIO_INPUT ;
				usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									 DEVIO_DATA_BOOL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 0, // pas de paramètres
									 NULL, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK ,DEVIO_FLAG_ALARM); // status OK ou non de la découverte..
				if(!usErreur)
				{
					alarmLinkIOs.insert(IntData_Pair(iNbAlarm++,sData));
					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
												   psDevice->achInterfaceEquipment,
												   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
												   DEVIO_DATA_BOOL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
													&sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
													0, // pas de paramètres
													NULL, // paramètres suplémentaire associé à l'objet.
													DEVIO_OK ,DEVIO_FLAG_ALARM); // status OK ou non de la découverte..
				}

			}

			usAlSystem++;
		}
		if(!Alarms.empty())
		{
			std::map <long, IAlarmPtr>::iterator Iter;
			for(Iter = Alarms.begin( ); Iter != Alarms.end( ); Iter++ )
			{
				_DEVIO_DATA sData;
				memset(&sData,0,sizeof(sData));
				IAlarmPtr alarm = Iter->second;
				ITagnamePtr TagName = alarm->Tagname;
				std::ostringstream StreamName;
				std::string name;		
				memcpy(sData.sHeaderIO.aucAddress, (char*) alarm->Message,min(alarm->Message.length(),DEVIO_LEN_ADDRESS+1));
				sData.sHeaderIO.usIOType = DEVIO_INPUT;

				USHORT usNumberOfParameters = 0 ;
				DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_TBOX_REFERENCES];
				CHAR achParametersValue[MAX_TBOX_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
				std::string description;
				if(bUseDesc && TagName->Comment.length())
					description = std::string((char*) TagName->Comment);
				else
					description = std::string((char*) TagName->Name);
				
				asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
				asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
				memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
				memcpy(achParametersValue[usNumberOfParameters], (char*) description.c_str(),min(description.length(),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
				usNumberOfParameters++;
				memcpy(sData.sHeader.aucName, (char*) description.c_str(),min(description.length(),DEVIO_LEN_OBJECT_NAME+1) ) ;
			
				usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									 DEVIO_DATA_BOOL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 usNumberOfParameters, // pas de paramètres
									 asParameters, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK ,DEVIO_FLAG_ALARM); // status OK ou non de la découverte..

				if(!usErreur)
				{
					alarmLinkIOs.insert(IntData_Pair(iNbAlarm++,sData));
					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
												   psDevice->achInterfaceEquipment,
												   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
												   DEVIO_DATA_BOOL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
													&sData, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
													usNumberOfParameters, // pas de paramètres
													asParameters, // paramètres suplémentaire associé à l'objet.
													DEVIO_OK ,DEVIO_FLAG_ALARM); // status OK ou non de la découverte..
				}


			}
		}
		DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									 psDevice->achInterfaceEquipment,
									 DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
									 DEVIO_BLOC, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									 &sBloc, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									 0, // pas de paramètres
									 NULL, // paramètres suplémentaire associé à l'objet.
									 DEVIO_OK ,DEVIO_NO_FLAG); // status OK ou non de la découverte..
	}
	
}
void FlushTboxAlarm(PTELYO_XML_DEVICE_REQUEST psDevice)
{
	USHORT	usErreur;
	_DEVIO_HISTORICAL_DATA	sHisto;
	memset(&sHisto,0,sizeof(sHisto));
	strcpy((PSZ)sHisto.sHeader.aucName,"H_ALARMS");
	strcpy((PSZ)sHisto.sHeaderIO.aucAddress,"ALARMS");
	strcpy((PSZ)sHisto.sHeaderIO.aucParameters,DEVIO_PARAMETER_ALARMS);

	createAlarmLink(psDevice);

	if(!alarmLinkIOs.empty())
	{
		usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
									   psDevice->achInterfaceEquipment,
									   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
									   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
									   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
									   0, // pas de paramètres
									   NULL, // paramètres suplémentaire associé à l'objet.
									   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..

		std::map <int, _DEVIO_DATA>::iterator Iter;

		
		for(Iter = alarmLinkIOs.begin( ); Iter != alarmLinkIOs.end( ); Iter++ )
		{
			_DEVIO_DATA sData= Iter->second;
			_DEVIO_HISTORICAL_LINK	sHistoLink;
			memset(&sHistoLink,0,sizeof(sHistoLink));
			sHistoLink.bLongName = FALSE ;
			sHistoLink.hData = NULL;
			
			memcpy(sHistoLink.aucDataAddress, sData.sHeaderIO.aucAddress, strlen((char*)sData.sHeaderIO.aucAddress));
			strcpy((PSZ)sHistoLink.aucLinkAddress,(PSZ)sHistoLink.aucDataAddress);
			sprintf((char*)sHistoLink.aucBlocAddress,"BLOC_ALARMS");
			USHORT usNumberOfParameters = 0 ;
			DEVIO_DISCOVERY_OTHERS_PARAMETERS	asParameters[MAX_TBOX_REFERENCES];
			CHAR achParametersValue[MAX_TBOX_REFERENCES][MAX_SIZE_PARAMETERS_VALUE+1];
			if(strlen((PSZ)sData.sHeader.aucName))
			{
				asParameters[usNumberOfParameters].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
				asParameters[usNumberOfParameters].pszValue = achParametersValue[usNumberOfParameters];
				memset(achParametersValue[usNumberOfParameters],0,MAX_SIZE_PARAMETERS_VALUE+1);
				memcpy(achParametersValue[usNumberOfParameters], (PSZ)sData.sHeader.aucName ,min(strlen((PSZ)sData.sHeader.aucName),MAX_SIZE_PARAMETERS_VALUE+1) ) ;
				usNumberOfParameters++;
			}
			
			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
											   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   usNumberOfParameters, // pas de paramètres
											   asParameters, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK,DEVIO_FLAG_ALARM); // status OK ou non de la découverte..

			if(!usErreur)
					usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
												   psDevice->achInterfaceEquipment,
												   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
												   DEVIO_LINK_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
												   &sHistoLink, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
												   usNumberOfParameters, // pas de paramètres
												   asParameters, // paramètres suplémentaire associé à l'objet.
												   DEVIO_OK,DEVIO_FLAG_ALARM); // status OK ou non de la découverte..

				

		}
		DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
											   psDevice->achInterfaceEquipment,
											   DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
											   DEVIO_DATA_HISTORICAL, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
											   &sHisto, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
											   0, // pas de paramètres
											   NULL, // paramètres suplémentaire associé à l'objet.
											   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
		
	}

}

void DecodeActivXFile(ITWinSoftDocPtr doc,PTELYO_XML_DEVICE_REQUEST psDevice)
{
	IOleCollectionPtr list = doc->Tagnames;
	IRTUPtr  rtu = doc->RTU;
	
	std::string rtuFamily = std::string((char*) rtu->Family);
	b32bits=false;
	if( rtuFamily.find("32")!= std::string::npos )
		b32bits = true;

	LONG iIndex;
	//enregistrement du Temp Réel
	for(iIndex= 0 ; iIndex < list->Count;iIndex++)	
	{
		ITagnamePtr tag =  list->Item[iIndex]; 
		
		if(tag->Format == TagFormatDigital)
		{	
			try
			{
				DigitalIOs.insert(IntTag_Pair(tag->ModbusAddress,tag));
			}
			catch(_com_error &)
			{
				DigitalIOs.insert(IntTag_Pair(tag->Address,tag));
			}
		}
		else if(	(tag->Format == TagFormatTextTag)||
					(tag->Format == TagFormatString)	)
		{	
			try
			{
				TextIOs.insert(IntTag_Pair(tag->ModbusAddress,tag));
			}
			catch(_com_error &)
			{
				TextIOs.insert(IntTag_Pair(tag->Address,tag));
			}
		}
		else if(	(tag->Format == TagFormatByte)||
					(tag->Format == TagFormatWord)	)
		{
			try
			{
				Analog16IOs.insert(IntTag_Pair(tag->ModbusAddress,tag));
			}
			catch(_com_error &)
			{
				Analog16IOs.insert(IntTag_Pair(tag->Address,tag));
			}
		}
		else if( tag->Format == TagFormatFloat)
		{
			try
			{
				FloatIOs.insert(IntTag_Pair(tag->ModbusAddress,tag));
			}
			catch(_com_error &)
			{
				FloatIOs.insert(IntTag_Pair(tag->Address,tag));
			}
		}
		else 
		{
			try
			{
				Analog32IOs.insert(IntTag_Pair(tag->ModbusAddress,tag));
			}
			catch(_com_error &)
			{
				Analog32IOs.insert(IntTag_Pair(tag->Address,tag));
			}
		}
	}
	//enregistrement historiques mesures
    list = doc->Chronologies;
	for(iIndex= 0 ; iIndex < list->Count;iIndex++)	
	{
		IChronoPtr chrono = list->Item[iIndex];	
		if(chrono->Type == ChronoAna)
			AnalogChronos.insert(IntChrono_Pair(iIndex,chrono));
		else
			DigitalChronos.insert(IntChrono_Pair(iIndex,chrono));
	}
    list = doc->Samplings;
	for(iIndex= 0 ; iIndex < list->Count;iIndex++)	
	{
		ISamplingPtr sampling = list->Item[iIndex];	
		Samplings.insert(IntSampling_Pair(iIndex,sampling));
	}
	//enregistrement historique d'alarmes
	list = doc->Alarms;
	for(iIndex= 0 ; iIndex < list->Count;iIndex++)	
	{
		IAlarmPtr alarm = list->Item[iIndex];
		Alarms.insert(IntAlarm_Pair(iIndex,alarm));
	}

	//envoi Temps Réel
	if(	!DigitalIOs.empty())
		FlushTboxDigitalIOs(psDevice);
	if(	!Analog16IOs.empty())
		FlushTboxAnalog16IOs(psDevice);
	if(	!Analog32IOs.empty())
		FlushTboxAnalog32IOs(psDevice);
	if(	!FloatIOs.empty())
		FlushTboxFloatIOs(psDevice);
	if(	!TextIOs.empty())
		FlushTboxTextIOs(psDevice);

	//envoi historique 
	if( !DigitalChronos.empty())
		FlushTboxChroDigi(psDevice);
	if( !AnalogChronos.empty())
		FlushTboxChroAna(psDevice);
	if( !Samplings.empty())
		FlushTboxSamplings(psDevice);
	//envoi alarm systeme et utilisateur
	iNbAlarm=0;
	FlushTboxAlarm(psDevice);

	//suppression des enregistrements
	DigitalIOs.clear();
	Analog16IOs.clear();
	Analog32IOs.clear();
	FloatIOs.clear();
	TextIOs.clear();
	Alarms.clear();
	Samplings.clear();
	DigitalChronos.clear();
	AnalogChronos.clear();
	devioIOs.clear();
	alarmLinkIOs.clear();
	iNbAlarm=0;
	 
}


USHORT StartTboxEquipmentImport(PTELYO_XML_DEVICE_REQUEST psDevice,
										_DEVIO_EQUIPMENT sDevioEquipment,
										CHAR achImportPathFile[])
{
USHORT usErreur = DEVIO_OK;
BOOL bStarEquipment = FALSE;
_DEVIO_PASSPORT sEquipmentPassport;


	CoInitialize(0);

	ITWinSoftDocPtr doc;

	HRESULT rc= doc.CreateInstance(L"TWinSoft.Document");
	if(rc != S_OK)
		usErreur = DEVIO_ERROR_LOAD;
	else
	{
		IPersistFilePtr myFile = doc;
		_bstr_t bstrTwsFile = achImportPathFile;
		rc = myFile->Load(bstrTwsFile,0);
		if (rc == E_ACCESSDENIED )
		{
			DevIOLogMsg("StartTboxEquipmentImport","Unable to open %s : E_ACCESSDENIED",achImportPathFile);
			usErreur = DEVIO_ACCES_DENIED;
		}
		else if(rc != S_OK)
		{
			DevIOLogMsg("StartTboxEquipmentImport","Unable to open %s : %lu",achImportPathFile, rc);
			usErreur = DEVIO_ERROR_OPEN;
		}
		else
		{
			bStarEquipment = TRUE;
			sprintf((PSZ)sDevioEquipment.aucAddress,"%s",(PSZ) sDevioEquipment.aucAddress);
			
			// Existe-il déjà dans la base ? Normalement Oui car créé précédemment lors du request.c
			usErreur = DevIOGetPassport((PSZ) sDevioEquipment.sHeader.aucName, DEVIO_NO_HANDLE, &sEquipmentPassport);

			//Bloc histo ?
			if( strstr((PSZ) sEquipmentPassport.psEquipmentInterface->aucArguments, DEVIO_PREFIXE_DISCOVERY_ITEM_HISTORICAL_DATA_CREATE) )
				bNewHistoLink = TRUE;
			else
				bNewHistoLink = FALSE;

			if( strstr((PSZ) sEquipmentPassport.psEquipmentInterface->aucArguments, "-DESC") )
				bUseDesc = TRUE;
			else
				bUseDesc = FALSE;

			usErreur = DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
													   psDevice->achInterfaceEquipment,
													   DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
													   DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
													   &sDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
													   0, // pas de paramètres
													   NULL, // paramètres suplémentaire associé à l'objet.
													   DEVIO_OK,DEVIO_NO_FLAG); // status OK ou non de la découverte..
			try
			{
				DecodeActivXFile(doc,psDevice);
			}
			catch(...)
			{
				//nettoyage
				DigitalIOs.clear();
				Analog16IOs.clear();
				Analog32IOs.clear();
				FloatIOs.clear();
				TextIOs.clear();
				Alarms.clear();
				Samplings.clear();
				DigitalChronos.clear();
				AnalogChronos.clear();
				devioIOs.clear();
				alarmLinkIOs.clear();
				iNbAlarm=0;
				usErreur = DEVIO_NOT_SUPPORTED;
			}
		}
	}	
	CoUninitialize();

	if(!bStarEquipment)
	{
		// on n'a même pas trouvé de quoi démarre.. c'est un monde !!..
		DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
							psDevice->achInterfaceEquipment,
							DEVIO_START, // début ou fin de découverte de l'objet (ex un bloc)
							DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
							&sDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
							0, // pas de paramètres
							NULL, // paramètres suplémentaire associé à l'objet.
							usErreur,DEVIO_NO_FLAG); // status OK ou non de la découverte..
	}


	DevIODiscoveryObject((HANDLE)(psDevice), // Handle du contexte de découverte
						psDevice->achInterfaceEquipment,
						DEVIO_STOP, // début ou fin de découverte de l'objet (ex un bloc)
						DEVIO_EQUIPMENT, // type d'objet Devio : DEVIO_TYPE_EQUIPMENT, DEVIO_BLOC, DEVIO_DATA_BOOL..., DEVIO_HISTORICAL, DEVIO_FILE
						&sDevioEquipment, // structure de la Base Devio, décrivant l'objet: exemple _DEVIO_EQUIPMENT, _DEVIO_DATA..
						DEVIO_OK,
						NULL, // paramètres suplémentaire associé à l'objet.
						usErreur,DEVIO_NO_FLAG); // status OK ou non de la découverte..

	// fermeture final du résultat de l'import..
	DevIODiscoveryStop(psDevice,sDevioEquipment,usErreur);

return usErreur;
}