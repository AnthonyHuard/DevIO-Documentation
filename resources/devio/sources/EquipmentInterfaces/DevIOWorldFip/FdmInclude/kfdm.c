/************************************************************
     
All rights reserved.
@1998,Cegelec,Levalois_Perret(France)
This computer program is protected under Copyright.Recipient is to retain the
program in confidence and is not permitted to copy , use,distribute,modify or
translate the program without autorization.  
  
      Projet      : Fip Device Manager NT

  Nom du fichier  : kfdm.c
  Description     : Primitives d'acces au driver FDM-NT 

  CEGELEC - 5 ,Av. Newton 92140 Clamart - BTP/CCD/DT4

  Auteur		  : besse@cegelec-red.fr
*************************************************************/

#include <windows.h>
#include <winioctl.h>

#include "fdm.h"
#include "kufdm.h"
#include "stdio.h"

//////////////////////////////////////////////////////////////////////////////

HANDLE 
 kfdm_create_contexte (  int Slot ) 
{
 	HANDLE  hdevice ;
	char buffer[50];
	sprintf(buffer,"//./Fdm%02d",Slot);

	hdevice = CreateFile(buffer, 
		GENERIC_READ | GENERIC_WRITE | SYNCHRONIZE,
		FILE_SHARE_WRITE | FILE_SHARE_READ ,
		NULL ,
		OPEN_EXISTING , 
		FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING ,
		NULL);
 return  hdevice ;
}


static int 
ASNS( unsigned char    ap , unsigned char * cp , char * argument)
{
	int lg;

	*cp++ = ap;
	lg = strlen(argument);
	*cp++ = (char)lg;
	if (lg < 119 )  memcpy(cp,argument,lg);
	return (lg+2) ;

}



BOOL 
 kfdm_initialize_network (
	HANDLE hdevice ,
	const FDM_CONFIGURATION_SOFT *  U_soft,
	      FDM_CONFIGURATION_HARD *  U_hard,
	const FDM_IDENTIFICATION     *  U_ident )


{
	K_INIT InitBuffer;
	int CR_FDM;
	DWORD nb;
	BOOL B ;

 	OVERLAPPED 	   gOverLapped ;

InitBuffer.Mode		= U_soft->Mode;
InitBuffer.TSlot	= U_soft->TSlot;

InitBuffer.TIMER_CNT_REGISTER	= U_soft->User_responsability.TIMER_CNT_REGISTER;
InitBuffer.MODE_REGISTER		= U_soft->User_responsability.MODE_REGISTER;

InitBuffer.K_PHYADR = U_hard->K_PHYADR;
InitBuffer.MySegment= U_hard->MySegment;
InitBuffer.NumberOfThisBusArbitrator= U_hard->NumberOfThisBusArbitrator;
InitBuffer.GreatestNumberOfBusArbitrator= U_hard->GreatestNumberOfBusArbitrator;

{/******* formatage de la variable d'identification *****************/
	Uchar *cp ;
	unsigned int k0;

	cp = &InitBuffer.Ident[2];
/* codage  de la variable d'identification au format en ASN-1*/
/*80:=vendeur*/	
	if ( U_ident->Vendor_Name == NULL ) {
		SetLastError(  _ILLEGAL_IDENTIFICATION_PARAMETER | 0x80000000 );
		return 0;
	}
	cp += ASNS(( unsigned char ) 0x80,(unsigned char *)cp, U_ident->Vendor_Name );
	k0 = (unsigned int) (cp - &InitBuffer.Ident[0]);
	if (k0 > 126)  {
		SetLastError(  _ILLEGAL_IDENTIFICATION_LENGTH | 0x80000000 );
		return 0;
	}

/*81:=modele*/	
	if ( U_ident->Model_Name == NULL ) {
		SetLastError(  _ILLEGAL_IDENTIFICATION_PARAMETER | 0x80000000 );
		return 0;
	}
	cp += ASNS(( unsigned char ) 0x81,(unsigned char *)cp, U_ident->Model_Name );
	k0 = (unsigned int) (cp - &InitBuffer.Ident[0]);
	if (k0 > 126)  {
		SetLastError(  _ILLEGAL_IDENTIFICATION_PARAMETER | 0x80000000 );
		return 0;
	}

/*82*/	
	*cp++ = 0x82;
	*cp++ = 1;
	if ( U_ident->Revision == NULL ){
		SetLastError(  _ILLEGAL_IDENTIFICATION_PARAMETER | 0x80000000 );
		return 0;
	}
	*cp++ = * (unsigned char *) U_ident->Revision ;

/*83:=repere*/	

/*84:F.sec SM_MPS  La variable de rapport est imposee !!! */

/*85:F.SMS_Conform*/

/*86:F.MPS_Conform ; MMS_Conform ; DLL_Conform , PHY_Conform*/

/*8A:F.Vendor_Field ; libre constructeur */
	if ( U_ident->Vendor_Field != NULL ) {
		cp += ASNS(( unsigned char ) 0x8A,(unsigned char *)cp, U_ident->Vendor_Field );
		k0 = (unsigned int) (cp - &InitBuffer.Ident[0]);
		if (k0 > 126)  {
			SetLastError(  _ILLEGAL_IDENTIFICATION_LENGTH | 0x80000000 );
			return 0;
		}
	}
	
/*fin*/
	k0 = (unsigned int) (cp - &InitBuffer.Ident[0]);
	if (k0 > 126)  {
		SetLastError(  _ILLEGAL_IDENTIFICATION_LENGTH | 0x80000000 );
		return 0;
	}
	InitBuffer.Ident[0] = 0x50;
	InitBuffer.Ident[1] = (Uchar) k0;

	}

	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_INITIALIZE_NETWORK  ,		//dwIoControlCode
		&InitBuffer ,						//lpInBuffer     
		sizeof(InitBuffer) , 				//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if (B != 0) {
		if ( CR_FDM != 0 ) {
			SetLastError(  CR_FDM );
			return 0 ;		
		}
	}
	return B;


}


BOOL
 kfdm_stop_network ( 
		HANDLE hdevice 
		)
{
	char InBuffer[10];
	int CR_FDM;
	DWORD nb;
	BOOL B ;


 	OVERLAPPED 	   gOverLapped ;
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_STOP_NETWORK  ,		//dwIoControlCode
		&InBuffer ,						//lpInBuffer     
		sizeof(InBuffer) , 				//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if (B != 0) {
		if ( CR_FDM != 0 ) {
			SetLastError(  CR_FDM );
			return 0 ;		
		}
	}

	return B;


}

/////////////////////////////////////////////////////////////////////////////
BOOL
 kfdm_ae_le_create ( 
		HANDLE hdevice ,
		int AE_LE_RANG , 
		int AE_LE_DIM
		)
{
 	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	AE_LE_DEF S ;
	int CR_FDM;
	DWORD nb;

	S.AE_LE_Rang = AE_LE_RANG  ;
	S.AE_LE_Dim  = AE_LE_DIM;
	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_AE_LE_CREATE  ,		//dwIoControlCode
		&S ,						//lpInBuffer     
		sizeof(S) , 				//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;
}

//////////////////////////////////////////////////////////////////////////////
BOOL
 kfdm_ae_le_start ( 
		HANDLE hdevice ,
		int AE_LE_RANG  
		)
{
 	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	int CR_FDM;
	DWORD nb;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_AE_LE_START  ,		//dwIoControlCode
		&AE_LE_RANG ,				//lpInBuffer     
		sizeof(int) , 				//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;
}

//////////////////////////////////////////////////////////////////////////////
BOOL
 kfdm_ae_le_stop ( 
		HANDLE hdevice ,
		int AE_LE_RANG  
		)
{
 	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	int CR_FDM;
	DWORD nb;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_AE_LE_STOP  ,			//dwIoControlCode
		&AE_LE_RANG ,				//lpInBuffer     
		sizeof(int) , 				//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;
}

//////////////////////////////////////////////////////////////////////////////
BOOL
 kfdm_ae_le_delete ( 
		HANDLE hdevice ,
		int AE_LE_RANG  
		)
{
 	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	int CR_FDM;
	DWORD nb;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_AE_LE_DELETE  ,		//dwIoControlCode
		&AE_LE_RANG ,				//lpInBuffer     
		sizeof(int) , 				//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;
}


//////////////////////////////////////////////////////////////////////////////
BOOL
 kfdm_mps_var_create ( 
		HANDLE hdevice ,
		int AE_LE_RANG , 
		FDM_XAE *X
		)
{
	VAR_DEF   T;
	BOOL Cr ;
	DWORD nb;
	int CR_FDM;
	OVERLAPPED 	   gOverLapped ;

	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 


	T.AE_LE_Rang			= AE_LE_RANG;
	T.Position				= X->Type.Position; 
    T.Communication			= X->Type.Communication ;
	T.Scope					= X->Type.Scope;  
    T.With_Time_Var			= X->Type.With_Time_Var;
    T.Refreshment			= X->Type.Refreshment;
    T.Indication			= 0;
    T.Priority				= X->Type.Priority;
    T.RQa					= X->Type.RQa;
    T.MSGa					= X->Type.MSGa;
    T.ID					= X->ID;
    T.Var_Length			= X->Var_Length;
    T.Refreshment_Period	= X->Refreshment_Period;
    T.Promptness_Period		= X->Promptness_Period;
	T.Rank					= X->Rank ;		

	Cr = DeviceIoControl ( 
			hdevice , 				   
			IOCTL_MPS_VAR_CREATE  ,	  //dwIoControlCode 
			&T ,					  //lpInBuffer      
			sizeof(T) , 			  //nInBufferSize   
			&CR_FDM ,				  //lpOutBuffer     
			sizeof(int),			  //nOutBufferSize  
			&nb,					  //lpBytesReturned 
			&gOverLapped) ; 			  //lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return Cr ;
}

//////////////////////////////////////////////////////////////////////////////
BOOL
 kfdm_mps_var_read_loc ( 
		HANDLE hdevice ,
		int                 AE_LE_RANG , 
		int                 VAR_RANG , 
		K_FDM_MPS_VAR_DATA_LOC          *Data_Buffer
		)
{
	BOOL B ;
	OVERLAPPED 	   gOverLapped ;
	DWORD NumberOfBytesRead ;

	gOverLapped.Offset     = VAR_RANG ; 
	gOverLapped.OffsetHigh = 
		( ReadLocCodeOp << 24 ) | AE_LE_RANG  ; 
	gOverLapped.hEvent     = NULL; 

	B = ReadFile(
		hdevice ,					// handle of file to read 
		(void*)Data_Buffer,				// address of buffer that receives data  
		sizeof(K_FDM_MPS_VAR_DATA_LOC),	// DWORD nNumberOfBytesToRead,	 
		&NumberOfBytesRead,				// &NumberOfBytesRead,		
		&gOverLapped 
   );

	if (B == FALSE ) return B;

	if ( Data_Buffer->Last_Error != 0 ) {
		SetLastError(  Data_Buffer->Last_Error );
		return 0 ;		
	}

	return B;
}

/////////////////////////////////////////////////////////////////////////////
BOOL
 kfdm_mps_var_write_loc ( 
		HANDLE hdevice ,
		int                 AE_LE_RANG , 
		int                 VAR_RANG ,
		int					Lg,
		USER_BUFFER_TO_READ Buffer
		)
{
	BOOL B ;
	OVERLAPPED 	   gOverLapped ;
	DWORD NumberOfBytesWritten ;

	gOverLapped.Offset     = VAR_RANG ; 
	gOverLapped.OffsetHigh = 
		( WriteLocCodeOp << 24 ) | AE_LE_RANG  ; 
	gOverLapped.hEvent     = NULL ; 

	B = WriteFile(
		hdevice ,					// handle of file to read 
		Buffer,	 					// address of buffer that receives data  
		Lg,							// DWORD nNumberOfBytesToWrite,	 
		&NumberOfBytesWritten,		// &NumberOfBytesWritten,	
		&gOverLapped 
	);
	return B ;
}



/////////////////////////////////////////////////////////////////////////////
BOOL
 kfdm_mps_var_synchronize ( 
		HANDLE				hdevice ,
		LPKFDM_ABSTRACT_SYNCHRO_TYPE	Tmp ,		// must be residant during wait
		LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
		)

{

	BOOL B ;


	Tmp->gOverLapped.Offset     = 0 ; 
	Tmp->gOverLapped.OffsetHigh = 
		( SynchroWaitCodeOp << 24 ) | 0  ; 

	B = ReadFileEx (
      hdevice ,		// handle of file to read 
		&Tmp->Buffer,	// address of buffer that receives data  
		4,						//DWORD nNumberOfBytesToRead,	 
		&Tmp->gOverLapped ,
		lpCompletionRoutine
   );

   return B;

}


///////////////////////////////////////////////////////////////////////////////////
BOOL
 kfdm_mps_var_read_far ( 
		HANDLE						hdevice ,
		int							AE_LE_RANG , 
		int							VAR_RANG , 
		K_FDM_MPS_VAR_DATA_FAR		*Data_Buffer ,
		
		LPOVERLAPPED						gOverLapped,			// must be residant during wait
		LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
		)

{

	BOOL B ;

 	gOverLapped->Offset     = VAR_RANG ; 
	gOverLapped->OffsetHigh = 
		( ReadUnivCodeOp << 24 ) | AE_LE_RANG  ; 


	B = ReadFileEx (
      hdevice ,						// handle of file to read 
		(void*)Data_Buffer,			// address of buffer that receives data  
		sizeof(K_FDM_MPS_VAR_DATA_LOC),	// DWORD nNumberOfBytesToRead,	 
		gOverLapped ,
		lpCompletionRoutine
   );

   return B;

}

BOOL
 kfdm_mps_var_write_far ( 
		HANDLE hdevice ,
		int                 AE_LE_RANG , 
		int                 VAR_RANG ,
		int					Lg,
		USER_BUFFER_TO_READ Buffer,

		LPOVERLAPPED					gOverLapped ,			// must be residant during wait
		LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
		)
{
	BOOL B ;

 	gOverLapped->Offset     = VAR_RANG ; 
	gOverLapped->OffsetHigh = 
		( WriteUnivCodeOp << 24 ) | AE_LE_RANG  ; 
//	gOverLapped->hEvent     = (void *)(( AE_LE_RANG << 16 ) | VAR_RANG) ; 


	B = WriteFileEx (
      hdevice ,							// handle of file to read 
		(void*)Buffer,					// pointer to input buffer  
		Lg,								// number of bytes to write	 
		gOverLapped ,				 	// pointer to async. i/o data
		lpCompletionRoutine
   );

   return B;


}


////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////B A ////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////

#define LABEL           101   
#define END_BA          102



typedef struct {
		Ushort longueur;
		Ushort label_code;
		Ushort nom_label;
		Ushort lg_liste;
		Ushort LISTE[1];
		}FIPCONF;

typedef struct {
	Ushort ID ;
	Ushort Frame_Code ;
	} LIST ;

		     
typedef struct {
	Ushort Op_Code ;
	Ushort Param1 ;
	Ushort Param2 ;
	} BA_PRG ;
	
typedef struct { BA_PRG INST[1];
               } BA_TAB;


typedef struct { Ushort BA[1] ; } TYPE_BA;

typedef struct{
        int	 long_BA;
		_TABLE  *tab_AntiDup;
		Ushort  *ptr_id_dat_exist;	/* pointeur dans tab_ba */
		int	 index;

		TYPE_BA *tab_BA;
		Ushort   FFip_AntiDup;
		Ushort   mot_bidon;
	       } PRIVE_BA ;



BOOL
 kfdm_ba_load_macrocycle_fipconfb ( 
		HANDLE				hdevice ,
		int					Rang,
		const Ushort*		BA
		)
{
	BOOL B ;
	OVERLAPPED 	   gOverLapped ;
	DWORD NumberOfBytesWritten ;
	FIPCONF  *deb_fipconf;

	gOverLapped.Offset     = Rang ; 
	gOverLapped.OffsetHigh = 
		( WriteBA << 24 ) | 0  ; 
	gOverLapped.hEvent     = NULL; 

	deb_fipconf=  (FIPCONF*)BA ;
 

	B = WriteFile(
		hdevice ,					// handle of file to read 
		(void*)BA,	 				// address of buffer that receives data  
		deb_fipconf->longueur*2,	// DWORD nNumberOfBytesToWrite,	 
		&NumberOfBytesWritten,		// &NumberOfBytesWritten,	
		&gOverLapped 
	);
	return B ;
}



BOOL
	kfdm_ba_load_macrocycle_manual ( 
		HANDLE hdevice ,
		int			Rang,
		int Nb_of_Liste, 
		int Nb_of_Instruction ,
		Ushort Label_no,
		const PTR_LISTS *Listes ,
		const PTR_INSTRUCTIONS *Instructions
		)
{
//////////////

	  BOOL B;

	Ushort size_macro_cycle;
	Ushort size_all_listes=0;
	Ushort size_liste=0; 
	Ushort offset=0;
	Ulong V,V1;
	int i,j;
    int       no_list;
	Ushort   *ba_fipconf;
	FIPCONF  *deb_fipconf;
	BA_TAB   *ba_inst_fipconf; 
	const PTR_LISTS   *ptr_listes_user;
	Ushort   *ptr_list_fipconf;
   
   
 /* allocation zone memoire  pour mise en forme ba user en format Fipconf */
   	                            
 	                            
 /* calcul de la taille totale des  listes */
 ptr_listes_user= Listes;
 for (i=0 ; i< Nb_of_Liste ; i++,ptr_listes_user++){
 	 size_all_listes =size_all_listes+ptr_listes_user->List_Size;      
 }
 size_all_listes =size_all_listes /2;	/*taille en mots*/    
 size_macro_cycle = 5 +size_all_listes+( (Nb_of_Instruction+1) *3) ; 
 
  
  ba_fipconf=(Ushort*)malloc(size_macro_cycle*2);
  if(ba_fipconf ==NULL){
		/*§§§§§§§*/   	
        return (0);     
  }
  deb_fipconf=  (FIPCONF*)ba_fipconf;
  deb_fipconf->longueur   = size_macro_cycle;
  deb_fipconf->label_code = LABEL;
  deb_fipconf->nom_label  = Label_no;
  deb_fipconf->lg_liste   = size_all_listes;
  
  /* remplissage des listes */
  
  ptr_list_fipconf = &deb_fipconf->LISTE[0];
  ba_inst_fipconf  =(BA_TAB*) (ptr_list_fipconf+ size_all_listes) ;
  ptr_listes_user= Listes;
  
  for (i=0 ; i< Nb_of_Liste ; i++,ptr_listes_user++){ 
        size_liste= ptr_listes_user->List_Size ;
  	memcpy ( ptr_list_fipconf,ptr_listes_user->Ptr_List_Element,size_liste );
        ptr_list_fipconf=ptr_list_fipconf+ (size_liste /2);	 		    
  }

   /* remplissage instructions */  
    for (i=0 ; i< Nb_of_Instruction ; i++,Instructions++){
    	 ba_inst_fipconf->INST[i].Op_Code = Instructions->Op_Code;
    	switch (Instructions->Op_Code){ 
    	     case TEST_P:
    	     case NEXT_MACRO:
    		ba_inst_fipconf->INST[i].Param1=0;
    		ba_inst_fipconf->INST[i].Param2=0; 
    		break;
    	     case SEND_APER:
    	     case SEND_MSG:
    	     case BA_WAIT:
    	     case SYN_WAIT:
    	      V=  Instructions->Param1 ; 
    	      V= V/100;	/* temps fourni par user en micro secondes */
    	      V1=  V >>16;
    	      ba_inst_fipconf->INST[i].Param1 = (Ushort) V1;
    	      ba_inst_fipconf->INST[i].Param2= (Ushort) V;
    	       	    
    	     break;
    	     case SEND_LIST: 
    	          no_list =(int)Instructions->Param1;
    	          ptr_listes_user= Listes;
    	          size_liste =0;
    	          offset=0;
    	          for (j=0;j< no_list;j++){ 
       			 offset += ptr_listes_user->List_Size ;
    	           	 ptr_listes_user++;
    	          }	
    	          ba_inst_fipconf->INST[i].Param1=ptr_listes_user->List_Size/4;
    		  ba_inst_fipconf->INST[i].Param2=offset/2; 
    	     break;
    	     default:
    	     break;
         }
    }
    ba_inst_fipconf->INST[i].Op_Code = END_BA;
    ba_inst_fipconf->INST[i].Param1=0;
    ba_inst_fipconf->INST[i].Param2=0; 
  
{ /* Calcul_checksum */

	Ushort lg , i , j;
	Ushort *CK ;

 	i = 0 ;
	CK = ( Ushort * ) ba_fipconf ;
	lg = *CK ; 
	lg--;
	for (  j = 0 ; j < lg ; j++){
		i+=*CK++;
	}

	*CK =~i +1;

}
B = kfdm_ba_load_macrocycle_fipconfb ( hdevice ,Rang , ba_fipconf ) ;
    
  
 /* liberation table ba_fipconf  */
 free((char*)ba_fipconf );
 return( B );
                       
}


BOOL  kfdm_ba_delete_macrocycle(
		HANDLE hdevice ,
		int RANG
	)
{
 	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	int CR_FDM;
	DWORD nb;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_BA_DELETE  ,		//dwIoControlCode
		&RANG ,						//lpInBuffer     
		sizeof(int) , 				//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	return B;

}

BOOL  kfdm_ba_start  (  
		HANDLE hdevice ,
		int RANG
		  )
{
 	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	int CR_FDM;
	DWORD nb;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_BA_START  ,		//dwIoControlCode
		&RANG ,						//lpInBuffer     
		sizeof(int) , 				//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;

}

BOOL kfdm_ba_commute_macrocycle ( HANDLE hdevice , int	BA_RANG )
{
 	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	int CR_FDM;
	DWORD nb;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_BA_COMMUTE  ,		//dwIoControlCode
		&BA_RANG ,						//lpInBuffer     
		sizeof(int) , 				//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;


}

BOOL  
kfdm_ba_stop    (  HANDLE hdevice )
{
 	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	int CR_FDM;
	DWORD nb;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_BA_STOP  ,		//dwIoControlCode
		NULL ,						//lpInBuffer     
		0	 ,		 				//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;


}



BOOL  
kfdm_ba_status    (  HANDLE hdevice , K_BA_INF_STATUS *ST)
{

	
	BOOL B ;
	OVERLAPPED 	   gOverLapped ;
	DWORD NumberOfBytesRead ;

	gOverLapped.Offset     = 0 ; 
	gOverLapped.OffsetHigh = 
		( ReadBaStatus << 24 ) | 0  ; 
	gOverLapped.hEvent     = NULL; 

	B = ReadFile(
		hdevice ,					// handle of file to read 
		(void*)ST,					// address of buffer that receives data  
		sizeof(K_BA_INF_STATUS),	// DWORD nNumberOfBytesToRead,	 
		&NumberOfBytesRead,			// &NumberOfBytesRead,		
		&gOverLapped 
   );

	return B ;
	

}


///////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////S M M P S /////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////

BOOL  
kfdm_read_presence    (  
	HANDLE hdevice ,
	int							subscriber , 
	K_FDM_PRESENCE_VAR          *Data_Buffer ,	// must be residant during wait

	LPOVERLAPPED					gOverLapped,			// must be residant during wait
	LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
	)
{


	BOOL B ;

 	gOverLapped->Offset     = 0 ; 
	gOverLapped->OffsetHigh = 
		( ReadPresence << 24 ) | subscriber  ; 


	B = ReadFileEx (
      hdevice ,						// handle of file to read 
		(void*)Data_Buffer,			// address of buffer that receives data  
		sizeof(K_FDM_PRESENCE_VAR),	// DWORD nNumberOfBytesToRead,	 
		gOverLapped ,
		lpCompletionRoutine
   );

   return B;



}



BOOL  
kfdm_read_present_list    (  
	HANDLE hdevice ,
	K_FDM_PRESENT_LIST          *Data_Buffer ,	// must be residant during wait

	LPOVERLAPPED					gOverLapped,			// must be residant during wait
	LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
	)
{


	BOOL B ;

 	gOverLapped->Offset     = 0 ; 
	gOverLapped->OffsetHigh = 
		( ReadListPresent << 24 ) | 0  ; 


	B = ReadFileEx (
      hdevice ,						// handle of file to read 
		(void*)Data_Buffer,			// address of buffer that receives data  
		sizeof(K_FDM_PRESENT_LIST),	// DWORD nNumberOfBytesToRead,	 
		gOverLapped ,
		lpCompletionRoutine
   );

   return B;



}


BOOL  
kfdm_read_report    (  
	HANDLE hdevice ,
	int							subscriber , 
	K_FDM_REPORT_VAR          *Data_Buffer ,	// must be residant during wait

	LPOVERLAPPED					gOverLapped,			// must be residant during wait
	LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
	)
{


	BOOL				B ;

	gOverLapped->Internal		= 0 ; 
 	gOverLapped->InternalHigh	= 0 ; 

 	gOverLapped->Offset     = 0 ; 
	gOverLapped->OffsetHigh = 
		( ReadReport << 24 ) | subscriber  ; 

	B = ReadFileEx (
      hdevice ,						// handle of file to read 
		(void*)Data_Buffer,			// address of buffer that receives data  
		sizeof(K_FDM_REPORT_VAR),	// DWORD nNumberOfBytesToRead,	 
		gOverLapped ,
		lpCompletionRoutine
    );
	
    return B;

}



BOOL  
kfdm_read_identification
    (  
	HANDLE hdevice ,
	int							subscriber , 
	K_KFDM_IDENT_VAR          *Data_Buffer ,	// must be residant during wait

	LPOVERLAPPED					gOverLapped,			// must be residant during wait
	LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
	)
{


	BOOL B ;

 	gOverLapped->Offset     = 0 ; 
	gOverLapped->OffsetHigh = 
		( ReadIdentification << 24 ) | subscriber  ; 


	B = ReadFileEx (
      hdevice ,						// handle of file to read 
		(void*)Data_Buffer,			// address of buffer that receives data  
		sizeof(K_KFDM_IDENT_VAR),	// DWORD nNumberOfBytesToRead,	 
		gOverLapped ,
		lpCompletionRoutine
   );

   return B;



}


BOOL  
kfdm_read_ba_synchronize	( 
	HANDLE hdevice ,
	K_FDM_SYNCHRO_BA_VAR          *Data_Buffer ,	// must be residant during wait

	LPOVERLAPPED					gOverLapped,			// must be residant during wait
	LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 
	)
{


	BOOL B ;

 	gOverLapped->Offset     = 0 ; 
	gOverLapped->OffsetHigh = 
		( ReadSynchroBA << 24 ) | 0  ; 


	B = ReadFileEx (
      hdevice ,						// handle of file to read 
		(void*)Data_Buffer,			// address of buffer that receives data  
		sizeof(K_FDM_SYNCHRO_BA_VAR),	// DWORD nNumberOfBytesToRead,	 
		gOverLapped ,
		lpCompletionRoutine
   );

   return B;



}

////////////////////////////////////////////////////////////////////////
//////////////// M E S S A G E R I E 
////////////////////////////////////////////////////////////////////////


BOOL  
kfdm_messaging_to_send_create(
	HANDLE hdevice ,						 
	int MSG_CTX_RANG , // [0..29]
	FDM_MESSAGING_TO_SEND *DLL_Init)

{
	BOOL B ;
	OVERLAPPED 	   gOverLapped ;
	DWORD		FDM_REPORT ;

	gOverLapped.Offset     = MSG_CTX_RANG ; 
	gOverLapped.OffsetHigh = 
		( WriteInitDLLtoSend << 24 ) | 0  ; 
	gOverLapped.hEvent     = NULL;  

	B = WriteFile(
		hdevice ,					// handle of file to read 
		(void*)DLL_Init,	 				// address of buffer that receives data  
		sizeof(FDM_MESSAGING_TO_SEND),	// DWORD nNumberOfBytesToWrite,	 
		&FDM_REPORT,		// &NumberOfBytesWritten,	
		&gOverLapped 
	);
	if ( gOverLapped.InternalHigh != 0 ) {
		SetLastError(  gOverLapped.InternalHigh );
		return 0 ;
	}
 	return B ;

}


extern BOOL  
kfdm_send_message (
	HANDLE hdevice ,
	int MSG_CTX_RANG ,	// [0..29]
	K_FDM_MSG_TO_SEND*Msg  ,
	LPOVERLAPPED					gOverLapped,			// must be residant during wait
	LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 

	)
{
 	BOOL B ;

	gOverLapped->Offset     = MSG_CTX_RANG ; 
	gOverLapped->OffsetHigh = 
		( WriteMessage << 24 ) | 0  ; 

	B = WriteFileEx(
		hdevice ,					// handle of file to read 
		(void*)Msg,	 				// address of buffer that receives data  
		sizeof(K_FDM_MSG_TO_SEND),	// DWORD nNumberOfBytesToWrite,	 
		gOverLapped ,
		lpCompletionRoutine

		);

 	return B ;


}



BOOL  
kfdm_messaging_to_rec_create(
	HANDLE hdevice ,						 
	int MSG_CTX_RANG , // [0..29]
	FDM_MESSAGING_TO_REC*DLL_Init)
{
	BOOL B ;
	OVERLAPPED 	   gOverLapped ;
	DWORD		FDM_REPORT ;

	int i;
	
	i = max(
		DLL_Init->receiving.Number_Of_Msg_Block,
		DLL_Init->receiving.Number_Of_Msg_Desc
		);
	DLL_Init->receiving.Number_Of_Msg_Block = i;
	DLL_Init->receiving.Number_Of_Msg_Desc  = i;
	
	gOverLapped.Offset     = MSG_CTX_RANG ; 
	gOverLapped.OffsetHigh = 
		( WriteInitDLLtoRece << 24 ) | 0  ; 
	gOverLapped.hEvent     = NULL;  

	B = WriteFile(
		hdevice ,					// handle of file to read 
		(void*)DLL_Init,	 				// address of buffer that receives data  
		sizeof(FDM_MESSAGING_TO_REC),	// DWORD nNumberOfBytesToWrite,	 
		&FDM_REPORT,		// &NumberOfBytesWritten,	
		&gOverLapped 
	);
	if ( gOverLapped.InternalHigh != 0 ) {
		SetLastError(  gOverLapped.InternalHigh );
		return 0 ;
	}
 	return B ;

}


BOOL  
kufdm_get_subscriber_number ( 		
		HANDLE hdevice ,
		USHORT * Subscriber)
{

 	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	DWORD nb;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_GET_SUBSCR_NR  ,		//dwIoControlCode
		NULL ,					//lpInBuffer     
		0, 	//nInBufferSize  
		Subscriber,						//lpOutBuffer    
		sizeof(USHORT),		//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if (B == FALSE) SetLastError(gOverLapped.Internal);
	return B;

}


BOOL  
kfdm_channel_create (
	HANDLE hdevice ,						 
	FDM_CHANNEL_PARAM *Channel )
{

	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	int CR_FDM;
	DWORD nb;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_CHANNEL_CREATE  ,		//dwIoControlCode
		Channel ,					//lpInBuffer     
		sizeof(FDM_CHANNEL_PARAM), 	//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;



}


BOOL  
kfdm_channel_delete (
	HANDLE hdevice ,						 
	Ushort Channel )
{

	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	int CR_FDM;
	DWORD nb;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_CHANNEL_DELETE  ,		//dwIoControlCode
		&Channel ,					//lpInBuffer     
		sizeof(Ushort), 	//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;



}


BOOL  
kfdm_received_message (
	HANDLE hdevice ,
	int MSG_CTX_RANG ,	// [0..29]
	K_FDM_MSG_RECEIVED*Data_Buffer	 ,

	LPOVERLAPPED					gOverLapped,			// must be residant during wait
	LPOVERLAPPED_COMPLETION_ROUTINE lpCompletionRoutine 	// address of completion routine 

	)

{
		BOOL B ;

 	gOverLapped->Offset     = MSG_CTX_RANG ; 
	gOverLapped->OffsetHigh = 
		( ReadMessage << 24 ) | 0  ; 


	B = ReadFileEx (
      hdevice ,						// handle of file to read 
		(void*)Data_Buffer,			// address of buffer that receives data  
		sizeof(K_FDM_MSG_RECEIVED),	// DWORD nNumberOfBytesToRead,	 
		gOverLapped ,
		lpCompletionRoutine
   );

   return B;


}


BOOL
kfdm_messaging_delete(
		HANDLE hdevice ,
		int MSG_CTX_RANG  // [0..29]
	)
{
	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	int CR_FDM;
	DWORD nb;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_MESSAGING_DELETE  ,		//dwIoControlCode
		&MSG_CTX_RANG ,					//lpInBuffer     
		sizeof(int), 	//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;

}


HINSTANCE  
kufdm_load_library ( void ) 
{
	LONG Cr ;
	HKEY hKey;
	unsigned char Buffer[80];

    DWORD  type_reg;
	DWORD  lg;
	HINSTANCE hlib;

	Cr =  RegOpenKeyEx(
		HKEY_LOCAL_MACHINE ,
		"SOFTWARE\\ALSTOM\\FDM_NT_MULTI_BOARD",	// address of subkey name 
		0,
		KEY_ALL_ACCESS,
		&hKey	// handle of open key 
	   );
	if ( Cr != 0 ) return NULL ;

	type_reg=REG_SZ;
	lg=60;
	Cr = RegQueryValueEx(
	  	hKey ,			//handle of key to set value for  
	    "DestinationPath" ,		// address of value to set 
	    0,				// reserved 
	    &type_reg,		// flag for value type 
	    Buffer,	// address of value data 
	    &lg 				// size of value data 
	   );

	strcat(Buffer,"\\Tools\\messages.dll");

	hlib = LoadLibraryEx(Buffer, NULL, DONT_RESOLVE_DLL_REFERENCES);
	return hlib;

}



#define MAX_MSG_LENGTH 1024
#define MSG_ID_MASK 0x0000FFFF


void 
kufdm_format_message (
		HINSTANCE hLib 
		) 
{
  BOOL bSuccess;
  LPTSTR msgBuf;  /* hold text of the error message that we build */
  DWORD dwMsgId;

 dwMsgId = GetLastError();

if (( dwMsgId & 0x80000000) == 0 ) {
  bSuccess = FormatMessage( 
    FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | 60 ,
    NULL,
    dwMsgId,
    MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
    (LPTSTR) &msgBuf,
    0,
    NULL 
	);
    if (!bSuccess){
		char Buffer[80];
	    sprintf(Buffer," NT Error Code =  0x%04X ", dwMsgId & 0xffff);
		MessageBox(NULL, 
			Buffer,
			"     NT-FipDrv Error",
			MB_OK | MB_ICONEXCLAMATION );
    } else {
		MessageBox(NULL, 
			msgBuf,
			"     NT-FipDrv Error",
			MB_OK | MB_ICONEXCLAMATION );
		  /* Free the buffer that FormatMessage allocated for us. */
		 LocalFree((HLOCAL) msgBuf);
	}


   return;
  

  } else {

  DWORD dwLangId = LANG_USER_DEFAULT;
  dwMsgId &=0xdfffffff;
  bSuccess = FormatMessage(
      FORMAT_MESSAGE_FROM_HMODULE | /* get the message from the DLL */
      FORMAT_MESSAGE_ALLOCATE_BUFFER | /* allocate the msg buffer for us */
      FORMAT_MESSAGE_ARGUMENT_ARRAY | /* lpArgs is an array of 32-bit values */
      60, /* line length for the mesages */
      hLib, /* the messagetable DLL handle */
      dwMsgId, /* message ID */
      dwLangId, /* language ID as defined in .mc file */
      (LPTSTR) &msgBuf, /* address of pointer to buffer for message */
      MAX_MSG_LENGTH, /* maximum size of the message buffer */
      NULL /*lpArgs*/ ); /* array of insert strings for the message */
  
  if (!bSuccess){
		char Buffer[80];
	    sprintf(Buffer," FDM Error Code =  0x%04X ", dwMsgId & 0xffff);
		MessageBox(NULL, 
			Buffer,
			"     FipDrv Error",
			MB_OK | MB_ICONEXCLAMATION );

  } else {
	 MessageBox(NULL, 
        msgBuf,
		"     FipDrv Error",
		MB_OK | MB_ICONEXCLAMATION );
     /* Free the buffer that FormatMessage allocated for us. */
     LocalFree((HLOCAL) msgBuf);
  }
  return;
}
}

BOOL  
kfdm_messaging_fullduplex_create (
	HANDLE hdevice ,						 
	int MSG_CTX_RANG , // [0..29]
	FDM_MESSAGING_FULLDUPLEX *DLL_Init)

{
	BOOL B ;
	OVERLAPPED 	   gOverLapped ;
	DWORD		FDM_REPORT ;

	int i;
	
	i = max(
		DLL_Init->receiving.Number_Of_Msg_Block,
		DLL_Init->receiving.Number_Of_Msg_Desc
		);
	DLL_Init->receiving.Number_Of_Msg_Block = i;
	DLL_Init->receiving.Number_Of_Msg_Desc  = i;


	gOverLapped.Offset     = MSG_CTX_RANG ; 
	gOverLapped.OffsetHigh = 
		( WriteInitDLLfull << 24 ) | 0  ; 
	gOverLapped.hEvent     = NULL;  

	B = WriteFile(
		hdevice ,					// handle of file to read 
		(void*)DLL_Init,	 				// address of buffer that receives data  
		sizeof(FDM_MESSAGING_FULLDUPLEX),	// DWORD nNumberOfBytesToWrite,	 
		&FDM_REPORT,		// &NumberOfBytesWritten,	
		&gOverLapped 
	);
	if ( gOverLapped.InternalHigh != 0 ) {
		SetLastError(  gOverLapped.InternalHigh );
		return 0 ;
	}
 	return B ;

}



BOOL  
kfdm_switch_image (
	HANDLE hdevice ,						 
	K_FDM_IMAGE_NR *Buffer 
	) 
{
	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	DWORD nb;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_SET_IMAGE  ,		//dwIoControlCode
		Buffer ,					//lpInBuffer     
		sizeof(K_FDM_IMAGE_NR), 	//nInBufferSize  
		Buffer,						//lpOutBuffer    
		sizeof(K_FDM_IMAGE_NR),		//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( Buffer->Last_Error != 0 ) {
		SetLastError(  Buffer->Last_Error );
		return 0 ;		
	}

	return B;



}


BOOL  
kfdm_get_image (
	HANDLE hdevice ,						 
	K_FDM_IMAGE_NR *Buffer 
	) 
{
	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	DWORD nb;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_GET_IMAGE  ,		//dwIoControlCode
		Buffer ,					//lpInBuffer     
		sizeof(K_FDM_IMAGE_NR), 	//nInBufferSize  
		Buffer,						//lpOutBuffer    
		sizeof(K_FDM_IMAGE_NR),		//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( Buffer->Last_Error != 0 ) {
		SetLastError(  Buffer->Last_Error );
		return 0 ;		
	}

	return B;

}


BOOL  
kfdm_ae_le_get_state (
	HANDLE hdevice ,
	int					AE_LE_Rang	,
	K_FDM_AE_LE_STATE	*Buffer 
	) 
{
	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	DWORD nb;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_GET_AE_LE_STATE  ,		//dwIoControlCode
		&AE_LE_Rang ,					//lpInBuffer     
		sizeof(int), 	//nInBufferSize  
		Buffer,						//lpOutBuffer    
		sizeof(K_FDM_AE_LE_STATE),		//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( Buffer->Last_Error != 0 ) {
		SetLastError(  Buffer->Last_Error );
		return 0 ;		
	}

	return B;

}

BOOL  
kfdm_ba_set_priority (
	HANDLE hdevice ,
	Uchar					Priority_Level	
	) 
{
	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	DWORD nb;
	int CR_FDM;
	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_BA_SET_PRIORITY  ,		//dwIoControlCode
		&Priority_Level ,					//lpInBuffer     
		sizeof(Uchar), 	//nInBufferSize  
		&CR_FDM,						//lpOutBuffer    
		sizeof(int),		//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;

}


BOOL  
kfdm_ba_set_parameters (
	HANDLE hdevice ,
		enum _BA_SET_MODE  BA_Mode, 
		Uchar MAX_Subscriber,
		Uchar MAX_Priority 
	) 
{
	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	DWORD nb;
	int CR_FDM;
	K_FDM_BA_PARAMETERS Params;

	Params.BA_Mode			= BA_Mode;
	Params.MAX_Subscriber	= MAX_Subscriber;
	Params.MAX_Priority		= MAX_Priority;

	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_BA_SET_PARAMETRES  ,		//dwIoControlCode
		&Params ,					//lpInBuffer     
		sizeof(Params), 	//nInBufferSize  
		&CR_FDM,						//lpOutBuffer    
		sizeof(int),		//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;

}


BOOL  
kfdm_physical_read    (  HANDLE hdevice , int Address ,Ushort *Buffer  )
{

	
	BOOL B ;
	OVERLAPPED 	   gOverLapped ;
	DWORD NumberOfBytesRead ;

	gOverLapped.Offset     = Address ; 
	gOverLapped.OffsetHigh = 
		( ReadPhysique << 24 ) | 0  ; 
	gOverLapped.hEvent     = NULL; 

	B = ReadFile(
		hdevice ,					// handle of file to read 
		Buffer,					    // address of buffer that receives data  
		128,						// DWORD nNumberOfBytesToRead,	 
		&NumberOfBytesRead,			// &NumberOfBytesRead,		
		&gOverLapped 
   );

	return B ;
	

}

BOOL
kfdm_generic_time_initialize (
	HANDLE hdevice ,
	FDM_GENERIC_TIME_DEFINITION  *User_param
)
{
	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	DWORD nb;
	int CR_FDM;
	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_INITIALIZE_GT  ,		//dwIoControlCode
		User_param ,					//lpInBuffer     
		sizeof(FDM_GENERIC_TIME_DEFINITION), 		//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;

}


BOOL kfdm_generic_time_delete ( HANDLE hdevice  )
{
	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	DWORD nb;
	int CR_FDM;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_STOP_GT  ,		//dwIoControlCode
		NULL ,					//lpInBuffer     
		0,				 		//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	return B;

}



BOOL
kfdm_generic_time_set_priority 
		( HANDLE hdevice , GT_PRIORITY  Priority )
{
	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	DWORD nb;
	int CR_FDM;
	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_TIME_SET_PRIO  ,		//dwIoControlCode
		&Priority ,					//lpInBuffer     
		sizeof(GT_PRIORITY), 		//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;

}


BOOL
kfdm_generic_time_set_candidate_for_election 
		( HANDLE hdevice , enum BOOLEAN  Valeur)
{
	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	DWORD nb;
	int CR_FDM;
	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_TIME_SET_CANDIDAT  ,		//dwIoControlCode
		&Valeur ,					//lpInBuffer     
		sizeof(enum BOOLEAN), 		//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;
}


BOOL
kfdm_generic_time_get_election_status( 
		HANDLE hdevice , 
		EtatAbonnes * Buffer  )
{

	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	DWORD nb;

	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_TIME_GET_ELU  ,		//dwIoControlCode
		Buffer ,					//lpInBuffer     
		sizeof(EtatAbonnes), 		//nInBufferSize  
		Buffer,						//lpOutBuffer    
		sizeof(EtatAbonnes),		//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   


	return B;


}





BOOL
kfdm_valid_medium   ( HANDLE hdevice  , enum  _MEDIUM_DEF Valeur )
{
	OVERLAPPED 	   gOverLapped ;
	BOOL B ;
	DWORD nb;
	int CR_FDM;
	
	gOverLapped.Offset     = 0; 
	gOverLapped.OffsetHigh = 0; 
	gOverLapped.hEvent     = NULL; 

	B = DeviceIoControl ( hdevice , 
		IOCTL_VALID_MEDIUM  ,		//dwIoControlCode
		&Valeur ,					//lpInBuffer     
		sizeof(enum _MEDIUM_DEF), 		//nInBufferSize  
		&CR_FDM,					//lpOutBuffer    
		sizeof(int),				//nOutBufferSize 
		&nb,						//lpBytesReturned
		&gOverLapped) ; 			//lpOverlapped   

	if ( CR_FDM != 0 ) {
		SetLastError(  CR_FDM );
		return 0 ;		
	}

	return B;

}