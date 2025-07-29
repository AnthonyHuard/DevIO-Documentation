#pragma warning( disable: 4786 )

#include <string>
#include <fstream>
#include <iostream>
#include <set>
#include <memory>
#include <time.h>

using namespace std;

#include "DevIO.h"
#include "DevIOKitFormat.h"

std::set<DEVIO_OBJECT_NUMBER> filterEi;
std::set<DEVIO_OBJECT_NUMBER> filterEq;
std::set<DEVIO_OBJECT_NUMBER> filterHisto;
std::set<ULONG> filterDico;


ostream &operator<<( ostream &os, const _DEVIO_TIME &t ) {
	struct tm *p = localtime( (time_t*)&t.ulTimeT );
	if ( p )
		os << "{time " << std::setfill('0') << std::setw(2) << p->tm_mday << "/"
					<< std::setfill('0') << std::setw(2) << ( p->tm_mon + 1 ) << "/" 
					<< std::setfill('0') << std::setw(4) << ( p->tm_year + 1900 ) << " " 
					<< std::setfill('0') << std::setw(2) << p->tm_hour << ":" 
					<< std::setfill('0') << std::setw(2) << p->tm_min << ":" 
					<< std::setfill('0') << std::setw(2) << p->tm_sec << "." 
					<< std::setfill('0') << std::setw(3) << t.usMs << " }";
	else
		os << "{time ERROR " << t.ulTimeT << "." << t.usMs << " }";
	return os;
}

ostream &operator<<( ostream &os, const _DEVIO_DAY_TIME_VALUE &t ) {
	os << "{daytime "
			<< t.sTime << " "
			<< t.usDay << " "
			<< t.usMonth << " "
			<< t.usYear << " "
			<< t.usHour << " "
			<< t.usMinute << " "
			<< t.usSecond << " "
			<< t.usNumDayInWeek << " "
			<< t.usNumWeekInYear << " }";
	return os;
}	

void usageHeader() {
	cout << "{header 'aucName' hHandle ulClients usEvenFamilly pExtension psFctCallBack usStatus sTime psOutputLink }" << endl;
}

ostream &operator<<( ostream &os, const _DEVIO_OBJECT_HEADER &h ) {

	os << "{header '" << (char *)h.aucName << "' "
		<< h.hHandle << " "
		<< "0x" << std::hex << h.ulClients << std::dec << " "
		<< h.usEvenFamilly << " "
		<< h.pExtension << " "
		<< h.psFctCallBack << " "
		<< h.usStatus << " "
		<< h.sTime << " "
		<< h.psOutputLink << " }";

	return os;
}

void usageHeaderIO() {
	cout << "{headerIO ulEquipmentNumber usBlocNumber aucAddress 'aucParameters' usIOType ulPeriodicity }" << endl;
}

ostream &operator<<( ostream &os, const _DEVIO_OBJECT_HEADER_IO &h ) {

	os << "{headerIO "
		<< h.ulEquipmentNumber << " "
		<< h.ulBlocNumber << " "
		<< "'" << h.aucAddress << "' "
		<< "'" << h.aucParameters << "' "
		<< h.usIOType << " "
		<< h.ulPeriodicity << " }";

	return os;
}

void usageHistoricalAttributs() {
	cout << "{histo usIoCtrl 'aucDirFileSource' 'aucDirFileEquipment' sStartTime sEndTime 'achIEContext' }" << endl;;
}

ostream &operator<<( ostream &os, const _DEVIO_HISTORICAL_ATTRIBUTS &h ) {

	os << "{histo "
		<< h.usIoCtrl << " "
		<< "'" << h.aucDirFileSource << "' "
		<< "'" << h.aucDirFileEquipment << "' "
		<< h.sStartTime << " "	
		<< h.sEndTime << " "	
		<< "'" << h.achIEContext << "' }";

	return os;
}

ostream &operator<<( ostream &os, const _DEVIO_FILE_ATTRIBUTS &f ) {

	os << "{file "
		<< f.usIoCtrl << " "
		<< "'" << f.aucDirFileSource << "' "
		<< "'" << f.aucDirFileEquipment << "' "
		<< f.ulSize << " "	
		<< f.ulPositionHigh << " "	
		<< f.ulPositionLow << " "	
		<< f.ulLastAccessTime << " }";

	return os;
}

ostream &operator<<( ostream &os, const _DEVIO_OBJECT_LINK &l ) {

	os << "{objlnk "
		<< l.usOriginObjectType << " "
		<< l.ulOriginObjectNumber << " "
		<< l.usDestinationObjectType << " "
		<< l.ulDestinationObjectNumber << " }";

	return os;
}

ostream &operator<<( ostream &os, const _DEVIO_BUFFER &b ) {

	os	<< "{buffer "
		<< b.usObjectType << " "
		<< b.usLengthMax << " "
		<< b.usLength << " "
		<< "0x" << b.pvData << " }";

	return os;
}

void printChannelParameters( istream &is, const char *b, int i ) {
	_PDEVIO_CHANNEL_PARAMETERS pCp = (_PDEVIO_CHANNEL_PARAMETERS)b;

	cout << "{cp" << i << " "
		<< pCp->sHeader << " "
		<< "'" << pCp->aucParameters << "' "
		<< pCp->ulSpeed << " "
		<< pCp->usParity << " "	
		<< pCp->usStopBits << " "
		<< pCp->usData << " "
		<< pCp->ulInactivityDetectionDelay << " "
		<< pCp->ulTimeOutSession << " "
		<< (int)pCp->byRtsFlowControl << " "
		<< (int)pCp->bCtsFlowControl << " "
		<< (int)pCp->bDsrFlowControl << " "
		<< (int)pCp->byDtrFlowControl << " "
		<< (int)pCp->bDsrSensitivity << " "
		<< (int)pCp->TXContinueOnXoff << " "
		<< (int)pCp->bOutXonXoff << " "
		<< (int)pCp->bInXonXoff << " "
		<< (int)pCp->bErrorChar << " "
		<< (int)pCp->bNull << " "
		<< pCp->usXonLimit << " "
		<< pCp->usXoffLimit << " "
		<< (int)pCp->byXonChar << " "
		<< (int)pCp->byXoffChar << " "
		<< (int)pCp->byErrorChar << " "
		<< (int)pCp->byEofChar << " "
		<< (int)pCp->byEvtChar << " }" << endl;
}

void printChannel( istream &is, const char *b, int i ) {
	_PDEVIO_CHANNEL pCh = (_PDEVIO_CHANNEL)b;

	cout << "{ch" << i << " "
		<< pCh->sHeader << " "
		<< pCh->usChannelInterfaceNumber << " "
		<< pCh->hWntHandle << " "
		<< (int)pCh->bScreen << " "
		<< "'" << pCh->aucArguments << "' "
		<< pCh->usBoardNumber << " "
		<< pCh->usChannelParametersNumber << " "
		<< "'" << pCh->aucParameters << "' "
		<< "'" << pCh->aucAddress << "' "
		<< "'" << pCh->aucCallAddress << "' ";
		for ( int j = 0; j < DEVIO_MAX_INCOMING_CALL_DESTINATION; ++j ) {
			cout << "{ic" << j << " "
				<< pCh->ausEquipmentInterfaceNumber[j] << " "
				<< "'" << pCh->aucEquipmentInterfaceParameters[j] << "' }";
		}
	cout << " }" << endl;
}

void printChannelInterface( istream &is, const char *b, int i ) {
	_PDEVIO_CHANNEL_INTERFACE pCi = (_PDEVIO_CHANNEL_INTERFACE)b;

	cout << "{ci" << i << " "
		<< pCi->sHeader << " "
		<< "'" << pCi->aucDirFile << "' "
		<< pCi->hWntHandle << " "
		<< "'" << pCi->aucArguments << "' "
		<< pCi->usType << " "
		<< (int)pCi->bScreen << " }" << endl;
}

void printBoard( istream &is, const char *b, int i ) {
	_PDEVIO_BOARD pB = (_PDEVIO_BOARD)b;

	cout << "{board" << i << " "
		<< pB->sHeader << " "
		<< "'" << pB->aucAddress << "' "
		<< "'" << pB->aucParameters << "' "
		<< pB->usType << " }" << endl;
}

void printEquipmentItf( istream &is, const char *b, int i ) {
	_PDEVIO_EQUIPMENT_INTERFACE pEI = (_PDEVIO_EQUIPMENT_INTERFACE)b;

	if (!filterEi.empty() && filterEi.find(i) == filterEi.end())
		return;

	cout << "{ei" << i << " "
		<< pEI->sHeader << " "
		<< "'" << pEI->aucDirFile << "' "
		<< pEI->bScreen << " "
		<< pEI->hWntHandle << " "
		<< pEI->usBoardNumber << " "
		<< "'" << pEI->aucArguments << "' "
		<< pEI->usNbMaxServices << " "
		<< pEI->usNbCurrentServices << " "
		<< pEI->pPeriodicAcces << " "
		<< "'" << pEI->aucSlaves << "' "
		<< pEI->ulTimeOut << " "
		<< pEI->usMaxRetry << " }" << endl;
}

void printEquipment( istream &is, const char *b, int i ) {
	_PDEVIO_EQUIPMENT pEq = (_PDEVIO_EQUIPMENT)b;

	if (!filterEq.empty() && filterEq.find(i) == filterEq.end())
		return;
	else if (!filterEq.empty()) {
		filterDico.insert(pEq->sHeader.hHandle);
		filterEi.insert(pEq->ulEquipmentInterfaceNumber);
	}

	cout << "{eq" << i << " " << pEq->sHeader << " "
		<< pEq->ulEquipmentInterfaceNumber << " "
		<< pEq->usLinkType << " "
		<< pEq->ulTimeOut << " "
		<< pEq->usMaxRetry << " "
		<< "'" << pEq->aucAddress << "' "
		<< "'" << pEq->aucParameters << "' "
		<< "'" << pEq->aucUser << "' "
		<< "'" << pEq->aucPassword << "' "

		<< "{channel ";

	for (int j = 0; j < DEVIO_MAX_CHANNEL_EQ; ++j)
	{
		cout << "{ '" << pEq->aucCallAddress[j] << "' "
			<< pEq->ausChannelParametersNumber[j] << " "
			<< pEq->ausChannelNumber[j] << " } ";
	}

	cout << "} "

		<< pEq->usChannelNumberInUse << " "
		<< pEq->usEquipmentChannelOffset << " "
		<< pEq->usStateConnection << " "
		<< pEq->usNumberOfHistoricalsInProcessSinceLastIOCTRL << " "
		<< pEq->usNumberOfHistoricalsCompleteSinceLastIOCTRL << " "
		<< pEq->usNumberOfHistoricalsUnCompleteSinceLastIOCTRL << " "
		<< pEq->usNumberOfRealTimeDataReadInProcessSinceLastIOCTRL << " "
		<< pEq->usNumberOfRealTimeDataReadCompleteSinceLastIOCTRL << " "
		<< pEq->usNumberOfRealTimeDataReadUnCompleteSinceLastIOCTRL << " "
		<< pEq->ulContextChannel << " "
		<< "'" << pEq->aucHistoContext << "' "
		<< pEq->sHistoStartTime << " "
		<< pEq->sHistoEndTime << " "
		<< pEq->usNbMaxServices << " "
		<< pEq->usNbCurrentServices << " }" << endl;
}

void printBloc( istream &is, const char *b, int i ) {
	_PDEVIO_BLOC pBloc = (_PDEVIO_BLOC)b;

	cout << "{bloc" << i << " "
		<< pBloc->sHeader << " "
		<< pBloc->sHeaderIO << " "
		<< pBloc->usNumberOfObjects << " "
		<< pBloc->psIdElt << " }" << endl;
}

void printHisto( istream &is, const char *b, int i ) {
	_PDEVIO_HISTORICAL_DATA pHisto = (_PDEVIO_HISTORICAL_DATA)b;

	if (!filterEq.empty() && filterEq.find(pHisto->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pHisto->sHeader.hHandle);

	filterHisto.insert(i);

	cout << "{histo" << i << " " << pHisto->sHeader << " "
		<< pHisto->sHeaderIO << " "
		<< pHisto->sHistoAttributs << " }" << endl;
}

void printFile( istream &is, const char *b, int i ) {
	_PDEVIO_FILE_DATA pFile = (_PDEVIO_FILE_DATA)b;

	if (!filterEq.empty() && filterEq.find(pFile->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pFile->sHeader.hHandle);

	cout << "{file" << i << " " << pFile->sHeader << " "
		<< pFile->sHeaderIO << " "
		<< pFile->sFileAttributs << " }" << endl;
}
void printDataBool( istream &is, const char *b, int i ) {
	_PDEVIO_DATA pData = (_PDEVIO_DATA)b;

	if (!filterEq.empty() && filterEq.find(pData->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pData->sHeader.hHandle);

	cout << "{dataB" << i << " "
		<< pData->sHeader << " "
		<< pData->sHeaderIO << " "
		<< (int)pData->sElectricalValue.b << " "
		<< (int)pData->sPhysicalValue.b << " "
		<< (int)pData->sDelta.b << " "
		<< (int)pData->sReference.b << " "
		<< (int)pData->sDefaultValue.b << " "
		<< "}" << endl;
}

void printDataByte( istream &is, const char *b, int i ) {
	_PDEVIO_DATA pData = (_PDEVIO_DATA)b;

	if (!filterEq.empty() && filterEq.find(pData->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pData->sHeader.hHandle);

	cout << "{dataBY" << i << " "
		<< pData->sHeader << " "
		<< pData->sHeaderIO << " "
		<< (int)pData->sElectricalValue.by << " "
		<< (int)pData->sPhysicalValue.by << " "
		<< (int)pData->sDelta.by << " "
		<< (int)pData->sReference.by << " "
		<< (int)pData->sDefaultValue.by << " "
		<< pData->usSubsamplingRate << " "
		<< pData->usSubsamplingTimeOffsetMin << " "
		<< pData->sHistoSubsamplingTime << " "
		<< pData->dInputScalingFactor << " "
		<< pData->dInputScalingOffset << " "
		<< "}" << endl;
}

void printDataChar( istream &is, const char *b, int i ) {
	_PDEVIO_DATA pData = (_PDEVIO_DATA)b;

	if (!filterEq.empty() && filterEq.find(pData->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pData->sHeader.hHandle);

	cout << "{dataC" << i << " "
		<< pData->sHeader << " "
		<< pData->sHeaderIO << " "
		<< (int)pData->sElectricalValue.c << " "
		<< (int)pData->sPhysicalValue.c << " "
		<< (int)pData->sDelta.c << " "
		<< (int)pData->sReference.c << " "
		<< (int)pData->sDefaultValue.c << " "
		<< pData->usSubsamplingRate << " "
		<< pData->usSubsamplingTimeOffsetMin << " "
		<< pData->sHistoSubsamplingTime << " "
		<< pData->dInputScalingFactor << " "
		<< pData->dInputScalingOffset << " "
		<< "}" << endl;
}

void printDataUChar( istream &is, const char *b, int i ) {
	_PDEVIO_DATA pData = (_PDEVIO_DATA)b;

	if (!filterEq.empty() && filterEq.find(pData->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pData->sHeader.hHandle);

	cout << "{dataUC" << i << " "
		<< pData->sHeader << " "
		<< pData->sHeaderIO << " "
		<< (int)pData->sElectricalValue.uc << " "
		<< (int)pData->sPhysicalValue.uc << " "
		<< (int)pData->sDelta.uc << " "
		<< (int)pData->sReference.uc << " "
		<< (int)pData->sDefaultValue.uc << " "
		<< pData->usSubsamplingRate << " "
		<< pData->usSubsamplingTimeOffsetMin << " "
		<< pData->sHistoSubsamplingTime << " "
		<< pData->dInputScalingFactor << " "
		<< pData->dInputScalingOffset << " "
		<< "}" << endl;
}

void printDataShort( istream &is, const char *b, int i ) {
	_PDEVIO_DATA pData = (_PDEVIO_DATA)b;

	if (!filterEq.empty() && filterEq.find(pData->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pData->sHeader.hHandle);

	cout << "{dataS" << i << " "
		<< pData->sHeader << " "
		<< pData->sHeaderIO << " "
		<< pData->sElectricalValue.s << " "
		<< pData->sPhysicalValue.s << " "
		<< pData->sDelta.s << " "
		<< pData->sReference.s << " "
		<< pData->sDefaultValue.s << " "
		<< pData->usSubsamplingRate << " "
		<< pData->usSubsamplingTimeOffsetMin << " "
		<< pData->sHistoSubsamplingTime << " "
		<< pData->dInputScalingFactor << " "
		<< pData->dInputScalingOffset << " "
		<< "}" << endl;
}

void printDataUShort( istream &is, const char *b, int i ) {
	_PDEVIO_DATA pData = (_PDEVIO_DATA)b;

	if (!filterEq.empty() && filterEq.find(pData->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pData->sHeader.hHandle);

	cout << "{dataUS" << i << " "
		<< pData->sHeader << " "
		<< pData->sHeaderIO << " "
		<< pData->sElectricalValue.us << " "
		<< pData->sPhysicalValue.us << " "
		<< pData->sDelta.us << " "
		<< pData->sReference.us << " "
		<< pData->sDefaultValue.us << " "
		<< pData->usSubsamplingRate << " "
		<< pData->usSubsamplingTimeOffsetMin << " "
		<< pData->sHistoSubsamplingTime << " "
		<< pData->dInputScalingFactor << " "
		<< pData->dInputScalingOffset << " "
		<< "}" << endl;
}

void printDataInt( istream &is, const char *b, int i ) {
	_PDEVIO_DATA pData = (_PDEVIO_DATA)b;

	if (!filterEq.empty() && filterEq.find(pData->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pData->sHeader.hHandle);

	cout << "{dataI" << i << " "
		<< pData->sHeader << " "
		<< pData->sHeaderIO << " "
		<< pData->sElectricalValue.i << " "
		<< pData->sPhysicalValue.i << " "
		<< pData->sDelta.i << " "
		<< pData->sReference.i << " "
		<< pData->sDefaultValue.i << " "
		<< pData->usSubsamplingRate << " "
		<< pData->usSubsamplingTimeOffsetMin << " "
		<< pData->sHistoSubsamplingTime << " "
		<< pData->dInputScalingFactor << " "
		<< pData->dInputScalingOffset << " "
		<< "}" << endl;
}

void printDataUInt( istream &is, const char *b, int i ) {
	_PDEVIO_DATA pData = (_PDEVIO_DATA)b;

	if (!filterEq.empty() && filterEq.find(pData->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pData->sHeader.hHandle);

	cout << "{dataUI" << i << " "
		<< pData->sHeader << " "
		<< pData->sHeaderIO << " "
		<< pData->sElectricalValue.ui << " "
		<< pData->sPhysicalValue.ui << " "
		<< pData->sDelta.ui << " "
		<< pData->sReference.ui << " "
		<< pData->sDefaultValue.ui << " "
		<< pData->usSubsamplingRate << " "
		<< pData->usSubsamplingTimeOffsetMin << " "
		<< pData->sHistoSubsamplingTime << " "
		<< pData->dInputScalingFactor << " "
		<< pData->dInputScalingOffset << " "
		<< "}" << endl;
}

void printDataLong( istream &is, const char *b, int i ) {
	_PDEVIO_DATA pData = (_PDEVIO_DATA)b;

	if (!filterEq.empty() && filterEq.find(pData->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pData->sHeader.hHandle);

	cout << "{dataL" << i << " "
		<< pData->sHeader << " "
		<< pData->sHeaderIO << " "
		<< pData->sElectricalValue.l << " "
		<< pData->sPhysicalValue.l << " "
		<< pData->sDelta.l << " "
		<< pData->sReference.l << " "
		<< pData->sDefaultValue.l << " "
		<< pData->usSubsamplingRate << " "
		<< pData->usSubsamplingTimeOffsetMin << " "
		<< pData->sHistoSubsamplingTime << " "
		<< pData->dInputScalingFactor << " "
		<< pData->dInputScalingOffset << " "
		<< "}" << endl;
}

void printDataULong( istream &is, const char *b, int i ) {
	_PDEVIO_DATA pData = (_PDEVIO_DATA)b;

	if (!filterEq.empty() && filterEq.find(pData->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pData->sHeader.hHandle);

	cout << "{dataUL" << i << " "
		<< pData->sHeader << " "
		<< pData->sHeaderIO << " "
		<< pData->sElectricalValue.ul << " "
		<< pData->sPhysicalValue.ul << " "
		<< pData->sDelta.ul << " "
		<< pData->sReference.ul << " "
		<< pData->sDefaultValue.ul << " "
		<< pData->usSubsamplingRate << " "
		<< pData->usSubsamplingTimeOffsetMin << " "
		<< pData->sHistoSubsamplingTime << " "
		<< pData->dInputScalingFactor << " "
		<< pData->dInputScalingOffset << " "
		<< "}" << endl;
}

void printDataFloat( istream &is, const char *b, int i ) {
	_PDEVIO_DATA pData = (_PDEVIO_DATA)b;

	if (!filterEq.empty() && filterEq.find(pData->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pData->sHeader.hHandle);

	cout << "{dataF" << i << " "
		<< pData->sHeader << " "
		<< pData->sHeaderIO << " "
		<< pData->sElectricalValue.f << " "
		<< pData->sPhysicalValue.f << " "
		<< pData->sDelta.f << " "
		<< pData->sReference.f << " "
		<< pData->sDefaultValue.f << " "
		<< pData->usSubsamplingRate << " "
		<< pData->usSubsamplingTimeOffsetMin << " "
		<< pData->sHistoSubsamplingTime << " "
		<< pData->dInputScalingFactor << " "
		<< pData->dInputScalingOffset << " "
		<< "}" << endl;
}

void printDataDouble( istream &is, const char *b, int i ) {
	_PDEVIO_DATA pData = (_PDEVIO_DATA)b;

	if (!filterEq.empty() && filterEq.find(pData->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pData->sHeader.hHandle);

	cout << "{dataD" << i << " "
		<< pData->sHeader << " "
		<< pData->sHeaderIO << " "
		<< pData->sElectricalValue.d << " "
		<< pData->sPhysicalValue.d << " "
		<< pData->sDelta.d << " "
		<< pData->sReference.d << " "
		<< pData->sDefaultValue.d << " "
		<< pData->usSubsamplingRate << " "
		<< pData->usSubsamplingTimeOffsetMin << " "
		<< pData->sHistoSubsamplingTime << " "
		<< pData->dInputScalingFactor << " "
		<< pData->dInputScalingOffset << " "
		<< "}" << endl;
}

void printDataString( istream &is, const char *b, int i ) {
	_PDEVIO_DATA pData = (_PDEVIO_DATA)b;

	if (!filterEq.empty() && filterEq.find(pData->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pData->sHeader.hHandle);

	cout << "{dataSt" << i << " "
		<< pData->sHeader << " "
		<< pData->sHeaderIO << " "
		<< pData->sElectricalValue.sBuffer << " "
		<< pData->sPhysicalValue.sBuffer << " "
		<< pData->sDelta.sBuffer << " "
		<< pData->sReference.sBuffer << " "
		<< pData->sDefaultValue.sBuffer << " }" << endl;
}

void printDataArray( istream &is, const char *b, int i ) {
	_PDEVIO_DATA pData = (_PDEVIO_DATA)b;

	if (!filterEq.empty() && filterEq.find(pData->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pData->sHeader.hHandle);

	cout << "{dataAr" << i << " "
		<< pData->sHeader << " "
		<< pData->sHeaderIO << " "
		<< pData->sElectricalValue.sBuffer << " "
		<< pData->sPhysicalValue.sBuffer << " "
		<< pData->sDelta.sBuffer << " "
		<< pData->sReference.sBuffer << " "
		<< pData->sDefaultValue.sBuffer << " }" << endl;
}

void printDataStructure( istream &is, const char *b, int i ) {
	_PDEVIO_DATA pData = (_PDEVIO_DATA)b;

	if (!filterEq.empty() && filterEq.find(pData->sHeaderIO.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pData->sHeader.hHandle);

	cout << "{dataSu" << i << " "
		<< pData->sHeader << " "
		<< pData->sHeaderIO << " }" << endl;
}

void printHistoLink( istream &is, const char *b, int i ) {
	_PDEVIO_OBJECTHISTO_LINK pHL = (_PDEVIO_OBJECTHISTO_LINK)b;

	if (!filterHisto.empty() && filterHisto.find(pHL->ulHistoNumber) == filterHisto.end())
		return;

	cout << "{Hlink" << i << " "
		<< pHL->ulHistoNumber << " "
		<< pHL->usDataType << " "
		<< pHL->usDataNumber << " "
		<< "'" << pHL->aucBlocAddress << "' "
		<< "'" << pHL->aucDataAddress << "' }" << endl;
}

void printVarLog( istream &is, const char *b, int i ) {
	_PDEVIO_LOGICAL_DATA pVar = (_PDEVIO_LOGICAL_DATA)b;

	if (!filterEq.empty() && filterEq.find(pVar->ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pVar->sHeader.hHandle);

	cout << "{VLog" << i << " "
		<< pVar->sHeader << " "
		<< pVar->ulEquipmentNumber << " "
		<< (int)pVar->bValue << " "
		<< (int)pVar->bReference << " "
		<< (int)pVar->bDefaultValue << " }" << endl;
}

void printVarAlarm( istream &is, const char *b, int i ) {
	_PDEVIO_ALARM_DATA pVar = (_PDEVIO_ALARM_DATA)b;

	if (!filterEq.empty() && filterEq.find(pVar->sLogical.ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pVar->sLogical.sHeader.hHandle);

	cout << "{VAlarm" << i << " "
		<< pVar->sLogical.sHeader << " "
		<< pVar->sLogical.ulEquipmentNumber << " "
		<< (int)pVar->sLogical.bValue << " "
		<< (int)pVar->sLogical.bReference << " "
		<< (int)pVar->sLogical.bDefaultValue << " "
		<< "{ "
		<< pVar->usSourceType << " "
		<< pVar->usSourceID << " "
		<< pVar->ulSourceHandle << " "
		<< pVar->shOnStateAlarm << " "
		<< (int)pVar->bPulseFront << " "
		<< (int)pVar->bPulseBack << " "
		<< pVar->shAcknowledgement << " "
		<< pVar->shEndIntervention << " "
		<< pVar->sBoundInferior.shSignCompare << " "
		<< pVar->sBoundInferior.dValue << " "
		<< pVar->sBoundSuperior.shSignCompare << " "
		<< pVar->sBoundSuperior.dValue << " "
		<< pVar->usLogicalOperator << " "
		<< pVar->usMaskType << " "
		<< pVar->usMaskID << " "
		<< pVar->ulMaskHandle << " "
		<< pVar->ulDelayAlarmActivation << " "
		<< pVar->ulDelayAlarmDeactivation << " "
		<< "'" << pVar->achAlarmMessageActive << "' "
		<< "'" << pVar->achAlarmMessageUnactive << "' "
		<< (int)pVar->bResetInstances << " "
		<< "} "
		<< "}" << endl;
}

void printVarAlarmInstance( istream &is, const char *b, int i ) {
	_PDEVIO_ALARM_DATA_INSTANCE pVar = (_PDEVIO_ALARM_DATA_INSTANCE)b;

	cout << "{ALInstance" << i << " "
		<< pVar->usNumAlarm << " "
		<< pVar->usNumInstance << " "
		<< pVar->timeChangeLastState << " "
		<< pVar->usState << " "
		<< pVar->timeSource << " "
		<< pVar->dValueSource << " "
		<< pVar->timeActivation << " }" << endl;
}

void printVarAna( istream &is, const char *b, int i ) {
	_PDEVIO_PHYSICAL_DATA pVar = (_PDEVIO_PHYSICAL_DATA)b;

	if (!filterEq.empty() && filterEq.find(pVar->ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pVar->sHeader.hHandle);

	cout << "{VPhy" << i << " "
		<< pVar->sHeader << " "
		<< pVar->ulEquipmentNumber << " "
		<< pVar->dValue << " "
		<< pVar->dDelta << " "
		<< pVar->dReference << " "
		<< pVar->dDefaultValue << " }" << endl;
}

void printVarCpt( istream &is, const char *b, int i ) {
	_PDEVIO_COUNTERS_DATA pVar = (_PDEVIO_COUNTERS_DATA)b;

	if (!filterEq.empty() && filterEq.find(pVar->ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pVar->sHeader.hHandle);

	cout << "{VCpt" << i << " "
		<< pVar->sHeader << " "
		<< pVar->ulEquipmentNumber << " "
		<< pVar->usFrontType << " "
		<< pVar->sValue.d << " "
		<< pVar->adValue[DEVIO_INFINITE] << " "
		<< pVar->adDelta[DEVIO_INFINITE] << " "
		<< pVar->adReference[DEVIO_INFINITE] << " "
		<< pVar->adDefaultValue[DEVIO_INFINITE] << " }" << endl;
}

void printVarChr( istream &is, const char *b, int i ) {
	_PDEVIO_CHRONOMETERS_DATA pVar = (_PDEVIO_CHRONOMETERS_DATA)b;

	if (!filterEq.empty() && filterEq.find(pVar->ulEquipmentNumber) == filterEq.end())
		return;
	else if (!filterEq.empty())
		filterDico.insert(pVar->sHeader.hHandle);

	cout << "{VChr" << i << " "
		<< pVar->sHeader << " "
		<< pVar->ulEquipmentNumber << " "
		<< pVar->usStartFrontType << " "
		<< pVar->usStopFrontType << " "
		<< pVar->sValue.d << " "
		<< pVar->adValue[DEVIO_INFINITE] << " "
		<< pVar->adDelta[DEVIO_INFINITE] << " "
		<< pVar->adReference[DEVIO_INFINITE] << " "
		<< pVar->adDefaultValue[DEVIO_INFINITE] << " }" << endl;
}

void printVersionDb(istream &is, const char *b)
{
	_PDEVIO_VERSION_DB pVersion = (_PDEVIO_VERSION_DB)b;

	cout << "{Version" << " "
		<< pVersion->ulVersionDb << " }" << endl;

	if (pVersion->ulVersionDb != DEVIO_CURRENT_DB_VERSION)
	{
		cout << "****ERROR: incorrect DB version. Expected: " << DEVIO_CURRENT_DB_VERSION << endl;
		exit(-1);
	}
}

void printDictionnary( istream &is, const char *b, int i ) {
	_PDEVIO_RECORD_DICTIONNARY pDico = (_PDEVIO_RECORD_DICTIONNARY)b;

	if (!filterDico.empty() && filterDico.find(pDico->hObjectHandle) == filterDico.end())
		return;

	cout << "{Dico" << i << " "
		<< "'" << pDico->aucName << "' "
		<< pDico->usObjectType << " "
		<< pDico->ulObjectNumber << " "
		<< pDico->hObjectHandle << " }" << endl;
}

void printTask( istream &is, const char *b, int i ) {
	_PDEVIO_TASK pTask = (_PDEVIO_TASK)b;

	cout << "{Task" << i << " "
		<< pTask->sHeader << " "
		<< pTask->usType << " "
		<< "'" << pTask->aucDirFile << "' "
		<< "'" << pTask->aucArguments << "' "
		<< "'" << pTask->aucWorkingPath << "' "
		<< pTask->ulControl << " "
		<< pTask->bSynchrone << " "
		<< pTask->sDayTimeStart << " "
		<< pTask->sDayTimeStop << " "
		<< pTask->hWntHandle << " "
		<< pTask->bPeriodic << " "
		<< (int)pTask->ucTimeZone << " }" << endl;
}

void printTriggerConnection( istream &is, const char *b, int i ) {
	_PDEVIO_LINK_CONNECTION pLC = (_PDEVIO_LINK_CONNECTION)b;

	cout << "{Clink" << i << " "
		<< pLC->sObjectLink << " "
		<< pLC->usMaxRetry << " "
		<< pLC->ulInterval << " }" << endl;
}

struct _DEVIO_DECODE_MEMORY {
	CHAR			aucName[DEVIO_LEN_OBJECT_NAME+1];
	USHORT			usType;
	USHORT			usSizeofStruct;
	void (*fct)( istream &is, const char *b, int i );
} sDevIODb[] = {
	{DEVIO_DB_FILE_DICTIONNARY,			DEVIO_SERVER,				sizeof(_DEVIO_RECORD_DICTIONNARY),	printDictionnary },
	{DEVIO_DB_FILE_CHANNEL_INTERFACE,	DEVIO_CHANNEL_INTERFACE,	sizeof(_DEVIO_CHANNEL_INTERFACE),	printChannelInterface },
	{DEVIO_DB_FILE_CHANNEL_PARAMETERS,	DEVIO_CHANNEL_PARAMETERS,	sizeof(_DEVIO_CHANNEL_PARAMETERS),	printChannelParameters },
	{DEVIO_DB_FILE_BOARD,				DEVIO_BOARD,				sizeof(_DEVIO_BOARD),				printBoard },
	{DEVIO_DB_FILE_CHANNEL,				DEVIO_CHANNEL,				sizeof(_DEVIO_CHANNEL),				printChannel },
	{DEVIO_DB_FILE_EQUIPMENT_INTERFACE,	DEVIO_EQUIPMENT_INTERFACE,	sizeof(_DEVIO_EQUIPMENT_INTERFACE),	printEquipmentItf },
	{DEVIO_DB_FILE_EQUIPMENT,			DEVIO_EQUIPMENT,			sizeof(_DEVIO_EQUIPMENT),			printEquipment },
	{DEVIO_DB_FILE_BLOCK,				DEVIO_BLOC,					sizeof(_DEVIO_BLOC),				printBloc },
	{DEVIO_DB_FILE_DATA_BOOL,			DEVIO_DATA_BOOL,			sizeof(_DEVIO_DATA),				printDataBool },
	{DEVIO_DB_FILE_DATA_BYTE,			DEVIO_DATA_BYTE,			sizeof(_DEVIO_DATA),				printDataByte },
	{DEVIO_DB_FILE_DATA_UCHAR,			DEVIO_DATA_UCHAR,			sizeof(_DEVIO_DATA),				printDataUChar },
	{DEVIO_DB_FILE_DATA_CHAR,			DEVIO_DATA_CHAR,			sizeof(_DEVIO_DATA),				printDataChar },
	{DEVIO_DB_FILE_DATA_USHORT,			DEVIO_DATA_USHORT,			sizeof(_DEVIO_DATA),				printDataUShort },
	{DEVIO_DB_FILE_DATA_SHORT,			DEVIO_DATA_SHORT,  			sizeof(_DEVIO_DATA),				printDataShort },
	{DEVIO_DB_FILE_DATA_UINT,			DEVIO_DATA_UINT,  			sizeof(_DEVIO_DATA),				printDataUInt },
	{DEVIO_DB_FILE_DATA_INT,			DEVIO_DATA_INT,  			sizeof(_DEVIO_DATA),				printDataInt },
	{DEVIO_DB_FILE_DATA_ULONG,			DEVIO_DATA_ULONG,			sizeof(_DEVIO_DATA),				printDataULong },
	{DEVIO_DB_FILE_DATA_LONG,			DEVIO_DATA_LONG,			sizeof(_DEVIO_DATA),				printDataLong },
	{DEVIO_DB_FILE_DATA_FLOAT,			DEVIO_DATA_FLOAT,			sizeof(_DEVIO_DATA),				printDataFloat },
	{DEVIO_DB_FILE_DATA_DOUBLE,			DEVIO_DATA_DOUBLE,			sizeof(_DEVIO_DATA),				printDataDouble },
	{DEVIO_DB_FILE_DATA_ARRAY,			DEVIO_DATA_ARRAY,			sizeof(_DEVIO_DATA),				printDataArray },
	{DEVIO_DB_FILE_DATA_STRUCTURE,		DEVIO_DATA_STRUCTURE,		sizeof(_DEVIO_DATA),				printDataStructure },
	{DEVIO_DB_FILE_DATA_STRING,			DEVIO_DATA_STRING,			sizeof(_DEVIO_DATA),				printDataString },
	{DEVIO_DB_FILE_DATA_DAY_TIME,		DEVIO_DATA_DAY_TIME,		sizeof(_DEVIO_DAY_TIME_DATA)},
	{DEVIO_DB_FILE_DATA_HISTORICAL,		DEVIO_DATA_HISTORICAL,		sizeof(_DEVIO_HISTORICAL_DATA),		printHisto },
	{DEVIO_DB_FILE_HISTOLINK,			DEVIO_DATA_HISTORICALS_RECORDS,	sizeof(_DEVIO_OBJECTHISTO_LINK),	printHistoLink },
	{DEVIO_DB_FILE_DATA_FILE,			DEVIO_DATA_FILE,				sizeof(_DEVIO_FILE_DATA),			printFile },
	{DEVIO_DB_FILE_DATA_PHYSICAL,		DEVIO_DATA_PHYSICAL,			sizeof(_DEVIO_PHYSICAL_DATA),		printVarAna },
	{DEVIO_DB_FILE_DATA_LOGICAL,		DEVIO_DATA_LOGICAL,				sizeof(_DEVIO_LOGICAL_DATA),		printVarLog },
	{DEVIO_DB_FILE_DATA_COUNTER,		DEVIO_DATA_COUNTER,				sizeof(_DEVIO_COUNTERS_DATA),		printVarCpt },
	{DEVIO_DB_FILE_DATA_CHRONOMETER,	DEVIO_DATA_CHRONOMETER,			sizeof(_DEVIO_CHRONOMETERS_DATA),	printVarChr },
	{DEVIO_DB_FILE_TASK,				DEVIO_TASK,						sizeof(_DEVIO_TASK),				printTask },
	{DEVIO_DB_FILE_GROUP,				DEVIO_GROUP,					sizeof(_DEVIO_GROUP)},
	{DEVIO_DB_FILE_SCRIPT,				DEVIO_SCRIPT,					sizeof(_DEVIO_SCRIPT)},
	{DEVIO_DB_FILE_CONTEXT,				DEVIO_GROUP_CONTEXT,			sizeof(_DEVIO_GROUP_CONTEXT)},
	{DEVIO_DB_FILE_DATA_ALARM,			DEVIO_DATA_ALARM,				sizeof(_DEVIO_ALARM_DATA),			printVarAlarm },
	{DEVIO_DB_FILE_DATA_ALARM_INSTANCE,	DEVIO_DATA_ALARM,				sizeof(_DEVIO_ALARM_DATA_INSTANCE),	printVarAlarmInstance },
	{DEVIO_DB_FILE_TRIGGER_CONNECTION,	DEVIO_TASK,						sizeof(_DEVIO_LINK_CONNECTION),		printTriggerConnection },
	{""}
};

int main( int argc, char *argv[] ) {
	string dbPath;

	int iarg = 1;
	while (iarg < argc) {
		if (std::string(argv[iarg]) == "-eq" && iarg + 1 < argc) {
			filterEq.insert(atoi(argv[iarg+1]));
			++iarg;
		}
		else if (argv[iarg][0] != '-') {
			dbPath = argv[ iarg ];
			dbPath += "\\";
		}
		++iarg;
	}

	ifstream ifs((dbPath + DEVIO_DB_FILE_VERSION_DB).c_str(), ios_base::in | ios_base::binary);
	auto_ptr<char> buf(new char[sizeof(_DEVIO_VERSION_DB)]);
	while (ifs.good()) {
		ifs.read(buf.get(), sizeof(_DEVIO_VERSION_DB));
		if (!ifs.good())
			break;
		printVersionDb(ifs, buf.get());
	}

	for (int i = filterEq.empty() ? 0 : 6; string(sDevIODb[i].aucName) != ""; ++i) {
		int j = 0;

		ifstream ifs((dbPath + sDevIODb[i].aucName).c_str(), ios_base::in | ios_base::binary);
		auto_ptr<char> buf(new char[sDevIODb[i].usSizeofStruct]);
		while (ifs.good() && sDevIODb[i].fct) {
			ifs.read(buf.get(), sDevIODb[i].usSizeofStruct);
			if (!ifs.good())
				break;
			sDevIODb[i].fct(ifs, buf.get(), j);
			++j;
		}
	}

	if( !filterEq.empty() ) {
		int j = 0;
		ifstream ifs( ( dbPath + sDevIODb[ DEVIO_EQUIPMENT_INTERFACE ].aucName ) .c_str(), ios_base::in | ios_base::binary );
		auto_ptr<char> buf( new char[ sDevIODb[ DEVIO_EQUIPMENT_INTERFACE ].usSizeofStruct ] );
		while ( ifs.good() && sDevIODb[ DEVIO_EQUIPMENT_INTERFACE ].fct ) {
			ifs.read( buf.get(), sDevIODb[ DEVIO_EQUIPMENT_INTERFACE ].usSizeofStruct );
			if ( !ifs.good() )
				break;
			sDevIODb[ DEVIO_EQUIPMENT_INTERFACE ].fct( ifs, buf.get(), j );
			++j;
		}
	}

	if( !filterEq.empty() ) {
		int j = 0;
		ifstream ifs( ( dbPath + sDevIODb[ 0 ].aucName ) .c_str(), ios_base::in | ios_base::binary );
		auto_ptr<char> buf( new char[ sDevIODb[ 0 ].usSizeofStruct ] );
		while ( ifs.good() && sDevIODb[ 0 ].fct ) {
			ifs.read( buf.get(), sDevIODb[ 0 ].usSizeofStruct );
			if ( !ifs.good() )
				break;
			sDevIODb[ 0 ].fct( ifs, buf.get(), j );
			++j;
		}
	}


	return 0;
}
