/************************************************************
   
     
All rights reserved.
@1998,Cegelec,Levalois_Perret(France)
This computer program is protected under Copyright.Recipient is to retain the
program in confidence and is not permitted to copy , use,distribute,modify or
translate the program without autorization.  

  
      Projet      : Fip Device Manager NT Release 1

  ALSTOM - 23-25 Av. Morane Saulnier  92364  Meudon la foret
                   
                   
*****************************************************************/
/****************
!!!!!!!!!!!!!!!!!don't change this file!!!!!!!!!
*****************/
/***********************************************************************/
/*                                                                     */
/*                 B A S I C   P A R A M E T E R S                     */
/*                                                                     */
/***********************************************************************/

#define YES	1 
#define NO	0
#define infini	0
#define _5_millisecondes 5000
/***********************************************************************/
/*                                                                     */
/*      S O F T W A R E     C O N F I G U R A T I O N                  */
/*                                                                     */
/***********************************************************************/
#define  FDM_WITH_FIPCODE_31_25 YES
#define  FDM_WITH_FIPCODE_1000 YES
#define  FDM_WITH_FIPCODE_5000 YES

#define  FDM_WITH_APER		NO

#if ( FDM_WITH_APER	==	YES )
#define  FDM_WITH_SM_MPS	YES
#endif

#define  FDM_WITH_MESSAGING	NO

#define  FDM_WITH_BA		NO

#define  FDM_WITH_DIAG		NO

#if (  FDM_WITH_BA == YES )
/******  #define SUSPEND_DELAI		 _5_millisecondes >>>> *infini pour debug ********/
#define SUSPEND_DELAI		infini
#define	FDM_WITH_FIPIO		YES
#endif

#define FDM_WITH_CONTROLS  	YES 

#define FDM_WITH_GT 		YES

#if (  FDM_WITH_GT  == NO )
#define FDM_WITH_GT_ONLY_PRODUCED NO
#define FDM_WITH_GT_ONLY_CONSUMED NO
#endif

#define  FDM_WITH_OPTIMIZED_BA  YES

/***********************************************************************/
/*                                                                     */
/*      H A R D W A R E     C O N F I G U R A T I O N                  */
/*                                                                     */
/***********************************************************************/

#define  FDM_WITH_BI_MEDIUM     	YES

#define  FDM_WITH_REDONDANCY_MGNT	YES

#define FDM_WITH_FREE_ACCESS		NO

#define FDM_WITH_CHAMP_IO		YES
#define FDM_WITH_WIN32			YES

#define FDM_WITH_DTACK   		YES

#define FDM_WITH_FIPCODE_LINKED  	YES

#define FDM_WITH_IRQ_EOC_ON_SAME_INTERRUPT	YES

/***********************************************************************/
/*                                                                     */
/*      M O N I T E U R      D E F I N I T I O N                       */
/*                                                                     */
/***********************************************************************/

#define  FDM_WITH_PSOS		NO

#if 						(  FDM_WITH_PSOS == YES )

#define  FDM_WITH_DELETE_RN_OVERRIDE		YES

/*******
set SPLX_VALUE_FOR_MASK_ALL at 31 for i960
and SPLX_VALUE_FOR_MASK_ALL at	7 for 68xxx
*******/

#define  SPLX_VALUE_FOR_MASK_ALL	31

#endif

#define  FDM_WITH_VXWORKS		NO

#define  FDM_WITH_NDIS			NO

#define  FDM_WITH_NT			NO

#define  FDM_WITH_MSDOS			NO

#define  FDM_WITH_RTX			NO

#define 	FDM_WITH_SEMAPHORE	NO
/* if FDM_WITH_SEMAPHORE == YES then
	if ( !PSOS && !FDM_WITH_VXWORKS && !FDM_WITH_NDIS ) then 
		User must write :
			FDM_ressources_create
			FDM_ressources_delete
			OS_semaphore_take
			OS_semaphore_release
		in fdm_os.c
	endif
   endif
*/


/***********************************************************************/
/*                                                                     */
/*      C O M P I L A T E U R     D E F I N I T I O N                  */
/*                                                                     */
/***********************************************************************/
#define FDM_WITH_LITTLE_ENDIAN		YES

#if	( FDM_WITH_LITTLE_ENDIAN == YES )

#define FDM_WITH_MICROSOFT		YES
#define FDM_WITH_BORLAND		NO
#define FDM_WITH_METAWARE		NO
#endif

#define FDM_WITH_MICROTEC		NO

#define FDM_WITH_GNU			NO
#define FDM_WITH_CAD_UL			NO

