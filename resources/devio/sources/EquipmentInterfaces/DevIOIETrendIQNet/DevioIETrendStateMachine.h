
enum _Evt
	{							// événement de l'automate en lecture.
	EVT_CNX,
	EVT_DCNX,
	EVT_DEM_REQ,
	EVT_DEM_HISTO,
	EVT_DEM_HISTO2,
	EVT_REP_CNX,
	EVT_REP_REQ,
	EVT_REP_HISTO,
	EVT_UNSOLL_DCNX,
	EVT_LOGIN,
	EVT_LOGIN2,
	EVT_DISLOGIN,
	EVT_REP_ERROR_CNX,
	EVT_REP_ERROR_REQ,
	EVT_REP_ERROR_HISTO,
	EVT_NOT_SEND_CNX,
	EVT_NOT_SEND_REQ,
	EVT_NOT_SEND_HISTO, 
	EVT_AUTO_DISCO_START,
	EVT_AUTO_DISCO_NEXT,
	EVT_NOT_SEND_AUTO_DISCO,
	EVT_PROG_START,
	EVT_PROG_NEXT,
	EVT_NOT_SEND_PROG,
	EVT_RETRY_CNX,
	EVT_RETURN_TO_NEUTRE,
	EVT_SET_TIME,
	MAX_EVTS					// maximum d'événements en lecture
	};

// liste d'etat automate
enum _Etats
	{						// états de l'automate en lecture
	ATT_NEUTRE,				
	ATT_REP_CNX,
	ATT_ACK_SETTIME,
	ATT_REP_REQ,
	ATT_REP_HISTO,
	ATT_REP_HISTO2,
	ATT_REP_AUTO_DISCO,
	ATT_REP_PROG,
	MAX_ETATS
	};


ref class DevIOTrendSite;

typedef INT (*P_STATEMACHINE_ACTION)(DevIOTrendSite^ pvApplicationCtx);



typedef struct _STATEMACHINETRANS
	{
	INT 	 iNextState;					// Next State.
	P_STATEMACHINE_ACTION  pactAction;	 // Transition Associate Function
	} _STATEMACHINE_TRANSITIONS, far* P_STATEMACHINE_TRANSITIONS;

typedef struct _HANDLESTATEMACHINE
	{
	PCHAR	    pcName;		    // Nom de l'automate
	INT 	    iNbStates; 	    // Nombre d'états
	INT 	    iNbEvts;		// Nombre d'événements
	INT 	    iOldState; 	    // Ancien état
	INT 	    iCurrentState;  // Etat courant
	P_STATEMACHINE_TRANSITIONS	    pTransTab; 	   // Table de définition des transitions de l'automate
    PSZ         *ppszEtat;      // Tableau de chaînes d'affichage pour les états
    PSZ         *ppszEvt;       // Tableau de chaînes d'affichage pour les états
    DEVIOCALLBACKSTATEMACHINEBEGINDBG  pfnDbgEvt;      // Fonction de débug des événements.
    DEVIOCALLBACKSTATEMACHINEENDDBG  pfnDbgEtat;     // Fonction de débug des états.
	} _STATEMACHINE_HANDLE, far* P_STATEMACHINE_HANDLE;


extern int ActEmetCnx(DevIOTrendSite	^eq);
extern int ActEmetLogin2(DevIOTrendSite	^eq);
extern int ActRepCnx(DevIOTrendSite	^eq);
extern int ActAllReadyDcnx(DevIOTrendSite	^eq);
extern int ActIllegal(DevIOTrendSite	^eq);
extern int ActAllReadyCnx(DevIOTrendSite	^eq);
extern int ActDislogin(DevIOTrendSite	^eq);
extern int ActEmetReq(DevIOTrendSite	^eq);
extern int ActEmetHisto(DevIOTrendSite	^eq);
extern int ActEmetHisto2(DevIOTrendSite	^eq);
extern int ActEmpiledCnxDcnx(DevIOTrendSite	^eq);
extern int ActUnsollDislogin(DevIOTrendSite	^eq);
extern int ActEmpiledReq(DevIOTrendSite	^eq);
extern int ActEmpiledHisto(DevIOTrendSite	^eq);
extern int ActRepReq(DevIOTrendSite	^eq);
extern int ActRepHisto(DevIOTrendSite	^eq);
extern int ActRepHisto2(DevIOTrendSite	^eq);
extern int ActDoNothing(DevIOTrendSite	^eq);	
extern int ActUpdateParam(DevIOTrendSite	^eq);
extern int ActRetablirReqs(DevIOTrendSite	^eq);
extern int ActRetablirCnx(DevIOTrendSite	^eq);
extern int ActRetablirHistos(DevIOTrendSite	^eq);
extern int ActEmetAutoDiscoStart(DevIOTrendSite	^eq);
extern int ActEmetAutoDiscoNext(DevIOTrendSite	^eq); 
extern int ActEmpiledAutoDiscoStart(DevIOTrendSite	^eq); 
extern int ActRepAutoDisco(DevIOTrendSite	^eq); 
extern int ActRetablirAutoDisco(DevIOTrendSite	^eq); 
extern int ActEmetProgStart(DevIOTrendSite	^eq);
extern int ActEmetProgNext(DevIOTrendSite	^eq); 
extern int ActEmpiledProgStart(DevIOTrendSite	^eq); 
extern int ActRepProg(DevIOTrendSite	^eq); 
extern int ActRetablirProg(DevIOTrendSite	^eq); 
extern int ActRetryCnx(DevIOTrendSite	^eq); 
extern int ActReturnToNeutre(DevIOTrendSite	^eq); 
extern int ActSetTime(DevIOTrendSite	^eq); 
extern int ActRepSetTime(DevIOTrendSite	^eq); 


const _STATEMACHINE_TRANSITIONS TransitionsIQ[MAX_ETATS * MAX_EVTS] =
{
	//Etat de départ : ATT_NEUTRE
	{ATT_REP_CNX	,	 ActEmetCnx			 },		//EVT_CNX,								
	{ATT_NEUTRE		,	 ActDoNothing	     },		//EVT_DCNX			
	{ATT_REP_REQ		,	 ActEmetReq			 },		//EVT_DEM_REQ,					
	{ATT_REP_HISTO		,	 ActEmetHisto			 },		//EVT_DEM_HISTO,
	{ATT_REP_HISTO2		,	 ActEmetHisto2			 },		//EVT_DEM_HISTO2,
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_REP_CNX,
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_REP_REQ,	
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_REP_HISTO,			
	{ATT_NEUTRE		,	 ActUnsollDislogin		 },		//EVT_UNSOLL_DCNX,
	{ATT_REP_CNX	,	 ActEmetCnx		     },		//EVT_LOGIN,
	{ATT_REP_CNX	,	 ActEmetLogin2		 },		//EVT_LOGIN2,
	{ATT_NEUTRE		,	 ActDislogin	 },		//EVT_DISLOGIN,
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_REP_ERROR_CNX,
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_REP_ERROR_REQ,	
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_REP_ERROR_HISTO,
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_NOT_SEND_CNX
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_NOT_SEND_REQ,
	{ATT_NEUTRE		,	 ActIllegal			 },		//EVT_NOT_SEND_HISTO,
	{ATT_REP_AUTO_DISCO		,	 ActEmetAutoDiscoStart			 },		//EVT_AUTO_DISCO_START,
	{ATT_REP_AUTO_DISCO		,	 ActEmetAutoDiscoNext			 },		//EVT_AUTO_DISCO_NEXT,
	{ATT_NEUTRE				,	 ActIllegal			 },		//EVT_NOT_SEND_AUTO_DISCO
	{ATT_REP_PROG		,	 ActEmetProgStart			 },//EVT_PROG_START,
	{ATT_REP_PROG		,	 ActEmetProgNext			 },//EVT_PROG_NEXT,
	{ATT_NEUTRE		,	 ActIllegal			 },//EVT_NOT_SEND_PROG,
	{ATT_REP_CNX		,	 ActRetryCnx		 },		//EVT_RETRY_CNX,	
	{ATT_NEUTRE		,	 ActReturnToNeutre	 },	//EVT_RETURN_TO_NEUTRE
	{ATT_ACK_SETTIME		,	 ActSetTime		},		//EVT_SET_TIME
													

	//Etat de départ : ATT_REP_CNX EVT_REP_CNX
	{ATT_REP_CNX		,	 ActEmpiledCnxDcnx	 },		//EVT_CNX,								
	{ATT_REP_CNX		,	 ActDoNothing		 },		//EVT_DCNX,ST,				
	{ATT_REP_CNX		,	 ActEmpiledReq			 },		//EVT_DEM_REQ,					
	{ATT_REP_CNX		,	 ActEmpiledHisto			 },		//EVT_DEM_HISTO,
	{ATT_REP_CNX		,	 ActEmpiledHisto			 },		//EVT_DEM_HISTO2,
	{ATT_NEUTRE			,	 ActRepCnx			 },		//EVT_REP_CNX,
	{ATT_REP_CNX		,	 ActIllegal			 },		//EVT_REP_REQ,	
	{ATT_REP_CNX		,	 ActIllegal			 },		//EVT_REP_HISTO,			
	{ATT_REP_CNX		,	 ActEmpiledCnxDcnx		 },		//EVT_UNSOLL_DCNX,
	{ATT_REP_CNX		,	 ActEmpiledCnxDcnx    },		//EVT_LOGIN,
	{ATT_REP_CNX		,	 ActEmpiledCnxDcnx    },		//EVT_LOGIN2,
	{ATT_REP_CNX		,	 ActEmpiledCnxDcnx	 },		//EVT_DISLOGIN,
	{ATT_NEUTRE			,	 ActRepCnx			 },		//EVT_REP_ERROR_CNX,
	{ATT_REP_CNX		,	 ActIllegal			 },		//EVT_REP_ERROR_REQ,	
	{ATT_REP_CNX		,	 ActIllegal			 },		//EVT_REP_ERROR_HISTO,
	{ATT_NEUTRE			,	 ActRetablirCnx 	 },		//EVT_NOT_SEND_CNX
	{ATT_REP_CNX		,	 ActIllegal			 },		//EVT_NOT_SEND_REQ,
	{ATT_REP_CNX		,	 ActIllegal			 },		//EVT_NOT_SEND_HISTO,
	{ATT_REP_CNX		,	 ActEmpiledAutoDiscoStart			 },		//EVT_AUTO_DISCO_START,
	{ATT_REP_CNX		,	 ActIllegal			 },		//EVT_AUTO_DISCO_NEXT,
	{ATT_REP_CNX			,	 ActIllegal			 },		//EVT_NOT_SEND_AUTO_DISCO
	{ATT_REP_CNX		,	 ActEmpiledProgStart			 },//EVT_PROG_START,
	{ATT_REP_CNX		,	 ActIllegal			 },//EVT_PROG_NEXT,
	{ATT_REP_CNX		,	 ActIllegal			 },//EVT_NOT_SEND_PROG,
	{ATT_REP_CNX		,	 ActIllegal		 },		//EVT_RETRY_CNX,
	{ATT_NEUTRE		,	 ActReturnToNeutre	 },	//EVT_RETURN_TO_NEUTRE
	{ATT_REP_CNX		,	 ActIllegal		},		//EVT_SET_TIME

	//Etat de départ : ATT_ACK_SETTIME
	{ATT_ACK_SETTIME		,	 ActEmpiledCnxDcnx	 },		//EVT_CNX,								
	{ATT_ACK_SETTIME		,	 ActDoNothing		 },		//EVT_DCNX,ST,				
	{ATT_ACK_SETTIME		,	 ActEmpiledReq			 },		//EVT_DEM_REQ,					
	{ATT_ACK_SETTIME		,	 ActEmpiledHisto			 },		//EVT_DEM_HISTO,
	{ATT_ACK_SETTIME		,	 ActEmpiledHisto			 },		//EVT_DEM_HISTO2,
	{ATT_ACK_SETTIME		,	 ActIllegal			 },		//EVT_REP_CNX,
	{ATT_NEUTRE			,	 ActRepSetTime		 },		//EVT_REP_REQ,	
	{ATT_ACK_SETTIME	,	 ActIllegal			 },		//EVT_REP_HISTO,			
	{ATT_ACK_SETTIME		,	 ActEmpiledCnxDcnx		 },		//EVT_UNSOLL_DCNX,
	{ATT_ACK_SETTIME		,	 ActEmpiledCnxDcnx    },		//EVT_LOGIN,
	{ATT_ACK_SETTIME		,	 ActEmpiledCnxDcnx    },		//EVT_LOGIN2,
	{ATT_ACK_SETTIME		,	 ActEmpiledCnxDcnx	 },		//EVT_DISLOGIN,
	{ATT_ACK_SETTIME		,	 ActIllegal			 },		//EVT_REP_ERROR_CNX,
	{ATT_NEUTRE			,	 ActRepSetTime			 },		//EVT_REP_ERROR_REQ,	
	{ATT_ACK_SETTIME	,	 ActIllegal			 },		//EVT_REP_ERROR_HISTO,
	{ATT_ACK_SETTIME	,	 ActIllegal 	 },		//EVT_NOT_SEND_CNX
	{ATT_ACK_SETTIME	,	 ActRetablirReqs	},		//EVT_NOT_SEND_REQ,
	{ATT_ACK_SETTIME	,	 ActIllegal			 },		//EVT_NOT_SEND_HISTO,
	{ATT_ACK_SETTIME	,	 ActEmpiledAutoDiscoStart			 },		//EVT_AUTO_DISCO_START,
	{ATT_ACK_SETTIME	,	 ActIllegal			 },		//EVT_AUTO_DISCO_NEXT,
	{ATT_ACK_SETTIME	,	 ActIllegal			 },		//EVT_NOT_SEND_AUTO_DISCO
	{ATT_ACK_SETTIME	,	 ActEmpiledProgStart			 },//EVT_PROG_START,
	{ATT_ACK_SETTIME	,	 ActIllegal			 },//EVT_PROG_NEXT,
	{ATT_ACK_SETTIME	,	 ActIllegal			 },//EVT_NOT_SEND_PROG,
	{ATT_ACK_SETTIME	,	 ActIllegal		 },		//EVT_RETRY_CNX,
	{ATT_NEUTRE			,	 ActReturnToNeutre	 },	//EVT_RETURN_TO_NEUTRE
	{ATT_ACK_SETTIME	,	 ActIllegal		},		//EVT_SET_TIME

	//Etat de départ : ATT_REP_REQ							
	{ATT_REP_REQ		,	 ActEmpiledCnxDcnx	 },		//EVT_CNX,								
	{ATT_REP_REQ		,	 ActDoNothing	 },		//EVT_DCNX,ST,				
	{ATT_REP_REQ		,	 ActEmpiledReq	 },		//EVT_DEM_REQ,					
	{ATT_REP_REQ		,	 ActEmpiledHisto	 },		//EVT_DEM_HISTO,
	{ATT_REP_REQ		,	 ActEmpiledHisto	 },		//EVT_DEM_HISTO2,
	{ATT_REP_REQ		,	 ActIllegal			 },		//EVT_REP_CNX,
	{ATT_NEUTRE		,	 ActRepReq		 },		//EVT_REP_REQ,	
	{ATT_REP_REQ		,	 ActIllegal		 },		//EVT_REP_HISTO,			
	{ATT_REP_REQ		,	 ActEmpiledCnxDcnx	 },		//EVT_UNSOLL_DCNX, 
	{ATT_REP_REQ		,	 ActEmpiledCnxDcnx	     },		//EVT_LOGIN,
	{ATT_REP_REQ		,	 ActEmpiledCnxDcnx    },		//EVT_LOGIN2,
	{ATT_REP_REQ		,	 ActEmpiledCnxDcnx	 },		//EVT_DISLOGIN,
	{ATT_REP_REQ		,	 ActIllegal			 },		//EVT_REP_ERROR_CNX,
	{ATT_NEUTRE			,	 ActRepReq			 },		//EVT_REP_ERROR_REQ,	
	{ATT_REP_REQ		,	 ActIllegal			 },		//EVT_REP_ERROR_HISTO,
	{ATT_REP_REQ		,	 ActIllegal			 },		//EVT_NOT_SEND_CNX
	{ATT_NEUTRE			,	 ActRetablirReqs     },		//EVT_NOT_SEND_REQ,
	{ATT_REP_REQ		,	 ActIllegal			 },		//EVT_NOT_SEND_HISTO,
	{ATT_REP_REQ		,	 ActEmpiledAutoDiscoStart},		//EVT_AUTO_DISCO_START,
	{ATT_REP_REQ		,	 ActIllegal			 },		//EVT_AUTO_DISCO_NEXT,
	{ATT_REP_REQ		,	 ActIllegal			 },		//EVT_NOT_SEND_AUTO_DISCO
	{ATT_REP_REQ		,	 ActEmpiledProgStart },//EVT_PROG_START,
	{ATT_REP_REQ		,	 ActIllegal	 },//EVT_PROG_NEXT,
	{ATT_REP_REQ		,	 ActIllegal			 },//EVT_NOT_SEND_PROG,
	{ATT_REP_REQ		,	 ActIllegal		 },		//EVT_RETRY_CNX,
	{ATT_NEUTRE		,	 ActReturnToNeutre	 },	//EVT_RETURN_TO_NEUTRE
	{ATT_REP_REQ		,	 ActIllegal		},		//EVT_SET_TIME


	//Etat de départ : ATT_REP_HISTO							
	{ATT_REP_HISTO		,	 ActEmpiledCnxDcnx	 },		//EVT_CNX,								
	{ATT_REP_HISTO		,	 ActDoNothing	 },		//EVT_DCNX,ST,				
	{ATT_REP_HISTO  	,	 ActEmpiledReq	 },		//EVT_DEM_REQ,					
	{ATT_REP_HISTO		,	 ActEmpiledHisto },		//EVT_DEM_HISTO,
	{ATT_REP_HISTO		,	 ActEmpiledHisto	 },		//EVT_DEM_HISTO2,
	{ATT_REP_HISTO		,	 ActIllegal			 },		//EVT_REP_CNX,
	{ATT_REP_HISTO		,	 ActIllegal		 },		//EVT_REP_REQ,	
	{ATT_NEUTRE			,	 ActRepHisto	 },		//EVT_REP_HISTO,			
	{ATT_REP_HISTO		,	 ActEmpiledCnxDcnx	 },		//EVT_UNSOLL_DCNX, 
	{ATT_REP_HISTO		,	 ActEmpiledCnxDcnx	     },		//EVT_LOGIN,
	{ATT_REP_HISTO		,	 ActEmpiledCnxDcnx    },		//EVT_LOGIN2,
	{ATT_REP_HISTO		,	 ActEmpiledCnxDcnx	 },		//EVT_DISLOGIN,
	{ATT_REP_HISTO		,	 ActIllegal			 },		//EVT_REP_ERROR_CNX,
	{ATT_REP_HISTO		,	 ActIllegal			 },		//EVT_REP_ERROR_REQ,	
	{ATT_NEUTRE			,	 ActRepHisto			 },		//EVT_REP_ERROR_HISTO,
	{ATT_REP_HISTO		,	 ActIllegal			 },		//EVT_NOT_SEND_CNX
	{ATT_REP_HISTO		,	 ActIllegal			 },		//EVT_NOT_SEND_REQ,
	{ATT_NEUTRE			,	 ActRetablirHistos		},		//EVT_NOT_SEND_HISTO,
	{ATT_REP_HISTO		,	 ActEmpiledAutoDiscoStart},		//EVT_AUTO_DISCO_START,
	{ATT_REP_HISTO		,	 ActIllegal },		//EVT_AUTO_DISCO_NEXT,
	{ATT_REP_HISTO		,	 ActIllegal			 },		//EVT_NOT_SEND_AUTO_DISCO
	{ATT_REP_HISTO		,	 ActEmpiledProgStart },//EVT_PROG_START,
	{ATT_REP_HISTO		,	 ActIllegal	 },//EVT_PROG_NEXT,
	{ATT_REP_HISTO		,	 ActIllegal			 },//EVT_NOT_SEND_PROG,
	{ATT_REP_HISTO		,	 ActIllegal		 },		//EVT_RETRY_CNX,
	{ATT_NEUTRE		,	 ActReturnToNeutre	 },	//EVT_RETURN_TO_NEUTRE
	{ATT_REP_HISTO		,	 ActIllegal		},		//EVT_SET_TIME

	//Etat de départ : ATT_REP_HISTO2
	{ATT_REP_HISTO2		,	 ActEmpiledCnxDcnx	 },		//EVT_CNX,								
	{ATT_REP_HISTO2		,	 ActDoNothing	 },		//EVT_DCNX,ST,				
	{ATT_REP_HISTO2  	,	 ActEmpiledReq	 },		//EVT_DEM_REQ,					
	{ATT_REP_HISTO2		,	 ActEmpiledHisto   },		//EVT_DEM_HISTO,
	{ATT_REP_HISTO2		,	 ActEmpiledHisto	 },		//EVT_DEM_HISTO2,
	{ATT_REP_HISTO2		,	 ActIllegal			 },		//EVT_REP_CNX,
	{ATT_NEUTRE		,	 ActRepHisto2		 },		//EVT_REP_REQ,	
	{ATT_REP_HISTO2		,	 ActIllegal	 },		//EVT_REP_HISTO,			
	{ATT_REP_HISTO2		,	 ActEmpiledCnxDcnx	 },		//EVT_UNSOLL_DCNX, 
	{ATT_REP_HISTO2		,	 ActEmpiledCnxDcnx	 },		//EVT_LOGIN,
	{ATT_REP_HISTO2		,	 ActEmpiledCnxDcnx    },		//EVT_LOGIN2,
	{ATT_REP_HISTO2		,	 ActEmpiledCnxDcnx	 },		//EVT_DISLOGIN,
	{ATT_REP_HISTO2		,	 ActIllegal			 },		//EVT_REP_ERROR_CNX,
	{ATT_NEUTRE		,	 ActRepHisto2			 },		//EVT_REP_ERROR_REQ,	
	{ATT_REP_HISTO2		,	 ActIllegal			 },		//EVT_REP_ERROR_HISTO,
	{ATT_REP_HISTO2		,	 ActIllegal			 },		//EVT_NOT_SEND_CNX
	{ATT_NEUTRE		,	 ActRetablirHistos	    },		//EVT_NOT_SEND_REQ,
	{ATT_NEUTRE		,	 ActRetablirHistos		},		//EVT_NOT_SEND_HISTO,
	{ATT_REP_HISTO2		,	 ActEmpiledAutoDiscoStart},		//EVT_AUTO_DISCO_START,
	{ATT_REP_HISTO2		,	 ActIllegal },		//EVT_AUTO_DISCO_NEXT,
	{ATT_REP_HISTO2		,	 ActIllegal			 },		//EVT_NOT_SEND_AUTO_DISCO
	{ATT_REP_HISTO2		,	 ActEmpiledProgStart },//EVT_PROG_START,
	{ATT_REP_HISTO2		,	 ActIllegal	 },//EVT_PROG_NEXT,
	{ATT_REP_HISTO2		,	 ActIllegal			 },//EVT_NOT_SEND_PROG,
	{ATT_REP_HISTO2		,	 ActIllegal		 },		//EVT_RETRY_CNX,
	{ATT_NEUTRE		,	 ActReturnToNeutre	 },	//EVT_RETURN_TO_NEUTRE
	{ATT_REP_HISTO2		,	 ActIllegal		},		//EVT_SET_TIME


	//Etat de départ : ATT_REP_AUTO_DISCO							
	{ATT_REP_AUTO_DISCO		,	 ActEmpiledCnxDcnx	 },		//EVT_CNX,								
	{ATT_REP_AUTO_DISCO		,	 ActDoNothing	 },		//EVT_DCNX,ST,				
	{ATT_REP_AUTO_DISCO		,	 ActEmpiledReq	 },		//EVT_DEM_REQ,					
	{ATT_REP_AUTO_DISCO		,	 ActEmpiledHisto },		//EVT_DEM_HISTO,
	{ATT_REP_AUTO_DISCO		,	 ActEmpiledHisto	 },		//EVT_DEM_HISTO2,
	{ATT_REP_AUTO_DISCO		,	 ActIllegal			 },		//EVT_REP_CNX,
	{ATT_NEUTRE		,	 ActRepAutoDisco		 },		//EVT_REP_REQ,	
	{ATT_REP_AUTO_DISCO		,	 ActIllegal		},		//EVT_REP_HISTO,			
	{ATT_REP_AUTO_DISCO				,	 ActEmpiledCnxDcnx	 },		//EVT_UNSOLL_DCNX, 
	{ATT_REP_AUTO_DISCO		,	 ActEmpiledCnxDcnx	     },		//EVT_LOGIN,
	{ATT_REP_AUTO_DISCO		,	 ActEmpiledCnxDcnx    },		//EVT_LOGIN2,
	{ATT_REP_AUTO_DISCO		,	 ActEmpiledCnxDcnx	 },		//EVT_DISLOGIN,
	{ATT_REP_AUTO_DISCO		,	 ActIllegal			 },		//EVT_REP_ERROR_CNX,
	{ATT_NEUTRE		,	 ActRepAutoDisco			 },		//EVT_REP_ERROR_REQ,	
	{ATT_REP_AUTO_DISCO		,	 ActIllegal			 },		//EVT_REP_ERROR_HISTO,
	{ATT_REP_AUTO_DISCO		,	 ActIllegal			 },		//EVT_NOT_SEND_CNX
	{ATT_REP_AUTO_DISCO		,	 ActIllegal			 },		//EVT_NOT_SEND_REQ,
	{ATT_REP_AUTO_DISCO		,	 ActIllegal			},		//EVT_NOT_SEND_HISTO,
	{ATT_REP_AUTO_DISCO		,	 ActEmpiledAutoDiscoStart},		//EVT_AUTO_DISCO_START,
	{ATT_REP_AUTO_DISCO		,	 ActIllegal				},		//EVT_AUTO_DISCO_NEXT,
	{ATT_NEUTRE			,	 ActRetablirAutoDisco			 },		//EVT_NOT_SEND_AUTO_DISCO
	{ATT_REP_AUTO_DISCO		,	 ActEmpiledProgStart },//EVT_PROG_START,
	{ATT_REP_AUTO_DISCO		,	 ActIllegal	 },//EVT_PROG_NEXT,
	{ATT_REP_AUTO_DISCO		,	 ActIllegal			 },//EVT_NOT_SEND_PROG,
	{ATT_REP_AUTO_DISCO		,	 ActIllegal		 },		//EVT_RETRY_CNX,
	{ATT_NEUTRE		,	 ActReturnToNeutre	 },	//EVT_RETURN_TO_NEUTRE
	{ATT_REP_AUTO_DISCO		,	 ActIllegal		},		//EVT_SET_TIME

	//Etat de départ : ATT_REP_PROG							
	{ATT_REP_PROG		,	 ActEmpiledCnxDcnx	 },		//EVT_CNX,								
	{ATT_REP_PROG		,	 ActDoNothing	 },		//EVT_DCNX,ST,				
	{ATT_REP_PROG		,	 ActEmpiledReq	 },		//EVT_DEM_REQ,					
	{ATT_REP_PROG		,	 ActEmpiledHisto },		//EVT_DEM_HISTO,
	{ATT_REP_PROG		,	 ActEmpiledHisto	 },		//EVT_DEM_HISTO2,
	{ATT_REP_PROG		,	 ActIllegal			 },		//EVT_REP_CNX,
	{ATT_NEUTRE		,	 ActRepProg		 },		//EVT_REP_REQ,	
	{ATT_REP_PROG		,	 ActIllegal		},		//EVT_REP_HISTO,			
	{ATT_REP_PROG			,	 ActEmpiledCnxDcnx	 },		//EVT_UNSOLL_DCNX, 
	{ATT_REP_PROG		,	 ActEmpiledCnxDcnx	     },		//EVT_LOGIN,
	{ATT_REP_PROG		,	 ActEmpiledCnxDcnx    },		//EVT_LOGIN2,
	{ATT_REP_PROG		,	 ActEmpiledCnxDcnx	 },		//EVT_DISLOGIN,
	{ATT_REP_PROG		,	 ActIllegal			 },		//EVT_REP_ERROR_CNX,
	{ATT_NEUTRE		,	 ActRepProg			 },		//EVT_REP_ERROR_REQ,	
	{ATT_REP_PROG		,	 ActIllegal			 },		//EVT_REP_ERROR_HISTO,
	{ATT_REP_PROG		,	 ActIllegal			 },		//EVT_NOT_SEND_CNX
	{ATT_REP_PROG		,	 ActIllegal			 },		//EVT_NOT_SEND_REQ,
	{ATT_REP_PROG		,	 ActIllegal			},		//EVT_NOT_SEND_HISTO,
	{ATT_REP_PROG		,	 ActEmpiledAutoDiscoStart},		//EVT_AUTO_DISCO_START,
	{ATT_REP_PROG		,	 ActIllegal				},		//EVT_AUTO_DISCO_NEXT,
	{ATT_REP_PROG		,	 ActIllegal			 },		//EVT_NOT_SEND_AUTO_DISCO
	{ATT_REP_PROG		,	 ActEmpiledProgStart },//EVT_PROG_START,
	{ATT_REP_PROG		,	 ActIllegal	 },//EVT_PROG_NEXT,
	{ATT_NEUTRE		,	 ActRetablirProg			 },//EVT_NOT_SEND_PROG,
	{ATT_REP_PROG		,	 ActIllegal		 },		//EVT_RETRY_CNX,
	{ATT_NEUTRE		,	 ActReturnToNeutre	 },	//EVT_RETURN_TO_NEUTRE	
	{ATT_REP_PROG		,	 ActIllegal		},		//EVT_SET_TIME
};
