/*****************************************************************************/
/*                                                                           */
/* Sujet    : Compilateur DevIO												 */
/*                                                                           */
/* Language : LEX                                                            */
/*                                                                           */
/* Date     : 21 janvier 2002                                                */
/*                                                                           */
/*****************************************************************************/
/* Ce fichier contient la spécification LEX, c'est à dire la liste des		 */
/* descriptions des tokens qui seront fournies à LEX pour qu'il génère un    */
/* analyseur lexical.														 */
/*****************************************************************************/

%{
#include <windows.h>
#include "declar.h"
#include "compil_bison.h"

INT iTypeVar;

%}
/*---------------Définition des nombres---------------*/ 
chiffre					[0-9]
entier					{chiffre}+
exposant				[eE][+-]?{entier}
reel					{entier}("."{entier})?{exposant}?
hexadecimal				[0-9a-fA-F]
nombre_hexa				("[0")[xX]({hexadecimal}){1,8}

/*---------------Définition des variables-------------*/ 						 
lettre					[a-zA-Z]
alfanum					[a-zA-Z0-9_]

/* F.D 10/02/2006 : Modif pour que les variables puissent commencer par un chiffre ou '_' */
variable				({alfanum}+)({lettre}*)
/* variable				({lettre}+)({alfanum}*) */

variable_nom_long		({variable}+)(((":"){variable})*)

handle_variable			 ((("$"){variable})*)
handle_variable_nom_long ((("$"){variable_nom_long})*)

/* variable_incorrecte		({chiffre}+)({variable}*) */

/*----------Définition d'une chaine de caractères-----*/ 						 
chaine_sans_fin			\"[^"\n]*[\n]
chaine					\"[^\"\n]*\"
 

%%
sqrt|SQRT			return(RACINE);
cos|COS				return(COS); 
sin|SIN				return(SIN);
tan|TAN				return(TAN);		
acos|ACOS			return(ACOS);
asin|ASIN			return(ASIN);	 
atan|ATAN			return(ATAN);	 
log|LOG				return(LOG);	
log10|LOG10			return(LOG10);
exp|EXP				return(EXP);
max|MAX				return(MAX);
min|MIN				return(MIN);
abs|ABS				return(ABS);

and|AND				return(AND);
or|OR				return(OR);
xor|XOR				return(XOR);
not|NOT				return(NOT);

bit|BIT				{
					 return(BIT);
					}

if|IF				{
					 //@@ CplTrace("43|");
					 CplTrace("90|");
					 return(SI);
					}
then|THEN			{
					 //@@ CplTrace("98|");
					 CplTrace("95|");
					 return(ALORS);
					}
else|ELSE			{
					 //@@ CplTrace("99|");
					 CplTrace("96|");
					 return(SINON);
					}
					
endif|ENDIF			return(FINSI);
					
while|WHILE			{;
					 //@@ CplTrace("44|");
					 CplTrace("92|");
					 return(TANTQUE);
					}
do|DO				{
					 //@@ CplTrace("97|");
					 CplTrace("94|");
					 return(FAIRE);
					}
endwhile|ENDWHILE return(FINTANTQUE);
					
            /*@@ On remplace 'ET' et 'OU' par respectivement 'AND' et 'OR' (pour parler anglais) */
            /*@@et|ET				return(ET);*/
            /*@@ou|OU				return(OU);*/

declare_logical|DECLARE_LOGICAL	{
						strcpy(pcAutorisation,"DECLARATION");
						usTypeDeclare = DEVIO_DATA_LOGICAL;
						return(DECLARE_VAR);
					}
declare_alarm|DECLARE_ALARM {
						strcpy(pcAutorisation,"DECLARATION");
						usTypeDeclare = DEVIO_DATA_ALARM;
						return(DECLARE_VAR);
					}
declare_physical|DECLARE_PHYSICAL {
						strcpy(pcAutorisation,"DECLARATION");
						usTypeDeclare = DEVIO_DATA_PHYSICAL;
						return(DECLARE_VAR);
					}
declare_chrono|DECLARE_CHRONO {
						strcpy(pcAutorisation,"DECLARATION");
						usTypeDeclare = DEVIO_DATA_CHRONOMETER;
						return(DECLARE_VAR);
					}
declare_counter|DECLARE_COUNTER {
						strcpy(pcAutorisation,"DECLARATION");
						usTypeDeclare = DEVIO_DATA_COUNTER;
						return(DECLARE_VAR);
					}

declare_message|DECLARE_MESSAGE	{
 						strcpy(pcAutorisation,"DECLARATION");
// Suppression du type DEVIO_DATA_TEXT
//						usTypeDeclare = DEVIO_DATA_TEXT;
 						return(DECLARE_VAR);
					}


trace|TRACE			{
					 //@@ CplTrace("70|");
					 CplTrace("6|");
					 return(TRACE);
					}
clr_trace|CLR_TRACE	return(CLR_TRACE);

					
prog|PROG			return (PROG);
endprog|ENDPROG		{CplTrace("{FIN}");return(FINPROG);}
					
msb|MSB				return(MSB);
lsb|LSB				return(LSB);
					
ft_m|FT_M			return(FT_M);	
ft_d|FT_D			return(FT_D);
					
					
					
gray16|GRAY16		return(GRAY16);
gray32|GRAY32		return(GRAY32);
bcd16|BCD16			return(BCD16);
bcd32|BCD32			return(BCD32);
pt10016|PT10016		return(PT10016);
pt10032|PT10032		return(PT10032);
	
signed16|SIGNED16	return(SIGNED16);
					
get_time|GET_TIME	return(GET_TIME);
year|YEAR			return(ANNEE);
month|MONTH			return(MOIS);
day|DAY				return(JOUR);
hour|HOUR			return(HEURE);
minute|MINUTE		return(MINUTE);
second|SECOND		return(SECONDE);
horodate|HORODATE	return(HORODATE);
dday|DDAY			return(JOURJ);

current|CURRENT		return(CURRENT);
infinite|INFINITE	return(INFINIT);
week|WEEK			return(WEEK);
					
wait|WAIT			return(ATTENDRE);
					
raz|RAZ				return(RAZ);

read|READ			return(READ);
write|WRITE			return(WRITE);
state|STATE			return(STATE);
dating|DATING		return(DATING);
					
yes|YES				return(OUI);
no|NO				return(NON);
					
true|TRUE			return(VRAI);
false|FALSE			return(FAUX);

one|ONE				return(UN);
zero|ZERO			return(ZERO);

monday|MONDAY			return(LUNDI);
tuesday|TUESDAY			return(MARDI);
wednesday|WEDNESDAY		return(MERCREDI);
thursday|THURSDAY		return(JEUDI);
friday|FRIDAY			return(VENDREDI);
saturday|SATURDAY		return(SAMEDI);
sunday|SUNDAY			return(DIMANCHE);

algostate|ALGOSTATE     return(ALGOSTATE);

num_value|NUM_VALUE		{yylval.sIdVar.hObjectHandle = DEVIO_NO_HANDLE; return(VALEUR_NUM);}
log_value|LOG_VALUE		{yylval.sIdVar.hObjectHandle = DEVIO_NO_HANDLE; return(VALEUR_LOG);}

{reel}					{
							 yylval.dNombre = atof(yytext); 
							 return (NOMBRE);
						}

{variable}				{
							 // Si c'est le nom du programme
							 if(!strcmp(pcAutorisation,"PROGRAMME"))
							 {
								strcpy(pcAutorisation,"VIDE");
								switch(usTypeDeclare)
								{
									case Type_PROGRAMME:
										CplTrace("{%s}\n",yytext);
										return(NOM_PROGRAMME);
									default:
										CplErreur("-%s- type de variable incorrecte!",yytext);
								}
							 }
							 // Sinon, Si c'est une déclaration de variable
							 else if (!strcmp(pcAutorisation,"DECLARATION"))
							 {
								strcpy(pcAutorisation,"VIDE");
								strcpy(yylval.sIdVar.aucName, yytext);
								yylval.sIdVar.usObjectType = usTypeDeclare;
								switch(usTypeDeclare)
								{
									case DEVIO_DATA_LOGICAL:
									case DEVIO_DATA_ALARM:
										return(VARIABLE_LOG);

									case DEVIO_DATA_PHYSICAL:
										return(VARIABLE_NUM);

// Suppression du type DEVIO_DATA_TEXT
//									case DEVIO_DATA_TEXT:
//										return(VARIABLE_MESSAGE);

									case DEVIO_DATA_COUNTER:
										return(VARIABLE_COMPTEUR);

									case DEVIO_DATA_CHRONOMETER:
										return(VARIABLE_CHRONO);

									default:
										CplErreur("-%s- type de variable incorrecte!",yytext);
								}
							 }
							 else // Utilisation d'une variable existante
							 {
								 // Si la fonction permettant d'obtenir l'ID de la variable
								 // existe
								 if(StructInit.pCmpFctGetIdSymb != NULL)
								 {
									// Demande de la structure ID de la variable
									if (StructInit.pCmpFctGetIdSymb(yytext, &yylval.sIdVar) == DEVIO_OK)
									{
										switch (yylval.sIdVar.usObjectType)
										{
											case DEVIO_DATA_LOGICAL:
											case DEVIO_DATA_ALARM:
											case DEVIO_DATA_BOOL   : 
												return(VARIABLE_LOG);

											case DEVIO_EQUIPMENT	:
											case DEVIO_DATA_BYTE    : 
											case DEVIO_DATA_UCHAR   :
											case DEVIO_DATA_CHAR    :
											case DEVIO_DATA_USHORT  :
											case DEVIO_DATA_SHORT   :
											case DEVIO_DATA_UINT    :
											case DEVIO_DATA_INT     :
											case DEVIO_DATA_ULONG   :
											case DEVIO_DATA_LONG    :
											case DEVIO_DATA_FLOAT   :
											case DEVIO_DATA_DOUBLE  :
											case DEVIO_DATA_PHYSICAL:
												return(VARIABLE_NUM);

// Suppression du type DEVIO_DATA_TEXT
//											case DEVIO_DATA_TEXT:
//												return(VARIABLE_MESSAGE);

											case DEVIO_DATA_COUNTER:
												return(VARIABLE_COMPTEUR);

											case DEVIO_DATA_CHRONOMETER:
												return(VARIABLE_CHRONO);

											default:
												CplErreur("-%s- type de variable incorrecte!",yytext);

										}
									}
								    else 
								    {
									   CplErreur("-%s- nom de variable incorrecte!",yytext);
								    }
								 }
								 else 
								 {
									CplErreur("-%s- nom de variable incorrecte!",yytext);
								 }
							 }
						}

{variable_nom_long}		{
							 // Si la fonction permettant d'obtenir l'ID de la variable
							 // existe
							 if(StructInit.pCmpFctGetIdSymb != NULL)
							 {
								// Demande de la structure ID de la variable
								if (StructInit.pCmpFctGetIdSymb(yytext, &yylval.sIdVar) == DEVIO_OK)
								{
									switch (yylval.sIdVar.usObjectType)
									{
										case DEVIO_DATA_LOGICAL:
										case DEVIO_DATA_ALARM:
										case DEVIO_DATA_BOOL   : 
											return(VARIABLE_LOG);

										case DEVIO_EQUIPMENT	:
										case DEVIO_DATA_BYTE    : 
										case DEVIO_DATA_UCHAR   :
										case DEVIO_DATA_CHAR    :
										case DEVIO_DATA_USHORT  :
										case DEVIO_DATA_SHORT   :
										case DEVIO_DATA_UINT    :
										case DEVIO_DATA_INT     :
										case DEVIO_DATA_ULONG   :
										case DEVIO_DATA_LONG    :
										case DEVIO_DATA_FLOAT   :
										case DEVIO_DATA_DOUBLE  :
										case DEVIO_DATA_PHYSICAL:
											return(VARIABLE_NUM);
										case DEVIO_DATA_COUNTER:
											return(VARIABLE_COMPTEUR);
										case DEVIO_DATA_CHRONOMETER:
											return(VARIABLE_CHRONO);

										default:
											CplErreur("-%s- type de variable incorrecte!",yytext);

									}
								}
								else 
								{
								   CplErreur("-%s- nom de variable incorrecte!",yytext);
								}
							 }
							 else 
							 {
								CplErreur("-%s- nom de variable incorrecte!",yytext);
							 }
						}

{handle_variable}	    {
							 // Si la fonction permettant d'obtenir l'ID de la variable
							 // existe
							 if(StructInit.pCmpFctGetIdSymb != NULL)
							 {
								// Demande de la structure ID de la variable
								if (StructInit.pCmpFctGetIdSymb(&yytext[1], &yylval.sIdVar) == DEVIO_OK)
								{
									// On prend le handle que l'on traite comme une constante
									yylval.dNombre = yylval.sIdVar.hObjectHandle; 
									return (NOMBRE);
								}
								else 
								{
								   CplErreur("-%s- nom de variable incorrecte!",&yytext[1]);
								}
							 }
							 else 
							 {
								CplErreur("-%s- nom de variable incorrecte!",&yytext[1]);
							 }
						}

{handle_variable_nom_long} {
							 // Si la fonction permettant d'obtenir l'ID de la variable
							 // existe
							 if(StructInit.pCmpFctGetIdSymb != NULL)
							 {
								// Demande de la structure ID de la variable
								if (StructInit.pCmpFctGetIdSymb(&yytext[1], &yylval.sIdVar) == DEVIO_OK)
								{
									// On prend le handle que l'on traite comme une constante
									yylval.dNombre = yylval.sIdVar.hObjectHandle; 
									return (NOMBRE);
								}
								else 
								{
								   CplErreur("-%s- nom de variable incorrecte!",&yytext[1]);
								}
							 }
							 else 
							 {
								CplErreur("-%s- nom de variable incorrecte!",&yytext[1]);
							 }
						}

{nombre_hexa}			{
							yylval.dNombre = CplExtrait_Nombre_Hexa (yytext);
							return(NOMBRE_HEXA);
						}


					
{chaine}				{
							 yylval.pcMessage = CplExtrait_message (yytext);
							 return (MESSAGE);
						}

{chaine_sans_fin}		{
							CplErreur("Chaine sans fin");
						}
							
 
 

"+"				return ('+');
"-"				return ('-');
"*"				return ('*');
"/"				return ('/');
"="				return ('=');
"("				return ('(');
")"				return (')');
"^"				return ('^');
" "				;
"\t"			;
"\n"			{iNumligne++;return (RC);}
"=="			return (EQ);
">="			return (GE);
">" 			return (GT);
"<="			return (LE);
"<" 			return (LT);
"<>"			return (NE);
","				return(',');
"!"				return('!');

":"				return (':');

"."				return('.');

"#"				return('#');
&.*				return (COMMENTAIRE);
"{"				{
					strcpy(pcAutorisation,"PROGRAMME");
					usTypeDeclare = Type_PROGRAMME;
					return('{');
				}
"}"				return('}');

.				{
					 /*tout autre caractère non valide*/
					 CplErreur("-%s- caractere non valide.",yytext);
				}


%%


INT yywrap()
{
	YY_NEW_FILE;
	return TRUE;
}
