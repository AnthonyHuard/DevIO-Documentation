/****************************************************************************/
//																			//
// CppHttp.dll																//
//																			//	
/****************************************************************************/
//																			//
// NOM DU FICHIER: CppHttp.cpp												//
//																			//	
//**************************************************************************//								
//																			//
// COMMENTAIRES:															//
//																			//
// Fichier envoi de requetes HTTP.											//
//																			//
//																			//
//**************************************************************************//
//																			//
// COMPILATION :															//
//																			//
// LIBRAIRIE   :	Standard Windows										//										
//																			//		
// REFERENCES  :															//
//																			//
//**************************************************************************//
//																			//
// (c) LABS Electronic S.A. - Le Roeuls -    			19/05/2005			//
//	Produit déposé LABS S.A													//
//																			//
// AUTEUR: J.RITOU	(technilog)												//
//																			//
/***************************************************************************/
#include <afx.h>
#include <afxwin.h>
#include <afxinet.h>
#include <stdio.h>


#define INTERF_HTTP extern "C" __declspec(dllexport)




INTERF_HTTP ULONG AxisSendHTTPRequest(LPCSTR strIP, LPCSTR strURL, LPCSTR strpwd, LPCSTR struser,USHORT usPort,PSZ pszResp,PUINT puiLenghtResp,UINT uiLenghtMax)
{
  CInternetSession aSession("Sample");
  CHttpConnection* pServer = NULL;
  CHttpFile* pFile = NULL;
  BYTE szBuff[64000];
  UINT nRead;
  ULONG ulErreur = 0;
  CString IP;
  CString URL;
  CString pwd;
  CString user;
  //PBYTE  pbyBuff;

	
	IP=strIP;
	URL=strURL;
	pwd=strpwd;
	user=struser;

  try
  {  // Open a connection to the Axis MPEG-2 video product
    pServer = aSession.GetHttpConnection(IP, (INTERNET_PORT)usPort, user, pwd);

    // Set the url to the url defined to set the parameter 
    //  (see the "Axis Camera API, HTTP - Interface Specification".)
    pFile = pServer->OpenRequest(CHttpConnection::HTTP_VERB_GET, URL);

    // Make the request
    pFile->SendRequest();

    // Check the response to the request
	DWORD dwResult;
    DWORD dwRet;
    pFile->QueryInfoStatusCode(dwRet);
	pFile->QueryInfo(HTTP_QUERY_CONTENT_LENGTH,dwResult,NULL);
 
	/*pbyBuff = (PBYTE) new char[2*dwResult];

	nRead = pFile->Read(pbyBuff,2*dwResult);*/
    nRead = pFile->Read(szBuff, 64000);
    szBuff[nRead] = '\0';

	if((pszResp)&&(uiLenghtMax != 0))
		memcpy(pszResp,szBuff,min((nRead+1),uiLenghtMax));

	*puiLenghtResp = nRead; 


	ulErreur = dwRet; 

    delete pFile;
    delete pServer;

    //CString aRet(szBuff);

	
 }
  catch (CInternetException* pEx)
  {
    char errorMessage[1024];
    pEx->GetErrorMessage(errorMessage, 1024);
    CString strMessage;
    strMessage.Format("The session failed (error = %u) \n%s",
                      pEx->m_dwError, errorMessage);
	ulErreur = pEx->m_dwError; 
    
  }
  aSession.Close();

return ulErreur;  
}
/*
INTERF_HTTP ULONG AxisSendHTTPRequest(LPCSTR strIP, LPCSTR strURL, LPCSTR strpwd, LPCSTR struser,USHORT usPort,PSZ pszResp,PUINT puiLenghtResp,UINT uiLenghtMax)
{
  CInternetSession aSession("Sample");
  CHttpConnection* pServer = NULL;
  CHttpFile* pFile = NULL;
  BYTE szBuff[1024];
  UINT nRead;
  ULONG ulErreur = 0;
  CString IP;
  CString URL;
  CString pwd;
  CString user;
	
	IP=strIP;
	URL=strURL;
	pwd=strpwd;
	user=struser;

  try
  {  // Open a connection to the Axis MPEG-2 video product
    pServer = aSession.GetHttpConnection(IP, (INTERNET_PORT)usPort, user, pwd);

    // Set the url to the url defined to set the parameter 
    //  (see the "Axis Camera API, HTTP - Interface Specification".)
    pFile = pServer->OpenRequest(CHttpConnection::HTTP_VERB_GET, URL);

    // Make the request
    pFile->SendRequest();

    // Check the response to the request
    DWORD dwRet;
    pFile->QueryInfoStatusCode(dwRet);
	pFile->QueryInfo(HTTP_QUERY_CONTENT_LENGTH,dwResult,NULL);
 
    nRead = pFile->Read(szBuff, 1024);
    szBuff[nRead] = '\0';

	if((pszResp)&&(uiLenghtMax != 0))
		memcpy(pszResp,szBuff,min((nRead+1),uiLenghtMax));

	*puiLenghtResp = nRead; 


	ulErreur = dwRet; 

    delete pFile;
    delete pServer;

    //CString aRet(szBuff);

	
 }
  catch (CInternetException* pEx)
  {
    char errorMessage[1024];
    pEx->GetErrorMessage(errorMessage, 1024);
    CString strMessage;
    strMessage.Format("The session failed (error = %u) \n%s",
                      pEx->m_dwError, errorMessage);
	ulErreur = pEx->m_dwError; 
    
  }
  aSession.Close();

return ulErreur;  
}*/
INTERF_HTTP ULONG AxisSendHTTPRequestFile(LPCSTR strIP, LPCSTR strURL, LPCSTR strpwd, LPCSTR struser,USHORT usPort,PSZ pszResp,PUINT puiLenghtResp,UINT uiLenghtMax,PSZ pszFile)
{
  CInternetSession aSession("Sample");
  CHttpConnection* pServer = NULL;
  CHttpFile* pFile = NULL;
  CFile  newFile;
  BYTE szBuff[1024];
  UINT nRead;
  ULONG ulErreur = 0;
  CString IP;
  CString URL;
  CString pwd;
  CString user;
  PBYTE  pbyBuff;
	
	IP=strIP;
	URL=strURL;
	pwd=strpwd;
	user=struser;

  try
  {  // Open a connection to the Axis MPEG-2 video product
    pServer = aSession.GetHttpConnection(IP, (INTERNET_PORT)usPort, user, pwd);

    // Set the url to the url defined to set the parameter 
    //  (see the "Axis Camera API, HTTP - Interface Specification".)
    pFile = pServer->OpenRequest(CHttpConnection::HTTP_VERB_GET, URL);

    // Make the request
    pFile->SendRequest();
	
    // Check the response to the request
	DWORD dwResult;
    DWORD dwRet;
    pFile->QueryInfoStatusCode(dwRet);
	pFile->QueryInfo(HTTP_QUERY_CONTENT_LENGTH,dwResult,NULL);
	pbyBuff = (PBYTE) new char[2*dwResult];

	nRead = pFile->Read(pbyBuff,2*dwResult);
	
	CFileException e;
	if(newFile.Open( pszFile,CFile::modeCreate |CFile::modeReadWrite,&e))
	{
		newFile.Write(pbyBuff,nRead);
		newFile.Close();
	}
	if((pszResp)&&(uiLenghtMax != 0))
		memcpy(pszResp,szBuff,min((nRead+1),uiLenghtMax));

	*puiLenghtResp = nRead; 


	ulErreur = dwRet; 


   // delete pFile;
    delete pServer;

    //CString aRet(szBuff);

	
  }
  catch (CInternetException* pEx)
  {
    char errorMessage[1024];
    pEx->GetErrorMessage(errorMessage, 1024);
    CString strMessage;
    strMessage.Format("The session failed (error = %u) \n%s",
                      pEx->m_dwError, errorMessage);
	ulErreur = pEx->m_dwError; 
    
  }
  aSession.Close();

return ulErreur;  
}



