//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          Domaine de Saint Paul					          |
//                          102 route de Limours                              |
//                   78471 SAINT REMY LES CHEVREUSE CEDEX                     |
//                      Phone: 33 (0) 1 30 52 26 25			                  |
//                             www.technilog.com				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2012    					      |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 )
#endif

#define _WIN32_WINNT 0x0400

#include <winsock2.h>
#include <winbase.h>
#include <stdio.h>
#include <map>
#include <queue>
#include <string>

#include <DevioOPCServer.h>
#include <DevIOCreateThread.h>

#include "ServOpcUA.h"

bool G_loadServer = false;
bool G_firstLoad = true;
FILETIME G_serverStart;

typedef USHORT (*LogMsg) ( PSZ pszFunction, PSZ pszFormat, ...);
LogMsg logMsg;
typedef BOOL (*CheckFileSecurity) ( PSZ pszSourceFile );
CheckFileSecurity checkFileSecurity;

//-----------------------------------------------------------------------------
// Exported Functions
//-----------------------------------------------------------------------------
INTERFSERVOPC int OPCInitServer(OPCINIT sInit)
{
	memcpy(&InitStructure, &sInit, sizeof(OPCINIT));

	if (OPCUAIsInitialized)
		return OPC_OK;

	logMsg = (LogMsg)GetProcAddress( GetModuleHandle( "devioapi.dll" ), "DevIOLogMsg" );
	checkFileSecurity = (CheckFileSecurity)GetProcAddress( GetModuleHandle( "devioapi.dll" ), "DevIOCheckFileSecurity" );

	WSADATA wsaData;
	if ( WSAStartup(0x101, &wsaData) != 0 )
		return OPC_ERR_SYSTEM;

	// Thread de traitement des requêtes envoyées par les clients
	G_serverStart.dwHighDateTime = 0;
	G_serverStart.dwLowDateTime = 0;

	DWORD threadID;
	ClientRequestsProcessingThreadHandle = 
		DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
						0, 
						OPCUAClientRequestsProcessingThread,
						NULL,
						0,&threadID);

	if(ClientRequestsProcessingThreadHandle == NULL)
		return OPC_ERR_SYSTEM;

	// Chargement du module serveur OPC UA
	if(strcmp(InitStructure.achServerModule,"")!=0)
	{
		G_loadServer = true;
	}
	

	return OPCUALoadAndConnectServerModule();
}

INTERFSERVOPC int OPCCreateVar(OPCINFOVAR sInfoVar, PULONG pulIndInfoVar)
{
	if (pulIndInfoVar == 0)
	{
		OPCUAPACKET packet;
		memset(&packet, 0, sizeof(OPCUAPACKET));
		packet.Header.Code = PACKET_END_CREATE;
		packet.Header.Len = sizeof(OPCUAHEADERPACKET);

		int sent = send(ServerSocket, (char*)&packet, packet.Header.Len, 0);

		if (sent != packet.Header.Len)
			return OPC_ERR_SYSTEM;

		return OPC_OK; // Signale la fin de la création des variables, soit en init, soit en autoconf. A EXPLOITER en OPC UA (TODO)
	}

	OPCUaScopedLock varListLocked(VarListMutex);

	if (ServerSocket == INVALID_SOCKET)
		return OPC_ERR_CNX;

	ULONG ulIndInfoVar;

	std::string pathName = InitStructure.achNomServeur;
	pathName += ":";
	pathName += sInfoVar.aucChemin;
	pathName += ":";
	pathName += sInfoVar.aucNomVar;

	bool bInfoAlreadyExists = false;
	bool bSendToOPCUAModule = true;

	if (OpcIndexListByPathName.find(pathName) != OpcIndexListByPathName.end())
	{
		// L'info existe déjà (même chemin et même nom)
		bInfoAlreadyExists = true;

		ulIndInfoVar = OpcIndexListByPathName[pathName];
		OPCINFOVAR sIV = VarList[ulIndInfoVar];
		if ( sIV.iFormat == sInfoVar.iFormat &&
			 sIV.iType == sInfoVar.iType &&
			 sIV.ulHandle == sInfoVar.ulHandle)
		{
			// Les caractéristiques sont inchangées : 
			// il n'est donc pas nécessaire de recréer l'info (on sauvegarde juste pour la valeur, l'état et l'horodate)
			bSendToOPCUAModule = false;
		}
	}

	
	
	OPCUAPACKET packet;
	memset(&packet, 0, sizeof(OPCUAPACKET));
	packet.Header.Code=PACKET_CREATE_INFOVAR;
	packet.Header.Len = sizeof(OPCUAHEADERPACKET) + sizeof(OPCUAINFOVAR);
	OPCUAOpcToOpcUA(packet.InfoVar, sInfoVar);

	int bufferLength = 0;
	if (packet.InfoVar.Format == OPCDEVIO_DATA_STRING || packet.InfoVar.Format == OPCDEVIO_DATA_ARRAY)
	{
		bufferLength = packet.InfoVar.Value.sBuffer.usLength;
		packet.Header.Len += bufferLength;

		PVOID pvData = malloc(sInfoVar.Valeur.sBuffer.usLengthMax);

		if(sInfoVar.Valeur.sBuffer.pvData)
			memmove(pvData, sInfoVar.Valeur.sBuffer.pvData, sInfoVar.Valeur.sBuffer.usLength);

		sInfoVar.Valeur.sBuffer.pvData = pvData;
	}

	if(bSendToOPCUAModule)
	{
		int sent = send(ServerSocket, (char*)&packet, packet.Header.Len - bufferLength, 0);

		if ((packet.InfoVar.Format == OPCDEVIO_DATA_STRING || packet.InfoVar.Format == OPCDEVIO_DATA_ARRAY) && packet.InfoVar.Value.sBuffer.usLength>0)
			sent += send(ServerSocket, (char*) sInfoVar.Valeur.sBuffer.pvData, bufferLength, 0);

		if (sent != packet.Header.Len)
			return OPC_ERR_SYSTEM;
	}

	if (bInfoAlreadyExists)
	{
		// L'info existe déjà (même chemin et même nom)
		// Dans le cas d'un buffer on libère la mémoire allouée
		if ((VarList[ulIndInfoVar].iFormat == (int)OPCDEVIO_DATA_STRING || VarList[ulIndInfoVar].iFormat == (int)OPCDEVIO_DATA_ARRAY) &&
			VarList[ulIndInfoVar].Valeur.sBuffer.pvData)
		{
			free(VarList[ulIndInfoVar].Valeur.sBuffer.pvData);
			VarList[ulIndInfoVar].Valeur.sBuffer.pvData = 0;
			VarList[ulIndInfoVar].Valeur.sBuffer.usLength = 0;
		}
	}
	else
	{
		ulIndInfoVar = VarList.size();

		// Sauvegarde de l'index
		OpcIndexListByPathName[pathName] = ulIndInfoVar;
	}

	// Ajout ou mise à jour de l'info dans la liste sauvegardée
	VarList[ulIndInfoVar] = sInfoVar;


	// Si le Handle existait déjà pour une autre info, on réinitialise le handle de l'ancienne info
	if (OpcIndexListByDevioHandle.find(sInfoVar.ulHandle) != OpcIndexListByDevioHandle.end() &&
		OpcIndexListByDevioHandle[sInfoVar.ulHandle] != ulIndInfoVar && 
		VarList[OpcIndexListByDevioHandle[sInfoVar.ulHandle]].ulHandle == sInfoVar.ulHandle)
	{
			VarList[OpcIndexListByDevioHandle[sInfoVar.ulHandle]].ulHandle = DEVIO_NO_HANDLE;
	}

	// Ajout ou mise à jour de la liste des Handle
	OpcIndexListByDevioHandle[sInfoVar.ulHandle] = ulIndInfoVar;

	return OPC_OK;
}

INTERFSERVOPC int OPCStartServer()
{
	OPCUAServerModuleMonitoring();
	return OPC_OK;
}

INTERFSERVOPC int OPCRemoveVar (OPCINFOVAR sInfoVar)
{
	int error = OPC_OK;
	return (error);
}

std::queue<std::pair<OPCINFOVAR, ULONG> > waitingQueueForWriteVar;
OPCUaMutex waitingQueueForWriteVarMutex;

INTERFSERVOPC int OPCWriteVar(OPCINFOVAR sInfoVar, ULONG ulIndice)
{
	{
		OPCUaScopedLock guard(waitingQueueForWriteVarMutex);
		waitingQueueForWriteVar.push(std::make_pair( sInfoVar, ulIndice ));
	}

	OPCUaScopedLock varListLocked(VarListMutex, false);
	if (!varListLocked.locked())
		return OPC_OK;

	while (true)
	{
		{
			OPCUaScopedLock guard(waitingQueueForWriteVarMutex);
			if (waitingQueueForWriteVar.empty())
				return OPC_OK;
			sInfoVar = waitingQueueForWriteVar.front().first;
			ulIndice = waitingQueueForWriteVar.front().second;
			waitingQueueForWriteVar.pop();
		}

		if (OpcIndexListByDevioHandle.find(sInfoVar.ulHandle) == OpcIndexListByDevioHandle.end())
			return OPC_ERR_VAR_NON_CONFIG;

		ulIndice = OpcIndexListByDevioHandle[sInfoVar.ulHandle];

		OPCUAPACKET packet;
		memset(&packet, 0, sizeof(OPCUAPACKET));
		packet.Header.Code=PACKET_WRITE_INFOVAR;
		packet.Header.Len = sizeof(OPCUAHEADERPACKET) + sizeof(OPCUAINFOVAR);
		OPCUAOpcToOpcUA(packet.InfoVar, sInfoVar);


		OPCINFOVAR& newInfoVar = VarList[ulIndice];
		newInfoVar.usEtat = sInfoVar.usEtat;
		newInfoVar.fTime = sInfoVar.fTime;

		if(packet.InfoVar.Format == OPCDEVIO_DATA_STRING || packet.InfoVar.Format == OPCDEVIO_DATA_ARRAY)
		{
			newInfoVar.Valeur.sBuffer.usLength = std::min(sInfoVar.Valeur.sBuffer.usLength, newInfoVar.Valeur.sBuffer.usLengthMax);
			if (sInfoVar.Valeur.sBuffer.pvData)
				memmove(newInfoVar.Valeur.sBuffer.pvData,  sInfoVar.Valeur.sBuffer.pvData, newInfoVar.Valeur.sBuffer.usLength);
		}
		else
			newInfoVar.Valeur = sInfoVar.Valeur;

		int bufferLength = 0;
		if (packet.InfoVar.Format == OPCDEVIO_DATA_STRING || packet.InfoVar.Format == OPCDEVIO_DATA_ARRAY)
		{
			bufferLength = packet.InfoVar.Value.sBuffer.usLength;
			packet.Header.Len += bufferLength;
		}

		int sended;
		sended = send(ServerSocket, (char*)&packet, packet.Header.Len - bufferLength, 0);

		if ((packet.InfoVar.Format == OPCDEVIO_DATA_STRING || packet.InfoVar.Format == OPCDEVIO_DATA_ARRAY) && packet.InfoVar.Value.sBuffer.usLength>0)
			sended += send(ServerSocket, (char*) sInfoVar.Valeur.sBuffer.pvData, bufferLength, 0);

		if (sended != packet.Header.Len)
			return OPC_ERR_SYSTEM;
	}
}

std::queue<std::pair<OPCEVENT, ULONG> > waitingQueueForSendEvent;
OPCUaMutex waitingQueueForSendEventMutex;

INTERFSERVOPC int OPCSendEvent(OPCEVENT sEvent, ULONG ulIndice)
{
	int i = 0;

	{
		OPCUaScopedLock guard(waitingQueueForSendEventMutex);
		waitingQueueForSendEvent.push(std::make_pair( sEvent, ulIndice ));
	}

	OPCUaScopedLock varListLocked(VarListMutex, false);
	if (!varListLocked.locked())
		return OPC_OK;

	while (true)
	{
		{
			OPCUaScopedLock guard(waitingQueueForSendEventMutex);
			if (waitingQueueForSendEvent.empty())
				return OPC_OK;
			sEvent = waitingQueueForSendEvent.front().first;
			ulIndice = waitingQueueForSendEvent.front().second;
			waitingQueueForSendEvent.pop();
		}

		// On vérifie juste que l'info existe
		if (OpcIndexListByDevioHandle.find(sEvent.ulHandle) == OpcIndexListByDevioHandle.end())
			return OPC_ERR_VAR_NON_CONFIG;

		// Longueur du message
		int messageLength = sEvent.pcMessage ? strlen(sEvent.pcMessage) : 0;

		OPCUAPACKET packet;
		memset(&packet, 0, sizeof(OPCUAPACKET));
		packet.Header.Code=PACKET_EVENT;
		packet.Header.Len = sizeof(OPCUAHEADERPACKET) + sizeof(OPCUAEVENT) + 
							messageLength * sizeof(CHAR) + 
							sEvent.iNbValeurs * sizeof(BYTE) +
							sEvent.iNbValeurs * sizeof(_OPCDEVIO_VALUE);

		OPCUAOpcToOpcUA(packet.Event, sEvent);

		// Mise à jour de la longueur en tenant comptes des données de type tableau ou string
		for ( i = 0; i < sEvent.iNbValeurs; i++)
		{
			if (sEvent.pbyFormats[i] == OPCDEVIO_DATA_STRING || sEvent.pbyFormats[i] == OPCDEVIO_DATA_ARRAY)
				packet.Header.Len += sEvent.pValeurs[i].sBuffer.usLength;
		}

		int sended;

		// Envoi du packet
		sended = send(ServerSocket, (char*)&packet, sizeof(OPCUAHEADERPACKET) + sizeof(OPCUAEVENT), 0);

		// Envoi du message
		if (messageLength)
			sended += send(ServerSocket, (char*) sEvent.pcMessage , messageLength, 0);

		// Envoi des types
		sended += send(ServerSocket, (char*) sEvent.pbyFormats , sEvent.iNbValeurs * sizeof(BYTE), 0);

		// Envoi des valeurs
		for (i = 0; i < sEvent.iNbValeurs; i++)
		{
			sended += send(ServerSocket, (char*) &sEvent.pValeurs[i], sizeof(_OPCDEVIO_VALUE), 0);

			if (sEvent.pbyFormats[i] == OPCDEVIO_DATA_STRING || sEvent.pbyFormats[i] == OPCDEVIO_DATA_ARRAY)
				sended += send(ServerSocket, (char*) sEvent.pValeurs[i].sBuffer.pvData, sEvent.pValeurs[i].sBuffer.usLength, 0);
		}

		if (sended != packet.Header.Len)
			return OPC_ERR_SYSTEM;

	}
}


INTERFSERVOPC int OPCStopServer()
{
	if(ServerModuleMonitoringSemaphore != NULL)
		WaitForSingleObject(ServerModuleMonitoringSemaphore, 0);

	if(ServerModuleHandle != NULL)
	{
		//TerminateProcess(ServerModuleHandle, 1);
		if(OPCUASendStopRequest())
			return OPC_OK;
		else
			return OPC_ERR_CNX;
	}

	return OPC_OK;
}

int OPCKillServer()
{
	logMsg("ServOpcUA.OPCKillServer", "OPCKillServer %p", ServerModuleHandle);
	if(ServerModuleMonitoringSemaphore != NULL)
		WaitForSingleObject(ServerModuleMonitoringSemaphore, 0);

	if(ServerModuleHandle != NULL)
	{
		TerminateProcess(ServerModuleHandle, 1);	
	}

	return OPC_OK;
}

int OPCUAResetServerModule()
{
	OPCUaScopedLock varListLocked(VarListMutex);

	// Déconnexion au module serveur (arrêtera le thread de réception)
	if (ServerSocket != INVALID_SOCKET)
	{
		shutdown(ServerSocket, SD_BOTH);
		closesocket (ServerSocket);
		ServerSocket = INVALID_SOCKET;
	}

	// Arrêt du module serveur
	if(G_loadServer)
		OPCKillServer();

	Sleep(2000); // Laisser le temps au parent de se faire tuer en cas de terminaison de l'arbre des processus

	OPCUAIsInitialized = false;
	G_serverStart.dwHighDateTime = 0;
	G_serverStart.dwLowDateTime = 0;


	// Relance et reconnexion au module serveur OPC UA
	int error = OPCUALoadAndConnectServerModule();

	if(error == OPC_OK)
	{
		for ( MAP_OPCINFOVAR::iterator it = VarList.begin() ; it != VarList.end(); it++ )
		{
			const OPCINFOVAR& sInfoVar = it->second;

			OPCUAPACKET packet;
			memset(&packet, 0, sizeof(OPCUAPACKET));
			packet.Header.Code=PACKET_CREATE_INFOVAR;
			packet.Header.Len = sizeof(OPCUAHEADERPACKET) + sizeof(OPCUAINFOVAR);
			OPCUAOpcToOpcUA(packet.InfoVar, sInfoVar);

			int bufferLength = 0;
			if (packet.InfoVar.Format == OPCDEVIO_DATA_STRING || packet.InfoVar.Format == OPCDEVIO_DATA_ARRAY)
			{
				bufferLength = packet.InfoVar.Value.sBuffer.usLength;
				packet.Header.Len += bufferLength;
			}

			int sended;
			sended = send(ServerSocket, (char*)&packet, packet.Header.Len - bufferLength, 0);

			if ((packet.InfoVar.Format == OPCDEVIO_DATA_STRING || packet.InfoVar.Format == OPCDEVIO_DATA_ARRAY) && packet.InfoVar.Value.sBuffer.usLength>0)
				sended += send(ServerSocket, (char*) sInfoVar.Valeur.sBuffer.pvData, bufferLength, 0);

			if (sended != packet.Header.Len)
			{
				sended = sended;
			}
		}
	}
	
	OPCUAServerModuleMonitoring();
	if (ServerModuleActivityMonitoringSemaphore)
	{
		//logMsg("ServOpcUA.OPCUAResetServerModule", "ReleaseSemaphore ServerModuleActivityMonitoringSemaphore");
		ReleaseSemaphore(ServerModuleActivityMonitoringSemaphore, 1, NULL);
	}

	return error;
}

int OPCUALoadAndConnectServerModule()
{
	// Chargement du module serveur OPC UA
	if(G_loadServer)
	{
		ServerModuleHandle = OPCUALoadServerModule(InitStructure.achServerModule);
		if(ServerModuleHandle == NULL)
			return OPC_ERR_LOAD;
	}

 	// Connexion au module serveur OPC UA
	int error = OPC_OK;
	error = OPCUAConnectServerModule();

	if(error == OPC_OK)
	{
		// Envoi au module serveur la requête d'init
		OPCUASendInitRequest();
		OPCUAIsInitialized = true;
	}

	return error;
}

int OPCUAConnectServerModule ()
{
	PHOSTENT	adresseServeur;		// structure de paramètres lus dans le fichiers host
	SOCKADDR_IN adresseSocket;		// Adresse de la socket destinataire 

	ServerSocket = socket(AF_INET, SOCK_STREAM, 0); 

	if (ServerSocket == INVALID_SOCKET)
		return OPC_ERR_SYSTEM;

		// Option pour pouvoir réutiliser la même adresse
		// et gérer le KeepAlive
		bool bOption = TRUE;
		if (setsockopt (ServerSocket,
							  SOL_SOCKET,
							  SO_REUSEADDR, 
							  (char *) &bOption,
							  sizeof (bOption)) == SOCKET_ERROR)
		{
			shutdown(ServerSocket, SD_BOTH);
			closesocket (ServerSocket);
			ServerSocket = INVALID_SOCKET;

			return OPC_ERR_SYSTEM;
		}

		if (setsockopt (ServerSocket,
							  SOL_SOCKET,
							  SO_KEEPALIVE, 
							  (char *) &bOption,
							  sizeof (bOption)) == SOCKET_ERROR)
		{
			shutdown(ServerSocket, SD_BOTH);
			closesocket (ServerSocket);
			ServerSocket = INVALID_SOCKET;

			return OPC_ERR_SYSTEM;
		}

		if (strlen(InitStructure.achServerAddress) == 0)
			adresseServeur = gethostbyname("localhost");
		else
		{
			ULONG ipaddr = inet_addr(InitStructure.achServerAddress);
			adresseServeur = gethostbyaddr((CHAR *)&ipaddr, 4, AF_INET );
			if (adresseServeur == NULL)
				adresseServeur = gethostbyname(InitStructure.achServerAddress);
		}

		if (adresseServeur == NULL)
		{
			shutdown(ServerSocket, SD_BOTH);
			closesocket (ServerSocket);
			ServerSocket = INVALID_SOCKET;

			return OPC_ERR_SYSTEM;
		}
		
		memmove((char FAR *)&adresseSocket.sin_addr,
				adresseServeur->h_addr,
				adresseServeur->h_length);
		adresseSocket.sin_family = AF_INET;
		adresseSocket.sin_port = htons(InitStructure.iServerIpPort != 0 ? InitStructure.iServerIpPort : (u_short)2525 );
		memset(adresseSocket.sin_zero, 0, sizeof adresseSocket.sin_zero);

		// 3 tentatives max de connexion
		int result=SOCKET_ERROR;
		int cpt=0;
		while ((result = connect(ServerSocket, (PSOCKADDR)&adresseSocket, sizeof(adresseSocket))) == SOCKET_ERROR 
			   && (cpt < 12 || !G_firstLoad))
		{
			cpt++;
			Sleep(5000);
		}

		G_firstLoad = false;

		if (result == SOCKET_ERROR)
		{
			shutdown(ServerSocket, SD_BOTH);
			closesocket (ServerSocket);
			ServerSocket = INVALID_SOCKET;

			return OPC_ERR_CNX;
		}

		DWORD threadID;

		// Thread de réception
		ServerModuleReceiveThreadHandle = 
			DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
							0, 
							OPCUAServerModuleReceiveThread,
							NULL,
							0,&threadID);

		if(ServerModuleReceiveThreadHandle == NULL)
		{
			shutdown(ServerSocket, SD_BOTH);
			closesocket (ServerSocket);
			ServerSocket = INVALID_SOCKET;

			return OPC_ERR_SYSTEM;
		}

	return OPC_OK;
}

int OPCUAServerModuleMonitoring()
{
	// Surveillance du module serveur
	DWORD threadID;

	// Surveillance du process
	if (!ServerModuleMonitoringSemaphore)
		ServerModuleMonitoringSemaphore = CreateSemaphore(NULL, 1, 1, "SEMAPHORE_OPCUA_PROCESS_MONITORING");
	else
		ReleaseSemaphore(ServerModuleMonitoringSemaphore, 1, NULL);

	// Surveillance de son activité (messages KEEPALIVE)
	if (!ServerModuleActivityMonitoringSemaphore)
		ServerModuleActivityMonitoringSemaphore = CreateSemaphore(NULL, 0, 1, "SEMAPHORE_OPCUA_ACTIVITY_MONITORING");

	if(G_loadServer)
	{
		if (ServerModuleProcessMonitoringThreadHandle == NULL)
			ServerModuleProcessMonitoringThreadHandle = 
				DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
								0, 
								OPCUAServerModuleProcessMonitoringThread,
								NULL,
								0,&threadID);
	}

	if (ServerModuleActivityMonitoringThreadHandle == NULL)
		ServerModuleActivityMonitoringThreadHandle = 
			DevIOCreateThread((LPSECURITY_ATTRIBUTES)NULL,
							0, 
							OPCUAServerModuleActivityMonitoringThread,
							NULL,
							0,&threadID);


	return OPC_OK;
}

DWORD WINAPI OPCUAServerModuleProcessMonitoringThread (void *arg)
{
	HANDLE  currentThreadHandle = ServerModuleProcessMonitoringThreadHandle;

	while (1)
	{
		WaitForSingleObject(ServerModuleHandle, INFINITE);

		if(WaitForSingleObject(ServerModuleMonitoringSemaphore, 0) == WAIT_OBJECT_0)
		{
			// Le module serveur OPC UA a disparu : on le reset
			logMsg("ServOpcUA.OPCUAServerModuleProcessMonitoringThread", "Resetting server module");
			OPCUAResetServerModule();
		}
	}

	CloseHandle(currentThreadHandle);

	return 0;
}

DWORD WINAPI OPCUAServerModuleActivityMonitoringThread (void *arg)
{
	HANDLE  currentThreadHandle = ServerModuleActivityMonitoringThreadHandle;

	while (1)
	{
		// Tant qu'on est posté avant le timeout c'est OK
		while (WaitForSingleObject(ServerModuleActivityMonitoringSemaphore,30000) != WAIT_TIMEOUT);

		if(WaitForSingleObject(ServerModuleMonitoringSemaphore, 0) == WAIT_OBJECT_0)
		{
#ifdef _DEBUG
			logMsg("ServOpcUA.OPCUAServerModuleActivityMonitoringThread", "DEBUG - NOT Resetting server module");
#else
			// Le module serveur OPC UA ne donne plus signe de vie : on le reset
			logMsg("ServOpcUA.OPCUAServerModuleActivityMonitoringThread", "Resetting server module");
			OPCUAResetServerModule();
#endif
		}
	}

	CloseHandle(currentThreadHandle);

	return 0;
}

DWORD WINAPI OPCUAServerModuleReceiveThread (void *arg)
{
	int		numberOfCharReceived = 0;
	char	receiveBuffer[SIZE_OF_RECEIVE_BUFFER]; 
	char	currentPacket[MAX_SIZE_OF_PACKET]; 
	int		sizeOfCurrentPacket = 0;
	int		numberOfCharToReceiveForCurrentPacket = -1;
	HANDLE  currentThreadHandle;

	// Récupération du handle du thread lui même
	currentThreadHandle = ServerModuleReceiveThreadHandle;

	do{
		// Fonction bloquante de reception
		numberOfCharReceived = recv(ServerSocket,receiveBuffer,
							        SIZE_OF_RECEIVE_BUFFER, 0);

		// si pas d'erreur de réception socket et des caractères reçus
		if(numberOfCharReceived != SOCKET_ERROR && numberOfCharReceived != 0)
		{
			if (ServerModuleActivityMonitoringSemaphore)
			{
				//logMsg("ServOpcUA.OPCUAServerModuleReceiveThread", "ReleaseSemaphore ServerModuleActivityMonitoringSemaphore");
				ReleaseSemaphore(ServerModuleActivityMonitoringSemaphore, 1, NULL);
			}

			if ((int)sizeof(currentPacket) - sizeOfCurrentPacket >= numberOfCharReceived)
			{
				memmove(&currentPacket[sizeOfCurrentPacket],receiveBuffer,numberOfCharReceived);
				sizeOfCurrentPacket += numberOfCharReceived;

				// Les deux premiers octets d'un paquet indique sa taille
				if (sizeOfCurrentPacket >=2)
				{
					numberOfCharToReceiveForCurrentPacket = *(USHORT*)currentPacket;
					if (numberOfCharToReceiveForCurrentPacket <= 0)
					{
						// Une taille de packet <= à 0, c'est pas possible !!!
						sizeOfCurrentPacket = 0;
						numberOfCharToReceiveForCurrentPacket = -1;
					}
				}

				while (sizeOfCurrentPacket >= numberOfCharToReceiveForCurrentPacket && numberOfCharToReceiveForCurrentPacket > 0)
				{
					// Le paquet en cours est entièrement reçu : on le traite ...
					OPCUAPACKETANDBUFFER packetAndBuffer;
					memmove(&packetAndBuffer.Packet, currentPacket, std::min((size_t)numberOfCharToReceiveForCurrentPacket,sizeof(packetAndBuffer.Packet)));
					packetAndBuffer.Buffer = new BYTE[numberOfCharToReceiveForCurrentPacket];
					memset(packetAndBuffer.Buffer,0,numberOfCharToReceiveForCurrentPacket);
					memmove(packetAndBuffer.Buffer, currentPacket, numberOfCharToReceiveForCurrentPacket);
					packetAndBuffer.BufferLength = numberOfCharToReceiveForCurrentPacket;

					{
					OPCUaScopedLock requestsQueueLocked(RequestsQueueMutex);
					RequestsQueue.push(packetAndBuffer);
					EventClientRequestSemaphore.signal();
					}

					if(sizeOfCurrentPacket > numberOfCharToReceiveForCurrentPacket)
					{
						// Le début du paquet suivant est à la suite
						memmove(currentPacket, &currentPacket[numberOfCharToReceiveForCurrentPacket], sizeOfCurrentPacket - numberOfCharToReceiveForCurrentPacket);
						sizeOfCurrentPacket -= numberOfCharToReceiveForCurrentPacket;
						numberOfCharToReceiveForCurrentPacket = (sizeOfCurrentPacket >=2) ? *(USHORT*)currentPacket : -1;
					}
					else
					{
						// On attend le paquet suivant
						sizeOfCurrentPacket = 0;
						numberOfCharToReceiveForCurrentPacket = -1;
					}
				}
			}
			else
			{
				// Le paquet dépasse la taille max !!!!
				sizeOfCurrentPacket = 0;
				numberOfCharToReceiveForCurrentPacket = -1;
			}

		}

	}while ( numberOfCharReceived != SOCKET_ERROR && numberOfCharReceived != 0 );

	if (ServerSocket != INVALID_SOCKET)
	{
		closesocket(ServerSocket);
		ServerSocket = INVALID_SOCKET;
	}

	// Il faut peut être relancer le module serveur OPC UA (si c'est pas un arrêt volontaire)
	if(WaitForSingleObject(ServerModuleMonitoringSemaphore, 0) == WAIT_OBJECT_0)
		OPCUAResetServerModule();

	CloseHandle(currentThreadHandle);

	return 0;
}

bool OPCUAClientRequestProcessing (OPCUAPACKETANDBUFFER packetAndBuffer)
{
	bool result=false;

	switch (packetAndBuffer.Packet.Header.Code)
	{
		case PACKET_KEEPALIVE:
			//logMsg("ServOpcUA.OPCUAClientRequestProcessing", "PACKET_KEEPALIVE");
			if((G_serverStart.dwHighDateTime == 0)&&(G_serverStart.dwHighDateTime == 0))
				G_serverStart = packetAndBuffer.Packet.InfoVar.Time;
			else
			{
#ifdef _DEBUG 
				logMsg("ServOpcUA.OPCUAClientRequestProcessing", "DEBUG - NOT Resetting server module");
#else
				if(CompareFileTime(&G_serverStart,&(packetAndBuffer.Packet.InfoVar.Time)))
					OPCUAResetServerModule();
#endif
			}

			break;

		case PACKET_WRITE_INFOVAR:

			logMsg("ServOpcUA.OPCUAClientRequestProcessing", "PACKET_WRITE_INFOVAR");
			if(InitStructure.pFctEcrOPC)
			{
				OPCINFOVAR infoVar;
				{
					OPCUaScopedLock varListLocked(VarListMutex);

					if (OpcIndexListByDevioHandle.find(packetAndBuffer.Packet.InfoVar.DevIOHandle) == OpcIndexListByDevioHandle.end())
						break;

					ULONG ulIndex = OpcIndexListByDevioHandle[packetAndBuffer.Packet.InfoVar.DevIOHandle];
					infoVar = VarList[ulIndex];

					if(infoVar.iFormat == OPCDEVIO_DATA_STRING || infoVar.iFormat == OPCDEVIO_DATA_ARRAY)
					{
						infoVar.Valeur.sBuffer.usLength = std::min(packetAndBuffer.Packet.InfoVar.Value.sBuffer.usLength, infoVar.Valeur.sBuffer.usLengthMax);

						memset(infoVar.Valeur.sBuffer.pvData,0, infoVar.Valeur.sBuffer.usLengthMax);
						if(packetAndBuffer.Buffer != NULL && packetAndBuffer.BufferLength > packetAndBuffer.Packet.InfoVar.Value.sBuffer.usLength)
							memmove(infoVar.Valeur.sBuffer.pvData, 
									&packetAndBuffer.Buffer[packetAndBuffer.BufferLength - packetAndBuffer.Packet.InfoVar.Value.sBuffer.usLength],
									infoVar.Valeur.sBuffer.usLength);
					}
					else
					{
						infoVar.Valeur = packetAndBuffer.Packet.InfoVar.Value;
					}
					infoVar.usEtat = packetAndBuffer.Packet.InfoVar.State;
					infoVar.fTime = packetAndBuffer.Packet.InfoVar.Time;

					// Mise à jour de la variable dans la liste sauvegardée
					VarList[ulIndex] = infoVar;
				}

				InitStructure.pFctEcrOPC(&infoVar, FALSE);

				result=true;
			}
			break;

		case PACKET_WRITE_PERIODICITY:

			logMsg("ServOpcUA.OPCUAClientRequestProcessing", "PACKET_WRITE_PERIODICITY");
			if(InitStructure.pFctSetPollingOpc)
			{
				OPCINFOVAR infoVar;
				{
					OPCUaScopedLock varListLocked(VarListMutex);

					if (OpcIndexListByDevioHandle.count(packetAndBuffer.Packet.InfoVar.DevIOHandle) != 1)
						break;

					ULONG ulIndex = OpcIndexListByDevioHandle[packetAndBuffer.Packet.InfoVar.DevIOHandle];
					infoVar = VarList[ulIndex];
					infoVar.usEtat = packetAndBuffer.Packet.InfoVar.State;
					infoVar.fTime = packetAndBuffer.Packet.InfoVar.Time;
					infoVar.ulPeriodicity = packetAndBuffer.Packet.InfoVar.Periodicity;

					// Mise à jour de la variable dans la liste sauvegardée
					VarList[ulIndex] = infoVar;
				}

				ULONG periodicity = infoVar.ulPeriodicity;
				InitStructure.pFctSetPollingOpc(&infoVar, periodicity);

				result=true;
			}
			break;

		case PACKET_WRITE_ALARM_LOWER_BOUND:
		case PACKET_WRITE_ALARM_UPPER_BOUND:

			logMsg("ServOpcUA.OPCUAClientRequestProcessing", 
				packetAndBuffer.Packet.Header.Code == PACKET_WRITE_ALARM_LOWER_BOUND ? "PACKET_WRITE_ALARM_LOWER_BOUND" : "PACKET_WRITE_ALARM_UPPER_BOUND");
			if(InitStructure.pFctSetBoundOpc)
			{
				OPCINFOVAR infoVar;
				{
					OPCUaScopedLock varListLocked(VarListMutex);

					if (OpcIndexListByDevioHandle.count(packetAndBuffer.Packet.InfoVar.DevIOHandle) != 1)
						break;

					ULONG ulIndex = OpcIndexListByDevioHandle[packetAndBuffer.Packet.InfoVar.DevIOHandle];
					infoVar = VarList[ulIndex];
					infoVar.usEtat = packetAndBuffer.Packet.InfoVar.State;
					infoVar.fTime = packetAndBuffer.Packet.InfoVar.Time;
					infoVar.dAlarmLowerBound = packetAndBuffer.Packet.InfoVar.LowerBound;
					infoVar.dAlarmUpperBound = packetAndBuffer.Packet.InfoVar.UpperBound;

					// Mise à jour de la variable dans la liste sauvegardée
					VarList[ulIndex] = infoVar;
				}

				BOOL bLowerBound = (packetAndBuffer.Packet.Header.Code == PACKET_WRITE_ALARM_LOWER_BOUND);
				InitStructure.pFctSetBoundOpc(&infoVar, bLowerBound, bLowerBound ? infoVar.dAlarmLowerBound : infoVar.dAlarmUpperBound);

				result=true;
			}
			break;
	}

	if (packetAndBuffer.Buffer != NULL)
		delete(packetAndBuffer.Buffer);

	return result;
}

void OPCUAOpcToOpcUA(OPCUAINFOVAR& opcUAInfoVar, const OPCINFOVAR& opcInfoVar)
{
	memset(&opcUAInfoVar, 0, sizeof(OPCUAINFOVAR));
	memmove(opcUAInfoVar.Name, opcInfoVar.aucNomVar, std::min(strlen(opcInfoVar.aucNomVar), sizeof(opcUAInfoVar.Name)));
	memmove(opcUAInfoVar.Path, opcInfoVar.aucChemin, std::min(strlen(opcInfoVar.aucChemin), sizeof(opcUAInfoVar.Path)));
	switch(opcInfoVar.iType)
	{
		case OPCDEVIO_OUTPUT:
		case OPCDEVIO_INPUT_OUTPUT:
			opcUAInfoVar.Writable = 1;
			break;
		default: // OPCDEVIO_INPUT
			opcUAInfoVar.Writable = 0;
			break;
	}
	opcUAInfoVar.Format = (BYTE)opcInfoVar.iFormat;
	opcUAInfoVar.DevIOType = (BYTE)opcInfoVar.iTypeDevIO;
	opcUAInfoVar.DevIOHandle = opcInfoVar.ulHandle;
	memmove(&opcUAInfoVar.Value, &opcInfoVar.Valeur, sizeof(_OPCDEVIO_VALUE));
	opcUAInfoVar.State = opcInfoVar.usEtat;
	memmove(&opcUAInfoVar.Time,&opcInfoVar.fTime,sizeof(FILETIME));
	memmove(opcUAInfoVar.Address, opcInfoVar.aucAddress, std::min(strlen((PSZ)opcInfoVar.aucAddress), sizeof(opcUAInfoVar.Address)));
	memmove(opcUAInfoVar.EquipmentParameters, opcInfoVar.aucEquipmentParameters, std::min(strlen((PSZ)opcInfoVar.aucEquipmentParameters), sizeof(opcUAInfoVar.EquipmentParameters)));
	opcUAInfoVar.IsHistory = opcInfoVar.bHisto;
	opcUAInfoVar.HasLowerBound = opcInfoVar.bAlarmLB;
	opcUAInfoVar.HasUpperBound = opcInfoVar.bAlarmUB;
	opcUAInfoVar.Periodicity = opcInfoVar.ulPeriodicity;
	opcUAInfoVar.LowerBound = opcInfoVar.dAlarmLowerBound;
	opcUAInfoVar.UpperBound = opcInfoVar.dAlarmUpperBound;
	opcUAInfoVar.TypeRecord = opcInfoVar.usTypeRecord;
	opcUAInfoVar.HistoValue = opcInfoVar.bHistoValue;
}

void OPCUAOpcToOpcUA (OPCUAEVENT& opcUAEvent, const OPCEVENT& opcEvent)
{
	memset(&opcUAEvent, 0, sizeof(OPCUAEVENT));
	memmove(opcUAEvent.Name, opcEvent.aucNomVar, std::min(strlen(opcEvent.aucNomVar), sizeof(opcUAEvent.Name)));
	memmove(opcUAEvent.Path, opcEvent.aucChemin, std::min(strlen(opcEvent.aucChemin), sizeof(opcUAEvent.Path)));
	opcUAEvent.DevIOHandle = opcEvent.ulHandle;
	opcUAEvent.Severity = opcEvent.severity;
	memmove(&opcUAEvent.Time,&opcEvent.fTime,sizeof(FILETIME));
	opcUAEvent.MessageLength = opcEvent.pcMessage ? strlen(opcEvent.pcMessage) : 0;
	opcUAEvent.NbValeurs = opcEvent.iNbValeurs;
}

DWORD WINAPI OPCUAClientRequestsProcessingThread (void *arg)
{
	while (1)
	{
		EventClientRequestSemaphore.wait();

		OPCUaScopedLock requestsQueueLocked(RequestsQueueMutex);

		while (!RequestsQueue.empty())
		{
			OPCUAPACKETANDBUFFER packetAndBuffer = RequestsQueue.front();
			{
				OPCUaScopedUnlock requestsQueueUnlocked(RequestsQueueMutex);
				OPCUAClientRequestProcessing(packetAndBuffer);
			}
			RequestsQueue.pop();
		}
	}
	return 0;
}

HANDLE OPCUALoadServerModule(CHAR *serverModulePathName)
{
	if (!checkFileSecurity(serverModulePathName))
	{
		logMsg( "OPCUALoadServerModule", "Error: <%s> not signed or invalid certificate", serverModulePathName );
		return NULL;
	}

	STARTUPINFO si;
	PROCESS_INFORMATION pi;

	memset(&si,0,sizeof(STARTUPINFO));
	si.cb = sizeof(STARTUPINFO);

	char environment[MAX_PATH+50];
	memset(environment, 0, sizeof environment);
	sprintf(environment, "DEVIO_PATH_BIN=%s", InitStructure.achPathBin);
	_putenv(environment); // Passer l'environnement a CreateProcess ne marche pas (Plante du serveur UA)
	sprintf(environment, "DEVIO_PATH_BASE=%s", InitStructure.achPathBase);
	_putenv(environment); // Passer l'environnement a CreateProcess ne marche pas (Plante du serveur UA)

	if (CreateProcess(NULL, serverModulePathName, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &pi))
		return pi.hProcess ;	

	return NULL;
}

bool OPCUASendInitRequest()
{
	OPCUAPACKET packet;
	memset(&packet, 0, sizeof(OPCUAPACKET));
	packet.Header.Code=PACKET_INIT;
	packet.Header.Len = sizeof(OPCUAHEADERPACKET) + sizeof(OPCUAINIT);
	memmove(packet.Init.ServerName, InitStructure.achNomServeur, std::min(strlen(InitStructure.achNomServeur), sizeof(packet.Init.ServerName)));
	memmove(packet.Init.Version, InitStructure.achVersion, std::min(strlen(InitStructure.achVersion), sizeof(packet.Init.Version)));
	memmove(packet.Init.Description, InitStructure.achDescription, std::min(strlen(InitStructure.achDescription), sizeof(packet.Init.Description)));
	packet.Init.WriteSameValue = InitStructure.bWriteSameValue == false ? 0:1;
	packet.Init.HistoricalSupported = InitStructure.bHisto == false ? 0:1;

	if (send(ServerSocket, (char*)&packet, packet.Header.Len, 0) == packet.Header.Len)
		return true;

	return false;
}

bool OPCUASendStopRequest()
{
	OPCUAPACKET packet;
	memset(&packet, 0, sizeof(OPCUAPACKET));
	packet.Header.Code=PACKET_STOP;
	packet.Header.Len = sizeof(OPCUAHEADERPACKET) + sizeof(OPCUAINIT);
	memmove(packet.Init.ServerName, InitStructure.achNomServeur, std::min(strlen(InitStructure.achNomServeur), sizeof(packet.Init.ServerName)));
	memmove(packet.Init.Version, InitStructure.achVersion, std::min(strlen(InitStructure.achVersion), sizeof(packet.Init.Version)));
	memmove(packet.Init.Description, InitStructure.achDescription, std::min(strlen(InitStructure.achDescription), sizeof(packet.Init.Description)));
	packet.Init.WriteSameValue = InitStructure.bWriteSameValue == false ? 0:1;

	if (send(ServerSocket, (char*)&packet, packet.Header.Len, 0) == packet.Header.Len)
		return true;

	return false;
}

bool OPCUASendKeepAlive ()
{
	OPCUAHEADERPACKET headerPacket;
	headerPacket.Code = PACKET_KEEPALIVE;
	headerPacket.Len = sizeof(OPCUAHEADERPACKET);
	if (send(ServerSocket, (char*)&headerPacket, headerPacket.Len, 0) == headerPacket.Len)
		return true;

	return false;
}
