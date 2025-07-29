#pragma warning (disable: 4786)

/*******select.c*********/
/*******Using select() for I/O multiplexing */
#include <stdio.h>
#include <stdlib.h>
#include <winsock2.h>
#include <string.h>
#include <sys/types.h>

#include <map>
#include <string>

/* port we're listening on */

int main(int argc, char *argv[])
{
	if (argc < 2)
	{
		printf("Usage: %s <numéro de port>\n", argv[0]);
		return -1;
	}
	WSADATA data;
	WSAStartup(0x202, &data);


	/* master file descriptor list */
	fd_set master;
	/* temp file descriptor list for select() */
	fd_set read_fds;
	/* server address */
	struct sockaddr_in serveraddr;
	/* client address */
	struct sockaddr_in clientaddr;
	/* maximum file descriptor number */
	int fdmax;
	/* listening socket descriptor */
	int listener;
	/* newly accept()ed socket descriptor */
	int newfd;
	/* buffer for client data */
	char buf[1024];
	int nbytes;
	/* for setsockopt() SO_REUSEADDR, below */
	int yes = 1;
	int addrlen;
	int i, j;
	/* clear the master and temp sets */
	FD_ZERO(&master);
	FD_ZERO(&read_fds);

	/* get the listener */
	if((listener = socket(AF_INET, SOCK_STREAM, 0)) == -1)
	{
		perror("Server-socket() error!");
		/*just exit!*/
		exit(1);
	}
	printf("Server-socket() is OK...\n");
	/*"address already in use" error message */
	if(setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, (const char *)&yes, sizeof(int)) == -1)
	{
		perror("Server-setsockopt() error!");
		exit(1);
	}
	printf("Server-setsockopt() is OK...\n");

	/* bind */
	serveraddr.sin_family = AF_INET;
	serveraddr.sin_addr.s_addr = INADDR_ANY;
	serveraddr.sin_port = htons(atoi(argv[1]));
	memset(&(serveraddr.sin_zero), '\0', 8);

	if(bind(listener, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1)
	{
		perror("Server-bind() error!");
		exit(1);
	}
	printf("Server-bind() is OK...\n");

	/* listen */
	if(listen(listener, 10) == -1)
	{
		perror("Server-listen() error!");
		exit(1);
	}
	printf("Server-listen() is OK...\n");

	/* add the listener to the master set */
	FD_SET(listener, &master);
	/* keep track of the biggest file descriptor */
	fdmax = listener; /* so far, it's this one*/

	std::map<int,std::string> buffers;

	/* loop */
	for(;;)
	{
		/* copy it */
		read_fds = master;

		if(select(fdmax+1, &read_fds, NULL, NULL, NULL) == -1)
		{
			perror("Server-select() error!");
			exit(1);
		}
		printf("Server-select() is OK...\n");

		/*run through the existing connections looking for data to be read*/
		for(i = 0; i <= fdmax; i++)
		{
			if(FD_ISSET(i, &read_fds))
			{ /* we got one... */
				if(i == listener)
				{
					/* handle new connections */
					addrlen = sizeof(clientaddr);
					if((newfd = accept(listener, (struct sockaddr *)&clientaddr, &addrlen)) == -1)
					{
						perror("Server-accept() error!");
					}
					else
					{
						printf("Server-accept() is OK...\n");

						FD_SET(newfd, &master); /* add to master set */
						if(newfd > fdmax)
						{ /* keep track of the maximum */
							fdmax = newfd;
						}
						printf("%s: New connection from %s on socket %d\n", argv[0], inet_ntoa(clientaddr.sin_addr), newfd);
					}
				}
				else
				{
					/* handle data from a client */
					if((nbytes = recv(i, buf, sizeof(buf), 0)) <= 0)
					{
						/* got error or connection closed by client */
						if(nbytes == 0)
							/* connection closed */
							printf("%s: socket %d hung up\n", argv[0], i);

						else
							perror("recv() error!");

						/* close it... */
						closesocket(i);
						/* remove from master set */
						FD_CLR(i, &master);
					}
					else
					{
						while (buffers[i].length() >= 4 && (buffers[i][0] != '\0' || buffers[i][1] != '\0' || buffers[i][2] != '\0' || buffers[i][3] != '\x01') )
							buffers[i].erase(0, 1);

						buffers[i].append(buf,nbytes);
						if (buffers[i].length() < 6)
							continue;

						while (buffers[i][0] != '\0' || buffers[i][1] != '\0' || buffers[i][2] != '\0' || buffers[i][3] != '\x01')
							continue;

						int len = (unsigned char)buffers[i][4] * 256 + (unsigned char)buffers[i][5];
						if (static_cast<int>(buffers[i].length()) < len + 6)
							continue;

						for (j = 0; j < len+6; ++j)
						{
							printf( "%02.2X ", (unsigned char)buffers[i][j] );
						}
						printf("\n");

						std::string reply = buffers[i].substr(0,12);
						std::swap(reply[8], reply[10]);
						std::swap(reply[9], reply[11]);
						if (buf[12] == 0x31)
						{
							reply.append("\x61\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0", 51);
							reply[5] = (char)57;
						}
						else if (buf[12] == 0x3A)
						{
							reply.append("\x6A\0", 2);
							reply[5] = (char)8;
						}
						else if (buf[12] == 0x3B)
						{
							reply.append("\x6B\0\0\0", 4);
							reply[5] = (char)10;
							reply[14] = buffers[i][14];
							reply[15] = buffers[i][15];
						}
						else if (buf[12] == 0x3C)
						{
							reply.append("\x6C\0", 2);
							reply[5] = (char)8;
						}
						else
						{
							reply += buffers[i].substr(12);
							reply[12] += '\x30';
						}
						send(i, reply.data(), reply.length(), 0);

						buffers[i].erase(0, len+6);
					}
				}
			}
		}
	}
	return 0;
}
