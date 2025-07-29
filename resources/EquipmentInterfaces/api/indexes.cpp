#pragma warning (disable: 4786 4503)
#define _DEVIO_API_

#include "indexes.h"

#include <map>
#include <list>
#include <set>
#include <string>
#include <limits>
#include <ctime>

#include <boost/shared_ptr.hpp>

extern "C" {
#include <devio.h>
#include <deviokit.h>
#include <os2like.h>
#include <devio_srv.h>
#include "servren.h"
#include "serv.h"
}

#ifndef DEVIO_CURRENT_DB_VERSION
typedef USHORT DEVIO_OBJECT_NUMBER, *PDEVIO_OBJECT_NUMBER;
#define u_(n) us ## n
#define DEVIO_UNSIGNIFIANT_TYPE DEVIO_UNSIGNIFIANT
#else
#define u_(n) ul ## n
#define DEVIO_UNSIGNIFIANT_TYPE DEVIO_UNSIGNIFIANT_S
#endif
struct HistoricalData {
	std::string blocAddress;
	std::string dataAddress;
};
typedef std::map<DEVIO_OBJECT_NUMBER, HistoricalData> HistoricalDataMap;
struct Data {
	typedef boost::shared_ptr<Data> Ptr;
	std::string address;
	_DEVIO_OBJECT_HANDLE handle;
	HistoricalDataMap historicalDataMap;
};
typedef std::map<DEVIO_OBJECT_NUMBER, Data::Ptr> DataTypeMap;
typedef std::map<USHORT, DataTypeMap> DataMap;
typedef std::map<std::string, std::list<std::pair<USHORT,DEVIO_OBJECT_NUMBER> > > DataByAddressMap;
struct Bloc {
	typedef boost::shared_ptr<Bloc> Ptr;
	std::string address;
	_DEVIO_OBJECT_HANDLE handle;
	DataMap dataMap;
	DataByAddressMap dataByAddressMap;
};
typedef std::map<DEVIO_OBJECT_NUMBER, Bloc::Ptr> BlocMap;
typedef std::map<std::string, std::list<DEVIO_OBJECT_NUMBER> > BlocByAddressMap;
struct HistoricalLink {
	DEVIO_OBJECT_NUMBER blocNumber;
	DEVIO_OBJECT_NUMBER dataNumber;
	USHORT dataType;
};
typedef std::map<std::string, HistoricalLink> LinkDataMap;
typedef std::map<std::string, LinkDataMap> LinkByBlocMap;

struct Historical {
	typedef boost::shared_ptr<Historical> Ptr;
	std::string address;
	LinkByBlocMap linkByBlocMap;
	_DEVIO_OBJECT_HANDLE handle;
};
typedef std::map<DEVIO_OBJECT_NUMBER, Historical::Ptr> HistoricalMap;
typedef std::map<std::string, std::list<DEVIO_OBJECT_NUMBER> > HistoricalByAddressMap;
typedef std::map<USHORT, std::string> CallAddressMap;

struct Equipment {
	typedef boost::shared_ptr<Equipment> Ptr;
	std::string address;
	_DEVIO_OBJECT_HANDLE handle;
	BlocMap blocMap;
	BlocByAddressMap blocByAddressMap;
	HistoricalMap historicalMap;
	HistoricalByAddressMap historicalByAddressMap;
	CallAddressMap callAddressMap;
};
typedef std::map<DEVIO_OBJECT_NUMBER, Equipment::Ptr> EquipmentMap;
typedef std::map<std::string, std::list<DEVIO_OBJECT_NUMBER> > EquipmentByAddressMap;
typedef std::map<std::string, std::list<std::pair<DEVIO_OBJECT_NUMBER,USHORT> > > EquipmentByCallAddressMap;

EquipmentMap g_equipmentMap;
EquipmentByAddressMap g_equipmentByAddressMap;
EquipmentByCallAddressMap g_equipmentByCallAddressMap;
struct SpinLock {
	SpinLock() :threadId(0), count(0) {}
	LONG threadId;
	LONG count;
};
SpinLock g_EquipmentMutex;

class SPScopedLock {
public:
	SPScopedLock(SpinLock& d) : destination(d)
	{
		DWORD curid = GetCurrentThreadId(), lockerid;
		int i;
		for (i = 0; i < 64 && (lockerid = InterlockedCompareExchangeAcquire(&destination.threadId, curid, 0)) != 0 && lockerid != curid; ++i)
			;
		while (i == 64 && (lockerid = InterlockedCompareExchangeAcquire(&destination.threadId, curid, 0) != 0) && lockerid != curid)
			Sleep(0);
		InterlockedIncrement(&destination.count);
	}
	~SPScopedLock()
	{
		DWORD curid = GetCurrentThreadId();
		while (InterlockedCompareExchangeRelease(&destination.threadId, curid, curid) != curid)
			;
		if (InterlockedDecrement(&destination.count) == 0)
			InterlockedCompareExchangeRelease(&destination.threadId, 0, curid);
	}
private:
	SpinLock& destination;
};

#if _MSC_VER < 1600
#	define MAPPED_TYPE(t) t::referent_type
#else
#	define MAPPED_TYPE(t) t::mapped_type
#endif

USHORT DevIOIndexEquipment(DEVIO_OBJECT_NUMBER usObjectNumber, _PDEVIO_EQUIPMENT psEquipment)
{
	if (psEquipment->sHeader.aucName[0] == '\0')
		return DEVIO_NO_OK;

	SPScopedLock guard(g_EquipmentMutex);
	bool addressChanged = false;
	Equipment::Ptr& eqPtr = g_equipmentMap[usObjectNumber];
	if (eqPtr.get() == 0)
	{
		eqPtr.reset( new Equipment );
		eqPtr->address = std::string((PSZ)psEquipment->aucAddress);
		eqPtr->handle = psEquipment->sHeader.hHandle;
		addressChanged = true;
	}
	else if (eqPtr->address != std::string((PSZ)psEquipment->aucAddress))
	{
		MAPPED_TYPE(EquipmentByAddressMap)& l = g_equipmentByAddressMap[eqPtr->address];
		MAPPED_TYPE(EquipmentByAddressMap)::iterator li = std::find(l.begin(), l.end(), usObjectNumber);
		if (li != l.end())
			l.erase(li);
		if (l.size() == 0)
			g_equipmentByAddressMap.erase(eqPtr->address);

		eqPtr->address = std::string((PSZ)psEquipment->aucAddress);
		addressChanged = true;
	}

	for (CallAddressMap::iterator cai = eqPtr->callAddressMap.begin(); cai != eqPtr->callAddressMap.end(); ++cai)
	{
		MAPPED_TYPE(EquipmentByCallAddressMap)& l = g_equipmentByCallAddressMap[cai->second];
		MAPPED_TYPE(EquipmentByCallAddressMap)::iterator li = std::find(l.begin(), l.end(), std::make_pair(usObjectNumber, cai->first));
		if (li != l.end())
			l.erase(li);
		if (l.size() == 0)
			g_equipmentByCallAddressMap.erase(cai->second);
	}
	eqPtr->callAddressMap.clear();
	for (USHORT i = 0; i < DEVIO_MAX_CHANNEL_EQ; ++i)
	{
		if (psEquipment->aucCallAddress[i][0] != '\0' && (i == 0 || psEquipment->ausChannelNumber[i] != DEVIO_UNSIGNIFIANT))
		{
			eqPtr->callAddressMap[i] = (PSZ)psEquipment->aucCallAddress[i];
			g_equipmentByCallAddressMap[(PSZ)psEquipment->aucCallAddress[i]].push_back(std::make_pair(usObjectNumber, i));
		}
		else
			break;
	}

	if (addressChanged)
	{
		MAPPED_TYPE(EquipmentByAddressMap)& l = g_equipmentByAddressMap[eqPtr->address];
		if (l.size() != 0)
		{
		}
		l.push_back(usObjectNumber);
	}

	return DEVIO_OK;
}

USHORT DevIOIndexDeleteEquipment(DEVIO_OBJECT_NUMBER usObjectNumber)
{
	SPScopedLock guard(g_EquipmentMutex);
	EquipmentMap::iterator ei = g_equipmentMap.find(usObjectNumber);
	if (ei == g_equipmentMap.end())
		return DEVIO_NOT_FOUND;

	EquipmentByAddressMap::iterator eai = g_equipmentByAddressMap.find(ei->second->address);
	if (eai != g_equipmentByAddressMap.end())
	{
		MAPPED_TYPE(EquipmentByAddressMap)& l = eai->second;
		MAPPED_TYPE(EquipmentByAddressMap)::iterator li = std::find(l.begin(), l.end(), usObjectNumber);
		if (li != l.end())
			l.erase(li);
		if (l.size() == 0)
			g_equipmentByAddressMap.erase(ei->second->address);
	}

	g_equipmentMap.erase(ei);
	return DEVIO_OK;
}

USHORT DevIOIndexScanEquipments(SCANEQUIPMENTSCALLBACK callback, PVOID userdata)
{
	SPScopedLock guard(g_EquipmentMutex);
	for (EquipmentMap::iterator ei = g_equipmentMap.begin(); ei != g_equipmentMap.end(); ++ei)
	{
		if (callback(ei->first, ei->second->handle, userdata))
			return DEVIO_OK;
	}
	return DEVIO_NOT_FOUND;
}

USHORT DevIOIndexFindEquipmentByAddress(PUCHAR pchAddress, PDEVIO_OBJECT_NUMBER pusObjectNumber)
{
	SPScopedLock guard(g_EquipmentMutex);
	std::string address((PSZ)pchAddress);
	EquipmentByAddressMap::iterator eai = g_equipmentByAddressMap.find(address);
	if (eai == g_equipmentByAddressMap.end() || eai->second.size() == 0)
	{
		*pusObjectNumber = DEVIO_UNSIGNIFIANT;
		return DEVIO_NOT_FOUND;
	}
	*pusObjectNumber = eai->second.front();
	return eai->second.size() == 1 ? DEVIO_OK : DEVIO_TOO_SMALL;
}

USHORT DevIOIndexScanEquipmentsByAddress(PUCHAR pchAddress, SCANEQUIPMENTSCALLBACK callback, PVOID userdata)
{
	SPScopedLock guard(g_EquipmentMutex);
	std::string address((PSZ)pchAddress);
	EquipmentByAddressMap::iterator eai = g_equipmentByAddressMap.find(address);
	if (eai == g_equipmentByAddressMap.end() || eai->second.size() == 0)
		return DEVIO_NOT_FOUND;

	MAPPED_TYPE(EquipmentByAddressMap)& l = eai->second;
	for (MAPPED_TYPE(EquipmentByAddressMap)::iterator li = l.begin(); li != l.end(); ++li)
	{
		EquipmentMap::iterator ei = g_equipmentMap.find(*li);
		if (ei == g_equipmentMap.end())
			continue;
		if (callback(ei->first, ei->second->handle, userdata))
			return DEVIO_OK;
	}
	return DEVIO_NOT_FOUND;
}

USHORT DevIOIndexScanEquipmentsByCallAddress(PUCHAR pchCallAddress, SCANEQUIPMENTSCALLBACK2 callback, PVOID userdata)
{
	SPScopedLock guard(g_EquipmentMutex);
	std::string callAddress((PSZ)pchCallAddress);
	EquipmentByCallAddressMap::iterator ecai = g_equipmentByCallAddressMap.find(callAddress);
	if (ecai == g_equipmentByCallAddressMap.end() || ecai->second.size() == 0)
		return DEVIO_NOT_FOUND;

	MAPPED_TYPE(EquipmentByCallAddressMap)& l = ecai->second;
	for (MAPPED_TYPE(EquipmentByCallAddressMap)::iterator li = l.begin(); li != l.end(); ++li)
	{
		EquipmentMap::iterator ei = g_equipmentMap.find(li->first);
		if (ei == g_equipmentMap.end())
			continue;
		if (callback(ei->first, li->second, ei->second->handle, userdata))
			return DEVIO_OK;
	}
	return DEVIO_NOT_FOUND;
}

USHORT DevIOIndexEquipmentStats(DEVIO_OBJECT_NUMBER usObjectNumber, ULONG minimum, ULONG maximum)
{
	SPScopedLock guard(g_EquipmentMutex);
	bool addressChanged = false;
	EquipmentMap::iterator ei = g_equipmentMap.find(usObjectNumber);
	if (ei == g_equipmentMap.end())
	{
		DevIOLogMsg("DevIOIndexEquipmentStats", "Eq %5lu: NOT_FOUND", usObjectNumber);
		return DEVIO_NOT_FOUND;
	}

	size_t nb = 0, nbFiles = 0, nbBlocs = ei->second->blocMap.size();
	for (BlocMap::iterator bi = ei->second->blocMap.begin(); bi != ei->second->blocMap.end(); ++bi)
	{
		if (bi->second.get() == 0)
			continue;
		for (DataMap::iterator ti = bi->second->dataMap.begin(); ti != bi->second->dataMap.end(); ++ti)
			if (ti->first == DEVIO_DATA_FILE)
				nbFiles += ti->second.size();
			else
				nb += ti->second.size();
	}

	if (nb >= minimum && nb < maximum)
	{
		std::string name;
		if (ei->second->handle < sDevIODico.ulNumberOfObjects)
			name = (PSZ)psDevIODico[ei->second->handle].aucName;

		if (nb > 0)
			nbBlocs -= 1; // NoBloc

		DevIOLogMsg("DevIOIndexEquipmentStats", "Eq %5u <%s><%s>: %lu bloc%s, %lu data, %lu histo%s, %lu file%s",
			usObjectNumber, name.c_str(), ei->second->address.c_str(),
			nbBlocs, nbBlocs == 1 ? "" : "s",
			nb,
			ei->second->historicalMap.size(), ei->second->historicalMap.size() == 1 ? "" : "s",
			nbFiles, nbFiles == 1 ? "" : "s");
	}
	return DEVIO_OK;
}

USHORT DevIOIndexStats(ULONG minimum, ULONG maximum)
{
	for (EquipmentMap::iterator ei = g_equipmentMap.begin(); ei != g_equipmentMap.end(); ++ei)
		DevIOIndexEquipmentStats(ei->first, minimum, maximum);
	return DEVIO_OK;
}

USHORT DevIOIndexBloc(DEVIO_OBJECT_NUMBER usObjectNumber, _PDEVIO_BLOC psBloc)
{
	if (psBloc->sHeader.aucName[0] == '\0')
		return DEVIO_NO_OK;

	SPScopedLock guard(g_EquipmentMutex);
	bool addressChanged = false;
	EquipmentMap::iterator ei = g_equipmentMap.find(psBloc->sHeaderIO.u_(EquipmentNumber));
	if (ei == g_equipmentMap.end())
		return DEVIO_NOT_FOUND;

	Equipment::Ptr eqPtr = ei->second;
	Bloc::Ptr& blocPtr = eqPtr->blocMap[usObjectNumber];
	if (blocPtr.get() == 0)
	{
		blocPtr.reset(new Bloc);
		blocPtr->address = std::string((PSZ)psBloc->sHeaderIO.aucAddress);
		blocPtr->handle = psBloc->sHeader.hHandle;
		addressChanged = true;
	}
	else if (blocPtr->address != std::string((PSZ)psBloc->sHeaderIO.aucAddress))
	{
		MAPPED_TYPE(BlocByAddressMap)& l = eqPtr->blocByAddressMap[blocPtr->address];
		MAPPED_TYPE(BlocByAddressMap)::iterator li = std::find(l.begin(), l.end(), usObjectNumber);
		if (li != l.end())
			l.erase(li);
		if (l.size() == 0)
			eqPtr->blocByAddressMap.erase(blocPtr->address);

		blocPtr->address = std::string((PSZ)psBloc->sHeaderIO.aucAddress);
		addressChanged = true;
	}

	if (addressChanged)
	{
		MAPPED_TYPE(BlocByAddressMap)& l = eqPtr->blocByAddressMap[blocPtr->address];
		if (l.size() != 0)
		{
		}
		l.push_back(usObjectNumber);
	}

	return DEVIO_OK;
}

USHORT DevIOIndexDeleteBloc(DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber)
{
	SPScopedLock guard(g_EquipmentMutex);
	EquipmentMap::iterator ei = g_equipmentMap.find(usEquipmentNumber);
	if (ei == g_equipmentMap.end())
		return DEVIO_NOT_FOUND;

	Equipment::Ptr eqPtr = ei->second;

	BlocMap::iterator bi = eqPtr->blocMap.find(usObjectNumber);
	if (bi == eqPtr->blocMap.end())
		return DEVIO_NOT_FOUND;

	BlocByAddressMap::iterator bai = eqPtr->blocByAddressMap.find(bi->second->address);
	if (bai != eqPtr->blocByAddressMap.end())
	{
		MAPPED_TYPE(BlocByAddressMap)& l = bai->second;
		MAPPED_TYPE(BlocByAddressMap)::iterator li = std::find(l.begin(), l.end(), usObjectNumber);
		if (li != l.end())
			l.erase(li);
		if (l.size() == 0)
			eqPtr->blocByAddressMap.erase(bi->second->address);
	}

	eqPtr->blocMap.erase(bi);
	return DEVIO_OK;
}

USHORT DevIOIndexScanBlocs(DEVIO_OBJECT_NUMBER usEquipmentNumber, BOOL bNoBloc, SCANBLOCSCALLBACK callback, PVOID userdata)
{
	SPScopedLock guard(g_EquipmentMutex);
	EquipmentMap::iterator ei = usEquipmentNumber == DEVIO_UNSIGNIFIANT ? g_equipmentMap.begin() : g_equipmentMap.find(usEquipmentNumber),
		end = g_equipmentMap.end();
	if (usEquipmentNumber != DEVIO_UNSIGNIFIANT && ei != end)
	{
		end = ei;
		++end;
	}

	for (; ei != end; ++ei)
	{
		for (BlocMap::iterator bi = ei->second->blocMap.begin(); bi != ei->second->blocMap.end(); ++bi)
		{
			if (bi->second.get() == 0)
				continue;
			if (bNoBloc == FALSE && bi->first == DEVIO_UNSIGNIFIANT)
				continue;
			if (callback(bi->first, ei->first, bi->second->handle, userdata))
				return DEVIO_OK;
		}
	}
	return DEVIO_NOT_FOUND;
}

USHORT DevIOIndexFindBlocByAddress(DEVIO_OBJECT_NUMBER usEquipmentNumber, PUCHAR pchAddress, PDEVIO_OBJECT_NUMBER pusObjectNumber)
{
	SPScopedLock guard(g_EquipmentMutex);
	EquipmentMap::iterator ei = g_equipmentMap.find(usEquipmentNumber);
	if (ei == g_equipmentMap.end())
	{
		*pusObjectNumber = DEVIO_UNSIGNIFIANT;
		return DEVIO_NOT_FOUND;
	}

	Equipment::Ptr eqPtr = ei->second;
	std::string address((PSZ)pchAddress);
	BlocByAddressMap::iterator bai = eqPtr->blocByAddressMap.find(address);
	if (bai == eqPtr->blocByAddressMap.end() || bai->second.size() == 0)
	{
		*pusObjectNumber = DEVIO_UNSIGNIFIANT;
		return DEVIO_NOT_FOUND;
	}
	*pusObjectNumber = bai->second.front();
	return bai->second.size() == 1 ? DEVIO_OK : DEVIO_TOO_SMALL;
}

USHORT DevIOIndexHistorical(DEVIO_OBJECT_NUMBER usObjectNumber, _PDEVIO_HISTORICAL_DATA psHistorical)
{
	if (psHistorical->sHeader.aucName[0] == '\0')
		return DEVIO_NO_OK;

	SPScopedLock guard(g_EquipmentMutex);
	bool addressChanged = false;
	EquipmentMap::iterator ei = g_equipmentMap.find(psHistorical->sHeaderIO.u_(EquipmentNumber));
	if (ei == g_equipmentMap.end())
		return DEVIO_NOT_FOUND;

	Equipment::Ptr eqPtr = ei->second;
	Historical::Ptr& historicalPtr = eqPtr->historicalMap[usObjectNumber];
	if (historicalPtr.get() == 0)
	{
		historicalPtr.reset(new Historical);
		historicalPtr->address = std::string((PSZ)psHistorical->sHistoAttributs.aucDirFileEquipment);
		historicalPtr->handle = psHistorical->sHeader.hHandle;
		addressChanged = true;
	}
	else if (historicalPtr->address != std::string((PSZ)psHistorical->sHistoAttributs.aucDirFileEquipment))
	{
		MAPPED_TYPE(HistoricalByAddressMap)& l = eqPtr->historicalByAddressMap[historicalPtr->address];
		MAPPED_TYPE(HistoricalByAddressMap)::iterator li = std::find(l.begin(), l.end(), usObjectNumber);
		if (li != l.end())
			l.erase(li);
		if (l.size() == 0)
			eqPtr->historicalByAddressMap.erase(historicalPtr->address);

		historicalPtr->address = std::string((PSZ)psHistorical->sHistoAttributs.aucDirFileEquipment);
		addressChanged = true;
	}

	if (addressChanged)
	{
		MAPPED_TYPE(HistoricalByAddressMap)& l = eqPtr->historicalByAddressMap[historicalPtr->address];
		if (l.size() != 0)
		{
		}
		l.push_back(usObjectNumber);
	}

	return DEVIO_OK;
}

USHORT DevIOIndexDeleteHistorical(DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber)
{
	SPScopedLock guard(g_EquipmentMutex);
	EquipmentMap::iterator ei = g_equipmentMap.find(usEquipmentNumber);
	if (ei == g_equipmentMap.end())
		return DEVIO_NOT_FOUND;

	Equipment::Ptr eqPtr = ei->second;

	HistoricalMap::iterator hi = eqPtr->historicalMap.find(usObjectNumber);
	if (hi == eqPtr->historicalMap.end())
		return DEVIO_NOT_FOUND;

	HistoricalByAddressMap::iterator hai = eqPtr->historicalByAddressMap.find(hi->second->address);
	if (hai != eqPtr->historicalByAddressMap.end())
	{
		MAPPED_TYPE(HistoricalByAddressMap)& l = hai->second;
		MAPPED_TYPE(HistoricalByAddressMap)::iterator li = std::find(l.begin(), l.end(), usObjectNumber);
		if (li != l.end())
			l.erase(li);
		if (l.size() == 0)
			eqPtr->historicalByAddressMap.erase(hi->second->address);
	}

	eqPtr->historicalMap.erase(hi);
	return DEVIO_OK;
}

USHORT DevIOIndexScanHistoricals(DEVIO_OBJECT_NUMBER usEquipmentNumber, SCANHISTORICALSCALLBACK callback, PVOID userdata)
{
	SPScopedLock guard(g_EquipmentMutex);
	EquipmentMap::iterator ei = usEquipmentNumber == DEVIO_UNSIGNIFIANT ? g_equipmentMap.begin() : g_equipmentMap.find(usEquipmentNumber),
		end = g_equipmentMap.end();
	if (usEquipmentNumber != DEVIO_UNSIGNIFIANT && ei != end)
	{
		end = ei;
		++end;
	}

	for (; ei != end; ++ei)
	{
		for (HistoricalMap::iterator hi = ei->second->historicalMap.begin(); hi != ei->second->historicalMap.end(); ++hi)
		{
			if (callback(hi->first, ei->first, hi->second->handle, userdata))
				return DEVIO_OK;
		}
	}
	return DEVIO_NOT_FOUND;
}

USHORT DevIOIndexFindHistoricalByAddress(DEVIO_OBJECT_NUMBER usEquipmentNumber, PUCHAR pchAddress, PDEVIO_OBJECT_NUMBER pusObjectNumber)
{
	SPScopedLock guard(g_EquipmentMutex);
	EquipmentMap::iterator ei = g_equipmentMap.find(usEquipmentNumber);
	if (ei == g_equipmentMap.end())
	{
		*pusObjectNumber = DEVIO_UNSIGNIFIANT;
		return DEVIO_NOT_FOUND;
	}

	Equipment::Ptr eqPtr = ei->second;
	std::string address((PSZ)pchAddress);
	HistoricalByAddressMap::iterator bai = eqPtr->historicalByAddressMap.find(address);
	if (bai == eqPtr->historicalByAddressMap.end() || bai->second.size() == 0)
	{
		*pusObjectNumber = DEVIO_UNSIGNIFIANT;
		return DEVIO_NOT_FOUND;
	}
	*pusObjectNumber = bai->second.front();
	return bai->second.size() == 1 ? DEVIO_OK : DEVIO_TOO_SMALL;
}

USHORT DevIOIndexData(USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber, _PDEVIO_OBJECT_GLOBAL_HEADER_IO psData)
{
	if (psData->sHeader.aucName[0] == '\0')
		return DEVIO_NO_OK;

	SPScopedLock guard(g_EquipmentMutex);
	bool addressChanged = false;
	EquipmentMap::iterator ei = g_equipmentMap.find(psData->sHeaderIO.u_(EquipmentNumber));
	if (ei == g_equipmentMap.end())
		return DEVIO_NOT_FOUND;

	Equipment::Ptr eqPtr = ei->second;

	Bloc::Ptr blocPtr = eqPtr->blocMap[psData->sHeaderIO.u_(BlocNumber)];
	if (blocPtr.get() == 0 && psData->sHeaderIO.u_(BlocNumber) == DEVIO_UNSIGNIFIANT)
	{
		blocPtr.reset( new Bloc );
		eqPtr->blocMap[psData->sHeaderIO.u_(BlocNumber)] = blocPtr;
	}
	else if (blocPtr.get() == 0)
	{
#ifndef DEVIO_CURRENT_DB_VERSION
		_PDEVIO_BLOC psBloc = sDevIODb[DEVIO_BLOC].sMem.psSingleBlocs[psData->sHeaderIO.u_(BlocNumber)].psBloc;
#else
		_PDEVIO_BLOC psBloc = &sDevIODb[DEVIO_BLOC].sMem.psBloc[psData->sHeaderIO.u_(BlocNumber)];
#endif
		DEVIO_OBJECT_NUMBER usBlocEqNumber = psBloc->sHeaderIO.u_(EquipmentNumber),
							usDataEqNumber = psData->sHeaderIO.u_(EquipmentNumber),
							usBlocNumber = psData->sHeaderIO.u_(BlocNumber);
		if (usBlocEqNumber != usDataEqNumber)
		{
			_PDEVIO_EQUIPMENT psBlocEquipment = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usBlocEqNumber];
			_PDEVIO_EQUIPMENT_INTERFACE psBlocEquipmentInterface = &sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psBlocEquipment->ulEquipmentInterfaceNumber];
			_PDEVIO_EQUIPMENT psDataEquipment = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[usDataEqNumber];
			_PDEVIO_EQUIPMENT_INTERFACE psDataEquipmentInterface = &sDevIODb[DEVIO_EQUIPMENT_INTERFACE].sMem.psEquipmentInterface[psDataEquipment->ulEquipmentInterfaceNumber];
			DevIOLogMsg("DevIOIndexData", "Inconsistency between EquipmentNumber of bloc <%u> (Eq <%u>) and EquipmentNumber of data <%s>:<%u> (Eq <%u>) - <%s.%s.%s> / <%s.%s.%s>",
				usBlocNumber, usBlocEqNumber,
				DevIOObjectType2Text((e_DEVIO_Objects)usObjectType), usObjectNumber, usDataEqNumber,
				psBlocEquipmentInterface->sHeader.aucName, psBlocEquipment->sHeader.aucName, psBloc->sHeader.aucName,
				psDataEquipmentInterface->sHeader.aucName, psDataEquipment->sHeader.aucName, psData->sHeader.aucName
				);
/*
			EquipmentMap::iterator ei2 = g_equipmentMap.find(usBlocEqNumber);
			if (ei2 == g_equipmentMap.end())
				return DEVIO_NOT_FOUND;

			BlocMap::iterator bi2 = ei2->second->blocMap.find(usBlocNumber);
			if (bi2 == ei2->second->blocMap.end())
				return DEVIO_NOT_FOUND;

			if (bi2->second->dataMap.size() == 0)
			{
				DevIOLogMsg("DevIOIndexData", "Moving bloc <%u> from equipment <%u> to equipment <%u>",
					usBlocNumber, usBlocEqNumber, usDataEqNumber);
				blocPtr = bi2->second;
				ei2->second->blocMap.erase(bi2);
				eqPtr->blocMap[psData->sHeaderIO.u_(BlocNumber)] = blocPtr;
				psBloc->sHeaderIO.u_(EquipmentNumber) = usDataEqNumber;
			}
			else
			{
			}
*/
			return DEVIO_NOT_FOUND;
		}
		else
		{
			DevIOLogMsg("DevIOIndexData", "No bloc <%u> in index for data <%s>:<%u> (Eq <%u>)", psData->sHeaderIO.u_(BlocNumber), DevIOObjectType2Text((e_DEVIO_Objects)usObjectType), usObjectNumber, usDataEqNumber);

			return DEVIO_NOT_FOUND;
		}
	}

	Data::Ptr& dataPtr = blocPtr->dataMap[usObjectType][usObjectNumber];
	if (dataPtr.get() == 0)
	{
		dataPtr.reset(new Data);
		dataPtr->address = std::string((PSZ)psData->sHeaderIO.aucAddress);
		dataPtr->handle = psData->sHeader.hHandle;
		addressChanged = true;
	}
	else if (dataPtr->address != std::string((PSZ)psData->sHeaderIO.aucAddress))
	{
		MAPPED_TYPE(DataByAddressMap)& l = blocPtr->dataByAddressMap[dataPtr->address];
		MAPPED_TYPE(DataByAddressMap)::iterator li = std::find(l.begin(), l.end(), std::make_pair(usObjectType, usObjectNumber));
		if (li != l.end())
			l.erase(li);
		if (l.size() == 0)
			blocPtr->dataByAddressMap.erase(dataPtr->address);

		dataPtr->address = std::string((PSZ)psData->sHeaderIO.aucAddress);
		addressChanged = true;
	}

	if (addressChanged)
	{
		MAPPED_TYPE(DataByAddressMap)& l = blocPtr->dataByAddressMap[dataPtr->address];
		if (l.size() != 0)
		{
		}
		l.push_back(std::make_pair(usObjectType, usObjectNumber));
	}

	return DEVIO_OK;
}

USHORT DevIOIndexDeleteData(USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usBlocNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber)
{
	SPScopedLock guard(g_EquipmentMutex);
	EquipmentMap::iterator ei = g_equipmentMap.find(usEquipmentNumber);
	if (ei == g_equipmentMap.end())
		return DEVIO_NOT_FOUND;

	Equipment::Ptr eqPtr = ei->second;

	BlocMap::iterator bi = eqPtr->blocMap.find(usBlocNumber);
	if (bi == eqPtr->blocMap.end())
		return DEVIO_NOT_FOUND;

	Bloc::Ptr blocPtr = bi->second;
	if (blocPtr.get() == 0)
		return DEVIO_NOT_FOUND;

	DataMap::iterator dti = blocPtr->dataMap.find(usObjectType);
	if (dti == blocPtr->dataMap.end())
		return DEVIO_NOT_FOUND;
	DataTypeMap::iterator di = dti->second.find(usObjectNumber);
	if (di == dti->second.end())
		return DEVIO_NOT_FOUND;

	DataByAddressMap::iterator dai = blocPtr->dataByAddressMap.find(di->second->address);
	if (dai != blocPtr->dataByAddressMap.end())
	{
		MAPPED_TYPE(DataByAddressMap)& l = dai->second;
		MAPPED_TYPE(DataByAddressMap)::iterator li = std::find(l.begin(), l.end(), std::make_pair(usObjectType, usObjectNumber));
		if (li != l.end())
			l.erase(li);
		if (l.size() == 0)
			blocPtr->dataByAddressMap.erase(di->second->address);
	}

	dti->second.erase(di);
	return DEVIO_OK;
}

USHORT DevIOIndexScanDataInBloc(DEVIO_OBJECT_NUMBER usEquipmentNumber, DEVIO_OBJECT_NUMBER usBlocNumber, USHORT usObjectType, SCANDATACALLBACK callback, PVOID userdata)
{
	SPScopedLock guard(g_EquipmentMutex);
	EquipmentMap::iterator ei = usEquipmentNumber == DEVIO_UNSIGNIFIANT ? g_equipmentMap.begin() : g_equipmentMap.find(usEquipmentNumber),
		ende = g_equipmentMap.end();
	if (usEquipmentNumber != DEVIO_UNSIGNIFIANT && ei != ende)
	{
		ende = ei;
		++ende;
	}

	for (; ei != ende; ++ei)
	{
		Equipment::Ptr eqPtr = ei->second;
		BlocMap::iterator bi = eqPtr->blocMap.find(usBlocNumber);
		if (bi != eqPtr->blocMap.end())
		{
			Bloc::Ptr blocPtr = bi->second;
			DataMap::iterator di = usObjectType == DEVIO_UNSIGNIFIANT_TYPE ? blocPtr->dataMap.begin() : blocPtr->dataMap.find(usObjectType),
				endd = blocPtr->dataMap.end();
			if (usObjectType != DEVIO_UNSIGNIFIANT_TYPE && di != endd)
			{
				endd = di;
				++endd;
			}
			for (; di != endd; ++di)
			{
				if (di->first < DEVIO_DATA_BOOL || di->first > DEVIO_DATA_STRING)
					continue;
				for (DataTypeMap::iterator dti = di->second.begin(); dti != di->second.end(); dti++)
				{
					if (callback(di->first, dti->first, bi->first, ei->first, dti->second->handle, userdata))
						return DEVIO_OK;
				}
			}
		}
	}
	return DEVIO_NOT_FOUND;
}

USHORT DevIOIndexScanAllData(DEVIO_OBJECT_NUMBER usEquipmentNumber, USHORT usObjectType, SCANDATACALLBACK callback, PVOID userdata)
{
	SPScopedLock guard(g_EquipmentMutex);
	EquipmentMap::iterator ei = usEquipmentNumber == DEVIO_UNSIGNIFIANT ? g_equipmentMap.begin() : g_equipmentMap.find(usEquipmentNumber),
							ende = g_equipmentMap.end();
	if (usEquipmentNumber != DEVIO_UNSIGNIFIANT && ei != ende)
	{
		ende = ei;
		++ende;
	}

	for (; ei != ende; ++ei)
	{
		Equipment::Ptr eqPtr = ei->second;
		for (BlocMap::iterator bi = eqPtr->blocMap.begin(); bi != eqPtr->blocMap.end(); ++bi)
		{
			Bloc::Ptr blocPtr = bi->second;
			DataMap::iterator di = usObjectType == DEVIO_UNSIGNIFIANT_TYPE ? blocPtr->dataMap.begin() : blocPtr->dataMap.find(usObjectType),
								endd = blocPtr->dataMap.end();
			if (usObjectType != DEVIO_UNSIGNIFIANT_TYPE && di != endd)
			{
				endd = di;
				++endd;
			}
			for (; di != endd; ++di)
			{
				if (di->first < DEVIO_DATA_BOOL || di->first > DEVIO_DATA_STRING)
					continue;
				for (DataTypeMap::iterator dti = di->second.begin(); dti != di->second.end(); dti++)
				{
					if (callback(di->first, dti->first, bi->first, ei->first, dti->second->handle, userdata))
						return DEVIO_OK;
				}
			}
		}
	}
	return DEVIO_NOT_FOUND;
}

USHORT DevIOIndexFindDataByAddress(DEVIO_OBJECT_NUMBER usEquipmentNumber, PUCHAR pchAddress, PUSHORT pusObjectType, PDEVIO_OBJECT_NUMBER pusObjectNumber)
{
	SPScopedLock guard(g_EquipmentMutex);
	*pusObjectNumber = DEVIO_UNSIGNIFIANT;
	EquipmentMap::iterator ei = g_equipmentMap.find(usEquipmentNumber);
	if (ei == g_equipmentMap.end())
		return DEVIO_NOT_FOUND;

	int nbFound = 0;
	Equipment::Ptr eqPtr = ei->second;
	std::string address((PSZ)pchAddress);
	for (BlocMap::iterator bi = eqPtr->blocMap.begin(); bi != eqPtr->blocMap.end(); ++bi)
	{
		Bloc::Ptr blocPtr = bi->second;
		if (blocPtr.get() == 0)
			continue;
		DataByAddressMap::iterator dai = blocPtr->dataByAddressMap.find(address);
		if (dai == blocPtr->dataByAddressMap.end() || dai->second.size() == 0)
			continue;

		nbFound += 1;
		if (nbFound == 1)
		{
			*pusObjectType = dai->second.front().first;
			*pusObjectNumber = dai->second.front().second;
		}
	}

	return nbFound == 1 ? DEVIO_OK : nbFound == 0 ? DEVIO_NOT_FOUND : DEVIO_TOO_SMALL;
}

USHORT DevIOIndexFindDataInBlocByAddress_NoLock(DEVIO_OBJECT_NUMBER usEquipmentNumber, DEVIO_OBJECT_NUMBER usBlocNumber, PUCHAR pchAddress, PUSHORT pusObjectType, PDEVIO_OBJECT_NUMBER pusObjectNumber, Data::Ptr& dataPtr)
{
	*pusObjectNumber = DEVIO_UNSIGNIFIANT;
	EquipmentMap::iterator ei = g_equipmentMap.find(usEquipmentNumber);
	if (ei == g_equipmentMap.end())
		return DEVIO_NOT_FOUND;

	int nbFound = 0;
	Equipment::Ptr eqPtr = ei->second;

	BlocMap::iterator bi = eqPtr->blocMap.find(usBlocNumber);
	if (bi == eqPtr->blocMap.end())
		return DEVIO_NOT_FOUND;

	std::string address((PSZ)pchAddress);
	Bloc::Ptr blocPtr = bi->second;
	if (blocPtr.get() == 0)
		return DEVIO_NOT_FOUND;
	DataByAddressMap::iterator dai = blocPtr->dataByAddressMap.find(address);
	if (dai == blocPtr->dataByAddressMap.end() || dai->second.size() == 0)
		return DEVIO_NOT_FOUND;

	*pusObjectType = dai->second.front().first;
	*pusObjectNumber = dai->second.front().second;

	DataMap::iterator di = blocPtr->dataMap.find(*pusObjectType);
	if (di != blocPtr->dataMap.end())
	{
		DataTypeMap::iterator dti = di->second.find(*pusObjectNumber);
		if (dti != di->second.end())
			dataPtr = dti->second;
	}

	return DEVIO_OK;
}

USHORT DevIOIndexFindDataInBlocByAddress(DEVIO_OBJECT_NUMBER usEquipmentNumber, DEVIO_OBJECT_NUMBER usBlocNumber, PUCHAR pchAddress, PUSHORT pusObjectType, PDEVIO_OBJECT_NUMBER pusObjectNumber)
{
	SPScopedLock guard(g_EquipmentMutex);
	Data::Ptr dataPtr;
	return DevIOIndexFindDataInBlocByAddress_NoLock(usEquipmentNumber, usBlocNumber, pchAddress, pusObjectType, pusObjectNumber, dataPtr);
}

USHORT DevIOIndexFindBlocOfData_NoLock(Equipment* eq, USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber, PDEVIO_OBJECT_NUMBER pusBlocNumber)
{
	if (eq == 0)
		return DEVIO_NO_OK;

	for (BlocMap::iterator bi = eq->blocMap.begin(); bi != eq->blocMap.end(); ++bi)
	{
		DataMap::iterator di = bi->second->dataMap.find(usObjectType);
		if (di != bi->second->dataMap.end())
		{
			DataTypeMap::iterator dti = di->second.find(usObjectNumber);
			if (dti != di->second.end())
			{
				*pusBlocNumber = bi->first;
				return DEVIO_OK;
			}
		}
	}
	return DEVIO_NOT_FOUND;
}

USHORT DevIOIndexHistoricalLink(_PDEVIO_OBJECTHISTO_LINK psHistoLink)
{
	if (psHistoLink->u_(HistoNumber) >= sDevIODb[DEVIO_DATA_HISTORICAL].u_(Number))
		return DEVIO_NOT_FOUND;

	SPScopedLock guard(g_EquipmentMutex);
	_PDEVIO_HISTORICAL_DATA psHisto = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[psHistoLink->u_(HistoNumber)]);
	EquipmentMap::iterator ei = g_equipmentMap.find(psHisto->sHeaderIO.u_(EquipmentNumber));
	if (ei == g_equipmentMap.end())
		return DEVIO_NOT_FOUND;

	Equipment::Ptr eqPtr = ei->second;

	HistoricalMap::iterator hi = eqPtr->historicalMap.find(psHistoLink->u_(HistoNumber));
	if (hi == eqPtr->historicalMap.end())
		return DEVIO_NOT_FOUND;

	Historical::Ptr histoPtr = hi->second;
	DEVIO_OBJECT_NUMBER usBlocNumber;
	if (DevIOIndexFindBlocOfData_NoLock(eqPtr.get(), psHistoLink->usDataType, psHistoLink->usDataNumber, &usBlocNumber) != DEVIO_OK)
		return DEVIO_NOT_FOUND;


	BlocMap::iterator bi = eqPtr->blocMap.find(usBlocNumber);
	if (bi == eqPtr->blocMap.end())
		return DEVIO_NOT_FOUND;

	Bloc::Ptr blocPtr = bi->second;

	DataMap::iterator di = blocPtr->dataMap.find(psHistoLink->usDataType);
	if (di == blocPtr->dataMap.end())
		return DEVIO_NOT_FOUND;

	DataTypeMap::iterator dti = di->second.find(psHistoLink->usDataNumber);
	if (dti == di->second.end())
		return DEVIO_NOT_FOUND;

	HistoricalData historicalData;
	historicalData.blocAddress = (PSZ)psHistoLink->aucBlocAddress;
	historicalData.dataAddress = (PSZ)psHistoLink->aucDataAddress;
	dti->second->historicalDataMap.insert(std::make_pair(psHistoLink->u_(HistoNumber), historicalData));

	HistoricalLink& hl = histoPtr->linkByBlocMap[(PSZ)psHistoLink->aucBlocAddress][(PSZ)psHistoLink->aucDataAddress];
	hl.blocNumber = usBlocNumber;
	hl.dataNumber = psHistoLink->usDataNumber;
	hl.dataType = psHistoLink->usDataType;

	return DEVIO_OK;
}

USHORT DevIOIndexDeleteHistoricalLink(_PDEVIO_OBJECTHISTO_LINK psHistoLink)
{
	if (psHistoLink->u_(HistoNumber) >= sDevIODb[DEVIO_DATA_HISTORICAL].u_(Number))
		return DEVIO_NOT_FOUND;

	SPScopedLock guard(g_EquipmentMutex);
	_PDEVIO_HISTORICAL_DATA psHisto = &(sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[psHistoLink->u_(HistoNumber)]);
	EquipmentMap::iterator ei = g_equipmentMap.find(psHisto->sHeaderIO.u_(EquipmentNumber));
	if (ei == g_equipmentMap.end())
		return DEVIO_NOT_FOUND;

	Equipment::Ptr eqPtr = ei->second;

	HistoricalMap::iterator hi = eqPtr->historicalMap.find(psHistoLink->u_(HistoNumber));
	if (hi == eqPtr->historicalMap.end())
		return DEVIO_NOT_FOUND;

	Historical::Ptr histoPtr = hi->second;

	LinkByBlocMap::iterator lbi = histoPtr->linkByBlocMap.find((PSZ)psHistoLink->aucBlocAddress);
	if (lbi == histoPtr->linkByBlocMap.end())
		return DEVIO_NOT_FOUND;

	LinkDataMap::iterator ldi = lbi->second.find((PSZ)psHistoLink->aucDataAddress);
	if (ldi == lbi->second.end())
		return DEVIO_NOT_FOUND;

	HistoricalLink hl = ldi->second;

	BlocMap::iterator bi = eqPtr->blocMap.find(hl.blocNumber);
	if (bi == eqPtr->blocMap.end())
		return DEVIO_NOT_FOUND;

	Bloc::Ptr blocPtr = bi->second;

	DataMap::iterator dti = blocPtr->dataMap.find(hl.dataType);
	if (dti == blocPtr->dataMap.end())
		return DEVIO_NOT_FOUND;

	DataTypeMap::iterator di = dti->second.find(hl.dataNumber);
	if (di == dti->second.end())
		return DEVIO_NOT_FOUND;

	Data::Ptr dataPtr = di->second;

	dataPtr->historicalDataMap.erase(psHistoLink->u_(HistoNumber));

	lbi->second.erase(ldi);
	if (lbi->second.size() == 0)
		histoPtr->linkByBlocMap.erase(lbi);

	return DEVIO_OK;
}

USHORT DevIOIndexVerifyHistoricalLink(DEVIO_OBJECT_NUMBER usEquipmentNumber, DEVIO_OBJECT_NUMBER usHistoNumber, DEVIO_OBJECT_NUMBER usBlocNumber, USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber, _PDEVIO_OBJECT_HANDLE phHandle)
{
	SPScopedLock guard(g_EquipmentMutex);
	EquipmentMap::iterator ei = g_equipmentMap.find(usEquipmentNumber);
	if (ei == g_equipmentMap.end())
		return DEVIO_NOT_FOUND;

	Equipment::Ptr eqPtr = ei->second;

	HistoricalMap::iterator hi = eqPtr->historicalMap.find(usHistoNumber);
	if (hi == eqPtr->historicalMap.end())
		return DEVIO_NOT_FOUND;

	Historical::Ptr histoPtr = hi->second;

	BlocMap::iterator bi = eqPtr->blocMap.find(usBlocNumber);
	if (bi == eqPtr->blocMap.end())
		return DEVIO_NOT_FOUND;

	Bloc::Ptr blocPtr = bi->second;

	DataMap::iterator dti = blocPtr->dataMap.find(usObjectType);
	if (dti == blocPtr->dataMap.end())
		return DEVIO_NOT_FOUND;

	DataTypeMap::iterator di = dti->second.find(usObjectNumber);
	if (di == dti->second.end())
		return DEVIO_NOT_FOUND;

	Data::Ptr dataPtr = di->second;
	HistoricalDataMap::iterator hdi = dataPtr->historicalDataMap.find(usHistoNumber);
	if (hdi == dataPtr->historicalDataMap.end())
		return DEVIO_NOT_FOUND;

	LinkByBlocMap::iterator lbi = histoPtr->linkByBlocMap.find(hdi->second.blocAddress);
	if (lbi == histoPtr->linkByBlocMap.end())
		return DEVIO_NOT_FOUND;

	LinkDataMap& l = lbi->second;
	LinkDataMap::iterator li = l.find(hdi->second.dataAddress);
	if (li == l.end())
		return DEVIO_NOT_FOUND;

	*phHandle = eqPtr->blocMap[usBlocNumber]->dataMap[usObjectType][usObjectNumber]->handle;

	return DEVIO_OK;
}

USHORT DevIOIndexScanHistoricalLink(DEVIO_OBJECT_NUMBER usEquipmentNumber, DEVIO_OBJECT_NUMBER usHistoNumber, SCANHISTORICALLINKSCALLBACK callback, PVOID userdata)
{
	SPScopedLock guard(g_EquipmentMutex);
	EquipmentMap::iterator ei = g_equipmentMap.find(usEquipmentNumber);
	if (ei == g_equipmentMap.end())
		return DEVIO_NOT_FOUND;

	Equipment::Ptr eqPtr = ei->second;

	HistoricalMap::iterator hi = eqPtr->historicalMap.find(usHistoNumber);
	if (hi == eqPtr->historicalMap.end())
		return DEVIO_NOT_FOUND;

	Historical::Ptr histoPtr = hi->second;

	for (LinkByBlocMap::iterator hli = histoPtr->linkByBlocMap.begin(); hli != histoPtr->linkByBlocMap.end(); ++hli)
	{
		for (LinkDataMap::iterator ii1 = hli->second.begin(); ii1 != hli->second.end(); ++ii1)
		{
			DEVIO_OBJECT_NUMBER usObjectNumber = ii1->second.dataNumber;
			USHORT usObjectType = ii1->second.dataType;
			DEVIO_OBJECT_NUMBER usBlocNumber = ii1->second.blocNumber;
			_PDEVIO_OBJECT_HEADER psData;

			psData = (_PDEVIO_OBJECT_HEADER)&((PCHAR)sDevIODb[usObjectType].sMem.pVoid)[usObjectNumber*sDevIODb[usObjectType].usSizeofStruct];
			if (callback(usEquipmentNumber, usHistoNumber, usBlocNumber, hli->first.c_str(), usObjectType, usObjectNumber, ii1->first.c_str(), psData->hHandle, userdata))
				return DEVIO_OK;
		}
	}

	return DEVIO_NOT_FOUND;
}

USHORT DevIOIndexFindHistoricalLink(DEVIO_OBJECT_NUMBER usEquipmentNumber, DEVIO_OBJECT_NUMBER usHistoNumber, PUCHAR pchBlocAddress, PUCHAR pchDataAddress, PUSHORT pusObjectType, PDEVIO_OBJECT_NUMBER pusObjectNumber)
{
	SPScopedLock guard(g_EquipmentMutex);
	EquipmentMap::iterator ei = g_equipmentMap.find(usEquipmentNumber);
	if (ei == g_equipmentMap.end())
		return DEVIO_NOT_FOUND;

	Equipment::Ptr eqPtr = ei->second;

	HistoricalMap::iterator hi = eqPtr->historicalMap.find(usHistoNumber);
	if (hi == eqPtr->historicalMap.end())
		return DEVIO_NOT_FOUND;

	Historical::Ptr histoPtr = hi->second;

	LinkByBlocMap::iterator hli = histoPtr->linkByBlocMap.find((PSZ)pchBlocAddress);
	if (hli != histoPtr->linkByBlocMap.end())
	{
		LinkDataMap::iterator ii1 = hli->second.find((PSZ)pchDataAddress);
		if (ii1 != hli->second.end())
		{
			*pusObjectType = ii1->second.dataType;
			*pusObjectNumber = ii1->second.dataNumber;
			return DEVIO_OK;
		}
	}

	return DEVIO_NOT_FOUND;
}

#ifdef DEVIO_CURRENT_DB_VERSION
extern "C" USHORT DevIOGetHistoricalData(DEVIO_OBJECT_NUMBER usHistoNumber,
	PSZ pszEqAddress,
	PSZ pszDataAddress,
	USHORT usTypeObject,
	PSZ pszBlocAddress,
	_PDEVIO_OBJECT_HANDLE phHandleData);

VOID BenchmarkGetHistoricalData()
{
	struct TestLink {
		std::string eqAdr;
		std::string blocAdr;
		USHORT type;
		std::string dataAdr;
		DEVIO_OBJECT_NUMBER histo;
	};
	std::list<TestLink> testData;
	for (int i = 0; i < 50000; ++i)
	{
		ULONG ln = rand() * sDevioHistoLink.ulNumber / (RAND_MAX + 1);
		if (ln >= sDevioHistoLink.ulNumber)
			ln = 0;

		_DEVIO_OBJECTHISTO_LINK& p = sDevioHistoLink.psHistoLink[ln];
		testData.push_back(TestLink());
		TestLink& tl = testData.back();

		_PDEVIO_HISTORICAL_DATA psHisto = &sDevIODb[DEVIO_DATA_HISTORICAL].sMem.psHistorical[p.u_(HistoNumber)];
		_PDEVIO_EQUIPMENT psEq = &sDevIODb[DEVIO_EQUIPMENT].sMem.psEquipment[psHisto->sHeaderIO.u_(EquipmentNumber)];

		tl.eqAdr = (PSZ)psEq->aucAddress;
		tl.blocAdr = (PSZ)p.aucBlocAddress;
		tl.type = p.usDataType;
		tl.dataAdr = (PSZ)p.aucDataAddress;
		tl.histo = p.ulHistoNumber;
	}

	for (int j = 0; j < 2; ++j)
	{
		DevIOLogMsg("BenchmarkGetHistoricalData", "Before Loop (%llu) %s UBI", testData.size(), sDevIOInitialisation.bUseIndexes != FALSE ? "AVEC" : "SANS");
		for (auto ii = testData.begin(); ii != testData.end(); ++ii)
		{
			_DEVIO_OBJECT_HANDLE hHandleData;
			DevIOGetHistoricalData(ii->histo, (PSZ)ii->eqAdr.c_str(), (PSZ)ii->dataAdr.c_str(), ii->type, (PSZ)ii->blocAdr.c_str(), &hHandleData);
		}
		DevIOLogMsg("BenchmarkGetHistoricalData", "After Loop (%llu) %s UBI", testData.size(), sDevIOInitialisation.bUseIndexes != FALSE ? "AVEC" : "SANS");
		sDevIOInitialisation.bUseIndexes = TRUE - sDevIOInitialisation.bUseIndexes;
	}
}
#endif

struct DicoMapElement {
	DicoMapElement() {}
	DicoMapElement(std::pair<USHORT,_DEVIO_OBJECT_HANDLE> p) : type(p.first), handle(p.second) {}
	USHORT type;
	_DEVIO_OBJECT_HANDLE handle;
};
struct ILess {
	bool operator()(const std::string& lhs, const std::string& rhs) const {
		return _stricmp(lhs.c_str(), rhs.c_str()) < 0;
	}
};
typedef std::map<std::string, DicoMapElement, ILess> DicoMap;
typedef std::map<USHORT, std::set<_DEVIO_OBJECT_HANDLE> > DicoFreeMap;
DicoMap g_dicoMap;
DicoFreeMap g_dicoFreeMap;
SpinLock g_DicoMutex;

static
_DEVIO_OBJECT_HANDLE DevIODicoMapFindUnused_NoLock(USHORT usObjectType)
{
	MAPPED_TYPE(DicoFreeMap)& l = g_dicoFreeMap[usObjectType];
	if (!l.empty())
		return *l.begin();

	return DEVIO_NO_HANDLE;
}

static
void DevIODicoMapSetUnused_NoLock(_DEVIO_OBJECT_HANDLE handle, USHORT usObjectType)
{
	MAPPED_TYPE(DicoFreeMap)& l = g_dicoFreeMap[usObjectType];
	MAPPED_TYPE(DicoFreeMap)::iterator li = l.find(handle);
	if (li == l.end())
		l.insert(handle);
}

static
void DevIODicoMapSetUsed_NoLock(_DEVIO_OBJECT_HANDLE handle, USHORT usObjectType)
{
	MAPPED_TYPE(DicoFreeMap)& l = g_dicoFreeMap[usObjectType];
	MAPPED_TYPE(DicoFreeMap)::iterator li = l.find(handle);
	if (li != l.end())
		l.erase(li);
}

void DevIODicoMapInsert(PSZ name, USHORT usObjectType, _DEVIO_OBJECT_HANDLE handle)
{
	SPScopedLock guard(g_DicoMutex);
	g_dicoMap[std::string(name)] = std::make_pair(usObjectType, handle);
	DevIODicoMapSetUsed_NoLock(handle, usObjectType);
}

void DevIODicoMapInsertInit(PSZ name, USHORT usObjectType, _DEVIO_OBJECT_HANDLE handle)
{
	SPScopedLock guard(g_DicoMutex);
	g_dicoMap[std::string(name)] = std::make_pair(usObjectType, handle);
}

void DevIODicoMapRemove(PSZ name)
{
	SPScopedLock guard(g_DicoMutex);
	std::string toRemove(name);
	size_t p1, p2;
	DicoMap::iterator it = g_dicoMap.find(toRemove);
	if (it != g_dicoMap.end())
	{
		DevIODicoMapSetUnused_NoLock(it->second.handle, it->second.type);
		g_dicoMap.erase(it);
	}
	else if ((p1 = toRemove.find(':')) != (p2 = toRemove.rfind(':')))
	{
		toRemove.erase(p1, p2 - p1);
		it = g_dicoMap.find(toRemove);
		if (it != g_dicoMap.end())
		{
			DevIODicoMapSetUnused_NoLock(it->second.handle, it->second.type);
			g_dicoMap.erase(it);
		}
	}
}

_DEVIO_OBJECT_HANDLE DevIODicoMapFind(PSZ name)
{
	SPScopedLock guard(g_DicoMutex);
	DicoMap::iterator it = g_dicoMap.find(std::string(name));
	if (it == g_dicoMap.end())
		return DEVIO_NO_HANDLE;

	// Verification
	if (it->second.handle >= sDevIODico.ulNumberOfObjects || psDevIODico[it->second.handle].aucName[0] == '\0')
	{
		g_dicoMap.erase(it);
		return DEVIO_NO_HANDLE;
	}

	return it->second.handle;
}

_DEVIO_OBJECT_HANDLE DevIODicoMapFindUnused(USHORT usObjectType)
{
	SPScopedLock guard(g_DicoMutex);
	return DevIODicoMapFindUnused_NoLock(usObjectType);
}

void DevIODicoMapSetUnused(_DEVIO_OBJECT_HANDLE handle, USHORT usObjectType)
{
	SPScopedLock guard(g_DicoMutex);
	DevIODicoMapSetUnused_NoLock(handle, usObjectType);
}

#ifndef DEVIO_CURRENT_DB_VERSION
LONG ulRequestCounter = 0;
#else
LONGLONG ulRequestCounter = 0;
#endif
SpinLock g_RequestMutex;
LONG g_PollRequestPaused = 0;

struct RequestData {
	RequestData(){}
	RequestData(ULONGLONG t, USHORT r, LPCSTR n) : issuedAt(t), rid(r), queueName(n) {}
	ULONGLONG issuedAt;
	USHORT rid;
	std::string queueName;
};

typedef std::set<HANDLE> RequestSet;
struct QueueData {
	QueueData() : pendingRequests(0), lastSeenAt(0) {}
	ULONG pendingRequests;
	RequestSet requests;
	ULONGLONG lastSeenAt;
};

typedef std::set<std::pair<ULONGLONG,HANDLE> > RequestTimeline;
typedef std::map<HANDLE,RequestData> RequestMap;
typedef std::map<std::string,QueueData> QueueMap;
RequestTimeline g_RequestTimeline;
RequestMap g_RequestMap;
QueueMap g_QueueMap;
ULONG g_PendingRequests = 0;
ULONG g_UnsolicitedRequests = 0;

USHORT DevIOIndexRequest(PDEVIO_SRV_HEADER psRequest, USHORT usRid, LPCSTR pchName)
{
	SPScopedLock guard(g_RequestMutex);

	DevIOGetTime(&psRequest->sTimeRequest);
	psRequest->sTimeRecept.ulTimeT = 0;
	psRequest->sTimeRecept.usMs = 0;
	psRequest->sTimeResponse.ulTimeT = 0;
	psRequest->sTimeResponse.usMs = 0;

	ULONGLONG timestamp = psRequest->sTimeRequest.ulTimeT * (ULONGLONG)1000 + psRequest->sTimeRequest.usMs;
	while (true)
	{
#ifndef DEVIO_CURRENT_DB_VERSION
		psRequest->hHandleRequest = (HANDLE)InterlockedIncrement(&ulRequestCounter);
#else
		psRequest->hHandleRequest = (HANDLE)InterlockedIncrement64(&ulRequestCounter);
#endif
		if (psRequest->hHandleRequest == 0)
			continue;

		std::pair<RequestMap::iterator,bool> ir = g_RequestMap.insert(std::make_pair(psRequest->hHandleRequest, RequestData(timestamp, usRid, pchName)));
		if (ir.second)
			break;
	}
	g_RequestTimeline.insert(std::make_pair(timestamp, psRequest->hHandleRequest));
	g_PendingRequests += 1;
	g_QueueMap[pchName].pendingRequests += 1;
	if (g_QueueMap[pchName].pendingRequests == 1)
	{
		_DEVIO_TIME now;
		DevIOGetTime(&now);
		ULONGLONG ulNow = now.ulTimeT * (ULONGLONG)1000 + now.usMs;
		g_QueueMap[pchName].lastSeenAt = ulNow; // le réveil après une grosse inactivité ne doit pas déclencher le kill
	}
	g_QueueMap[pchName].requests.insert(psRequest->hHandleRequest);

	return DEVIO_OK;
}

USHORT DevIOIndexDeleteRequest(PDEVIO_SRV_HEADER psRequest, USHORT usRid, LPCSTR pchName)
{
	if (psRequest->hHandleRequest == 0)
		return DEVIO_NO_OK;

	SPScopedLock guard(g_RequestMutex);

	RequestMap::iterator it = g_RequestMap.find(psRequest->hHandleRequest);
	if (it == g_RequestMap.end())
		return DEVIO_NOT_FOUND;

	QueueData& qd = g_QueueMap[it->second.queueName];
	qd.requests.erase(psRequest->hHandleRequest);
	qd.pendingRequests -= 1;
	_DEVIO_TIME now;
	DevIOGetTime(&now);
	ULONGLONG ulNow = now.ulTimeT * (ULONGLONG)1000 + now.usMs;
	qd.lastSeenAt = ulNow;

	g_PendingRequests -= 1;
	g_RequestTimeline.erase(std::make_pair(it->second.issuedAt,it->first));
	g_RequestMap.erase(it);

	return DEVIO_OK;
}

USHORT DevIOIndexDeleteRequestsForQueue(LPCSTR pchName)
{
	SPScopedLock guard(g_RequestMutex);

	QueueData& qd = g_QueueMap[pchName];
	for (RequestSet::iterator qri = qd.requests.begin(); qri != qd.requests.end(); ++qri)
	{
		HANDLE h = *qri;
		RequestMap::iterator ri = g_RequestMap.find(h);
		if (ri != g_RequestMap.end())
		{
			g_RequestTimeline.erase(std::make_pair(ri->second.issuedAt, h));
			g_RequestMap.erase(ri);
			g_PendingRequests -= 1;
		}
	}

	qd.requests.clear();
	qd.pendingRequests = 0;

	return DEVIO_OK;
}

extern "C" VOID DevIOKillApiricProcess(PSZ pszMnemo);
USHORT DevIOIndexPollRequests(ULONG ulTimeout)
{
	if (ulTimeout == 0 || g_PollRequestPaused != 0)
		return DEVIO_NO_OK;

	_DEVIO_TIME now;
	DevIOGetTime(&now);
	ULONGLONG ulNow = now.ulTimeT * (ULONGLONG)1000 + now.usMs,
				notBefore = ulNow - ulTimeout;

	if (ulTimeout != 0)
	{
		SPScopedLock guard(g_RequestMutex);
		for (QueueMap::iterator qi = g_QueueMap.begin(); qi != g_QueueMap.end(); ++qi)
		{
			if (qi->second.lastSeenAt < notBefore && !qi->second.requests.empty())
			{
				DevIOLogMsg("DevIOIndexPollRequests", "Interface <%s> non responsive for %lu ms with %lu pending requests: Killed", qi->first.c_str(), (ULONG)(ulNow - qi->second.lastSeenAt), qi->second.pendingRequests);
				ProcKill((PSZ)qi->first.c_str());
			}
		}
	}
/*
	RequestTimeline::iterator ii = g_RequestTimeline.begin();
	while (ii != g_RequestTimeline.end())
	{
		if (ii->first > notBefore)
			break;

		RequestMap::iterator ri = g_RequestMap.find(ii->second);
		if (ri != g_RequestMap.end())
		{
			ProcKill((PSZ)ri->second.queueName.c_str());
		}

		++ii;
	}
*/
	return DEVIO_OK;
}

USHORT DevIOIndexPollRequestsPause()
{
	InterlockedIncrement(&g_PollRequestPaused);
	return DEVIO_OK;
}

USHORT DevIOIndexPollRequestsRestart()
{
	InterlockedDecrement(&g_PollRequestPaused);
	return DEVIO_OK;
}
