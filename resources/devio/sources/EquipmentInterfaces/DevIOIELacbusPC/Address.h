#ifndef _Address_h_
#define _Address_h_

//adresse des blocs
#define AD_DEVICE_STATE  "BLOC_DEVICE"
#define AD_BLOC_REALTIME "BLOC_REALTIME"
#define AD_BLOC_HISTO	 "BLOC_HISTO"
//FR1000 Command
#define	AD_SHUTDONE		"_SHUTDONE"		// Command to shutdown the FR1000 (R/W) (Bool)
#define	AD_UPDATE_TIME	"_UPDATE_TIME"	// Command to set the time of FR1000 (R/W) (Bool)

//FR1000 State 
#define AD_Error		"_Error"		// Connection string status with FR1000 (R) (String)
#define AD_Com1Fault	"_Com1Fault"	// Communication card 1 failure (R) (Bool)
#define AD_Com2Fault	"_Com2Fault"	 // Communication card 2 failure (R) (Bool)
#define AD_Com3Fault	"_Com3Fault"	// Communication card 3 failure (R) (Bool)
#define AD_Com4Fault	"_Com4Fault"	// Communication card 4 failure (R) (Bool)
#define AD_Com5Fault	"_Com5Fault"	// Communication card 5 failure (R) (Bool)
#define AD_Com6Fault	"_Com6Fault"	// Communication card 6 failure (R) (Bool)
#define AD_Com7Fault	"_Com7Fault"	// Communication card 7 failure (R) (Bool)
#define AD_Com8Fault	"_Com8Fault"	// Communication card 8 failure (R) (Bool)
#define AD_Overflow		"_Overflow"		// Daily call number overflow (R) (Bool)
#define AD_S500Default	"_S500Default"	// Downgraded reporting transmission failure (R) (Bool)
#define AD_Scada1Fault	"_Scada1Fault"	// Supervisor 1 transmission failure (R) (Bool)
#define AD_Scada2Fault	"_Scada2Fault"	// Supervisor 2 transmission failure (R) (Bool)
#define AD_Scada3Fault	"_Scada3Fault"	// Supervisor 3 transmission failure (R) (Bool)
#define AD_Scada4Fault	"_Scada4Fault"	// Supervisor 4 transmission failure (R) (Bool)

//Device Command
#define AD_CNX_CMD1 "_CNX_CMD1"		// Command to connect the device on primary link (R/W) (Bool)
#define AD_CNX_CMD2 "_CNX_CMD2"		// Command to connect the device on secondary link (R/W) (Bool)
#define AD_CNX_TIME "_CNX_TIME"     // Command to set the connection time (R/W) (USHORT)

//Device State
#define Ad_LastCommunicationTime	"_LastCommunicationTime"   // Time of the last device connection (R) (ULONG)
#define AD_Default				"_Default"				// Default status (R) (Bool)
#define AD_PrimaryLinkFault     "_PrimaryLinkFault"		// Primary link failure (R) (Bool)
#define AD_SecondaryLinkFault   "_SecondaryLinkFault"	// Secondary link failure (R) (Bool)
#define AD_UnacknowledgedAlarm  "_UnacknowledgedAlarm"	// Presence of unacknowledged alarm(s) (R) (Bool)

//Data's 
#define AD_AI	"AI" //VAI[n] Analog input value (R or R/W for lacbus_RTU counter) (Double) 
#define AD_DI	"DI" //VDI[n] Digital input value (R) (Bool)  
#define AD_AO	"AO" //VAO[n] Analog output value (R/W) (Double)
#define AD_DO	"DO" //VDO[n] Digital output value (R/W) (Bool)
#define AD_TS	"TS" //TS[n] Télésignalisation) (R) (Bool)
#define AD_TM	"TM" //TM[n] Télémesure) (R) (USHORT)
#define AD_TL	"TL" //TL[n] Télécomptage) (R/W) (ULONG)
#define AD_TC	"TC" //TC[n] Télécommande) (R/W) (Bool)
#define AD_TR	"TR" //TR[n] Télémesure) (R) (USHORT)

//adresse de l'historique
#define AD_HISTO_DEVICE "HISTO_DEVICE" 



//"bilans S50" Archived Data's
#define AD_HTMAverage	"TMAverage" //HAIAverage[n] Average analog input value (R) (USHORT)
#define AD_HTMMax	"TMMax" //HAIMax[n] Maximum analog input value (R) (USHORT)
#define AD_HTMMin	"TMMin" //HAIMin[n] Minimum analog input value (R) (USHORT)
#define AD_HTLIndex	"TLIndex" //HCIIndex[n] Counter index value (R) (ULONG)
#define AD_HTLP1	"TLP1" //HCIP1[n] Counter value for period 1 (R) (ULONG)
#define AD_HTLP2	"TLP2" //HCIP2[n] Counter value for period 2 (R) (ULONG)
#define AD_HTLP3	"TLP3" //HCIP3[n] Counter value for period 3 (R) (ULONG)
#define AD_HTSCounter	"TSCounter" //HDICounter[n] Active event state counter value (R) (ULONG)
#define AD_HTSDuration	"TSDuration" //HDIDuration[n] Active state duration value (R) (ULONG)

#endif