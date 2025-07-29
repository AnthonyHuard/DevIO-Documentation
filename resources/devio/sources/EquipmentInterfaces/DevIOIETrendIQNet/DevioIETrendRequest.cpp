#include "stdafx.h"
#include "devioIETrendInterface.h"

extern DEVIO_TREND_GLOBAL_INFOS sDevioTrendInfo;

//son constructeur est con
DevIOTrendRequest::DevIOTrendRequest(PSZ pszSrc,PVOID pReq,USHORT usRidReq,ULONG ulLengthReq,USHORT usPriorityReq)
{
	pszSource = (PSZ) new UCHAR[DEVIO_NAME_LAYER+1];
	strcpy(pszSource,pszSrc);
	pRequest = pReq;
	usRid = usRidReq;
	ulLength = ulLengthReq; 
	usPriority = usPriorityReq;
};
// son destructeur est tres inteligent!
void DevIOTrendRequest::FreeRequest(void)
{
	if(pRequest != nullptr)
	{	
		DevIOReqSendL((PSZ)pszSource,
			usRid,pRequest,ulLength,usPriority);
		if(usRid == DEVIO_RID_CONNECTION)			
		{
			if(sDevioTrendInfo.bScreen)
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSEND req DEVIO_RID_CONNECTION");				
		}
		else if(usRid == DEVIO_RID_DISCONNECTION)			
		{
			if(sDevioTrendInfo.bScreen)
				DevIOScreenMsg(DEVIO_SCR_GREEN,"\nSEND req DEVIO_RID_DISCONNECTION");				
		}
		else
		{
			if(sDevioTrendInfo.bScreen)
				DevIOScreenReq(DEVIO_RESPONSE, usRid,pRequest);		
		}
		DevIOMemFree((PCHAR)pRequest);
		delete(pszSource);
	}	
};