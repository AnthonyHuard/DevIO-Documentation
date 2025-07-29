

struct S_ITEM {
	std::string AccessPath;
	std::string Name;
	unsigned short usReqDatatype;
};

struct S_GROUP {
	unsigned long ulValidParameters;
	DWORD ConnectionType;
	DWORD DataRetrieval;
	std::string Name;
	unsigned long ulUpdateRate;
	long lTimeBias;
	float fDeadBand;
	unsigned long ulLCID;
	unsigned long ulNbItem;
};

struct S_HEAD {
	unsigned long ulFileVersion;
	unsigned long ulServerCount;
	unsigned long ulValidParameters;
	std::string ServerName;
	std::string NodeName;
	GUID guid;
	unsigned long ulClsctx;
	std::string ClientName;
	unsigned long ulLCID;
	unsigned long ulNbGroup;
};

struct S_END {
	std::string  ProgID;
	std::string  ServerName;
};

struct S_OPC_GROUP
{
	BSTR Name;
	long lUpdateRate;
};

struct S_OPC_ITEM
{
	BSTR Name;
};