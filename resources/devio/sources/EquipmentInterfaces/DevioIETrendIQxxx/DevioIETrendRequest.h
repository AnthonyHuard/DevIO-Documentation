
ref class DevIOTrendRequest
{
	public:
	PSZ  pszSource;
	PVOID pRequest;
	USHORT usRid;
	ULONG ulLength;
	USHORT usPriority;
	//son constructeur est con
	DevIOTrendRequest(PSZ pszSrc,PVOID pReq,USHORT usRidReq,ULONG ulLengthReq,USHORT usPriorityReq);
	//pseudo destructor
	void FreeRequest(void);
};

