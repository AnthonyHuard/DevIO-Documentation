//F0 include poiur les fonction de connection socket

#define TCPIP_SOCKETVERSION_H	1	// V ersion H.L attendue des  DLL socket NT.
#define TCPIP_SOCKETVERSION_L	1

#define NO_FLAGS_SET			0  // pas d'option particulière (recv)

#define TCPIP_MAX_LEN_HOST 128		// longueur maximale d'un nom HOST ou d'une adresse IP
#define TCPIP_LEN_BUFFER   1024    	// longueur maximum des buffer
#define SIMULATION_CONNECT_PERIODICITY	2000	// periode de recponnexion sur erreur

enum _TcpIperror{
	SIMULATION_OK,
	SIMULATION_BAD_PARAM,
	SIMULATION_ERROR_OPEN,
	MAX_SIMULATION_ERROR
	};