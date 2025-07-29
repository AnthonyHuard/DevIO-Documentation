/************************************************************
     
All rights reserved.
@1998,Cegelec,Levalois_Perret(France)
This computer program is protected under Copyright.Recipient is to retain the
program in confidence and is not permitted to copy , use,distribute,modify or
translate the program without autorization.  

 
      Projet      : Fip Device Manager NT
 
   Nom du fichier  : kufdm.h
  Description     : Primitives utilisateur fd FDM-NT

  

  CEGELEC - 5 ,Av. Newton 92140 Clamart - BTP/CCD/DT4


  Auteur		  : besse@cegelec-red.fr
*************************************************************/

#ifndef __KUFDM_H
#define __KUFDM_H

#include <windows.h>
#include <winioctl.h>


#include "user_opt.h"
#include "fdm.h"
#include "fdmtime.h"
#include "kfdm.h"


#ifdef __cplusplus
extern "C" {
#endif



 HANDLE 
 kfdm_create_contexte (  int Rank ) ;


 BOOL 
 kfdm_initialize_network (
	HANDLE hdevice ,
	const FDM_CONFIGURATION_SOFT *  U_soft,
	      FDM_CONFIGURATION_HARD *  U_hard,
	const FDM_IDENTIFICATION     *  U_ident );


BOOL
 kfdm_stop_network ( 
		HANDLE hdevice 
		);

 
 BOOL
 kfdm_ae_le_create ( 
		HANDLE hdevice ,
		int AE_LE_RANG , 
		int AE_LE_DIM
		);


 BOOL
 kfdm_ae_le_start ( 
		HANDLE hdevice ,
		int AE_LE_RANG  
		);


 BOOL
 kfdm_ae_le_stop ( 
		HANDLE hdevice ,
		int AE_LE_RANG  
		);


 BOOL
 kfdm_ae_le_delete ( 
		HANDLE hdevice ,
		int AE_LE_RANG  
		);

 BOOL
 kfdm_mps_var_create ( 
		HANDLE hdevice ,
		int AE_LE_RANG , 
		FDM_XAE *X
		);
typedef K_VAR_DATA K_FDM_MPS_VAR_DATA_LOC ;

typedef K_VAR_DATA K_FDM_MPS_VAR_DATA_FAR ;


 BOOL
 kfdm_mps_var_read_loc ( 
		HANDLE hdevice ,
		int                 AE_LE_RANG , 
		int                 VAR_RANG , 
		K_FDM_MPS_VAR_DATA_LOC   *Data_Buffer
		);

 BOOL
 kfdm_mps_var_write_loc ( 
		HANDLE 			hdevice ,
		int                 	AE_LE_RANG , 
		int                 	VAR_RANG ,
		int			Lg,
		USER_BUFFER_TO_READ 	Buffer
		);

typedef struct {
		int				Buffer ;
	 	OVERLAPPED 			gOverLapped ;
} KFDM_ABSTRACT_SYNCHRO_TYPE  ,*LPKFDM_ABSTRACT_SYNCHRO_TYPE;


 BOOL
 kfdm_mps_var_synchronize ( 
		HANDLE				hdevice ,
		LPKFDM_ABSTRACT_SYNCHRO_TYPE	InternalInfos ,			// must be residant during wait
		LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
		) ;

 BOOL
 kfdm_mps_var_read_far ( 
		HANDLE			hdevice ,
		int                	AE_LE_RANG , 
		int                 	VAR_RANG , 
		K_FDM_MPS_VAR_DATA_FAR   *Data_Buffer ,

		LPOVERLAPPED		InternalInfos,			// must be residant during wait
		LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
		) ;


 BOOL
 kfdm_mps_var_write_far ( 
		HANDLE hdevice ,
		int                 AE_LE_RANG , 
		int                 VAR_RANG ,
		int					Lg,
		USER_BUFFER_TO_READ Buffer,
		
		LPOVERLAPPED			InternalInfos ,		// must be residant during wait
		LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
		);



///////////////////////////////////////////////////////////////
 ///////////// BA
//////////////////////////////////////////////////////////////
  BOOL
	kfdm_ba_load_macrocycle_manual ( 
		HANDLE			hdevice ,
		int                 	BA_RANG , 

		int Nb_of_Liste, 
		int Nb_of_Instruction ,
		Ushort Label,
		const PTR_LISTS* ,
		const PTR_INSTRUCTIONS * 
		);

   BOOL
	kfdm_ba_load_macrocycle_fipconfb ( 
		HANDLE			hdevice ,
		int			BA_RANG , 
		const Ushort *		ba_fipconf
		) ;


BOOL  kfdm_ba_delete_macrocycle( HANDLE hdevice ,int RANG );

BOOL  kfdm_ba_start ( HANDLE hdevice ,int RANG ); 

BOOL  kfdm_ba_stop    (  HANDLE hdevice ); 

BOOL kfdm_ba_status 	( HANDLE hdevice , K_BA_INF_STATUS * );

BOOL kfdm_ba_commute_macrocycle ( HANDLE hdevice , int	BA_RANG ); 

BOOL kfdm_ba_set_priority ( HANDLE hdevice , Uchar Priority_Level ) ;


BOOL  
kfdm_ba_set_parameters (
	HANDLE hdevice ,
		enum _BA_SET_MODE  BA_Mode, 
		Uchar MAX_Subscriber,
		Uchar MAX_Priority 
);


/////////////////////////////////////////////////////////////////
////////// SM MPS
/////////////////////////////////////////////////////////////////

 BOOL  
kfdm_read_presence   (  
	HANDLE hdevice ,
	int							subscriber , 
	K_FDM_PRESENCE_VAR       *Data_Buffer ,	// must be residant during wait

	LPOVERLAPPED		gOverLapped,			// must be residant during wait
	LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
) ;


 BOOL  
kfdm_read_present_list    (  
	HANDLE hdevice ,
	K_FDM_PRESENT_LIST       *Data_Buffer ,	// must be residant during wait

	LPOVERLAPPED		gOverLapped,			// must be residant during wait
	LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
	)	;


 BOOL  
kfdm_read_report  	( 
	HANDLE hdevice ,
	int							subscriber , 
	K_FDM_REPORT_VAR        *Data_Buffer ,	// must be residant during wait

	LPOVERLAPPED		gOverLapped,			// must be residant during wait
	LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
	)	;
					

 BOOL  
kfdm_read_identification  	( 
	HANDLE hdevice ,
	int						subscriber , 
	K_KFDM_IDENT_VAR        *Data_Buffer ,	// must be residant during wait

	LPOVERLAPPED		gOverLapped,			// must be residant during wait
	LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
	)	;
					
 
 BOOL  
kfdm_read_ba_synchronize	( 
	HANDLE hdevice ,
	K_FDM_SYNCHRO_BA_VAR     *Data_Buffer ,	// must be residant during wait

	LPOVERLAPPED		gOverLapped,			// must be residant during wait
	LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
	) ;





/////////////////////////////////////////////////////////////////
////////// M E  S S A G E R I E
/////////////////////////////////////////////////////////////////


BOOL  
kfdm_messaging_to_rec_create(
	HANDLE hdevice ,						 
	int MSG_CTX_RANG , // [0..29]
	FDM_MESSAGING_TO_REC*
	);


BOOL  
kfdm_messaging_to_send_create(
	HANDLE hdevice ,						 
	int MSG_CTX_RANG , // [0..29]
	FDM_MESSAGING_TO_SEND*
	);


BOOL  
kfdm_messaging_fullduplex_create (
	HANDLE hdevice ,						 
	int MSG_CTX_RANG , // [0..29]
	FDM_MESSAGING_FULLDUPLEX *
	);


BOOL  
kfdm_send_message (
	HANDLE hdevice ,
	int MSG_CTX_RANG ,	// [0..29]
	K_FDM_MSG_TO_SEND*	 ,

	LPOVERLAPPED		gOverLapped,			// must be residant during wait
	LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 

	);


 BOOL  
kfdm_received_message (
	HANDLE hdevice ,
	int MSG_CTX_RANG ,	// [0..29]
	K_FDM_MSG_RECEIVED*	 ,

	LPOVERLAPPED		gOverLapped,			// must be residant during wait
	LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 

	);


BOOL  
kfdm_channel_delete (
	HANDLE hdevice ,						 
	Ushort Channel 
	) ;


BOOL  
kfdm_channel_create (
	HANDLE hdevice ,						 
	FDM_CHANNEL_PARAM *Channel 
	) ;


BOOL
kfdm_messaging_delete(
		HANDLE hdevice ,
		int MSG_CTX_RANG  // [0..29]
	);



//////////////////////////////////////////////////////
///////// Ulilitaires
//////////////////////////////////////////////////////
HINSTANCE  
kufdm_load_library ( void ) ;


void 
kufdm_format_message (
		HINSTANCE hlib 
		) ;


BOOL 
kufdm_get_subscriber_number ( 	
		HANDLE hdevice ,
		USHORT * Subscriber);



BOOL  
kfdm_switch_image (
	HANDLE hdevice ,						 
	K_FDM_IMAGE_NR *Value 
	) ;


BOOL  
kfdm_get_image (
	HANDLE hdevice ,						 
	K_FDM_IMAGE_NR *Value 
	) ;


BOOL  
kfdm_ae_le_get_state (
	HANDLE hdevice ,
	int					AE_LE_Rang	,
	K_FDM_AE_LE_STATE	*Buffer 
	) ;


/////////////////////////////////////////////////////////////////
////////// G E S T I O N   D E   L ' H E U R E
/////////////////////////////////////////////////////////////////

BOOL
kfdm_generic_time_initialize (
	HANDLE hdevice ,
	FDM_GENERIC_TIME_DEFINITION  *User_param
);


BOOL kfdm_generic_time_delete ( HANDLE hdevice  );


BOOL kfdm_generic_time_set_priority ( HANDLE hdevice , GT_PRIORITY  priority )  ;


BOOL kfdm_generic_time_set_candidate_for_election ( HANDLE hdevice , enum BOOLEAN  );


BOOL kfdm_generic_time_get_election_status ( HANDLE hdevice , EtatAbonnes * Buffer  );


BOOL
kfdm_valid_medium   ( HANDLE hdevice  , enum  _MEDIUM_DEF Valeur ) ;

///////////////////////////////////////////////////////
//// reserved ALSTOM
//////////////////////////////////////////////////////
 BOOL
 kfdm_physical_read ( 
		HANDLE hdevice ,
		int                 Address , 
		Ushort* Data_Buffer
		);



////////////////////////////////////////////////////
#ifdef __cplusplus
}
#endif


#define  Bus_Arbitrator__CREATE(Device,Numero,Label,Listes,Programme_BA) \
	kfdm_ba_load_macrocycle_manual(Device,Numero,\
		sizeof(Listes)/sizeof(PTR_LISTS),\
		sizeof(Programme_BA)/sizeof(PTR_INSTRUCTIONS),\
		Label,Listes,Programme_BA) 

#endif