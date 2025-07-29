
#include "stdafx.h"

#include "DevioIETrendIQ.h"


int ActEmetCnx(DevIOTrendSite	^eq)
{
	return eq->ActEmetCnx();
};

int ActEmetLogin2(DevIOTrendSite	^eq)
{
	return eq->ActEmetLogin2();
};

int ActRepCnx(DevIOTrendSite	^eq)
{
	return eq->ActRepCnx();
};

int ActAllReadyDcnx(DevIOTrendSite	^eq)
{
	return eq->ActAllReadyDcnx();
};

int ActIllegal(DevIOTrendSite	^eq)
{
	return eq->ActIllegal();
};

int ActAllReadyCnx(DevIOTrendSite	^eq)
{
	return eq->ActAllReadyCnx();
};

int ActDislogin(DevIOTrendSite	^eq)
{
	return eq->ActDislogin();
};

int ActEmetReq(DevIOTrendSite	^eq)
{
	return eq->ActEmetReq();
};

int ActEmetHisto(DevIOTrendSite	^eq)
{
	return eq->ActEmetHisto();
};

int ActEmetHisto2(DevIOTrendSite	^eq)
{
	return eq->ActEmetHisto2();
};

int ActEmpiledCnxDcnx(DevIOTrendSite	^eq)
{
	return eq->ActEmpiledCnxDcnx();
};

int ActUnsollDislogin(DevIOTrendSite	^eq)
{
	
	return eq->ActUnsollDislogin();
};

int ActEmpiledReq(DevIOTrendSite	^eq)
{
	return eq->ActEmpiledReq();
};

int ActEmpiledHisto(DevIOTrendSite	^eq)
{
	return eq->ActEmpiledHisto();
};

int ActRepReq(DevIOTrendSite	^eq)
{
	return eq->ActRepReq();
};

int ActRepHisto(DevIOTrendSite	^eq)
{
	return eq->ActRepHisto();
};

int ActRepHisto2(DevIOTrendSite	^eq)
{
	return eq->ActRepHisto2();
};

int ActDoNothing(DevIOTrendSite	^eq)
{
	return eq->ActDoNothing();
};

int ActUpdateParam(DevIOTrendSite	^eq)
{
	return eq->ActUpdateParam();
};

int ActRetablirReqs(DevIOTrendSite	^eq)
{
	return eq->ActRetablirReqs();
};
int ActRetablirCnx(DevIOTrendSite	^eq)
{
	return eq->ActRetablirCnx();
};

int ActRetablirHistos(DevIOTrendSite	^eq)
{
	return eq->ActRetablirHistos();
};

int ActEmetAutoDiscoStart(DevIOTrendSite	^eq)
{
	return eq->ActEmetAutoDiscoStart();
};

int ActEmetAutoDiscoNext(DevIOTrendSite	^eq)
{
	return eq->ActEmetAutoDiscoNext();
};

int ActEmpiledAutoDiscoStart(DevIOTrendSite	^eq)
{
	return eq->ActEmpiledAutoDiscoStart();
};

int ActRepAutoDisco(DevIOTrendSite	^eq)
{
	return eq->ActRepAutoDisco();
};

int ActRetablirAutoDisco(DevIOTrendSite	^eq)
{
	return eq->ActRetablirAutoDisco();
};

int ActEmetProgStart(DevIOTrendSite	^eq)
{
	return eq->ActEmetProgStart();
};

int ActEmetProgNext(DevIOTrendSite	^eq)
{
	return eq->ActEmetProgNext();
};

int ActEmpiledProgStart(DevIOTrendSite	^eq)
{
	return eq->ActEmpiledProgStart();
}; 

int ActRepProg(DevIOTrendSite	^eq)
{
	return eq->ActRepProg();
};

int ActRetablirProg(DevIOTrendSite	^eq)
{
	return eq->ActRetablirProg();
};

int ActRetryCnx(DevIOTrendSite	^eq)
{
	return eq->ActRetryCnx();
};

int ActReturnToNeutre(DevIOTrendSite	^eq)
{
	return eq->ActReturnToNeutre();
}; 
int ActSetTime(DevIOTrendSite	^eq)
{
	return eq->ActSetTime();
}; 
int ActRepSetTime(DevIOTrendSite	^eq)
{
	return eq->ActRepSetTime();
}; 




void DevIOTrendSite::StateMachineSetup( P_STATEMACHINE_TRANSITIONS pTransTab, int iNbStates, int iNbEvts, PCHAR pcName, int iInitState)
{
	my_StateMachine = new _STATEMACHINE_HANDLE();
// Mettre a jour le descripteur de l'automate                            
		my_StateMachine->iCurrentState  = iInitState;
		my_StateMachine->iOldState 	  = iInitState;
		my_StateMachine->iNbStates 	  = iNbStates;
		my_StateMachine->iNbEvts		  = iNbEvts;
		my_StateMachine->pcName		  = pcName;
		my_StateMachine->pTransTab 	  = pTransTab;
		my_StateMachine->pfnDbgEvt      = NULL;
		my_StateMachine->pfnDbgEtat     = NULL;
};




int DevIOTrendSite::StateMachineRun( INT iEvt)
{
P_STATEMACHINE_TRANSITIONS	ptransTmp;
int 	iRc;
CHAR	achCascade[256];
//DevIOIETrendScopedLock lock(*(this->my_StateMachineMutex));

	//Si la transition est possible.
	if(    (my_StateMachine->iCurrentState < my_StateMachine->iNbStates)
		&& (iEvt					 < my_StateMachine->iNbEvts  ))
		{
	//Tant que les événements s'enchainent.
	while(iEvt >= 0)
		{
       

		// Memoriser l'état courant pour un retour éventuel.
		my_StateMachine->iOldState = my_StateMachine->iCurrentState;


		ptransTmp  =  my_StateMachine->pTransTab;
		ptransTmp += (my_StateMachine->iNbEvts*my_StateMachine->iCurrentState);
        ptransTmp += iEvt;

		// Mémoriser le nouvel état et appeler l'action associée
		my_StateMachine->iCurrentState = ptransTmp->iNextState;

		iEvt = ptransTmp->pactAction(this);

		//Si transition interdite ou inhibée.
		if(iEvt == DEVIO_STATEMACHINE_ERROR)
			{
			//Restaurer l'ancien état.
			my_StateMachine->iCurrentState = my_StateMachine->iOldState;
			strcpy(achCascade,"EVT_ERROR");
            }
		else if(iEvt == DEVIO_STATEMACHINE_INHIBIT) 
			{
			//Restaurer l'ancien état.
			my_StateMachine->iCurrentState = my_StateMachine->iOldState;
			strcpy(achCascade,"EVT_INHIBIT");
            }
		else if(iEvt == DEVIO_STATEMACHINE_TRANSITION) 
			{
			//Restaurer l'ancien état.
			my_StateMachine->iCurrentState = my_StateMachine->iOldState;
			strcpy(achCascade,"EVT_TRANSITION_ERROR");
            }
		else if((iEvt == DEVIO_STATEMACHINE_OK) )
			{
				strcpy(achCascade,"<>");
			}
		else if(my_StateMachine->pfnDbgEtat != NULL)
			{
				strcpy(achCascade,my_StateMachine->ppszEvt[iEvt]);
			}
        }


	//Retourner le code retour de la fonction d'action.
	iRc = iEvt;
	}
	else
	{
	//Signaler événement illicite.
	iRc = DEVIO_STATEMACHINE_TRANSITION;
	}

return	iRc;
};

int DevIOTrendSite::MyStateMachineRun(INT iEvt)
{
	int 	iRc;
	DevIOIETrendScopedLock lock(*(this->my_StateMachineMutex));
	iRc = this->StateMachineRun( iEvt);
	return	iRc;
};

bool DevIOTrendSite::foundIQLastErrorCnx(PSZ pszAddEq)
{
	System::String ^aAddEq = gcnew System::String(pszAddEq);	
	int i = 0;
	while(i < ListIQs.Count)
	{
		if( ListIQs[i]->my_iqAddress == aAddEq)
		{
			if(ListIQs[i]->my_bErrorLastCnx)
				return(true);
			else
				return(false);
		}
		i++;		
	}
	return(false);
};


int DevIOTrendSite::MyStateMachineRunWhitReqCnxDcnx(INT iEvt,PSZ pszSrc,PVOID pReq,USHORT usRidReq,ULONG ulLengthReq,USHORT usPriorityReq)
{
	int 	iRc;
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\nIQ MyStateMachineRunWhitReqCnxDcnx");
			
	DevIOIETrendScopedLock lock(*(this->my_StateMachineMutex));
	if(iEvt == EVT_LOGIN)
	{
		PDEVIO_SRV_IOCTRL_EQUIPMENT psReqEquipment = (PDEVIO_SRV_IOCTRL_EQUIPMENT) pReq;
		if(	foundIQLastErrorCnx( (PSZ)psReqEquipment->sEquipment[0].aucAddress))																
		{
			iEvt = EVT_LOGIN2;
			this->EmpileReqRealTime(pszSrc,pReq,usRidReq,  ulLengthReq, usPriorityReq);
			iRc = this->StateMachineRun( iEvt);
			return	iRc;
		}
	}
	this->EmpileReqCnxDcnx(pszSrc,pReq,usRidReq,  ulLengthReq, usPriorityReq);
	iRc = this->StateMachineRun( iEvt);
	return	iRc;
};
int DevIOTrendSite::MyStateMachineRunWhitReqRealTime(INT iEvt,PSZ pszSrc,PVOID pReq,USHORT usRidReq,ULONG ulLengthReq,USHORT usPriorityReq)
{
	int 	iRc;
	DevIOIETrendScopedLock lock(*(this->my_StateMachineMutex));
	this->EmpileReqRealTime(pszSrc,pReq,usRidReq,  ulLengthReq, usPriorityReq);
	iRc = this->StateMachineRun( iEvt);
	return	iRc;
};
int DevIOTrendSite::MyStateMachineRunWhitReqHisto(INT iEvt,PSZ pszSrc,PVOID pReq,USHORT usRidReq,ULONG ulLengthReq,USHORT usPriorityReq)
{
	int 	iRc;
	DevIOIETrendScopedLock lock(*(this->my_StateMachineMutex));
	this->EmpileReqRealTime(pszSrc,pReq,usRidReq,  ulLengthReq, usPriorityReq);
	iRc = this->StateMachineRun( iEvt);
	return	iRc;
};
