

/****************** SECTION 1 ******************/
#define TIMEOUT 6000 /* milliseconds */
#define RETRIES 3
#define MAX_OID_NAME_LENGTH 50
#define FUNCTION_SUCCESS 0
#define FUNCTION_FAILED -1

enum Operations { GET, SET, TRAP };
char * operationsArray[3] = { "GET", "SET", "TRAP" };

/****************** SECTION 2 ******************/
INT programMode, operation;
LPSTR SNMPAgentName, SNMPCommunity, OIDstring;
RFC1157VarBindList variableBindings;
LPSNMP_MGR_SESSION SNMPsession;
AsnAny retrievedInstanceValue; 
INT timeout = TIMEOUT;
INT retries = RETRIES;
BYTE requestType;
AsnInteger errorStatus, errorIndex;

/****************** SECTION 3 ******************/
int allocateResources(PCHAR agentName, PCHAR community, PCHAR objectIdentifier);
int deallocateResources();
void prepareForOp(int reqOperation, PCHAR agentName,
			PCHAR community, PCHAR objectIdentifier, PCHAR objectValue);
int prepareDataForOperation(int reqOperation, 
                PCHAR newObjectValue);
int prepareSetOperation(PCHAR newObjectValue);
int prepareGetOperation();
void dispatchOperation(int programMode);
int createSNMPSession(PCHAR SNMPAgentName, PCHAR Community);
int executeRequest();
int displayMIBInstanceValue(int reqOperation);
int doSnmpOperation(int reqOperation, PCHAR agentName,
                PCHAR community, PCHAR objectIdentifier, PCHAR objectValue);
int executeMibWalk();
int waitForTraps();
