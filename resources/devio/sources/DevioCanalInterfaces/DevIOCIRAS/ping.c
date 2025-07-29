/******************************************************************************\
* ping.c - Simple ping utility using SOCK_RAW
* 
*       This is a part of the Microsoft Source Code Samples.
*       Copyright 1996-1997 Microsoft Corporation.
*       All rights reserved.
*       This source code is only intended as a supplement to
*       Microsoft Development Tools and/or WinHelp documentation.
*       See these sources for detailed information regarding the
*       Microsoft samples programs.
\******************************************************************************/
#define _DEVIO_API_

#define INCL_BASE
#pragma pack(4)

#define WIN32_LEAN_AND_MEAN

#include <windows.h>
//#include "nsecure.h"

#include <winsock2.h>
#include <stdio.h>
#include <stdlib.h>
//#include <string.H>
//#include <io.h>

//#include <sys\types.h>
//#include <sys\stat.h>

//#include "DevIO.h"
//#include "DevIOKit.h"
//#include "DevIO_srv.h"

//#define APIRIC
#include <servren.h>
#include <serv.h>
#include "LNK.H"
#include "DevIORas.h"

#define DEVIO_OK 0
#define DEVIO_SYSTEM_ERROR 6
#define ICMP_ECHO 8
#define ICMP_ECHOREPLY 0

#define ICMP_MIN 8 // minimum 8 byte icmp packet (just header)

int i_G_Ret;

/* The IP header */
typedef struct iphdr {
	unsigned int h_len:4;          // length of the header
	unsigned int version:4;        // Version of IP
	unsigned char tos;             // Type of service
	unsigned short total_len;      // total length of the packet
	unsigned short ident;          // unique identifier
	unsigned short frag_and_flags; // flags
	unsigned char  ttl; 
	unsigned char proto;           // protocol (TCP, UDP etc)
	unsigned short checksum;       // IP checksum

	unsigned int sourceIP;
	unsigned int destIP;

}IpHeader;

//
// ICMP header
//
typedef struct _ihdr {
  BYTE i_type;
  BYTE i_code; /* type sub code */
  USHORT i_cksum;
  USHORT i_id;
  USHORT i_seq;
  /* This is not the std header, but we reserve space for time */
  ULONG timestamp;
}IcmpHeader;

//JR pour en cas de timeout faire un closesocket
SOCKET sockRaw;
//pour eviter de faire plusieur alllocation du timer
unsigned short usIdTimer = 0;

#define STATUS_FAILED 0xFFFF
#define DEF_PACKET_SIZE 32
#define MAX_PACKET 1024

#define xmalloc(s) HeapAlloc(GetProcessHeap(),HEAP_ZERO_MEMORY,(s))
#define xfree(p)   HeapFree (GetProcessHeap(),0,(p))

void fill_icmp_data(char *, int);
USHORT checksum(USHORT *, int);
int decode_resp(char *,int ,struct sockaddr_in *);

void Usage(char *progname){
  
  printf("Usage:\n");
  printf("%s <host> [data_size]\n",progname);
  printf("datasize can be up to 1Kb\n");
  ExitProcess(STATUS_FAILED);

}

VOID   HdlTimer(USHORT   usIdxTimer,  PVOID    pvContext)
{

	printf("\nDevioPing time out..");
	// tmer avant réponse donc erreur de réception
	//ExitProcess(STATUS_FAILED);
	closesocket(sockRaw);

}

VOID fairelemenage(VOID)
{
	WSACleanup();
}

int DevioPing(PSTR_PING pstrPing/*PSZ pszAdresse/*,PSZ pszParameter*/)
{

  WSADATA wsaData;
  //SOCKET sockRaw;
  struct sockaddr_in dest,from;
  struct hostent * hp;
  int bread,datasize;
  int fromlen = sizeof(from);
  int timeout = 1000;
  char *dest_ip;
  char icmp_data[MAX_PACKET];
  char recvbuf[MAX_PACKET];
  //char *icmp_data;
  //char *recvbuf;
  unsigned int addr=0;
  USHORT seq_no = 0;
  int bwrote;
  int iRet = DEVIO_SYSTEM_ERROR;

  i_G_Ret = iRet;
  //unsigned short usIdTimer;

  printf("\nDevioPing WSASocket... ");

  if (WSAStartup(MAKEWORD(2,1),&wsaData) != 0){
	printf("WSAStartup failed: %d\n",GetLastError());
	//ExitProcess(STATUS_FAILED);
	iRet = DEVIO_SYSTEM_ERROR;
	i_G_Ret = iRet;
	return iRet;
  }

  /*if (argc <2 ) {
	Usage(argv[0]);
  }*/
  pstrPing->sockRaw = WSASocket (AF_INET,
					   SOCK_RAW,
					   IPPROTO_ICMP,
					   NULL, 0,0);
  
  if (pstrPing->sockRaw == INVALID_SOCKET) {
	printf("WSASocket() failed: %d\n",WSAGetLastError());
	//ExitProcess(STATUS_FAILED);
	iRet = DEVIO_SYSTEM_ERROR;
	i_G_Ret = iRet;
	return iRet;
  }

  printf("\nDevioPing setsockopt SO_RCVTIMEO... ");

  timeout = 1000;

  bread = setsockopt(pstrPing->sockRaw,SOL_SOCKET,SO_RCVTIMEO,(char*)&timeout,
  					sizeof(timeout));
  if(bread == SOCKET_ERROR) {
  	printf("failed to set recv timeout: %d\n",WSAGetLastError());
	//ExitProcess(STATUS_FAILED);
	iRet = DEVIO_SYSTEM_ERROR;
	i_G_Ret = iRet;
	if(pstrPing->sockRaw)
	{
		closesocket(pstrPing->sockRaw);
	}
	return iRet;
  }

  printf("\nDevioPing WSASocket SO_SNDTIMEO... ");
  timeout = 1000;
  bread = setsockopt(pstrPing->sockRaw,SOL_SOCKET,SO_SNDTIMEO,(char*)&timeout,
  					sizeof(timeout));
  if(bread == SOCKET_ERROR) {
  	printf("failed to set send timeout: %d\n",WSAGetLastError());
	//ExitProcess(STATUS_FAILED);
	iRet = DEVIO_SYSTEM_ERROR;
	i_G_Ret = iRet;
	if(pstrPing->sockRaw)
	{
		closesocket(pstrPing->sockRaw);
	}
	return iRet;
  }
  memset(&dest,0,sizeof(dest));
	
  /*if(!usIdTimer)
	{	iRet = (INT)AllocTimer(HdlTimer, &usIdTimer,  
						 1000,	// la résolution d'une seconde
						 NULL);
	}
	*/			
	
		// on arme un time OUT car le recv ne le supporte pas..
		 //StartTimer(usIdTimer,FALSE,5000);

		  printf("\nDevioPing gethostbyname... ");

		  hp = gethostbyname(pstrPing->pszCmd/*argv[1]*/);

		  printf("\nDevioPing inet_addr... ");

		  if (!hp){
			addr = inet_addr(pstrPing->pszCmd/*argv[1]*/);
		  }
		  if ((!hp)  && (addr == INADDR_NONE) ) {
			printf("Unable to resolve %s\n",pstrPing->pszCmd/*argv[1]*/);
			//ExitProcess(STATUS_FAILED);
			iRet = DEVIO_SYSTEM_ERROR;
			i_G_Ret = iRet;
			//StopTimer(usIdTimer);
			if(pstrPing->sockRaw)
			{
				closesocket(pstrPing->sockRaw);
			}
			return iRet;
		  }

		  if (hp != NULL)
			  memcpy(&(dest.sin_addr),hp->h_addr,hp->h_length);
		  else
  			dest.sin_addr.s_addr = addr;

		  if (hp)
			  dest.sin_family = hp->h_addrtype;
		  else
			  dest.sin_family = AF_INET;

		  printf("\nDevioPing inet_ntoa... ");

		  dest_ip = inet_ntoa(dest.sin_addr);

		  /*if (argc >2) */
		  //datasize = atoi(pszParameter/*argv[2]*/);
			datasize = 0;
		  if (datasize == 0)
		  {
			  datasize = DEF_PACKET_SIZE;

		  }
		  /*else
			  datasize = DEF_PACKET_SIZE;*/
			
		  datasize += sizeof(IcmpHeader);  

		  //icmp_data = xmalloc(MAX_PACKET);
		  //recvbuf = xmalloc(MAX_PACKET);

		  if (!icmp_data) {
			printf("HeapAlloc failed %d\n",GetLastError());
			//ExitProcess(STATUS_FAILED);
			iRet = DEVIO_SYSTEM_ERROR;
			i_G_Ret = iRet;
			//StopTimer(usIdTimer);
			if(pstrPing->sockRaw)
			{
				closesocket(pstrPing->sockRaw);
			}
			return iRet;
		  }
  

		  memset(icmp_data,0,MAX_PACKET);
		  fill_icmp_data(icmp_data,datasize);

			((IcmpHeader*)icmp_data)->i_cksum = 0;
			((IcmpHeader*)icmp_data)->timestamp = GetTickCount();

			((IcmpHeader*)icmp_data)->i_seq = seq_no++;
			((IcmpHeader*)icmp_data)->i_cksum = checksum((USHORT*)icmp_data, 
													datasize);
			 printf("\nDevioPing sendto... ");

			bwrote = sendto(pstrPing->sockRaw,icmp_data,datasize,0,(struct sockaddr*)&dest,
							sizeof(dest));
			
			if (bwrote == SOCKET_ERROR)
				{
				if (WSAGetLastError() == WSAETIMEDOUT) 
	  				printf("timed out\n");
				
				printf("sendto failed: %d\n",WSAGetLastError());
				//ExitProcess(STATUS_FAILED);
				iRet = DEVIO_SYSTEM_ERROR;
				i_G_Ret = iRet;
				//StopTimer(usIdTimer);
				if(pstrPing->sockRaw)
				{
					closesocket(pstrPing->sockRaw);
				}
				return iRet;
				}

			fprintf(stdout,"Wrote %d = %d bytes\n",bwrote,datasize);
			
			 printf("\nDevioPing senrecvfrom... ");

		/*
			bread = recvfrom(pstrPing->sockRaw,recvbuf,MAX_PACKET,0,(struct sockaddr*)&from,
						 &fromlen);
		*/	
			bread = recv(pstrPing->sockRaw,recvbuf,MAX_PACKET,0);

			 
			 if (bread == SOCKET_ERROR)
				{
				if (WSAGetLastError() == WSAETIMEDOUT) 
	  				printf("timed out\n");

				printf("recvfrom failed: %d\n",WSAGetLastError());
				//ExitProcess(STATUS_FAILED);
				iRet = DEVIO_SYSTEM_ERROR;
				i_G_Ret = iRet;
				//StopTimer(usIdTimer);
				if(pstrPing->sockRaw)
				{
					closesocket(pstrPing->sockRaw);
				}
				return iRet;
				}
			
			printf("\nDevioPing decode_resp... ");

			iRet = decode_resp(recvbuf,bread,&from);
			i_G_Ret = iRet;
			//StopTimer(usIdTimer);
	


    printf("\nDevioPing end");
	if(pstrPing->sockRaw)
	{
		closesocket(pstrPing->sockRaw);
	}

return iRet;
}
/* 
	The response is an IP packet. We must decode the IP header to locate 
	the ICMP data 
*/
int decode_resp(char *buf, int bytes,struct sockaddr_in *from) {

	IpHeader *iphdr;
	IcmpHeader *icmphdr;
	unsigned short iphdrlen;

	iphdr = (IpHeader *)buf;

	iphdrlen = iphdr->h_len * 4 ; // number of 32-bit words *4 = bytes

	if (bytes  < iphdrlen + ICMP_MIN) {
//		printf("Too few bytes from %s\n",inet_ntoa(from->sin_addr));
		printf("Too few bytes \n");
	}

	icmphdr = (IcmpHeader*)(buf + iphdrlen);

	if (icmphdr->i_type != ICMP_ECHOREPLY) {
		printf("non-echo type %d recvd\n",icmphdr->i_type);
		return(1);
	}
	if (icmphdr->i_id != (USHORT)GetCurrentProcessId()) {
		printf("someone else's packet!\n");
		return(1) ;
	}
/*
	printf("%d bytes from %s:",bytes, inet_ntoa(from->sin_addr));
*/
	printf(" icmp_seq = %d. ",icmphdr->i_seq);
	printf(" time: %d ms ",GetTickCount()-icmphdr->timestamp);
	printf("\n");
	return(0);
		
}


USHORT checksum(USHORT *buffer, int size) {

  unsigned long cksum=0;

  while(size >1) {
	cksum+=*buffer++;
	size -=sizeof(USHORT);
  }
  
  if(size ) {
	cksum += *(UCHAR*)buffer;
  }

  cksum = (cksum >> 16) + (cksum & 0xffff);
  cksum += (cksum >>16);
  return (USHORT)(~cksum);
}
/* 
	Helper function to fill in various stuff in our ICMP request.
*/
void fill_icmp_data(char * icmp_data, int datasize){

  IcmpHeader *icmp_hdr;
  char *datapart;

  icmp_hdr = (IcmpHeader*)icmp_data;

  icmp_hdr->i_type = ICMP_ECHO;
  icmp_hdr->i_code = 0;
  icmp_hdr->i_id = (USHORT)GetCurrentProcessId();
  icmp_hdr->i_cksum = 0;
  icmp_hdr->i_seq = 0;
  
  datapart = icmp_data + sizeof(IcmpHeader);
  //
  // Place some junk in the buffer.
  //
  memset(datapart,'E', datasize - sizeof(IcmpHeader));

}
