typedef struct {
	UCHAR	aucAddressChannel[DEVIO_LEN_ADDRESS+1];	
	SOCKET	*pskSocket;
} SOCKCHANNEL;

typedef struct {	
	USHORT	     usNumberSocketEquipment;
	SOCKCHANNEL str_SockChEquip[1];
}CONTEXTSOCKCHLEQUIP, *PCONTEXTSOCKCHLEQUIP;


typedef struct{
	BOOL	bEquipInTheardCnx;
	UCHAR	aucAddressChannel[DEVIO_LEN_ADDRESS+1];
}CONTEXTCNXEQUIPTHREAD, *PCONTEXTCNXEQUIPTHREAD;
