/*
Auteur JR 08/09/2004

pour partager ces resources avec d'autre fichier que CommandesEnLignes.c

*/
#define DEVIO_LEN_CMD_RESP_LIGNE 512


typedef struct _sDevIOCmdLine{
	_DEVIO_CMD_RESPONSE_LIGNE_OPTIONS sOptions;	// options d'élaboration des réponses
	_DEVIO_OBJECT_HANDLE hCommandHandleOPC;		// alloué par OPC 
	USHORT ausCommand[DEVIO_LEN_CMD_RESP_LIGNE]; // buffer de passage de commandes
	_DEVIO_OBJECT_HANDLE hResponseHandleOPC;      // alloué par OPC 
	SIZE_T				usLenResponse;
	USHORT				ausResponse[DEVIO_LEN_CMD_RESP_LIGNE];
	UCHAR				auchResponse[DEVIO_LEN_CMD_RESP_LIGNE];// buffer de fourniture des réponses
}_DEVIO_CMD_RESPONSE_LIGNE, _PDEVIO_CMD_RESPONSE_LIGNE;