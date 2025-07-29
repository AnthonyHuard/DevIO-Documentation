// fonctiopn de connection ety de listen sur des socket pour vérifier la connexion RAS
#include "windows.h"
#include "stdio.h"

#include "connectlistensocket.h"






//CHAR	achHost[TCPIP_MAX_LEN_HOST+1];	// nom du distant pour simulation
BOOL SocketConnect(PCHAR achHost,USHORT usPort)
{
USHORT		usErreur= SIMULATION_ERROR_OPEN;
BOOL		bFound = FALSE;
INT			iErreur;
SOCKET	    skSocketService;
SOCKADDR_IN sinAdresseSocket;		// Adresse de la socket destinataire 
PHOSTENT	pheAdresseServeur;		// structure de paramètres lus dans le fichiers host
INT			iRcvBufferSize;
BOOL		bConnect=FALSE;			//code de retour "CONNECT" ou "NOT_CONNECT"    

	// création de la socket format d'échange :AF_INET type: SOCK_STREAM (point à point)
	// protocole particulier: 0 
	skSocketService = socket(AF_INET, SOCK_STREAM, 0); 

	if (skSocketService == INVALID_SOCKET)
	{
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();
	}
	else
	{
		// positionnement des options d'utilisation de la socket.
		iRcvBufferSize = TCPIP_LEN_BUFFER;	

		iErreur = setsockopt (skSocketService,
							  SOL_SOCKET,
							  SO_RCVBUF, (char *) &iRcvBufferSize,
							  sizeof (iRcvBufferSize));
		
		if (iErreur == SOCKET_ERROR)
		{
			iErreur = WSAGetLastError();

			closesocket (skSocketService);
			skSocketService = INVALID_SOCKET;
		}
		else
		{
			pheAdresseServeur = gethostbyname(achHost);

			if (pheAdresseServeur == NULL)
			{
				// on referme la socket
				closesocket (skSocketService);
				skSocketService = INVALID_SOCKET;
			}
			else 
			{
				// Préparation de l'adresse de la socket destinataire 
				// renseignement de la structure sockaddr_in
				memcpy((char FAR *)&sinAdresseSocket.sin_addr,
						pheAdresseServeur->h_addr,
						pheAdresseServeur->h_length);

				sinAdresseSocket.sin_family = AF_INET;

				sinAdresseSocket.sin_port = htons((u_short)usPort);
				strncpy(sinAdresseSocket.sin_zero, "00000000", 8);

				// on se connecte
				iErreur = connect(skSocketService, (PSOCKADDR)&sinAdresseSocket,
													sizeof(sinAdresseSocket)); 
				
				if (iErreur == SOCKET_ERROR)
				{
					/** on détaille le code de l'erreur **/
					iErreur = WSAGetLastError();

					closesocket (skSocketService);
					skSocketService = INVALID_SOCKET;
					printf("\nTEST de connection : \n NON_CONNECTE A [%s] PORT [%d]\nCODE ERREUR [%d]",
							achHost,usPort,iErreur);

				}
				else
				{
					printf("\nTEST de connection : \n CONNECTE A [%s] PORT [%d]",achHost,usPort);
					bConnect=TRUE;
					//on fait une connection
					closesocket (skSocketService);
				}
			}
		}
	}
return(bConnect);
}	


VOID SocketReceive( SOCKET skSocketService)
{
USHORT		usErreur= SIMULATION_ERROR_OPEN;
BYTE		abyBuffer[TCPIP_LEN_BUFFER+1];		// message en cours de reconstitution.
INT			iNbCar =0;

	memset(abyBuffer,0,sizeof(abyBuffer));

	do{
		Sleep(SIMULATION_CONNECT_PERIODICITY);
		// Fonction bloquante de reception
		iNbCar = recv(skSocketService,abyBuffer,TCPIP_LEN_BUFFER, NO_FLAGS_SET);

		// si pas d erreur de reception socket et des caractères reçus		
	}while((iNbCar!=0)&&(iNbCar != SOCKET_ERROR));

	
}


USHORT SocketListenAccept(USHORT	usPort,
						  SOCKET *pskSocketService,SOCKET *pskSocketEcoute) 
{
USHORT				usErreur= SIMULATION_ERROR_OPEN;
BOOL				bFound = FALSE;
INT					iErreur;
SOCKET				skSocketService;
SOCKET				skSocketEcoute;					// Contexte de la socket utile au thread d'écoute;
INT					iLongueurEcoute;
INT					iLongueurService;
SOCKADDR_IN			sinAdresseSocketEcoute;		// Adresse de la socket d'écoute
SOCKADDR_IN			sinAdresseSocketService;		// Adresse de la socket de service
BOOL				bOption;

	// création de la socket format d'échange :AF_INET type: SOCK_STREAM (point à point)
	// protocole particulier: 0 
	skSocketEcoute = socket(AF_INET, SOCK_STREAM, 0); 

	if (skSocketEcoute == INVALID_SOCKET)
	{
		/** on détaille le code de l'erreur **/
		iErreur = WSAGetLastError();
	}
	else
	{
		// positionnement de la structure d'adresse 
		sinAdresseSocketEcoute.sin_family = AF_INET;
		sinAdresseSocketEcoute.sin_addr.s_addr = INADDR_ANY;

		sinAdresseSocketEcoute.sin_port = htons((u_short)usPort);	
		strncpy(sinAdresseSocketEcoute.sin_zero, "00000000", 8);

		// Option pour pouvoir réutiliser la même adresse
		bOption = TRUE;

		iErreur = setsockopt (skSocketEcoute,
							  SOL_SOCKET,
							  SO_REUSEADDR, 
							  (char *) &bOption,
							  sizeof (bOption));
		
		if (iErreur == SOCKET_ERROR)
		{
			iErreur = WSAGetLastError();
			closesocket (skSocketEcoute);

			skSocketEcoute = INVALID_SOCKET;
		}
		else
		{
			/** attachement de la socket à une adresse **/
			iErreur = bind(skSocketEcoute, (PSOCKADDR)&sinAdresseSocketEcoute, sizeof(sinAdresseSocketEcoute));
			
			if (iErreur)
			{
				/** on détaille le code de l'erreur **/
				iErreur = WSAGetLastError();
			}
			else
			{
				/** obtention du nom de la socket **/
				iLongueurEcoute = sizeof(SOCKADDR_IN);

				iErreur = getsockname(skSocketEcoute,
										(PSOCKADDR)&sinAdresseSocketEcoute, &iLongueurEcoute);
				if (iErreur)
				{
					/** on détaille le code de l'erreur **/
					iErreur = WSAGetLastError();
				}

				else
				{
					//usPort = ntohs(sinAdresseSocketEcoute.sin_port);
					/** création de la file de connexions pendantes **/
					printf("\n Simulation : attente du distant...");
					iErreur = listen(skSocketEcoute,SOMAXCONN);

					if (iErreur)				
					{
						/** on détaille le code de l'erreur **/
						iErreur = WSAGetLastError();
					}

					else
					{
						iLongueurService = sizeof(sinAdresseSocketService);

						/** on récupère l'adresse dans le domaine Internet de la socket crée par le client **/
						skSocketService = accept(skSocketEcoute, 
												 (PSOCKADDR)&sinAdresseSocketService, &iLongueurService);
						if (skSocketService == INVALID_SOCKET)
						{
							/** on détaille le code de l'erreur **/
							iErreur = WSAGetLastError();
						}
						else
						{
							// Connexion etablie !!!!!!!!!!!!!
							usErreur = SIMULATION_OK;
							printf("\n Simulation operationnelle...\n\n");
						}
					}
				}
			}
		}
	}

	// retourner la socket...
	*pskSocketService =  skSocketService;
	*pskSocketEcoute  =  skSocketEcoute;
	// on ferme la socket d'écoute locale : on ne prend qu'une connexion...
	

return(usErreur);
}



//JR ThreadSocketListenAcceptReceive
DWORD WINAPI ThreadSocketListenAcceptReceive(PUSHORT pusPort)
{
SOCKET				skSocketService;
SOCKET				skSocketEcoute;
USHORT				usErreur = SIMULATION_ERROR_OPEN;
BOOL				bConnect = FALSE;
	do
	{
		// par défaut, non connecté
		bConnect = FALSE ;

		while(!bConnect) 
		{
			// on tente de se connecter à la socket, tant qu'il n'y a pas une ereur irremédiable !!
			usErreur = SocketListenAccept(*pusPort,&skSocketService,&skSocketEcoute);

			if(usErreur == SIMULATION_ERROR_OPEN)
			{
				// pas d'erreur critique, mais equipement non connecté pour l'instant..
				// on reprendra plus tard la connexion
				Sleep(SIMULATION_CONNECT_PERIODICITY);
			}
			else if(usErreur == SIMULATION_OK)
			{
				bConnect = TRUE ; //  connecté
				usErreur = SIMULATION_OK;
			}
		}

	
		SocketReceive(skSocketService);
		// si on a une erreur, on considère déconnecté
		bConnect = FALSE;	
		// sur erreur on ferme la socket de service : elle sera recréer.
		closesocket(skSocketService);
		closesocket(skSocketEcoute);

	// tant que l'on veut rester en attente des connexion -AUTOCNX dans les paramètres
	}while(1); 

	return 0;
}