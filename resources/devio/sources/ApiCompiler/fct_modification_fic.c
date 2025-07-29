/*****************************************************************************/
/*                                                                           */
/* Fonction :	Modif														 */
/*				Decalage													 */
/*				Changer_Code										         */
/*                                                                           */
/* Language : C																 */
/*                                                                           */
/* Date     : Juin 2000                                                      */
/*                                                                           */
/*****************************************************************************/

#include <windows.h>
#include <stdio.h>
#include "declar.h"


//modification du fichier
//@@ //suppression des lignes avec que 79
//suppression des lignes avec que 150
//appel de la fonction decalage permettant d'inserer les offset des SI & TANTQUE
USHORT Modif(VOID)
{
	FILE *	Fichier1;
	FILE *	Fichier2;
	CHAR	achPseudo[NBRE_INS_MAX];
	DOUBLE	dCode, dCodeAvant;
	USHORT  usErreur = OK;
	CHAR	achBuf[4];
	USHORT	usLongueur;
	PCHAR pPsd = NULL;
	CHAR achTmp[MAX_PATH + 1];

	//ouverture du fichier contenant le pseudo-code
	Fichier1 = fopen(achPSEUDOCODE,"r");
	if(Fichier1 == NULL)
	{
		CplErreur("Impossible d'ouvrir '%s'",achPSEUDOCODE);
		return NOK;
	}

	//ouverture d'un fichier temporaire
	Fichier2 = tmpfile();
	if(Fichier2 == NULL)
	{
		sprintf( achTmp, "%s", achPSEUDOCODE );
		if( pPsd = strstr( achTmp, ".psd" ))
			strcpy( pPsd, ".tmp" );
		Fichier2 = fopen( achTmp, "w+b" );
		if(Fichier2 == NULL)
		{
			CplErreur("Impossible d'ouvrir un fichier");
			return NOK;
		}
	}

	//on copie le fichier dans le fichier temporaire
	while(!feof(Fichier1))
	{
		fgets(achPseudo,NBRE_INS_MAX,Fichier1);
		//@@ //on ne recopie pas un 79 seul (79 => fin instrcution)
		//on ne recopie pas un 150 seul (150 => fin instrcution)
		//@@ if(strcmp(achPseudo,"79\n") != 0)
		if(strcmp(achPseudo,"150\n") != 0)
		{
			fprintf(Fichier2,"%s",achPseudo);
		}		
	}
	
	rewind(Fichier2);//on replace le pointeur au debut du fichier

	//changement du mode d'ouverture du fichier achPSEUDODODE en écriture
	fclose(Fichier1);
	Fichier1 = fopen(achPSEUDOCODE,"w");
	if(Fichier1 == NULL)
	{
		CplErreur("Impossible d'ouvrir : %s",achPSEUDOCODE);
		return NOK;
	}

	//@@ F.D 27/05/2004
	dCodeAvant = 0;

	while(!feof(Fichier2))
	{
		fgets(achPseudo,NBRE_INS_MAX,Fichier2);
		dCode=atof(achPseudo);
		//@@ if(dCode == 43 || dCode == 44)//si code SI ou TANTQUE
		//@@ F.D 27/05/2004
		//if(dCode == 90 || dCode == 92)//si code SI ou TANTQUE
		if((dCode == 90 || dCode == 92) && dCodeAvant != 1)//si code SI ou TANTQUE
		{
			Decalage(achPseudo);//on effectue le decalage
			usLongueur= (USHORT)(strlen(achPseudo));
			//@@ //on verifie qu'il y a 79 en fin de chaine
			//on verifie qu'il y a 150 en fin de chaine
			//@@ if((achPseudo[usLongueur-2] != '9') || 
			//@@    (achPseudo[usLongueur-3] != '7'))
			if((achPseudo[usLongueur-2] != '0') || 
			   (achPseudo[usLongueur-3] != '5') || 
			   (achPseudo[usLongueur-4] != '1'))
			{
				//@@ //on insere le 79 qui a été supprimé
				//on insere le 150 qui a été supprimé
				//@@ _itoa(79,achBuf,10);
				_itoa(150,achBuf,10);
				strcat(achPseudo,achBuf);
			}
			//on modifie les codes des finsi et fintantque
			usErreur = Changer_Code(achPseudo);
			
			if(usErreur == NOK)
			{
				return NOK;
			}

		}
		fprintf(Fichier1,"%s",achPseudo);

		//@@ F.D 27/05/2004
		dCodeAvant = dCode;
	}

	fclose(Fichier1);
	fclose(Fichier2);
	
	if( pPsd )
		DeleteFile( achTmp ) ;

	//on insere le nombre de ligne au debut du fichier
	usErreur = InsertionNbreLigne();
	
	return usErreur;
}


//fonction inserant les offset
USHORT Decalage(PCHAR pcPseudo)
{
	DOUBLE	dCode,dCodeAvant;
	CHAR	achTemp[NBRE_INS_MAX];
	CHAR	achTemp2[NBRE_INS_MAX];
	CHAR	achTemp3[NBRE_INS_MAX];
	USHORT	usSINON;
	USHORT	usALORS;
	USHORT	usFINSI;
	USHORT	usFAIRE;
	USHORT	usFINTANTQUE;
	CHAR    achBuf[4];
	USHORT  usCpt=1;
	USHORT  usOffset=0;	


	//@@ F.D 27/05/2004
	dCodeAvant = 0;

	strcpy(achTemp2,"");
	//on travaille dans la chaine temporaire
	strcpy(achTemp,pcPseudo);
	//on detecte le Si ou Tantque
	dCode = atof(achTemp);
	
	//@@ if(dCode == 43)//détection du si
	//@@ F.D 27/05/2004
	//@@if(dCode == 90)//détection du si
	if((dCode == 90)&&(dCodeAvant != 1))//détection du si
	{
		//@@ while(dCode != 68)
		//@@ F.D 27/05/2004
		//@@while(dCode != 91)
		while((dCode != 91)||(dCodeAvant == 1))
		{
			//on recopie le debut de la chaine jusqu'au premier "|" de achTemp dans achTemp2
			strcpy(achTemp3,achTemp);
			strcat(achTemp2,strtok(achTemp3,"|"));
			strcat(achTemp2,"|");
						
			//on deplace le pointeur jusqu'au premier "|"
			strcpy(achTemp,strstr(achTemp,"|"));
			strcpy(achTemp,achTemp+strlen("|"));

			//@@ F.D 27/05/2004
			dCodeAvant=dCode;

			dCode=atof(achTemp);

			//@@ if(dCode == 98)//detection du ALORS
			//@@ F.D 27/05/2004
			//@@if(dCode == 95)//detection du ALORS
			if((dCode == 95)&&(dCodeAvant != 1))//detection du ALORS
			{
				//on se cale sur l'opération après le ALORS + le declage pour cause d'insertion des offset
				usALORS = usCpt+4;
			}
			//@@ if(dCode == 99)//detection du SINON
			//@@ F.D 27/05/2004
			//@@if(dCode == 96)//detection du SINON
			if((dCode == 96)&&(dCodeAvant != 1))//detection du SINON
			{
				usSINON = usCpt+4;
			}
			//@@ if(dCode == 68)//detection du FINSI
			//@@ F.D 27/05/2004
			//@@if(dCode == 91)//detection du FINSI
			if((dCode == 91)&&(dCodeAvant != 1))//detection du FINSI
			{
				usFINSI = usCpt+4;
			}
			//@@ if(dCode == 43)//dectection d'un SI dans la boucle SI
			//@@ F.D 27/05/2004
			//@@if(dCode == 90)//dectection d'un SI dans la boucle SI
			if((dCode == 90)&&(dCodeAvant != 1))//dectection d'un SI dans la boucle SI
			{
				strcpy(pcPseudo,"");
				Decalage(achTemp);//on insere les offset (appel de decalage par recurssivité)
								
				//@@ F.D 27/05/2004
				dCodeAvant=dCode;

				dCode=atof(achTemp);
				//@@ while(dCode != 68)//on recopie la chaine dans achTemp2 jusqu'au FINSI
				//@@ F.D 27/05/2004
				//@@while(dCode != 91)//on recopie la chaine dans achTemp2 jusqu'au FINSI
				while((dCode != 91)||(dCodeAvant == 1))//on recopie la chaine dans achTemp2 jusqu'au FINSI
				{
					//on recopie le debut de la chaine jusqu'au premier "|" de achTemp dans achTemp2
					strcpy(achTemp3,achTemp);
					strcat(achTemp2,strtok(achTemp3,"|"));
					strcat(achTemp2,"|");
					
					//on deplace le pointeur jusqu'au premier "|"
					strcpy(achTemp,strstr(achTemp,"|"));
					strcpy(achTemp,achTemp+strlen("|"));

					//@@ F.D 27/05/2004
					dCodeAvant=dCode;

					dCode=atof(achTemp);

					usCpt++;
				}
				//@@ F.D 27/05/2004
				dCodeAvant=dCode;

				dCode = 0;
			}
			//@@ if(dCode == 44)//dectection d'un TANTQUE dans la boucle SI
			//@@ F.D 27/05/2004
			//@@if(dCode == 92)//dectection d'un TANTQUE dans la boucle SI
			if((dCode == 92)&&(dCodeAvant != 1))//dectection d'un TANTQUE dans la boucle SI
			{
				strcpy(pcPseudo,"");
				Decalage(achTemp);//on insere les offset (appel de decalage par recurssivité)
								
				//@@ F.D 27/05/2004
				dCodeAvant=dCode;

				dCode = atof(achTemp);
				//@@ while(dCode != 65)//on recopie la chaine dans achTemp2 jusqu'au FINTANTQUE
				//@@ F.D 27/05/2004
				//@@while(dCode != 93)//on recopie la chaine dans achTemp2 jusqu'au FINTANTQUE
				while((dCode != 93)||(dCodeAvant == 1))//on recopie la chaine dans achTemp2 jusqu'au FINTANTQUE
				{
					//on recopie le debut de la chaine jusqu'au premier "|" de achTemp dans achTemp2
					strcpy(achTemp3,achTemp);
					strcat(achTemp2,strtok(achTemp3,"|"));
					strcat(achTemp2,"|");
								
					
					//on deplace le pointeur jusqu'au premier "|"
					strcpy(achTemp,strstr(achTemp,"|"));
					strcpy(achTemp,achTemp+strlen("|"));

					//@@ F.D 27/05/2004
					dCodeAvant=dCode;

					dCode = atof(achTemp);
					usCpt++;
				}
				//@@ F.D 27/05/2004
				dCodeAvant=dCode;

				dCode = 0;
			}
			usCpt++;
		}
		_itoa((INT)dCode,achBuf,10);//on rajoute le 91 /*68*/
		strcat(achTemp2,achBuf);
		strcat(achTemp2,"|");
		
		if(strcmp(achTemp2,pcPseudo) < 0)
		{
			strcpy(achTemp2,pcPseudo);
		}

			
		strcpy(achTemp,achTemp2);//sauvegarde de la bonne chaine

		//@@ strcpy(achTemp2,"43|");//insertion du code du SI
		strcpy(achTemp2,"90|");//insertion du code du SI
		
		_itoa(usALORS,achBuf,10);//insertion de l'offset du ALORS
		strcat(achTemp2,achBuf);
		strcat(achTemp2,"|");

		_itoa(usSINON,achBuf,10);//insertion de l'offset du SINON
		strcat(achTemp2,achBuf);
		strcat(achTemp2,"|");

		_itoa(usFINSI,achBuf,10);//insertion de l'offset du FINSI
		strcat(achTemp2,achBuf);
		strcat(achTemp2,"|");

		strcpy(achTemp,strstr(achTemp,"|"));//on recopie le reste de la chaine
		strcpy(achTemp,achTemp+strlen("|"));
		strcat(achTemp2,achTemp);
		
		strcpy(pcPseudo,achTemp2);

	}
	else		//dCode==44->declalage à cause du tantque
	{
		do
		{
			//on recopie le debut de la chaine jusqu'au premier "|" de achTemp dans achTemp2
			strcpy(achTemp3,achTemp);
			strcat(achTemp2,strtok(achTemp3,"|"));
			strcat(achTemp2,"|");
						
			//on deplace le pointeur jusqu'au premier "|"
			strcpy(achTemp,strstr(achTemp,"|"));
			strcpy(achTemp,achTemp+strlen("|"));

			//@@ F.D 27/05/2004
			dCodeAvant=dCode;

			dCode = atof(achTemp);

			//@@ if(dCode == 97)
			//@@ F.D 27/05/2004
			//@@if(dCode == 94)
			if((dCode == 94)&&(dCodeAvant!=1))
			{
				//on se cale sur l'opération après le SINON + le declage pour cause d'insertion des offset
				usFAIRE = usCpt+3;
			}
			//@@ if(dCode == 65)
			//@@ F.D 27/05/2004
			//@@if(dCode == 93)
			if((dCode == 93)&&(dCodeAvant!=1))
			{
				usFINTANTQUE = usCpt+3;
			}

			//@@ if(dCode == 43)//dectection d'un SI dans la boucle TANTQUE
			//@@ F.D 27/05/2004
			//@@if(dCode == 90)//dectection d'un SI dans la boucle TANTQUE
			if((dCode == 90)&&(dCodeAvant!=1))//dectection d'un SI dans la boucle TANTQUE
			{
				strcpy(pcPseudo,"");
				Decalage(achTemp);//on insere les offset (appel de decalage par recurssivité)
								
				//@@ F.D 27/05/2004
				dCodeAvant=dCode;

				dCode=atof(achTemp);

				//@@ while(dCode != 68)//on recopie la chaine dans achTemp2 jusqu'au FINSI
				//@@ F.D 27/05/2004
				//@@while(dCode != 91)//on recopie la chaine dans achTemp2 jusqu'au FINSI
				while((dCode != 91)||(dCodeAvant==1))//on recopie la chaine dans achTemp2 jusqu'au FINSI
				{
					//on recopie le debut de la chaine jusqu'au premier "|" de achTemp dans achTemp2
					strcpy(achTemp3,achTemp);
					strcat(achTemp2,strtok(achTemp3,"|"));
					strcat(achTemp2,"|");
								
					//on deplace le pointeur jusqu'au premier "|"
					strcpy(achTemp,strstr(achTemp,"|"));
					strcpy(achTemp,achTemp + strlen("|"));

					//@@ F.D 27/05/2004
					dCodeAvant=dCode;

					dCode=atof(achTemp);

					usCpt++;
				}
				//@@ F.D 27/05/2004
				dCodeAvant=dCode;

				dCode = 0;
			}
			//@@ if(dCode == 44)//dectection d'un TANTQUE dans la boucle TANTQUE
			//@@ F.D 27/05/2004
			//@@if(dCode == 92)//dectection d'un TANTQUE dans la boucle TANTQUE
			if((dCode == 92)&&(dCodeAvant!=1))//dectection d'un TANTQUE dans la boucle TANTQUE
			{
				strcpy(pcPseudo,"");
				Decalage(achTemp);//on insere les offset (appel de decalage par recurssivité)
								
				//@@ F.D 27/05/2004
				dCodeAvant=dCode;

				dCode=atof(achTemp);

				//@@ while(dCode != 65)//on recopie la chaine dans achTemp2 jusqu'au FINTANTQUE
				//@@ F.D 27/05/2004
				//@@while(dCode != 93)//on recopie la chaine dans achTemp2 jusqu'au FINTANTQUE
				while((dCode != 93)||(dCodeAvant==1))//on recopie la chaine dans achTemp2 jusqu'au FINTANTQUE
				{
					//on recopie le debut de la chaine jusqu'au premier "|" de achTemp dans achTemp2
					strcpy(achTemp3,achTemp);
					strcat(achTemp2,strtok(achTemp3,"|"));
					strcat(achTemp2,"|");
									
					//on deplace le pointeur jusqu'au premier "|"
					strcpy(achTemp,strstr(achTemp,"|"));
					strcpy(achTemp,achTemp + strlen("|"));

					//@@ F.D 27/05/2004
					dCodeAvant=dCode;

					dCode=atof(achTemp);

					usCpt++;
				}
				//@@ F.D 27/05/2004
				dCodeAvant=dCode;

				dCode = 0;
			}	
			usCpt++;
		}
		//@@while(dCode != 65);
		//@@ F.D 27/05/2004
		//@@while(dCode != 93);
		while((dCode != 93)||(dCodeAvant==1));
 
		_itoa((INT)dCode,achBuf,10);//on rajoute le 93 /*65*/
		strcat(achTemp2,achBuf);
		strcat(achTemp2,"|");
		
		if(strcmp(achTemp2,pcPseudo) < 0)
		{
			strcpy(achTemp2,pcPseudo);
		}
		
		strcpy(achTemp,achTemp2);//sauvegarde de la bonne chaine

		//@@ strcpy(achTemp2,"44|");//insertion du code TANTQUE
		strcpy(achTemp2,"92|");//insertion du code TANTQUE
		
		_itoa(usFAIRE,achBuf,10);//insertion de l'offset du FAIRE
		strcat(achTemp2,achBuf);
		strcat(achTemp2,"|");

		_itoa(usFINTANTQUE,achBuf,10);//insertion de l'offset du FINTANTQUE
		strcat(achTemp2,achBuf);
		strcat(achTemp2,"|");

		strcpy(achTemp,strstr(achTemp,"|"));//on recopie le reste de la chaine
		strcpy(achTemp,achTemp + strlen("|"));

		strcat(achTemp2,achTemp);
		
		strcpy(pcPseudo,achTemp2);
	}
	return usCpt;
}



//@@ //permet de changer les codes 98 & 99 en 68 et 97 en 65
//permet de changer les codes 95 & 96 en 91 et 94 en 93
USHORT Changer_Code(PCHAR pcPseudo)
{
	CHAR	achTemp[NBRE_INS_MAX];
	CHAR	achTemp2[NBRE_INS_MAX];
	CHAR	achTemp3[NBRE_INS_MAX];
	CHAR    achBuf[4];
	DOUBLE  dCode, dCodeAvant;

	USHORT	usNbPipe =0;
	INT		i, iCptPipe,iLng ;
	

	// @@ BG Compter le nb de pipe pour connaitre la fin 
	// (une équation est toujours de la forme "...|...|...|150" avec 150 = code de fin)
	iLng = strlen(pcPseudo);
	for (i = 0; i< iLng; i++)
	{
		if (pcPseudo[i] == '|')
		{
			usNbPipe++;
		}
	}

	//@@ F.D 27/05/2004
	dCodeAvant = 0;

	strcpy(achTemp,pcPseudo);
	strcpy(achTemp2,"");
	dCode=atof(achTemp);

	iCptPipe = 0;

	//@@ while(dCode != 79)
	// @@ BG Fin de la chaine pseudo par rapport au nb de pipes (plus par rapport au 150)
	// while(dCode != 150)
	while (iCptPipe <usNbPipe)
	{
		strcpy(achTemp3,achTemp);
		strcat(achTemp2,strtok(achTemp3,"|"));
		strcpy(achTemp2,strcat(achTemp2,"|"));

		strcpy(achTemp,strstr(achTemp,"|"));
		strcpy(achTemp,achTemp + strlen("|"));
		
		//@@ F.D 27/05/2004
		dCodeAvant=dCode;

		dCode=atof(achTemp);

		//@@ if(dCode == 98 || dCode == 99)
		//@@ F.D 27/05/2004
		//@@if(dCode == 95 || dCode == 96)
		if((dCode == 95 || dCode == 96)&&(dCodeAvant!=1))
		{
			//@@ //on remplace les codes par 68
			//on remplace les codes par 91
			//@@ _itoa(68,achBuf,10);
			_itoa(91,achBuf,10);
			strcat(achTemp2,achBuf);
			strcat(achTemp2,"|");
		
			strcpy(achTemp,strstr(achTemp,"|"));
			strcpy(achTemp,achTemp + strlen("|"));

			// @@ BG un pipe en plus de traité
			iCptPipe++;
		}
		//@@ if(dCode == 97)
		//@@ F.D 27/05/2004
		//@@if(dCode == 94)
		if((dCode == 94) &&(dCodeAvant!=1))
		{
			//@@ //on remplace les codes par 65
			//on remplace les codes par 93
			//@@ _itoa(65,achBuf,10);
			_itoa(93,achBuf,10);
			strcat(achTemp2,achBuf);
			strcat(achTemp2,"|");
		
			strcpy(achTemp,strstr(achTemp,"|"));
			strcpy(achTemp,achTemp+strlen("|"));

			// @@ BG un pipe en plus de traité
			iCptPipe++;
		}
		// @@ BG un pipe en plus de traité
		iCptPipe++;
	}
	//@@ _itoa(79,achBuf,10);
	_itoa(150,achBuf,10);
	strcat(achTemp2,achBuf);
	strcat(achTemp2,"\n");
	strcpy(pcPseudo,achTemp2);

	return OK;
}


//permet d'inserer le nombre de ligne au debut du programme
USHORT InsertionNbreLigne(VOID)
{
	FILE *	Fichier1;
	FILE *	Fichier2;
	CHAR	achPseudo[NBRE_INS_MAX];
	USHORT  usErreur = OK;
	USHORT	usNbreLigne = 0;
	PCHAR pPsd = NULL;
	CHAR achTmp[MAX_PATH + 1];
	
	//ouverture du fichier contenant le pseudo-code
	Fichier1 = fopen(achPSEUDOCODE,"r");
	if(Fichier1 == NULL)
	{
		CplErreur("Impossible d'ouvrir '%s'",achPSEUDOCODE);
		return NOK;
	}

	//ouverture d'un fichier temporaire
	Fichier2 = tmpfile();
	if(Fichier2 == NULL)
	{
		sprintf( achTmp, "%s", achPSEUDOCODE );
		if( pPsd = strstr( achTmp, ".psd" ))
			strcpy( pPsd, ".tmp" );
		Fichier2 = fopen( achTmp, "w+b" );
		if(Fichier2 == NULL)
		{
			CplErreur("Impossible d'ouvrir un fichier");
			return NOK;
		}
	}

	//on copie le fichier dans le fichier temporaire
	while(!feof(Fichier1))
	{
		usNbreLigne++;
		fgets(achPseudo,NBRE_INS_MAX,Fichier1);
		fprintf(Fichier2,"%s",achPseudo);
	}
	
	rewind(Fichier2);//on replace le pointeur au debut du fichier

	//changement du mode d'ouverture du fichier achPSEUDODODE en écriture
	fclose(Fichier1);
	Fichier1 = fopen(achPSEUDOCODE,"w");
	if(Fichier1 == NULL)
	{
		CplErreur("Impossible d'ouvrir : %s",achPSEUDOCODE);
		return NOK;
	}
	
	fprintf(Fichier1,"%d\n",usNbreLigne-2);
	// -2 car on enlève les lignes qui comportent le nombre de ligne
	// et {FIN}
	while(!feof(Fichier2))
	{
		fgets(achPseudo,NBRE_INS_MAX,Fichier2);
		fprintf(Fichier1,"%s",achPseudo);
	}
	fclose(Fichier1);
	fclose(Fichier2);

	if( pPsd )
		DeleteFile( achTmp ) ;

	return usErreur;
}