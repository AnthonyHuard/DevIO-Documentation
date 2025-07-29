//**************************************************************************//
//																			//
// LabsDevioIEAxis.exe														//
//																			//	
//***************************************************************************/
//																			//
// NOM DU FICHIER: LabsDevioIEAxis.c										//
//																			//	
//**************************************************************************//								
//																			//
// COMMENTAIRES:															//
//																			//
// Fichier interfaces API AXIS sous requetes HTTP.							//
//																			//
// Fonction commandes URL par HTTP											//
//																			//
//**************************************************************************//
//																			//
// COMPILATION :															//
//																			//
// LIBRAIRIE   :	Standard Windows & Kit de librairie DEVIO				//										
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
//**************************************************************************//
#define _DEVIO_API_

#define INCL_BASE

#include <windows.h>	      

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <Wininet.h>
//#include "winhttp.h"

#include <sys\types.h>
#include <sys\stat.h>
#include <sys/timeb.h>

#include "DevIOCreateThread.h"
#include "devio.h"		
#include "DevIoKit.h"

//#include "DevIOHTTPlib.h"
#include "DevIOIEAxis.h"


extern USHORT DevIoAxisHTTPcmdMoveUp(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevIoAxisHTTPcmdMoveDown(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevIoAxisHTTPcmdMoveLeft(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevIoAxisHTTPcmdMoveRight(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevIoAxisHTTPcmdMoveUpLeft(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevIoAxisHTTPcmdMoveUpRight(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevIoAxisHTTPcmdMoveDownLeft(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevIoAxisHTTPcmdMoveDownRight(PDEVIO_SRV_WRITE pWriteData);

extern USHORT DevIoAxisHTTPcmdMoveRel(PDEVIO_SRV_WRITE pWriteData);

extern USHORT DevIoAxisHTTPcmdMovePos(PDEVIO_SRV_WRITE pWriteData);

extern USHORT DevIoAxisHTTPcmdFocus(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevIoAxisHTTPcmdIris(PDEVIO_SRV_WRITE pWriteData);

extern USHORT DevIoAxisHTTPcmdRelFocus(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevIoAxisHTTPcmdRelIris(PDEVIO_SRV_WRITE pWriteData);

extern USHORT DevIoAxisHTTPcmdAutoFocus(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevIoAxisHTTPcmdAutoIris(PDEVIO_SRV_WRITE pWriteData);

extern USHORT DevIoAxisHTTPcmdContinousPanTilt(PDEVIO_SRV_WRITE pWriteData);

//IO
extern	USHORT DevIoAxisHTTPIO(PDEVIO_SRV_READ pReadData,PSZ pszIO,PSZ pszCmdIO);

//enregistrement,restitution de position
extern	USHORT DevIoAxisHTTPcmdSavPosNum(PDEVIO_SRV_WRITE pWriteData);
extern	USHORT DevIoAxisHTTPcmdRazPosNum(PDEVIO_SRV_WRITE pWriteData);
extern	USHORT DevIoAxisHTTPcmdGoToPosNum(PDEVIO_SRV_WRITE pWriteData);
extern	USHORT DevIoAxisHTTPcmdSavPosName(PDEVIO_SRV_WRITE pWriteData);
extern	USHORT DevIoAxisHTTPcmdRazPosName(PDEVIO_SRV_WRITE pWriteData);
extern	USHORT DevIoAxisHTTPcmdGoToPosName(PDEVIO_SRV_WRITE pWriteData);

//reglage vitesse des moteurs
extern USHORT DevIoAxisHTTPcmdSpeed(PDEVIO_SRV_READ pReadData);

//lecture de parametres
extern USHORT DevIoAxisHTTPReadSpeed(PDEVIO_SRV_READ pReadData);
extern USHORT DevIoAxisHTTPReadPosition(PDEVIO_SRV_READ pReadData);
extern USHORT DevIoAxisHTTPReadPresetposcam(PDEVIO_SRV_READ pReadData);

//prise de photos
extern USHORT DevIoAxisHTTPcmdSnapShot(PDEVIO_SRV_READ pReadData);

//prise de video
extern USHORT DevIoAxisHTTPcmdVideoMjpg(PDEVIO_SRV_READ pReadData);

//fonctions de memorisation pour rejouer des commandes internes
extern USHORT DevIoAxisHTTPStartListCmd(PDEVIO_SRV_READ pReadData);
extern USHORT DevIoAxisHTTPStopListCmd(PDEVIO_SRV_READ pReadData);
extern USHORT DevIoAxisHTTPReplayListCmd(PDEVIO_SRV_READ pReadData);

extern USHORT DevIOAxisHTTPReadParamList(PDEVIO_SRV_READ pReadData);
extern USHORT DevioAxisHTTPparamBandwith(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageColorEnable(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageCompression(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageResolution(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageRotation(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSquarePixelEnabled(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageMPEGProfileLevel(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageMPEGVideoObjectType(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageMPEGConfigHeaderInterval(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageMPEGICount(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageMPEGPCount(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageMPEGBCount(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageMPEGResyncMarkerEnabled(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageMPEGUserDataEnabled(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageMPEGCyclicIblockRefresh(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageOverlayEnabled(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageOverlayXPOS(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageOverlayYPOS(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageRateControlMode(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageRateControlPriority(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageRateControlTargetBitRate(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageRateControlMaxFPS(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageRateControlMinFPS(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageRateControlMaxCompression(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageRateControlMinCompression(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageRateControlMaxBitrate(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageStreamDuration(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageStreamFPS(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageStreamNbrOfFrames(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageTextBGColor(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageTextClockEnabled(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageTextColor(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageTextDateEnabled(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageTextPosition(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageTextString(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageTextEnabled(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageTriggerDataIOEnabled(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageTriggerDataMotionLevelEnabled(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageTriggerDataMotionDetectionEnabled(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageTriggerDataVideoLossEnabled(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageTriggerDataUserTriggers(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSourceName(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSourceDayNight(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSourceDCIris(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorAFlowSensitivity(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorAutoSlowShutter(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorBackLightCompensation(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorBackLight(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorBrightness(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorColorLevel(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorContrast(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorExposurePriority(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorExposureWindow(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorExposure(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorGainThreshold(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorMaxExposureTime(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorMaxGain(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorNightVision(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorNoiseReduction(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorSharpness(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorShutter(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorStabilizer(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPparamImageSensorWhiteBalance(PDEVIO_SRV_WRITE pWriteData);
//fonction ki fait tous ce qui n'est pas encore supporter en paramétrage
extern USHORT DevioAxisHTTPFreeParam(PDEVIO_SRV_WRITE pWriteData);
//fonction ki fait tous ce qui n'est pas encore supporter en paramétrage mais mieu
extern USHORT DevioAxisHTTPFreeParamValue(PDEVIO_SRV_WRITE pWriteData);

extern USHORT DevioAxisHTTPFreeOutput(PDEVIO_SRV_WRITE pWriteData);
extern USHORT DevioAxisHTTPCmdOutput(PDEVIO_SRV_WRITE pWriteData);


DEVIO_CONTEXT sDevIoContext;						// contexte du programme.

// Version de l'IE HTTP
PSZ pszHTTPVersion = "V1.01";

typedef struct _DevIoUnollicitedDat{
	USHORT          usLength;
	PDEVIO_SRV_READ pReadData; // simulation de données non sollicitées.
}DEVIO_UNSOLLICITED_DATA, *PDEVIO_UNSOLLICITED_DATA ;

DEVIO_UNSOLLICITED_DATA DevioUnsollicitedData;
// pour utilisation de DEVIO dans RDS ou autre application spécifiques

//spooling
typedef struct{
	USHORT usSizeStruct;				// pour controle de cohérence des 
										// structure non partagée dans un include,
										// puisque non liée à un produit...
	CHAR auchSpoolSend[MAX_PATH+1];
	CHAR auchSpoolReceive[MAX_PATH+1];
}_RDS_IOCTRL_SET_INTERFACE_EQ,*_PRDS_IOCTRL_SET_INTERFACE_EQ;	


HANDLE  hDevIOThread;		// Handle du thread 

//**************************************************************************//
//																			//
//	DevIOAxisInterfaceEquipmentInitialisation:								//
//	Initialisation de l'interface equipement Axis							//
//																			//
//**************************************************************************//
USHORT	DevIOAxisInterfaceEquipmentInitialisation(PDEVIO_SRV_INIT_INTERFACE_EQ pInit)
{
USHORT usErreur = DEVIO_OK;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n\n Initialisation <%s>",sDevIoContext.aucInternalName);	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Data Base :  <%s> ",pInit->pszDataBase);
	
	// mémoriser le chemin pour les descriptions
	DevIOSetDataBasePath(pInit->pszDataBase);

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Board     :  <%s> ",pInit->sBoard.sHeader.aucName);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%s> ",pInit->sBoard.aucParameters);				
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%s> ",pInit->sBoard.aucAddress);	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%s> ",DevIOBoardType2Text(pInit->sBoard.usType));	
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Interface :  <%s> - H(%lu) - N(%u) ",
							pInit->sEquipmentInterface.sHeader.aucName,
							pInit->sEquipmentInterface.sHeader.hHandle,
							pInit->usInterfaceNumber);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n           :  <%s> ",pInit->sEquipmentInterface.aucDirFile);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%u> ",pInit->sEquipmentInterface.usNbMaxServices);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%s> ",pInit->sEquipmentInterface.aucSlaves);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%lu> ",pInit->sEquipmentInterface.ulTimeOut);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%u> ",pInit->sEquipmentInterface.usMaxRetry);
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n			 :  <%u> ",pInit->sEquipmentInterface.bScreen);

	sDevIoContext.bScreen = pInit->sEquipmentInterface.bScreen;
	
	// initialisation des statuts en retour
	pInit->sHeader.sStatus.usBoard = DEVIO_OK;

	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Initialisation de AXIS ..");
	DevIOScreenMsg(DEVIO_SCR_BLUE,"\n Initialisation de l'interface equipement: %s",(!usErreur)?"SUCCES":"ECHEC");
	pInit->sHeader.sStatus.usEquipmentInterface = usErreur;
	
	

return(usErreur);
}

//**************************************************************************//
//																			//
//	DevIOAxisReadData:														//																		//
//	Lecture de parametres Axis												//
//																			//
//**************************************************************************//
USHORT DevIOAxisReadData(USHORT usRid,PDEVIO_SRV_READ pReadData)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
USHORT usCmp;
struct _timeb sTimePtr ;

	//

	if((strcmp(pReadData->aucBlocAddress,"INPUT_STATE")==0)||
	   (strncmp(pReadData->sObject[0].aucAddress,"INPUT_STATE",strlen("INPUT_STATE"))==0) ) 
    {
		usErreur = DevIoAxisHTTPIO(pReadData,"input","checkactive");		
	}
	else if((strcmp(pReadData->aucBlocAddress,"INPUT_VAL")==0)||
			(strncmp(pReadData->sObject[0].aucAddress,"INPUT_VAL",strlen("INPUT_VAL"))==0)  )
	{
		usErreur = DevIoAxisHTTPIO(pReadData,"input","check");
	}
	else if((strcmp(pReadData->aucBlocAddress,"OUTPUT_STATE")==0)||
			(strncmp(pReadData->sObject[0].aucAddress,"OUTPUT_STATE",strlen("OUTPUT_STATE"))==0) ) 
    {
		usErreur = DevIoAxisHTTPIO(pReadData,"output","checkactive");	
	}
	else if((strcmp(pReadData->aucBlocAddress,"OUTPUT_VAL")==0)||
			(strncmp(pReadData->sObject[0].aucAddress,"OUTPUT_VAL",strlen("OUTPUT_VAL"))==0)  )
	{
		usErreur = DevIoAxisHTTPIO(pReadData,"output","check");	
	}
	else if(strncmp(pReadData->sObject[0].aucAddress,"SPEED",strlen("SPEED"))==0)  
	{
		usErreur = DevIoAxisHTTPReadSpeed(pReadData);	
	}
	else if(strncmp(pReadData->aucBlocAddress,"POSITION",strlen("POSITION"))==0)  
	{
		usErreur = DevIoAxisHTTPReadPosition(pReadData);	
	}
	else if(strncmp(pReadData->sObject[0].aucAddress,"PRESETPOSCAM",strlen("PRESETPOSCAM"))==0)  
	{
		usErreur = DevIoAxisHTTPReadPresetposcam(pReadData);	
	}
	else if(strcmp(pReadData->aucBlocAddress,"PARAM_LIST")==0)
	{
		usErreur = DevIOAxisHTTPReadParamList(pReadData);
	}
	else
		usErreur = DEVIO_NOT_SUPPORTED;
	// initialisation des statuts en retour
	pReadData->sHeader.sStatus.usBoard = DEVIO_OK;
	pReadData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pReadData->sHeader.sStatus.usEquipment = usErreur ;
	
	for(usCmp = 0;usCmp < pReadData->usNumberOfData;usCmp++ )
	{
		if(usErreur)
		{
			pReadData->sObject[usCmp].usState = usErreur;
		}
		// Datation courante
		_ftime( &sTimePtr );
		pReadData->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
		pReadData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
	}				
	
	
return(usErreur);
}
//**************************************************************************//
//																			//
//	DevIOAxisWriteData:														//																		//
//	envoi de commandes Axis													//
//																			//
//**************************************************************************//

USHORT DevIOAxisWriteData(USHORT usRid,PDEVIO_SRV_WRITE pWriteData)
{
USHORT usErreur = DEVIO_NOT_SUPPORTED;
USHORT usCmp;
struct _timeb sTimePtr ;
	
	if(strchr(pWriteData->sObject[0].aucAddress,'.'))
	{
		usErreur = DevioAxisHTTPFreeParamValue(pWriteData);
	}
	// Cmd ptz Axis move=up, down, right, left, updown,...	 	
	else if(strcmp(pWriteData->sObject[0].aucAddress,"MOVE_UP")==0)
		usErreur = DevIoAxisHTTPcmdMoveUp(pWriteData);	
	else if(strcmp(pWriteData->sObject[0].aucAddress,"MOVE_DOWN")==0)
		usErreur = DevIoAxisHTTPcmdMoveDown(pWriteData);
	else if(strcmp(pWriteData->sObject[0].aucAddress,"MOVE_RIGHT")==0)
		usErreur = DevIoAxisHTTPcmdMoveRight(pWriteData);
	else if(strcmp(pWriteData->sObject[0].aucAddress,"MOVE_LEFT")==0)
		usErreur = DevIoAxisHTTPcmdMoveLeft(pWriteData);
	else if(strcmp(pWriteData->sObject[0].aucAddress,"MOVE_UPLEFT")==0)
		usErreur = DevIoAxisHTTPcmdMoveUpLeft(pWriteData);
	else if(strcmp(pWriteData->sObject[0].aucAddress,"MOVE_UPRIGHT")==0)
		usErreur = DevIoAxisHTTPcmdMoveUpRight(pWriteData);
	else if(strcmp(pWriteData->sObject[0].aucAddress,"MOVE_DOWNLEFT")==0)
		usErreur = DevIoAxisHTTPcmdMoveDownLeft(pWriteData);
	else if(strcmp(pWriteData->sObject[0].aucAddress,"MOVE_DOWNRIGHT")==0)
		usErreur = DevIoAxisHTTPcmdMoveDownRight(pWriteData);
	//mouvement en degres et incrementation du zoom par rapport à la position relative
	else if((strcmp(pWriteData->aucBlocAddress,"MOVE_REL")==0)||
			(strcmp(pWriteData->sObject[0].aucAddress,"MOVE_REL_PAN")==0)||
			(strcmp(pWriteData->sObject[0].aucAddress,"MOVE_REL_TILT")==0)||
			(strcmp(pWriteData->sObject[0].aucAddress,"MOVE_REL_ZOOM")==0)	)
		usErreur = DevIoAxisHTTPcmdMoveRel(pWriteData);
	//mouvement en degres et incrementation du zoom par rapport à la position (0,0,0)
	else if((strcmp(pWriteData->aucBlocAddress,"MOVE_POS")==0)||
			(strcmp(pWriteData->sObject[0].aucAddress,"MOVE_POS_PAN")==0)||
			(strcmp(pWriteData->sObject[0].aucAddress,"MOVE_POS_TILT")==0)||
			(strcmp(pWriteData->sObject[0].aucAddress,"MOVE_POS_ZOOM")==0)	)
		usErreur = DevIoAxisHTTPcmdMovePos(pWriteData);
	//reglage camera
	else if(strcmp(pWriteData->sObject[0].aucAddress,"FOCUS")==0)
		usErreur = DevIoAxisHTTPcmdFocus(pWriteData);
	else if(strcmp(pWriteData->sObject[0].aucAddress,"IRIS")==0)
		usErreur = DevIoAxisHTTPcmdIris(pWriteData);
	else if(strcmp(pWriteData->sObject[0].aucAddress,"REL_FOCUS")==0)
		usErreur = DevIoAxisHTTPcmdRelFocus(pWriteData);
	else if(strcmp(pWriteData->sObject[0].aucAddress,"REL_IRIS")==0)
		usErreur = DevIoAxisHTTPcmdRelIris(pWriteData);
	else if(strcmp(pWriteData->sObject[0].aucAddress,"AUTOFOCUS")==0)
		usErreur = DevIoAxisHTTPcmdAutoFocus(pWriteData);
	else if(strcmp(pWriteData->sObject[0].aucAddress,"AUTOIRIS")==0)
		usErreur = DevIoAxisHTTPcmdAutoIris(pWriteData);
	//mouvement continu
	else if(strcmp(pWriteData->aucBlocAddress,"CONTINUOUS_PAN_TILT")==0)
		usErreur = DevIoAxisHTTPcmdContinousPanTilt(pWriteData);

	//enregistrement restitution suppression de position par numéro
	else if(strcmp(pWriteData->sObject[0].aucAddress,"SAV_POS_NUM")==0)
		usErreur = DevIoAxisHTTPcmdSavPosNum(pWriteData);
	else if(strcmp(pWriteData->sObject[0].aucAddress,"RAZ_POS_NUM")==0)
		usErreur = DevIoAxisHTTPcmdRazPosNum(pWriteData);
	else if(strcmp(pWriteData->sObject[0].aucAddress,"GOTO_POS_NUM")==0)
		usErreur = DevIoAxisHTTPcmdGoToPosNum(pWriteData);

	//enregistrement restitution suppression de position par nom
	else if(strcmp(pWriteData->sObject[0].aucAddress,"SAV_POS_NAME")==0)
		usErreur = DevIoAxisHTTPcmdSavPosName(pWriteData);
	else if(strcmp(pWriteData->sObject[0].aucAddress,"RAZ_POS_NAME")==0)
		usErreur = DevIoAxisHTTPcmdRazPosName(pWriteData);
	else if(strcmp(pWriteData->sObject[0].aucAddress,"GOTO_POS_NAME")==0)
		usErreur = DevIoAxisHTTPcmdGoToPosName(pWriteData);

	//reglage vitesse des moteurs
	else if(strcmp(pWriteData->sObject[0].aucAddress,"SPEED")==0)
		usErreur = DevIoAxisHTTPcmdSpeed(pWriteData);

	//prise de photos
	else if(strcmp(pWriteData->aucBlocAddress,"SNAPSHOT")==0)
		usErreur = DevIoAxisHTTPcmdSnapShot(pWriteData);

	//enregistrenment de vidéo au format MJPG
	else if(strcmp(pWriteData->aucBlocAddress,"VIDEO_MJPG")==0)
		usErreur = DevIoAxisHTTPcmdVideoMjpg(pWriteData);
	//paramétrage caméra***
	else if(strncmp(pWriteData->sObject[0].aucAddress,"PARAM",strlen("PARAM"))==0)
	{
		//para bandwidth
		if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_BANDWIDTH")==0)
			usErreur = DevioAxisHTTPparamBandwith(pWriteData);
		//param Image appearance
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_COLOR_ENABLE")==0)
			usErreur = DevioAxisHTTPparamImageColorEnable(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_COMPRESSION")==0)
			usErreur = DevioAxisHTTPparamImageCompression(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_RESOLUTION")==0)
			usErreur = DevioAxisHTTPparamImageResolution(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_ROTATION")==0)
			usErreur = DevioAxisHTTPparamImageRotation(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_SQUARE_PIXEL_ENABLE")==0)
			usErreur = DevioAxisHTTPparamImageSquarePixelEnabled(pWriteData);
		//param Image MPEG
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_MPEG_PROFILE_LEVEL")==0)
			usErreur = DevioAxisHTTPparamImageMPEGProfileLevel(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_MPEG_VIDEO_OBJECT_TYPE")==0)
			usErreur = DevioAxisHTTPparamImageMPEGVideoObjectType(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_MPEG_CONFIG_HEADERINTERVAL")==0)
			usErreur = DevioAxisHTTPparamImageMPEGConfigHeaderInterval(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_MPEG_ICOUNT")==0)
			usErreur = DevioAxisHTTPparamImageMPEGICount(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_MPEG_PCOUNT")==0)
			usErreur = DevioAxisHTTPparamImageMPEGPCount(pWriteData);	
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_MPEG_BCOUNT")==0)
			usErreur = DevioAxisHTTPparamImageMPEGBCount(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_MPEG_RESYNC_MARKER_ENABLE")==0)
			usErreur = DevioAxisHTTPparamImageMPEGResyncMarkerEnabled(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_MPEG_USER_DATA_ENABLE")==0)
			usErreur = DevioAxisHTTPparamImageMPEGUserDataEnabled(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_MPEG_CYCLIC_IBLOCK_REFRESH")==0)
			usErreur = DevioAxisHTTPparamImageMPEGCyclicIblockRefresh(pWriteData);
		//param Overlay
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_OVERLAY_ENABLED")==0)
			usErreur = DevioAxisHTTPparamImageOverlayEnabled(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_OVERLAY_XPOS")==0)
			usErreur = DevioAxisHTTPparamImageOverlayXPOS(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_OVERLAY_YPOS")==0)
			usErreur = DevioAxisHTTPparamImageOverlayYPOS(pWriteData);
		//param image RateControl
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_RATECONTROL_MODE")==0)
			usErreur = DevioAxisHTTPparamImageRateControlMode(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_RATECONTROL_PRIORITY")==0)
			usErreur = DevioAxisHTTPparamImageRateControlPriority(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_RATECONTROL_TARGETBITRATE")==0)
			usErreur = DevioAxisHTTPparamImageRateControlTargetBitRate(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_RATECONTROL_MAXFPS")==0)
			usErreur = DevioAxisHTTPparamImageRateControlMaxFPS(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_RATECONTROL_MINFPS")==0)
			usErreur = DevioAxisHTTPparamImageRateControlMinFPS(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_RATECONTROL_MAXCOMPRESSION")==0)
			usErreur = DevioAxisHTTPparamImageRateControlMaxCompression(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_RATECONTROL_MINCOMPRESSION")==0)
			usErreur = DevioAxisHTTPparamImageRateControlMinCompression(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_RATECONTROL_MAXBITRATE")==0)
			usErreur = DevioAxisHTTPparamImageRateControlMaxBitrate(pWriteData);
		//param image STREAM
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_STREAM_DURATION")==0)
			usErreur = DevioAxisHTTPparamImageStreamDuration(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_STREAM_FPS")==0)
			usErreur = DevioAxisHTTPparamImageStreamFPS(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_STREAM_NBROFFRAMES")==0)
			usErreur = DevioAxisHTTPparamImageStreamNbrOfFrames(pWriteData);
		//param image text
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_TEXT_BGCOLOR")==0)
			usErreur = DevioAxisHTTPparamImageTextBGColor(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_TEXT_CLOCK_ENABLED")==0)
			usErreur = DevioAxisHTTPparamImageTextClockEnabled(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_TEXT_COLOR")==0)
			usErreur = DevioAxisHTTPparamImageTextColor(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_TEXT_DATE_ENABLED")==0)
			usErreur = DevioAxisHTTPparamImageTextDateEnabled(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_TEXT_POSITION")==0)
			usErreur = DevioAxisHTTPparamImageTextPosition(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_TEXT_STRING")==0)
			usErreur = DevioAxisHTTPparamImageTextString(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_TEXT_ENABLED")==0)
			usErreur = DevioAxisHTTPparamImageTextEnabled(pWriteData);
		//param image TriggerData
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_TRIGGERDATA_IOENABLED")==0)
			usErreur = DevioAxisHTTPparamImageTriggerDataIOEnabled(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_TRIGGERDATA_MOTIONDETECTIONENABLED")==0)
			usErreur = DevioAxisHTTPparamImageTriggerDataMotionDetectionEnabled(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_TRIGGERDATA_MOTIONLEVELENABLED")==0)
			usErreur = DevioAxisHTTPparamImageTriggerDataMotionLevelEnabled(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_TRIGGERDATA_VIDEOLOSSENABLED")==0)
			usErreur = DevioAxisHTTPparamImageTriggerDataVideoLossEnabled(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGE_TRIGGERDATA_USERTRIGGERS")==0)
			usErreur = DevioAxisHTTPparamImageTriggerDataUserTriggers(pWriteData);
		//param image source
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGESOURCE_NAME")==0)
			usErreur = DevioAxisHTTPparamImageSourceName(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGESOURCE_DAYNIGHT")==0)
			usErreur = DevioAxisHTTPparamImageSourceDayNight(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGESOURCE_DCIRIS")==0)
			usErreur = DevioAxisHTTPparamImageSourceDCIris(pWriteData);
		//param image source sensor
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_AFLOWSENSITIVITY")==0)
			usErreur = DevioAxisHTTPparamImageSensorAFlowSensitivity(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_AUTOSLOWSHUTTER")==0)
			usErreur = DevioAxisHTTPparamImageSensorAutoSlowShutter(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_BACKLIGHTCOMPENSATION")==0)
			usErreur = DevioAxisHTTPparamImageSensorBackLightCompensation(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_BACKLIGHT")==0)
			usErreur = DevioAxisHTTPparamImageSensorBackLight(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_BRIGHTNESS")==0)
			usErreur = DevioAxisHTTPparamImageSensorBrightness(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_COLORLEVEL")==0)
			usErreur = DevioAxisHTTPparamImageSensorColorLevel(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_CONTRAST")==0)
			usErreur = DevioAxisHTTPparamImageSensorContrast(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_EXPOSUREPRIORITY")==0)
			usErreur = DevioAxisHTTPparamImageSensorExposurePriority(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_EXPOSUREWINDOW")==0)
			usErreur = DevioAxisHTTPparamImageSensorExposureWindow(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_EXPOSURE")==0)
			usErreur = DevioAxisHTTPparamImageSensorExposure(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_GAINTHRESHOLD")==0)
			usErreur = DevioAxisHTTPparamImageSensorGainThreshold(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_MAXEXPOSURETIME")==0)
			usErreur = DevioAxisHTTPparamImageSensorMaxExposureTime(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_MAXGAIN")==0)
			usErreur = DevioAxisHTTPparamImageSensorMaxGain(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_NIGHTVISION")==0)
			usErreur = DevioAxisHTTPparamImageSensorNightVision(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_NOISEREDUCTION")==0)
			usErreur = DevioAxisHTTPparamImageSensorNoiseReduction(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_SHARPNESS")==0)
			usErreur = DevioAxisHTTPparamImageSensorSharpness(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_SHUTTER")==0)
			usErreur = DevioAxisHTTPparamImageSensorShutter(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_STABILIZER")==0)
			usErreur = DevioAxisHTTPparamImageSensorStabilizer(pWriteData);
		else if(strcmp(pWriteData->sObject[0].aucAddress,"PARAM_IMAGES_SENSOR_WHITEBALANCE")==0)
			usErreur = DevioAxisHTTPparamImageSensorWhiteBalance(pWriteData);
		else
			usErreur = DEVIO_NOT_SUPPORTED;
	}
	//free param (paramétrage libre
	else if(strcmp(pWriteData->sObject[0].aucAddress,"FREE_PARAM")==0)
	{
		usErreur = DevioAxisHTTPFreeParam(pWriteData);
	}
	//commander les sorties
	else if(strcmp(pWriteData->sObject[0].aucAddress,"FREE_CMD_OUTPUT")==0)
	{
		usErreur = DevioAxisHTTPFreeOutput(pWriteData);
	}
	else if(strncmp(pWriteData->sObject[0].aucAddress,"OUTPUT_VAL",strlen("OUTPUT_VAL"))==0)
	{
		usErreur = DevioAxisHTTPCmdOutput(pWriteData);
	}
	//rejouer des commandes
	else if(strcmp(pWriteData->aucBlocAddress,"START_LIST_CMD")==0)
		usErreur = DevIoAxisHTTPStartListCmd(pWriteData);
	else if(strcmp(pWriteData->aucBlocAddress,"STOP_LIST_CMD")==0)
		usErreur = DevIoAxisHTTPStopListCmd(pWriteData);
	else if(strcmp(pWriteData->aucBlocAddress,"REPLAY_LIST_CMD")==0)
		usErreur = DevIoAxisHTTPReplayListCmd(pWriteData);
	else
		usErreur = DEVIO_NOT_SUPPORTED;

	
	pWriteData->sHeader.sStatus.usBoard = DEVIO_OK;	
	pWriteData->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pWriteData->sHeader.sStatus.usEquipment = usErreur ;

	for(usCmp = 0;usCmp < pWriteData->usNumberOfData;usCmp++ )
	{
		pWriteData->sObject[usCmp].usState = usErreur;
		// Datation courante
		_ftime( &sTimePtr );
		pWriteData->sObject[usCmp].sTime.ulTimeT = sTimePtr.time ;
		pWriteData->sObject[usCmp].sTime.usMs = sTimePtr.millitm;
	}				

return(usErreur);
}

//**************************************************************************//
//																			//
//	main:																	//																		//
//	point d'entrée du programme												//
//	intitialisation des échange avec le serveur DEVIO						//
//																			//
//**************************************************************************//
VOID main(INT Argc,CHAR *Argv[] )
{
	__try
	{
		USHORT usCmp =0 ;
		USHORT usError = DEVIO_BAD_PARAMETERS;		// par défaut : simul pas d'arguments
		UCHAR  pszSource[DEVIO_NAME_LAYER+1];	// émetteur de la requête
		USHORT usRid;							// identifiant de la requête.
		USHORT usLength;						// longueur de la requête
		USHORT usPriority;						// priorité de la requête
		ULONG  ulId	;							// Identifiant unique de la requete.	
		PVOID  pRequest;						// pointeur sur les requêtes reçues.
		PDEVIO_SRV_IOCTRL_EQUIPMENT pCnx;
 
		DevIOScreenSet(TRUE); // à l'init on force l'affichage
			
		sDevIoContext.usSizeChunk = 1024 ;	 // par défaut :1 Ko rmq: sur Ethernet
												 // MTU = 1400-2*20 (entete tcp-ip)

		// l'interface est lancée par le serveur DevIO, après le DevIOStart du premier
		// client (qui est généralement le serveur OPC/DDE).
		while(usCmp < Argc)
		{

			if(stricmp(Argv[usCmp],"-SERVER")==0)
			{//MAJ 30/06
				// les interfaces reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(sDevIoContext.aucServerName,Argv[usCmp+1]);

				usCmp += 1 ;
			}

			if(stricmp(Argv[usCmp],"-NAME")==0)
			{
				// les interfaces reçoivent en argument leur nom (spécifié dans la DB
				// en configuration par l'utilisateur).
				// Ce nom doit être mémorisé.
				strcpy(sDevIoContext.aucInternalName,Argv[usCmp+1]);

				// il faut s'enregistrer dans DEVIO.
				usError = DevIOOpen(sDevIoContext.aucInternalName,sDevIoContext.aucServerName);

				usCmp += 1 ;
			}

			if(stricmp(Argv[usCmp],"-HANDLE")==0)
			{
				// les interfaces reçoivent en argument leur handle, pour information
				// Mémorisation facultative
				sDevIoContext.hHandle = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(stricmp(Argv[usCmp],"-NUMBER")==0)
			{
				// les interfaces reçoivent en argument leur indexe dans le type 
				// DEVIO_EQUIPMENT_INTERFACE. Pour information: mémorisation facultative
				sDevIoContext.usInterfaceNumber = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

		
			if(stricmp(Argv[usCmp],"-ZIP")==0)
			{
				//  mémorisation le flag de Zip, (!!actuellement aucun zippage réalisé par IE)
				if (atoi(Argv[usCmp+1]) > 0)
				{
					sDevIoContext.bZip = TRUE;
				}
				else
				{
					sDevIoContext.bZip = FALSE;
				}
				usCmp += 1 ;
			}

			if(stricmp(Argv[usCmp],"-PACK")==0)
			{
				//  mémorisation la taille des paquets (octet)
				sDevIoContext.uiSizePaket = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			
			}
			
			if(stricmp(Argv[usCmp],"-CHUNK")==0)
			{
				//  mémorisation la taille des buffer d'envoie de donnée¨(octet)
				sDevIoContext.usSizeChunk = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}

			if(stricmp(Argv[usCmp],"-PERIOD")==0)
			{
				//  mémorisation la periode de scrutation du repertoire d'arrivées
				sDevIoContext.ulPeriodicity = atoi(Argv[usCmp+1]);
				usCmp += 1 ;
			}


		usCmp += 1 ;	
		}

 		//  version 
		DevIOScreenMsg(DEVIO_SCR_RED,"\n(c) TECHNILOG 1999-2005 - HTTP Interface %s",pszHTTPVersion);
 		DevIOScreenMsg(DEVIO_SCR_RED,"\n <%s> - H(%lu) - N(%u) Server DevIO Connection %s \n",
							sDevIoContext.aucInternalName,
							sDevIoContext.hHandle,sDevIoContext.usInterfaceNumber,DevIOStatus2Text(usError));

		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Spooler %s ",(sDevIoContext.bSpool)?"ACTIF":"INACTIF");
		if (sDevIoContext.bSpool)
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Spooler send <%s>",sDevIoContext.auchSpoolSend);
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Spooler receive <%s>",sDevIoContext.auchSpoolReceive);
		}
		DevIOScreenMsg(DEVIO_SCR_BLACK,"\n Zip %u Packet size %lu PGP %u", sDevIoContext.bZip ,sDevIoContext.uiSizePaket,
											sDevIoContext.usPGP);


		if(!usError)
		{

			do{
				// on est déclaré dans le système DEVIO
				// on se place à l'écoute de demandes issues du serveur
				usError = DevIOReqWait(sDevIoContext.aucInternalName,
										pszSource,&usRid,&usLength,&usPriority,&ulId,
										DEVIO_REQUEST_WAIT);
				if(usError == DEVIO_OK)
				{
					// on alloue la taille
					pRequest = DevIOMemAlloc((ULONG)usLength);

					if(pRequest)
					{
						// une requête reçue: on la lit
						usError = DevIOReqReceiveId(sDevIoContext.aucInternalName,
															pszSource,&usRid,pRequest,
															&usLength,&usPriority,ulId);
					
						if(!usError)
						{
							// dump de la demande du serveur
							DevIOScreenReq(DEVIO_REQUEST,usRid,pRequest);

							// on traite la demande.
							switch(usRid)
							{
							case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
								// initialisation de l'interface equipement
								DevIOAxisInterfaceEquipmentInitialisation(pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
												usRid,pRequest,usLength,usPriority);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								
								// à partir de la, on tient compte de la demande de trace ou non
								DevIOScreenSet(sDevIoContext.bScreen);
								
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break;
							case DEVIO_RID_EQUIPMENT:	// commande de connexion logique équipement
								//cnx automatique de l'équipement dans le serveur
								pCnx = (PDEVIO_SRV_IOCTRL_EQUIPMENT) pRequest;
								pCnx->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
								DevIOReqSend(sDevIoContext.aucServerName,//cf RID_READ ??
												usRid,pRequest,usLength,usPriority);
								DevIOMemFree(pRequest);
								break;
							case DEVIO_RID_READ :

								DevIOAxisReadData(usRid,pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break ;
							case DEVIO_RID_WRITE :

								DevIOAxisWriteData(usRid,pRequest);
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);							
								break ;
							case DEVIO_RID_READ_DAYTIME:		
							case DEVIO_RID_WRITE_DAYTIME:		
							case DEVIO_RID_FILE:
							case DEVIO_RID_HISTORICAL:
								//non-implementer dans cette version

								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break ;
								
							case DEVIO_RID_STOP :
								// arret de DevIO
								sDevIoContext.bArret = TRUE ;
								DevIOScreenMsg(DEVIO_SCR_RED,"\n\n Arret............");
								usError = DEVIO_NO_OK; 
								((PDEVIO_SRV_INIT_INTERFACE_EQ)pRequest)->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break;

							default :
								// la demande est inconnue : on signale l'erreur dans le statut
								// On émet le compte rendu en retournant la requête complète
								DevIOReqSend(sDevIoContext.aucServerName,
													usRid,pRequest,usLength,usPriority);
								// dump de la réponse
								DevIOScreenReq(DEVIO_RESPONSE,usRid,pRequest);
								
								// on libère le service puisqu'il est acquitté
								DevIOMemFree(pRequest);
								break;
							}

						}
					}
				}

			}while((usError == DEVIO_OK) || (usError == DEVIO_NO_DATA));

			DevIOClose();
		}
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
}
