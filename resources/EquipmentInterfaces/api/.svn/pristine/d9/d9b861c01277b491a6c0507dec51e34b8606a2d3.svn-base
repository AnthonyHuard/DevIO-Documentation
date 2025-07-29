
#ifndef _indexes_h_
#define _indexes_h_

#include <windows.h>
#include <DevIO.h>
#include <DevIOKit.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef BOOL (*SCANEQUIPMENTSCALLBACK)(DEVIO_OBJECT_NUMBER usObjectNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata);
typedef BOOL (*SCANEQUIPMENTSCALLBACK2)(DEVIO_OBJECT_NUMBER usObjectNumber, USHORT usChannelIndex, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata);
typedef BOOL (*SCANBLOCSCALLBACK)(DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata);
typedef BOOL (*SCANHISTORICALSCALLBACK)(DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata);
typedef BOOL (*SCANHISTORICALLINKSCALLBACK)(DEVIO_OBJECT_NUMBER usEquipmentNumber, DEVIO_OBJECT_NUMBER usHistoNumber, DEVIO_OBJECT_NUMBER usBlocNumber, LPCSTR pchBlocAddress, USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber, LPCSTR pchDataAddress, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata);
typedef BOOL (*SCANDATACALLBACK)(USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usBlocNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber, _DEVIO_OBJECT_HANDLE hHandle, PVOID userdata);

USHORT DevIOIndexStats(ULONG minimum, ULONG maximum);

USHORT DevIOIndexEquipment(DEVIO_OBJECT_NUMBER usObjectNumber, _PDEVIO_EQUIPMENT psEquipment);
USHORT DevIOIndexDeleteEquipment(DEVIO_OBJECT_NUMBER usObjectNumber);
USHORT DevIOIndexScanEquipments(SCANEQUIPMENTSCALLBACK callback, PVOID userdata);
USHORT DevIOIndexFindEquipmentByAddress(PUCHAR pchAddress, PDEVIO_OBJECT_NUMBER pusObjectNumber);
USHORT DevIOIndexScanEquipmentsByAddress(PUCHAR pchAddress, SCANEQUIPMENTSCALLBACK callback, PVOID userdata);
USHORT DevIOIndexScanEquipmentsByCallAddress(PUCHAR pchCallAddress, SCANEQUIPMENTSCALLBACK2 callback, PVOID userdata);
USHORT DevIOIndexEquipmentStats(DEVIO_OBJECT_NUMBER usObjectNumber, ULONG minimum, ULONG maximum);

USHORT DevIOIndexBloc(DEVIO_OBJECT_NUMBER usObjectNumber, _PDEVIO_BLOC psBloc);
USHORT DevIOIndexDeleteBloc(DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber);
USHORT DevIOIndexScanBlocs(DEVIO_OBJECT_NUMBER usEquipmentNumber, BOOL bNoBloc, SCANBLOCSCALLBACK callback, PVOID userdata);
USHORT DevIOIndexFindBlocByAddress(DEVIO_OBJECT_NUMBER usEquipmentNumber, PUCHAR pchAddress, PDEVIO_OBJECT_NUMBER pusObjectNumber);

USHORT DevIOIndexHistorical(DEVIO_OBJECT_NUMBER usObjectNumber, _PDEVIO_HISTORICAL_DATA psHistorical);
USHORT DevIOIndexDeleteHistorical(DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber);
USHORT DevIOIndexScanHistoricals(DEVIO_OBJECT_NUMBER usEquipmentNumber, SCANHISTORICALSCALLBACK callback, PVOID userdata);
USHORT DevIOIndexFindHistoricalByAddress(DEVIO_OBJECT_NUMBER usEquipmentNumber, PUCHAR pchAddress, PDEVIO_OBJECT_NUMBER pusObjectNumber);

USHORT DevIOIndexHistoricalLink(_PDEVIO_OBJECTHISTO_LINK psHistoLink);
USHORT DevIOIndexDeleteHistoricalLink(_PDEVIO_OBJECTHISTO_LINK psHistoLink);
USHORT DevIOIndexVerifyHistoricalLink(DEVIO_OBJECT_NUMBER usEquipmentNumber, DEVIO_OBJECT_NUMBER usHistoNumber, DEVIO_OBJECT_NUMBER usBlocNumber, USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber, _PDEVIO_OBJECT_HANDLE hHandle);
USHORT DevIOIndexScanHistoricalLink(DEVIO_OBJECT_NUMBER usEquipmentNumber, DEVIO_OBJECT_NUMBER usHistoNumber, SCANHISTORICALLINKSCALLBACK callback, PVOID userdata);
USHORT DevIOIndexFindHistoricalLink(DEVIO_OBJECT_NUMBER usEquipmentNumber, DEVIO_OBJECT_NUMBER usHistoNumber, PUCHAR pchBlocAddress, PUCHAR pchDataAddress, PUSHORT pusObjectType, PDEVIO_OBJECT_NUMBER pusObjectNumber);

USHORT DevIOIndexData(USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber, _PDEVIO_OBJECT_GLOBAL_HEADER_IO psData);
USHORT DevIOIndexDeleteData(USHORT usObjectType, DEVIO_OBJECT_NUMBER usObjectNumber, DEVIO_OBJECT_NUMBER usBlocNumber, DEVIO_OBJECT_NUMBER usEquipmentNumber);
USHORT DevIOIndexScanDataInBloc(DEVIO_OBJECT_NUMBER usEquipmentNumber, DEVIO_OBJECT_NUMBER usBlocNumber, USHORT usObjectType, SCANDATACALLBACK callback, PVOID userdata);
USHORT DevIOIndexScanAllData(DEVIO_OBJECT_NUMBER usEquipmentNumber, USHORT usObjectType, SCANDATACALLBACK callback, PVOID userdata);
USHORT DevIOIndexFindDataByAddress(DEVIO_OBJECT_NUMBER usEquipmentNumber, PUCHAR pchAddress, PUSHORT pusObjectType, PDEVIO_OBJECT_NUMBER pusObjectNumber);
USHORT DevIOIndexFindDataInBlocByAddress(DEVIO_OBJECT_NUMBER usEquipmentNumber, DEVIO_OBJECT_NUMBER usBlocNumber, PUCHAR pchAddress, PUSHORT pusObjectType, PDEVIO_OBJECT_NUMBER pusObjectNumber);

USHORT DevIOIndexRequest(PDEVIO_SRV_HEADER psRequest, USHORT usRid, LPCSTR pchName);
USHORT DevIOIndexDeleteRequest(PDEVIO_SRV_HEADER psRequest, USHORT usRid, LPCSTR pchName);
USHORT DevIOIndexDeleteRequestsForQueue(LPCSTR pchName);
USHORT DevIOIndexPollRequests(ULONG ulTimeout);
USHORT DevIOIndexPollRequestsPause();
USHORT DevIOIndexPollRequestsRestart();

VOID BenchmarkGetHistoricalData();

void DevIODicoMapInsert(PSZ name, USHORT usObjectType, _DEVIO_OBJECT_HANDLE handle);
void DevIODicoMapInsertInit(PSZ name, USHORT usObjectType, _DEVIO_OBJECT_HANDLE handle);
void DevIODicoMapRemove(PSZ name);
_DEVIO_OBJECT_HANDLE DevIODicoMapFind(PSZ name);
_DEVIO_OBJECT_HANDLE DevIODicoMapFindUnused(USHORT usObjectType);
void DevIODicoMapSetUnused(_DEVIO_OBJECT_HANDLE handle, USHORT usObjectType);

#ifdef __cplusplus
}
#endif

#endif // _indexes_h_
