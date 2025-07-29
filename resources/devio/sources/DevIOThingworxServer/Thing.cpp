//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "Thing.h"
#include "ThingworxServer.h"

#include <boost/regex.hpp>
#include <cJSON.h>

namespace DevIO { namespace Thingworx {

Thing::Thing(const std::string& n)
	: m_name(n)
{
}

void Thing::addProperty(const std::string& propertyName, OPCINFOVAR& sInfoVar, ULONG ulIndice, const std::string& dataShape, const std::string& infoTable, bool ignore, std::string const& blocJson, std::string const& propJson)
{
	Property::Ptr p(new Property(sInfoVar, ulIndice, dataShape, infoTable, ignore, blocJson, propJson));
	ThingworxServer::global().registerProperty(p);
	m_propertyList[propertyName] = p;
}

Property::Ptr Thing::addProperty(std::string const& propertyName, std::string const& propertyAlias, std::string const& address, int iType, ULONG ulHandle)
{
	OPCINFOVAR sInfoVar;
	memset(&sInfoVar, 0, sizeof sInfoVar);
	strcpy(sInfoVar.aucChemin, m_name.c_str());
	strcpy(sInfoVar.aucNomVar, propertyName.c_str());
	strcpy((PCHAR)sInfoVar.aucAddress, address.c_str());
	sInfoVar.iFormat = OPCDEVIO_MAX_OBJECTS + 10;
	sInfoVar.ulHandle = ulHandle;
	sInfoVar.iType = iType;
	sInfoVar.usEtat = OPCDEVIO_QUALITY_GOOD;
	GetSystemTimeAsFileTime(&sInfoVar.fTime);
	Property::Ptr p(new Property(sInfoVar, 0, "", "", false, "", propertyAlias));
	ThingworxServer::global().registerProperty(p);
	m_propertyList[propertyName] = p;
	return p;
}

void Thing::addInfoTable(const std::string& propertyName, const std::string& infoTable, const std::string& dataShape, const std::string& fieldName)
{
	m_infoTables[infoTable].dataShapeName = dataShape;
	m_infoTables[infoTable].elements[propertyName].fieldName = fieldName;
	m_infoTables[infoTable].elements[propertyName].index = ThingworxServer::global().getDataShapeElementIndex(dataShape, propertyName);
	m_infoTables[infoTable].elements[propertyName].format = m_propertyList[propertyName]->iFormat;
	m_infoTables[infoTable].order[m_infoTables[infoTable].elements[propertyName].index] = propertyName;
}

msgCodeEnum Thing::propertyHandler(const char *entityName, const char *propertyName, twInfoTable **value, char isWrite, void *userdata)
{
	if (value == 0)
		return TWX_BAD_REQUEST;

	if (!isWrite && *value)
		return static_cast<Property*>(userdata)->propertyReadHandler(entityName, propertyName, value);
	else
		return TWX_BAD_REQUEST;
}

msgCodeEnum Thing::propertyReadHandler(const char *entityName, const char *propertyName, twInfoTable **value)
{
	return TWX_SUCCESS;
}

void Thing::registerProperties(Thing::Ptr self)
{
	for (PropertyList::iterator ii = m_propertyList.begin(); ii != m_propertyList.end(); ++ii)
	{
		ii->second->registerProperty();
	}
	for (InfoTableMap::iterator ii = m_infoTables.begin(); ii != m_infoTables.end(); ++ii)
	{
		ElementList& el = ii->second.elements;
		for (ElementList::iterator ei = el.begin(); ei != el.end(); ++ei)
		{
			Property::Ptr p = m_propertyList[ei->first];
			p->setThing(self);
		}

		int ret = twApi_RegisterProperty(TW_THING, (char*)m_name.c_str(), (char*)ii->first.c_str(), TW_INFOTABLE, 0, "ALWAYS", 0, &Thing::propertyHandler, this);
	}
}

void Thing::synchronizeState(PropertySet& propertySet)
{
	for (PropertyList::iterator ii = m_propertyList.begin(); ii != m_propertyList.end(); ++ii)
	{
		ii->second->isUsed(propertySet.find(ii->first) != propertySet.end());
	}
}

void Thing::pushRecord(const std::string& tableName, InfoTable& table, Record& record, const uint64_t& ts)
{
	twDataShape* dataShape = 0;
	for (size_t i = 0; i < table.order.size(); ++i)
	{
		Property::Ptr p = m_propertyList[table.order[i]];
		twDataShapeEntry* dse = twDataShapeEntry_Create(table.elements[table.order[i]].fieldName.c_str(), NULL, p->twType());
		if (dataShape == 0)
			dataShape = twDataShape_Create(dse);
		else
			twDataShape_AddEntry(dataShape, dse);
	}
	twDataShape_SetName(dataShape, (char*)table.dataShapeName.c_str());
	twInfoTable* it = twInfoTable_Create(dataShape);
	twInfoTableRow* row = 0;
	for (size_t i = 0; i < table.elements.size(); ++i)
	{
		twPrimitive* prim = 0;
		if (record.values[i].get())
			prim = record.values[i]->createPrimitive();
		else
			prim = Property::createDefaultPrimitive(table.elements[table.order[i]].format);

		if (row == 0)
			row = twInfoTableRow_Create(prim);
		else
			twInfoTableRow_AddEntry(row, prim);
	}
	twInfoTable_AddRow(it, row);
	twPrimitive* primitive = twPrimitive_CreateFromInfoTable(it);

	twApi_SetSubscribedPropertyVTQ((char*)m_name.c_str(), (char*)tableName.c_str(), primitive, ts, "GOOD", FALSE, FALSE);
	twApi_PushSubscribedProperties((char*)m_name.c_str(), FALSE);
}

void Thing::synchronizeRecords(const Element& e, Record& r0, Record& r)
{
	for (size_t i = 0; i < e.fieldName.size(); ++i)
	{
		ValueList& vl0 = r0.values;
		ValueList& vl1 = r.values;
		ValueList::iterator v0 = vl0.find(i);
		ValueList::iterator v1 = vl1.find(i);
		if (v1 != vl1.end())
			vl0[i] = vl1[i]; // Sauvegarde dernière valeur
		else if (v0 != vl0.end())
			vl1[i] = vl0[i]; // Reprise dernière valeur
	}
}

void Thing::setInfoTableField(const std::string& infoTable, const std::string& propertyName)
{
	InfoTable& t = m_infoTables[infoTable];
	Element& e = t.elements[propertyName];
	Property::Ptr p = m_propertyList[propertyName];

	uint64_t ts = (*reinterpret_cast<uint64_t*>(&p->fTime) - 116444736000000000) / 10000;



	std::ostringstream oss;
	oss << "Thing::setInfoTableField : " << ts << " " << propertyName;
	twLog(TW_DEBUG, oss.str().c_str());


	// lastValues en [0]
	for (RecordList::iterator ir = t.records.begin(); ir != t.records.end() && ir->first < ts; ++ir)
	{
		if (ir->first == 0)
			continue;

		Record& r = ir->second;
		synchronizeRecords(e, t.records[0], r);
		pushRecord(infoTable, t, r, ir->first);
	}

	RecordList::iterator ir = t.records.begin();
	while (ir != t.records.end() && ir->first < ts)
	{
		if (ir->first == 0)
		{
			++ir;
			continue;
		}
		t.records.erase(ir++);
	}

	Record& r = t.records[ts];
	ValueList::iterator vi = r.values.find(e.index);
	if (vi == r.values.end())
	{
		r.values[e.index] = p;
		if (r.values.size() == t.elements.size())
		{
			pushRecord(infoTable, t, r, ts);
			t.records.erase(ts);
		}
	}
	else
	{
		synchronizeRecords(e, t.records[0], r);
		pushRecord(infoTable, t, r, ts);
		t.records.erase(ts);

		t.records[ts].values[e.index] = p;
	}
}

static std::string DevIOTypeString(USHORT iTypeDevIO, _OPCDEVIO_VALUE const& Valeur)
{

	std::ostringstream devioType;
	devioType << DevIOObjectType2Text((e_DEVIO_Objects)iTypeDevIO);
	if (iTypeDevIO == DEVIO_DATA_ARRAY)
	{
		_DEVIO_VALUE sValue;
		switch (Valeur.sBuffer.usObjectType)
		{
		case OPCDEVIO_DATA_BOOL:	sValue.sBuffer.usObjectType = DEVIO_DATA_BOOL;		break;
		case OPCDEVIO_DATA_BYTE:	sValue.sBuffer.usObjectType = DEVIO_DATA_BYTE;		break;
		case OPCDEVIO_DATA_CHAR:	sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;		break;
		case OPCDEVIO_DATA_USHORT:	sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;	break;
		case OPCDEVIO_DATA_SHORT:	sValue.sBuffer.usObjectType = DEVIO_DATA_SHORT;		break;
		case OPCDEVIO_DATA_INT:		sValue.sBuffer.usObjectType = DEVIO_DATA_INT;		break;
		case OPCDEVIO_DATA_UINT:	sValue.sBuffer.usObjectType = DEVIO_DATA_UINT;		break;
		case OPCDEVIO_DATA_ULONG:	sValue.sBuffer.usObjectType = DEVIO_DATA_ULONG;		break;
		case OPCDEVIO_DATA_LONG:	sValue.sBuffer.usObjectType = DEVIO_DATA_LONG;		break;
		case OPCDEVIO_DATA_FLOAT:	sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT;		break;
		case OPCDEVIO_DATA_DOUBLE:	sValue.sBuffer.usObjectType = DEVIO_DATA_DOUBLE;	break;
		}
		sValue.sBuffer.usLengthMax = Valeur.sBuffer.usLengthMax;
		USHORT nb = DevIOMaxNumberOfValueInBuffer(&sValue);
		devioType << " of " << DevIOObjectType2Text((e_DEVIO_Objects)sValue.sBuffer.usObjectType) << "(" << nb << ")";
	}
	else if (iTypeDevIO == DEVIO_DATA_STRING)
	{
		_DEVIO_VALUE sValue;
		sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		sValue.sBuffer.usLengthMax = Valeur.sBuffer.usLengthMax;
		USHORT nb = DevIOMaxNumberOfValueInBuffer(&sValue);
		devioType << "(" << nb << ")";
	}

	return devioType.str();
}

void Thing::browse(twInfoTable* infoTable, std::string const& filter)
{
	boost::regex fre;
	try {
		fre = filter;
	}
	catch (boost::bad_expression&)
	{
		fre = boost::regex();
	}

	for (auto prop : m_propertyList)
	{
		if (!fre.empty() && !boost::regex_search(prop.first, fre))
			continue;
		if (!prop.second->browsable())
			continue;

		twInfoTableRow* row = twInfoTableRow_Create(twPrimitive_CreateFromString(baseTypeToString(prop.second->twType()), TRUE));	// BaseType
		twInfoTableRow_AddEntry(row, twPrimitive_CreateFromString("", TRUE));								// DataShape
		twInfoTableRow_AddEntry(row, twPrimitive_CreateFromString(prop.first.c_str(), TRUE));				// Description
		twInfoTableRow_AddEntry(row, twPrimitive_CreateFromString(prop.first.c_str(), TRUE));				// Name
		twInfoTableRow_AddEntry(row, twPrimitive_CreateFromBoolean(prop.second->iType == OPCDEVIO_INPUT));	// ReadOnly
		std::string source = std::string(prop.second->aucChemin) + ":" + prop.second->aucNomVar;
		twInfoTableRow_AddEntry(row, twPrimitive_CreateFromString(source.c_str(), TRUE));					// Source
		std::string devioType = DevIOTypeString(prop.second->iTypeDevIO, prop.second->Valeur);
		twInfoTableRow_AddEntry(row, twPrimitive_CreateFromString(devioType.c_str(), TRUE));				// SourceType

		twInfoTable_AddRow(infoTable, row);
	}
}

msgCodeEnum Thing::getPropertyDiagnostics(twInfoTable* params, twInfoTable** content)
{
	twDataShape* ds = 0;
	if (params != 0)
		ds = params->ds;

	int pathIdx = -1;
	if (ds != 0)
		twDataShape_GetEntryIndex(ds, "propertyName", &pathIdx);

	std::string propertyName;
	twInfoTableRow* row;
	if (params != 0 && (row = twInfoTable_GetEntry(params, 0)) != 0)
	{
		auto p = twInfoTableRow_GetEntry(row, pathIdx);
		if (p != 0)
			propertyName = std::string(p->val.bytes.data, p->val.bytes.len);
	}

	return getPropertyDiagnostics(propertyName, content);
}

msgCodeEnum Thing::getPropertyDiagnostics(std::string const& propertyName, twInfoTable** content)
{
	if (propertyName.empty())
		return TWX_BAD_REQUEST;

	auto pi = m_propertyList.find(propertyName);
	if (pi == m_propertyList.end() || !pi->second->browsable())
		return TWX_NOT_FOUND;

	twDataShape* dso = twDataShape_Create(twDataShapeEntry_Create("Valid", "", TW_BOOLEAN));
	twDataShape_AddEntry(dso, twDataShapeEntry_Create("DriverPersistedName", "DriverPersistedName", TW_STRING));
	twDataShape_AddEntry(dso, twDataShapeEntry_Create("DriverFriendlyName", "DriverFriendlyName", TW_STRING));
	twDataShape_AddEntry(dso, twDataShapeEntry_Create("Model", "Model", TW_STRING));
	twDataShape_AddEntry(dso, twDataShapeEntry_Create("Error", "Error", TW_BOOLEAN));
	twDataShape_AddEntry(dso, twDataShapeEntry_Create("Name", "Name", TW_STRING));
	twDataShape_AddEntry(dso, twDataShapeEntry_Create("Description", "Description", TW_STRING));
	twDataShape_AddEntry(dso, twDataShapeEntry_Create("Address", "Address", TW_STRING));
	twDataShape_AddEntry(dso, twDataShapeEntry_Create("Datatype", "Datatype", TW_STRING));
	twDataShape_AddEntry(dso, twDataShapeEntry_Create("ReadOnly", "ReadOnly", TW_BOOLEAN));
	twDataShape_AddEntry(dso, twDataShapeEntry_Create("CurrentValue", "CurrentValue", TW_VARIANT));
	twDataShape_AddEntry(dso, twDataShapeEntry_Create("CurrentQuality", "CurrentQuality", TW_STRING));
	twDataShape_AddEntry(dso, twDataShapeEntry_Create("CurrentTimestamp", "CurrentTimestamp", TW_DATETIME));

	*content = twInfoTable_Create(dso);
	twInfoTableRow* row = twInfoTableRow_Create(twPrimitive_CreateFromBoolean(TRUE));	// Valid	boolean
	twInfoTableRow_AddEntry(row, twPrimitive_CreateFromString(ThingworxServer::global().server().c_str(), TRUE));	// DriverPersistedName	string
	twInfoTableRow_AddEntry(row, twPrimitive_CreateFromString(ThingworxServer::global().server().c_str(), TRUE));	// DriverFriendlyName	string
	twInfoTableRow_AddEntry(row, twPrimitive_CreateFromString(getMetadata("Model").c_str(), TRUE));				// Model	string
	twInfoTableRow_AddEntry(row, twPrimitive_CreateFromBoolean(FALSE));						// Error	boolean
	twInfoTableRow_AddEntry(row, twPrimitive_CreateFromString(propertyName.c_str(), TRUE));	// Name	string
	twInfoTableRow_AddEntry(row, twPrimitive_CreateFromString("", TRUE));					// Description	string
	twInfoTableRow_AddEntry(row, twPrimitive_CreateFromString((PSZ)pi->second->aucAddress, TRUE));	// Address	string
	std::string devioType = DevIOTypeString(pi->second->iTypeDevIO, pi->second->Valeur);
	twInfoTableRow_AddEntry(row, twPrimitive_CreateFromString(devioType.c_str(), TRUE));	// Datatype	string
	twInfoTableRow_AddEntry(row, twPrimitive_CreateFromBoolean(pi->second->iType == OPCDEVIO_INPUT));	// ReadOnly	boolean
	twInfoTableRow_AddEntry(row, twPrimitive_CreateVariant(pi->second->createPrimitive()));	// CurrentValue	variant
	twInfoTableRow_AddEntry(row, twPrimitive_CreateFromString((PSZ)pi->second->getQuality(), TRUE));	// CurrentQuality	string
	twInfoTableRow_AddEntry(row, twPrimitive_CreateFromDatetime(pi->second->getTimestamp()));	// CurrentTimestamp	datetime

	twInfoTable_AddRow(*content, row);

	//cJSON* pJSON = twInfoTable_ToJson(*content);
	//char* jsonStr = cJSON_PrintUnformatted(pJSON);
	//cJSON_Delete(pJSON);
	//TW_FREE(jsonStr);

	return TWX_SUCCESS;
}

ULONG Thing::getPropertyHandle(std::string const& propertyName)
{
	auto pi = m_propertyList.find(propertyName);
	if (pi == m_propertyList.end())
		return DEVIO_NO_HANDLE;
	return pi->second->ulHandle;
}

void Thing::getPropertyValue(std::string const& propertyName, _OPCDEVIO_VALUE& v, std::shared_ptr<BYTE[]>& m, jsoncons::json const& j)
{
	auto pi = m_propertyList.find(propertyName);
	if (pi == m_propertyList.end())
		return;

	pi->second->dataWrite(v, m, j);
}

Thing::InfoTable::~InfoTable()
{
	if (dataShape != 0)
		twDataShape_Delete(dataShape);
	dataShape = 0;
}

} }