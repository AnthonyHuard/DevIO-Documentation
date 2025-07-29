
extern "C"
{
#include "DevIO.h"
#include "DevIOKit.h"
}

#include <stdio.h>


#define NB_BITS 33

int main()
{
	PDEVIO_SRV_WRITE pReq = (PDEVIO_SRV_WRITE)new char[sizeof(DEVIO_SRV_WRITE) + NB_BITS * sizeof(DEVIO_SRV_OBJECT)];
	UCHAR pdu[256];
	

	pReq->usNumberOfData = NB_BITS;
	int i;
	for (i = 0; i < NB_BITS; ++i)
	{
		pReq->sObject[i].usTypeIO = DEVIO_INPUT_OUTPUT;
		sprintf((char*)pReq->sObject[i].aucAddress, "[W%u/%u]", i / 16, i % 16);
		sprintf((char*)pReq->sObject[i].aucParameters, "", i);
		pReq->sObject[i].usType = DEVIO_DATA_BOOL;
		pReq->sObject[i].sValue.b = (i == 0);
	}

	USHORT usLenDataPdu = 0;
	USHORT usErreur = DevIOPDUCommonEncoding(	DEVIO_PDU_MOTOROLA_CODING,
										DEVIO_MAX_IOTYPE,
										pReq,
										256,
										pdu,
										&usLenDataPdu );



	delete[] pReq;

	return 0;
}