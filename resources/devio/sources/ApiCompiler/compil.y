/*****************************************************************************/
/*                                                                           */
/* Sujet    : Compilateur pour le serveur OPC                                */
/*                                                                           */
/* Language : YACC                                                           */
/*                                                                           */
/* Date     : Juin 2000                                                      */
/*                                                                           */
/*****************************************************************************/

%{

#include <windows.h>
#include <stdio.h>
#include <time.h>
#include <malloc.h>
#include <stdlib.h>
#include <conio.h>
#include <direct.h>


#include "declar.h"

USHORT	usNombreErreurCompil;
CMPINIT StructInit;
HANDLE	hMutexProtection;
HANDLE	hMutexProtection2;
CHAR	achPSEUDOCODE[MAX_PATH];
CHAR	achCODE[MAX_PATH];
CHAR    szBufferErreur[MAX_BUFF_ERREUR];
CHAR	szBufferPseudoCode[MAX_BUFF_PSEUDO];
%}

%union
{	
	DOUBLE		dNombre;
	PCHAR		pcMessage;
	CHAR		achNom[20];
	_DEVIO_ID	sIdVar;
}


/*************************************************************************************/
/*						Déclaration des mots clés du langage						 */
/*************************************************************************************/

%token <dNombre>	NOMBRE				/* Déclaration d'un nombre	  */
%token <dNombre>	NOMBRE_HEXA

%token <sIdVar>	 VARIABLE_NUM		/* Déclaration des variables  */
%token <sIdVar>	 VARIABLE_LOG
%token <sIdVar>  VARIABLE_MESSAGE
%token <sIdVar>	 VARIABLE_CHRONO
%token <sIdVar>	 VARIABLE_COMPTEUR
%token <sIdVar>	 VARIABLE_CUMUL

%token <sIdVar>	 VALEUR_NUM
%token <sIdVar>	 VALEUR_LOG

%token <sIdVar>  NOM_PROGRAMME	/* Nom du programme			  */


/* Variable E/S				  */
/*@@
%token <achNom>		VARIABLE_ES_BOOL	
%token <achNom>		VARIABLE_ES_USHORT
%token <achNom>		VARIABLE_ES_ULONG
%token <achNom>		VARIABLE_ES_ARRAY
*/

%token <dNombre>	COMMENTAIRE		/* Déclaration du commentaire */

%token <dNombre>	RC				/* Retour Chariot			  */
%token <pcMessage>	MESSAGE			/* Déclaration du message	  */
	
%token <dNombre>	RACINE			/* Racine carrée */
%token <dNombre>	COS				/* Cos			 */
%token <dNombre>	SIN				/* Sin			 */		
%token <dNombre>	TAN				/* Tan			 */
%token <dNombre>	ACOS			/* Acos			 */
%token <dNombre>	ASIN			/* Asin			 */ 
%token <dNombre>	ATAN			/* Atan			 */ 
%token <dNombre>	LOG				/* Log naturel	 */
%token <dNombre>	LOG10			/* Log en base 10*/
%token <dNombre>	EXP				/* Exponentiel	 */
%token <dNombre>	ABS				/* Valeur Absolue*/
%token <dNombre>	MAX				/* Maximum		 */
%token <dNombre>	MIN				/* Minimum		 */
									
%token <dNombre>	AND				/* ET logique	 */
%token <dNombre>	OR				/* OU logique	 */
%token <dNombre>	XOR				/* OU exclusif	 */
%token <dNombre>	NOT				/* Complement	 */
									
%token <dNombre>	BIT				/* Extraction d'un bit */

%token <dNombre>	EQ				/* Egalité		 */
%token <dNombre>	GE				/* Sup ou Egal	 */
%token <dNombre>	GT				/* Sup Strict	 */
%token <dNombre>	LE				/* Inf ou Egal	 */
%token <dNombre>	LT				/* Inf Strict	 */
%token <dNombre>	NE				/* Différent     */
				
%token <dNombre>	SI				/* Instruction du*/
%token <dNombre>	ALORS			/* SI...ALORS... */
%token <dNombre>	SINON			/* SINON		 */	
%token <dNombre>	FINSI	
				
%token <dNombre>	TANTQUE			/* Instruction du*/
%token <dNombre>	FAIRE			/* TANTQUE...    */
%token <dNombre>	FINTANTQUE		

		
/*@@ On remplace 'ET' et 'OU' par respectivement 'AND' et 'OR' (pour parler anglais) */
/*@@%token <dNombre>	ET	*/			/* ET entre 2 conditions */
/*@@%token <dNombre>	OU	*/			/* OU entre 2 conditions */
					
%token <dNombre>	DECLARE_VAR		/* Déclaration des variables */

%token <dNombre>	LSB				/* Bit de Poids Faibles */
%token <dNombre>	MSB				/* Bit de Poids Forts   */

%token <dNombre>	FT_M			/* Front montant d'un bit    */
%token <dNombre>	FT_D			/* Front descendant d'un bit */ 

%token <dNombre>	GRAY16			/* Fonction de transformation */
%token <dNombre>	GRAY32
%token <dNombre>	BCD16
%token <dNombre>	BCD32
%token <dNombre>	PT10016
%token <dNombre>	PT10032
%token <dNombre>	SIGNED16

%token <dNombre>	TRACE			/* Fonction écrivant un message dans un fichier */
%token <dNombre>	CLR_TRACE		/* Fonction vidant le fichier de ma trace		*/
					
%token <dNombre>	PROG			/* Début du PROGRAMME */
%token <dNombre>	FINPROG			/* Fin du PROGRAMME   */

%token <dNombre>	GET_TIME		/* Fonction retournant le nombre de secondes  */
%token <dNombre>	ANNEE			/* Fonction retournant l'année du get_time    */
%token <dNombre>	MOIS			/* Fonction retournant le mois du get_time    */
%token <dNombre>	JOUR			/* Fonction retournant le jour du get_time    */
%token <dNombre>	JOURJ			/* Fonction retournant le jour littéral di get_time*/
%token <dNombre>	HEURE			/* Fonction retournant l'heure du get_time    */
%token <dNombre>	MINUTE			/* Fonction retournant la minute du get_time  */
%token <dNombre>	SECONDE			/* Fonction retournant la seconde du get_time */
%token <dNombre>	HORODATE		/* Fonction affichant l'heure en format standart*/

%token <dNombre>	ATTENDRE		/* Fonction effectuant un attente			  */

%token <dNombre>	RAZ				/* Remise à Zéro des Compteurs et des Cumuls  */
%token <dNombre>	CURRENT
%token <dNombre>	INFINIT
%token <dNombre>	WEEK

%token <dNombre>	READ			/* Fonction lisant une entrée/sortie		  */
%token <dNombre>	WRITE			/* Fonction écrivant sur une entrée/sortie	  */
%token <dNombre>	STATE			/* Fonction renvoyant l'état d'une E/S        */
%token <dNombre>	DATING			/* Fonction renvoyant la datation (horodatage)*/
									/* d'une E/S        */

%token <dNombre>	OUI				/* Définition de constantes utilisateurs	  */
%token <dNombre>	NON
%token <dNombre>	VRAI
%token <dNombre>	FAUX
%token <dNombre>	UN
%token <dNombre>	ZERO

%token <dNombre>	LUNDI			/* Définitions des jours de la semaine		  */
%token <dNombre>	MARDI
%token <dNombre>	MERCREDI
%token <dNombre>	JEUDI
%token <dNombre>	VENDREDI
%token <dNombre>	SAMEDI
%token <dNombre>	DIMANCHE

%token <dNombre>	ALGOSTATE      /* Etat d'un algo appliqué à une variable */



/*************************************************************************************/
/*							Déclaration des priorités								 */
/*************************************************************************************/

%right '='
/*@@ On remplace 'ET' et 'OU' par respectivement 'AND' et 'OR' (pour parler anglais) */
/*@@%left OU ET '!' AND OR XOR NOT*/
%left '!' AND OR XOR NOT
%left EQ GE GT LE LT NE
%left '+','-'
%left '*','/'
%left '^'
%left '#'
%nonassoc PLUS MOINS


/*************************************************************************************/
/*						Déclaration du debut de l'analyse lexicale			         */
/*************************************************************************************/

%start programme						/* L'analyse commence par "programme" */

%%

/*************************************************************************************/
/*						Déclaration des règles syntaxiques du langage				 */
/*************************************************************************************/


programme:  suite_commentaire PROG'{'NOM_PROGRAMME'}'RC sequence FINPROG suite_RC  {return ERREUR;};

sequence: /*vide*/											{CplFin();};
sequence: sequence declaration RC							{CplFin();};
sequence: sequence instruction RC							{CplFin();};
sequence: sequence COMMENTAIRE RC							{CplFin();};

suite_RC: /*vide*/											{};
suite_RC: suite_RC RC										{};

suite_commentaire: /*vide*/									{};
suite_commentaire: suite_commentaire RC						{};
suite_commentaire: suite_commentaire COMMENTAIRE RC			{};

declaration: DECLARE_VAR'('VARIABLE_LOG')' 				{CplDeclareVar($3);};
declaration: DECLARE_VAR'('VARIABLE_NUM')'				{CplDeclareVar($3);};
declaration: DECLARE_VAR'('VARIABLE_CHRONO')'			{CplDeclareVar($3);};
declaration: DECLARE_VAR'('VARIABLE_COMPTEUR')'			{CplDeclareVar($3);};
declaration: DECLARE_VAR'('VARIABLE_MESSAGE')'			{CplDeclareVar($3);};			


instruction: /*vide*/										{};
instruction: formule	 									{};
instruction: instruction_SI 								{};
instruction: instruction_TANTQUE 							{};
instruction: instruction_TRACE			 					{};

suite_instruction: /*vide*/									{};
suite_instruction: suite_instruction RC						{};
suite_instruction: suite_instruction COMMENTAIRE RC			{};
suite_instruction: suite_instruction formule RC				{};
suite_instruction: suite_instruction instruction_SI RC		{};
suite_instruction: suite_instruction instruction_TANTQUE RC	{};
suite_instruction: suite_instruction instruction_TRACE RC	{};

formule: formule_num										{};
formule: formule_log										{};
formule: formule_mes										{};
formule: formule_ccc										{};

/**@@ 07/03/2005 une formule peut être entre () @@@@@@@@@@@@*/ 
formule_num: '('formule_num')'								{};
formule_num: affectation_num								{};
formule_num: ATTENDRE'('duree')'							{CplAttendre();};
/**@@ Ajout pour pouvoir avoir des formules sans affectation **/
formule_num: '='expression_num								{};
	

/**@@ 07/03/2005 une formule peut être entre () @@@@@@@@@@@@*/ 
formule_log: '('formule_log')'								{};
formule_log: affectation_log								{};
formule_log: WRITE'('VARIABLE_LOG','expression_log')'	{CplVar_ES($3);CplEcrire();};
/**@@ Ajout pour pouvoir avoir des formules sans affectation **/
formule_log: '='expression_log								{};

/**@@ 07/03/2005 une formule peut être entre () @@@@@@@@@@@@*/ 
formule_mes: '('formule_mes')'								{};
formule_mes: affectation_mes								{};
/**@@ Ajout pour pouvoir avoir des formules sans affectation **/
formule_mes: '='expression_mes								{};

formule_ccc: RAZ'('VARIABLE_COMPTEUR')'						{CplEvalVar($3);CplRaz();};
formule_ccc: RAZ'('VARIABLE_CHRONO')'						{CplEvalVar($3);CplRaz();};

affectation_num: VARIABLE_NUM'='expression_num				{CplAssignVar($1);};
affectation_log: VARIABLE_LOG'='expression_log				{CplAssignVar($1);};
affectation_mes: VARIABLE_MESSAGE'='expression_mes			{CplAssignVar($1);};

instruction_SI: SI'('expression_log')'ALORS RC suite_instruction FINSI								
															{
															 //@@ CplTrace("99|68|");
															 CplTrace("96|91|");
															 };
instruction_SI: SI'('expression_log')'ALORS RC suite_instruction SINON RC suite_instruction FINSI	
															{
															 //@@ CplTrace("68|");
															 CplTrace("91|");
															};
instruction_TANTQUE: TANTQUE'('expression_log')'FAIRE RC suite_instruction FINTANTQUE	
															{
															 //@@ CplTrace("65|");
															 CplTrace("93|");
															};

instruction_TRACE: TRACE'('expression_mes','expression_mes')'{CplEcrire_Message();};
instruction_TRACE: TRACE'('expression_mes','expression_mes','variable')'{CplEcrire_Message();};
instruction_TRACE: CLR_TRACE'('expression_mes')'			{CplClrTrace();};

variable: VARIABLE_NUM										{CplEvalVar($1);};
variable: VARIABLE_LOG										{CplEvalVar($1);};
variable: VARIABLE_COMPTEUR									{CplEvalVar($1);};
variable: VARIABLE_CHRONO									{CplEvalVar($1);};

expression_num: VALEUR_NUM									{CplEvalVar($1);};
expression_num: VARIABLE_NUM								{CplEvalVar($1);};
expression_num: NOMBRE										{CplConstNombre($1);};
expression_num: NOMBRE_HEXA									{CplConstNombre($1);};
expression_num: '('expression_num')'						{};
expression_num: expression_num'+'expression_num				{CplAdd();};
expression_num: expression_num'-'expression_num				{CplSub();};
expression_num: expression_num'*'expression_num				{CplMul();};
expression_num: expression_num'/'expression_num				{CplDiv();};
expression_num: expression_num'^'expression_num				{CplPuis();};
expression_num: RACINE'('expression_num')' 					{CplRacine();};
expression_num: COS'('expression_num')'						{CplCos();};
expression_num: SIN'('expression_num')'						{CplSin();};
expression_num: TAN'('expression_num')'						{CplTan();};
expression_num: ACOS'('expression_num')'					{CplAcos();};
expression_num: ASIN'('expression_num')'					{CplAsin();};
expression_num: ATAN'('expression_num')'					{CplAtan();};
expression_num: LOG'('expression_num')'						{CplLog();};
expression_num: LOG10'('expression_num')'					{CplLog10();};
expression_num: EXP'('expression_num')'						{CplExp();};
expression_num: ABS'('expression_num')'						{CplAbs();};
expression_num: MAX'('expression_num','expression_num')'	{CplMax();};
expression_num: MIN'('expression_num','expression_num')'	{CplMin();};
expression_num: '-'expression_num %prec MOINS				{CplMoins();};
expression_num: '+'expression_num %prec PLUS				{};
expression_num: GET_TIME									{CplGettime();};
expression_num: ANNEE'('expression_num')'					{CplAnnee();};
expression_num: MOIS'('expression_num')'					{CplMois();};
expression_num: JOUR'('expression_num')'					{CplJour();};
expression_num: JOURJ'('expression_num')'					{CplTrace("58|");};
expression_num: HEURE'('expression_num')'					{CplHeure();};
expression_num: MINUTE'('expression_num')'					{CplMinute();};
expression_num: SECONDE'('expression_num')'					{CplSeconde();};

expression_num: GRAY16'('expression_num')'					{CplGRAY16();};
expression_num: GRAY32'('expression_num')'					{CplGRAY32();};
expression_num: BCD16'('expression_num')'					{CplBCD16();};
expression_num: BCD32'('expression_num')'					{CplBCD32();};
expression_num: PT10016'('expression_num')'					{CplPT10016();};
expression_num: PT10032'('expression_num')'					{CplPT10032();};
expression_num: SIGNED16'('expression_num')'				{CplSIGNED16();};

expression_num: STATE'('expression_num')'					{CplState();};
expression_num: STATE'('expression_log')'					{CplState();};

expression_num: STATE'('VARIABLE_COMPTEUR')'				{CplEvalVar($3);CplState();};
expression_num: STATE'('VARIABLE_CHRONO')'					{CplEvalVar($3);CplState();};

expression_num: DATING'('expression_num')'					{CplDating();};
expression_num: DATING'('expression_log')'					{CplDating();};

expression_num: DATING'('VARIABLE_COMPTEUR')'				{CplEvalVar($3);CplDating();};
expression_num: DATING'('VARIABLE_CHRONO')'					{CplEvalVar($3);CplDating();};

expression_num: ALGOSTATE'('expression_mes','expression_num')'{CplAlgoState();};

expression_num: VARIABLE_COMPTEUR'.'CURRENT 				{CplEvalVar($1);CplCCurrent();};
expression_num: VARIABLE_CHRONO'.'CURRENT 					{CplEvalVar($1);CplCCurrent();};
expression_num: VARIABLE_COMPTEUR'.'SECONDE					{CplEvalVar($1);CplCSecond();};
expression_num: VARIABLE_CHRONO'.'SECONDE					{CplEvalVar($1);CplCSecond();};
expression_num: VARIABLE_COMPTEUR'.'MINUTE					{CplEvalVar($1);CplCMinute();};
expression_num: VARIABLE_CHRONO'.'MINUTE					{CplEvalVar($1);CplCMinute();};
expression_num: VARIABLE_COMPTEUR'.'HEURE					{CplEvalVar($1);CplCHour();};
expression_num: VARIABLE_CHRONO'.'HEURE						{CplEvalVar($1);CplCHour();};
expression_num: VARIABLE_COMPTEUR'.'JOUR					{CplEvalVar($1);CplCDay();};
expression_num: VARIABLE_CHRONO'.'JOUR						{CplEvalVar($1);CplCDay();};
expression_num: VARIABLE_COMPTEUR'.'WEEK					{CplEvalVar($1);CplCWeek();};
expression_num: VARIABLE_CHRONO'.'WEEK						{CplEvalVar($1);CplCWeek();};
expression_num: VARIABLE_COMPTEUR'.'MOIS					{CplEvalVar($1);CplCMonth();};
expression_num: VARIABLE_CHRONO'.'MOIS						{CplEvalVar($1);CplCMonth();};
expression_num: VARIABLE_COMPTEUR'.'ANNEE					{CplEvalVar($1);CplCYear();};
expression_num: VARIABLE_CHRONO'.'ANNEE						{CplEvalVar($1);CplCYear();};
expression_num: VARIABLE_COMPTEUR'.'INFINIT					{CplEvalVar($1);CplCInfinite();};
expression_num: VARIABLE_CHRONO'.'INFINIT					{CplEvalVar($1);CplCInfinite();};

constante_log: VRAI											{CplConstLog(1);};
constante_log: FAUX											{CplConstLog(0);};
constante_log: OUI											{CplConstLog(1);};
constante_log: NON											{CplConstLog(0);};
constante_log: UN											{CplConstLog(1);};
constante_log: ZERO											{CplConstLog(0);};

expression_log: VALEUR_LOG									{CplEvalVar($1);};
expression_log: VARIABLE_LOG								{CplEvalVar($1);};
expression_log: constante_log								{};
expression_log: '('expression_log')'						{};
expression_log: expression_log AND expression_log			{CplAnd();};
expression_log: expression_log OR  expression_log			{CplOr();};
expression_log: expression_log XOR expression_log			{CplXor();};
expression_log: NOT expression_log							{CplNot();};
expression_log: '!'expression_log							{CplNot();};

expression_log: expression_log EQ expression_log 			{CplEq();};
expression_log: expression_log NE expression_log 			{CplNe();};

expression_log: expression_num EQ expression_num 			{CplEq();};
expression_log: expression_num NE expression_num 			{CplNe();};
expression_log: expression_num GE expression_num 			{CplGe();};
expression_log: expression_num GT expression_num 			{CplGt();};
expression_log: expression_num LE expression_num 			{CplLe();};
expression_log: expression_num LT expression_num 			{CplLt();};

expression_log: BIT'('expression_num','expression_num')'		{CplExtract_Bit();};



expression_mes: expression_mes'+'expression_mes				{CplAddMes();};
expression_mes: VARIABLE_MESSAGE							{CplEvalVar($1);};
expression_mes: MESSAGE										{CplMessage($1);};						
expression_mes: HORODATE'('expression_num')'				{CplHorodate();};
/*@@expression_mes: READ'('VARIABLE_ES_ARRAY')'				{};*/
expression_mes: READ'('VARIABLE_MESSAGE')'				{};


duree: expression_num										{};

/*
front: FT_M													{CplFrontMontant();};
front: FT_D													{CplFrontDescendant();};
*/
/*
jour: LUNDI													{CplConstLog(1);};
jour: MARDI													{CplConstLog(2);};	
jour: MERCREDI												{CplConstLog(3);};
jour: JEUDI													{CplConstLog(4);};
jour: VENDREDI												{CplConstLog(5);};
jour: SAMEDI												{CplConstLog(6);};
jour: DIMANCHE												{CplConstLog(7);};
*/

/*************************************************************************************/
/*							Détection des erreurs									 */
/*************************************************************************************/

programme:  suite_commentaire PROG error								
															{CplErreur("Il manque le nom du programme");CplErreur("FIN de la compilation...");/*return ERREUR;*/};
programme: suite_commentaire PROG '{'NOM_PROGRAMME error	{CplErreur("Il manque le '}'");};
programme: suite_commentaire PROG '{'NOM_PROGRAMME'}' error	{CplErreur("Il faut passez à la ligne");CplErreur("FIN de la compilation...");/*return ERREUR;*/};

programme: suite_commentaire PROG '{'NOM_PROGRAMME'}'RC sequence error 
															{CplErreur("Il manque le <FINPROG>");CplErreur("FIN de la compilation...");/*return ERREUR;*/};

sequence: sequence error RC									{CplErreur("Erreur de syntaxe !");};

sequence: sequence PROG error								{CplErreur("<PROG> tout seul");};

sequence: sequence FINPROG suite_RC error					{CplErreur("<FINPROG> tout seul");};

sequence: sequence ALORS error								{CplErreur("<ALORS> tout seul");};

sequence: sequence SINON error								{CplErreur("<SINON> tout seul");};

sequence: sequence FINSI error								{CplErreur("<FINSI> tout seul");};

sequence: sequence FAIRE error								{CplErreur("<FAIRE> tout seul");};

sequence: sequence FINTANTQUE error							{CplErreur("<FINTANTQUE> tout seul");};

sequence: sequence RACINE error								{CplErreur("<RACINE> tout seul");};
sequence: sequence RACINE'('error							{CplErreur("Il manque l'affectation devant <RACINE>");};

sequence: sequence COS error								{CplErreur("<COS> tout seul");};
sequence: sequence COS'('error								{CplErreur("Il manque l'affectation devant <COS>");};

sequence: sequence SIN error								{CplErreur("<SIN> tout seul");};
sequence: sequence SIN'('error								{CplErreur("Il manque l'affectation devant <SIN>");};

sequence: sequence TAN error								{CplErreur("<TAN> tout seul");};
sequence: sequence TAN'('error								{CplErreur("Il manque l'affectation devant <TAN>");};

sequence: sequence ACOS error								{CplErreur("<ACOS> tout seul");};
sequence: sequence ACOS'('error								{CplErreur("Il manque l'affectation devant <ACOS>");};

sequence: sequence ASIN error								{CplErreur("<ASIN> tout seul");};
sequence: sequence ASIN'('error								{CplErreur("Il manque l'affectation devant <ASIN>");};

sequence: sequence ATAN error								{CplErreur("<ATAN> tout seul");};
sequence: sequence ATAN'('error								{CplErreur("Il manque l'affectation devant <ATAN>");};

sequence: sequence LOG error								{CplErreur("<LOG> tout seul");};
sequence: sequence LOG'('error								{CplErreur("Il manque l'affectation devant <LOG>");};

sequence: sequence LOG10 error								{CplErreur("<LOG10> tout seul");};
sequence: sequence LOG10'('error							{CplErreur("Il manque l'affectation devant <LOG10>");};

sequence: sequence EXP error								{CplErreur("<EXP> tout seul");};
sequence: sequence EXP'('error								{CplErreur("Il manque l'affectation devant <EXP>");};

sequence: sequence '=' error								{CplErreur("'=' tout seul");};
sequence: sequence '+' error								{CplErreur("'+' tout seul");};
sequence: sequence '-' error								{CplErreur("'-' tout seul");};
sequence: sequence '/' error								{CplErreur("'/' tout seul");};
sequence: sequence '*' error								{CplErreur("'*' tout seul");};
sequence: sequence '(' error								{CplErreur("'(' tout seul");};
sequence: sequence ')' error								{CplErreur("')' tout seul");};
sequence: sequence '<' error								{CplErreur("'<' tout seul");};
sequence: sequence '>' error								{CplErreur("'<' tout seul");};
sequence: sequence ',' error								{CplErreur("',' tout seul");};
sequence: sequence '!' error								{CplErreur("'!' tout seul");};
sequence: sequence '#' error								{CplErreur("'#' tout seul");};

declaration: DECLARE_VAR error 							{CplErreur("Erreur dans le format de <DECLARE_xxxx()>");};
declaration: DECLARE_VAR'('VARIABLE_LOG error 			{CplErreur("Il manque ')'");};
declaration: DECLARE_VAR'('VARIABLE_CHRONO error			{CplErreur("Il manque ')'");};
declaration: DECLARE_VAR'('VARIABLE_COMPTEUR error		{CplErreur("Il manque ')'");};
declaration: DECLARE_VAR'('VARIABLE_MESSAGE error		{CplErreur("Il manque ')'");};	

formule_num: ATTENDRE error 								{CplErreur("Erreur dans le format de <ATTENDRE(...)>");};
formule_num: ATTENDRE'('duree error 						{CplErreur("Il manque ')'");};
formule_num: ATTENDRE'('error 								{CplErreur("Erreur dans le format de <ATTENDRE>");};

formule_ccc: RAZ error 										{CplErreur("Il manque '('");};
formule_ccc: RAZ'(' error 									{CplErreur("Erreur dans le format de <RAZ>");};
formule_ccc: RAZ'('VARIABLE_COMPTEUR error 					{CplErreur("Il manque ')'");};
formule_ccc: RAZ'('VARIABLE_CHRONO error 					{CplErreur("Il manque ')'");};

/*@@formule_log: WRITE'('VARIABLE_ES_BOOL','expression_log error{CplErreur("Il manque ')'");};*/
formule_log: WRITE'('VARIABLE_LOG','expression_log error{CplErreur("Il manque ')'");};

instruction_TRACE: TRACE'('expression_mes','expression_mes error
														 	{CplErreur("Il manque ')'");};
instruction_TRACE: TRACE'('expression_mes','expression_mes','expression_num error 	{CplErreur("Il manque ')'");};
instruction_TRACE: TRACE'('error 							{CplErreur("Erreur dans le format de <TRACE>");};
instruction_TRACE: TRACE error 								{CplErreur("Erreur dans le format de <TRACE(...)>");};

expression_num: '('expression_num error 					{CplErreur("Il manque ')'");};

expression_num: RACINE'('expression_num error 				{CplErreur("Il manque ')'");};
expression_num: RACINE'('error 								{CplErreur("Erreur dans le format de <RACINE>");};

expression_num: COS'('expression_num error 					{CplErreur("Il manque ')'");};
expression_num: COS'('error 								{CplErreur("Erreur dans le format de <COS>");};

expression_num: SIN'('expression_num error 					{CplErreur("Il manque ')'");};
expression_num: SIN'('error 								{CplErreur("Erreur dans le format de <SIN>");};

expression_num: TAN'('expression_num error 					{CplErreur("Il manque ')'");};
expression_num: TAN'('error 								{CplErreur("Erreur dans le format de <TAN>");};

expression_num: ACOS'('expression_num error 				{CplErreur("Il manque ')'");};
expression_num: ACOS'('error 								{CplErreur("Erreur dans le format de <ACOS>");};

expression_num: ASIN'('expression_num error 				{CplErreur("Il manque ')'");};
expression_num: ASIN'('error 								{CplErreur("Erreur dans le format de <ASIN>");};

expression_num: ATAN'('expression_num error 				{CplErreur("Il manque ')'");};
expression_num: ATAN'('error 								{CplErreur("Erreur dans le format de <ATAN>");};

expression_num: LOG'('expression_num error 					{CplErreur("Il manque ')'");};
expression_num: LOG'('error 								{CplErreur("Erreur dans le format de <LOG>");};

expression_num: LOG10'('expression_num error 				{CplErreur("Il manque ')'");};
expression_num: LOG10'('error 								{CplErreur("Erreur dans le format de <LOG10>");};

expression_num: EXP'('expression_num error 					{CplErreur("Il manque ')'");};
expression_num: EXP'('error 								{CplErreur("Erreur dans le format de <EXP>");};

expression_num: ABS'('expression_num error 					{CplErreur("Il manque ')'");};
expression_num: ABS'('error 								{CplErreur("Erreur dans le format de <ABS>");};

expression_num: MAX'('expression_num','expression_num error {CplErreur("Il manque ')'");};
expression_num: MAX'('expression_num error					{CplErreur("Erreur dans le format de <MAX>");};
expression_num: MAX'('error									{CplErreur("Erreur dans le format de <MAX>");};

expression_num: MIN'('expression_num','expression_num error {CplErreur("Il manque ')'");};
expression_num: MIN'('expression_num error					{CplErreur("Erreur dans le format de <MIN>");};
expression_num: MIN'('error									{CplErreur("Erreur dans le format de <MIN>");};

expression_num: ANNEE'('expression_num error 				{CplErreur("Il manque ')'");};
expression_num: ANNEE'('error 								{CplErreur("Erreur dans le format de <ANNEE>");};

expression_num: MOIS'('expression_num error 				{CplErreur("Il manque ')'");};
expression_num: MOIS'('error 								{CplErreur("Erreur dans le format de <MOIS>");};

expression_num: JOUR'('expression_num error 				{CplErreur("Il manque ')'");};
expression_num: JOUR'('error 								{CplErreur("Erreur dans le format de <JOUR>");};

expression_num: HEURE'('expression_num error 				{CplErreur("Il manque ')'");};
expression_num: HEURE'('error 								{CplErreur("Erreur dans le format de <HEURE>");};

expression_num: MINUTE'('expression_num error 				{CplErreur("Il manque ')'");};
expression_num: MINUTE'('error 								{CplErreur("Erreur dans le format de <MINUTE>");};

expression_num: SECONDE'('expression_num error 				{CplErreur("Il manque ')'");};
expression_num: SECONDE'('error 							{CplErreur("Erreur dans le format de <SECONDE>");};



expression_num: STATE'(' error								{CplErreur("Erreur dans le format de <STATE>");};
expression_num: STATE'('expression_num error				{CplErreur("Il manque ')'");};
expression_num: STATE'('expression_log error				{CplErreur("Il manque ')'");};
expression_num: STATE'('VARIABLE_COMPTEUR error				{CplErreur("Il manque ')'");};
expression_num: STATE'('VARIABLE_CHRONO error				{CplErreur("Il manque ')'");};

expression_num: DATING'(' error								{CplErreur("Erreur dans le format de <DATING>");};
expression_num: DATING'('expression_num error				{CplErreur("Il manque ')'");};
expression_num: DATING'('expression_log error				{CplErreur("Il manque ')'");};
expression_num: DATING'('VARIABLE_COMPTEUR error			{CplErreur("Il manque ')'");};
expression_num: DATING'('VARIABLE_CHRONO error				{CplErreur("Il manque ')'");};

expression_num: ALGOSTATE'(' error							{CplErreur("Erreur dans le format de <ALGOSTATE>");};
expression_num: ALGOSTATE'('expression_mes error			{CplErreur("Erreur dans le format de <ALGOSTATE>");};
expression_num: ALGOSTATE'('expression_mes','expression_num error {CplErreur("Il manque ')'");};


expression_num: VARIABLE_COMPTEUR'.' error					{CplErreur("Erreur dans le format de <VARIABLE_COMPTEUR>");};
expression_num: VARIABLE_CHRONO'.' error					{CplErreur("Erreur dans le format de <VARIABLE_CHRONO>");};

expression_log: '('expression_log error 					{CplErreur("Il manque ')'");};
/*@@expression_log: READ'('VARIABLE_ES_BOOL error				{CplErreur("Il manque ')'");};*/
expression_log: READ'('VARIABLE_LOG error					{CplErreur("Il manque ')'");};
expression_log: READ error 									{CplErreur("Erreur dans le format de <READ(...)>");};

expression_log: BIT'('error									{CplErreur("Erreur dans le format de <BIT>");};
expression_log: BIT'('expression_num error					{CplErreur("Il manque ','");};
expression_log: BIT'('expression_num',' error				{CplErreur("Erreur dans le format de <BIT>");};
expression_log: BIT'('expression_num','expression_num error	{CplErreur("Il manque ')'");};

expression_mes: HORODATE'('expression_num error				{CplErreur("Il manque ')'");};


instruction_SI: SI'('expression_log')'ALORS RC suite_instruction SINON RC suite_instruction error
															{CplErreur("Il manque le <ENDIF>");CplErreur("FIN de la compilation...");/*return ERREUR;*/};	
instruction_SI: SI'('expression_log')'ALORS RC suite_instruction error
															{CplErreur("Il manque le <ENDIF>");CplErreur("FIN de la compilation...");/*return ERREUR;*/};
instruction_SI: SI'('expression_log')'ALORS error				{CplErreur("Il faut passez a la ligne apres le <ALORS>");CplErreur("FIN de la compilation...");/*return ERREUR;*/};
instruction_SI: SI'('expression_log')'error						{CplErreur("Il manque le <THEN>");CplErreur("FIN de la compilation...");/*return ERREUR;*/};
instruction_SI: SI'('expression_log error						{CplErreur("Il manque ')'");};	
instruction_SI: SI error									{CplErreur("Erreur dans le format de <IF(...)THEN>");};	

instruction_TANTQUE: TANTQUE'('expression_log')'FAIRE RC suite_instruction error
															{CplErreur("Il manque le <ENDWHILE>");CplErreur("FIN de la compilation...");/*return ERREUR;*/};
instruction_TANTQUE: TANTQUE'('expression_log')'FAIRE error		{CplErreur("Il faut passez a la ligne apres le <DO>");CplErreur("FIN de la compilation...");/*return ERREUR;*/};
instruction_TANTQUE: TANTQUE'('expression_log')'error			{CplErreur("Il manque le <DO>");CplErreur("FIN de la compilation...");/*return ERREUR;*/};	
instruction_TANTQUE: TANTQUE'('expression_log error				{CplErreur("Il manque ')'");};	
instruction_TANTQUE: TANTQUE error							{CplErreur("Erreur dans le format de <WHILE(...)DO>");};	

affectation_num: VARIABLE_NUM error							{CplErreur("Erreur avant '='");};
affectation_log: VARIABLE_LOG error							{CplErreur("Erreur avant '='");};
affectation_mes: VARIABLE_MESSAGE error						{CplErreur("Erreur avant '='");};

affectation_num: VARIABLE_NUM'='error						{CplErreur("Erreur apres '='");};
affectation_log: VARIABLE_LOG'='error						{CplErreur("Erreur apres '='");};
affectation_mes: VARIABLE_MESSAGE'='error					{CplErreur("Erreur apres '='");};

%%
extern FILE *yyin;
//FILE *yyin;

yyerror(PCHAR pcMessage)
{
	PCHAR pcMsgErreur;
	PCHAR pcMsgCommentaire = "Ligne %d : %s\n";
	USHORT usLong;
	ERREUR = NOK;

	usLong = (USHORT)(strlen(pcMessage) + strlen(pcMsgCommentaire));
	
	pcMsgErreur = (PCHAR) malloc (sizeof(CHAR) * (usLong) + 10);

	if(pcMsgErreur)
	{
		sprintf(pcMsgErreur,pcMsgCommentaire,iNumligne,pcMessage);
		strtok(pcMsgErreur,"\n");
		printf("Err Compil : %s",pcMsgErreur);

		free(pcMsgErreur);
	}

	iNbreErreur++;
	return 1;
}





USHORT CmpProgram(CMPINIT sInit,PCHAR achRepFicProg)
{
	USHORT usErreur = OK;
	FILE * Fichier;
	CHAR achMsg[100];
	iVarLog = 0;
	iVarPhys = 0;
	iVarNum = 0;

	iNumligne = 1;
	iNbreErreur = 0;
	ERREUR = OK;

	// On attend le MUTEX de protection
	WaitForSingleObject(hMutexProtection,INFINITE);

	// Sauvegarde de la structure d'init
	memcpy(&StructInit, &sInit, sizeof(StructInit));
		
	strcpy(achCODE,achRepFicProg);
	strcpy(achPSEUDOCODE,achRepFicProg);

	//on change le nom du fichier ".???" en ".psd"
	strtok(achPSEUDOCODE,".");
	strcat(achPSEUDOCODE,".psd");

	//on vide le fichier contenant le pseudo-code
	Fichier = fopen(achPSEUDOCODE,"w");
	if (Fichier)
	{
		fclose(Fichier);

		//on ouvre le fichier contenant le code
		yyin = fopen(achCODE,"r");
		if(yyin)
		{	
			printf("Compilation %s",achCODE);
			

			usErreur = (USHORT)yyparse();

			fclose(yyin);

			yyin = NULL;
			
			if(!usErreur)
			{
				//modification du fichier			
				usErreur = Modif();
			}
			usNombreErreurCompil = (USHORT)iNbreErreur;
			sprintf(achMsg,"%d erreur(s)...",iNbreErreur);
			printf("Nbre Erreur(s) : %s",achMsg);
			if(!iNbreErreur)
			{
 				printf("Fichier a interpreter  : %s\n",achPSEUDOCODE);
			}
			else
			{
				//on détruit le fichier du pseudo-code
				DeleteFile(achPSEUDOCODE);
			}
		}
		else
		{
			printf("Fichier introuvable : %s...", achCODE);
			usErreur = 1;
		}

	}
	else
	{
		printf("Impossible de creer le fichier contenant le pseudo-code : %s...", achPSEUDOCODE);
		usErreur = 1;
	}

	// On rend le MUTEX
	ReleaseMutex(hMutexProtection);	

	if (usErreur)
	{
		return usErreur;
	}
	else
	{
		return ERREUR ;
	}
}



USHORT CmpGetResultCompileInstuction(PCHAR	pszFicComp,
                                     PCHAR	pszResult,
									 ULONG	ulTailleMaxResult)
{
	USHORT	usErreur=NOK;
	FILE	*pFile;
	CHAR	szBuffer[MAX_PATH*10];
	INT		iNbInstructions;
	INT		i;
	BOOL	bFinBoucle=FALSE;

	// Ouverture du fichier en lecture
	pFile = fopen(pszFicComp, "r");

	if (pFile)
	{
		// Lecture de la première ligne
		if(fgets(szBuffer, MAX_PATH*10, pFile))
		{
			// Sur cette prmière ligne est indiqué le nombre de lignes d'instructions
			// (sans compter PROG et ENDPROG)
			szBuffer[strlen(szBuffer)-1]=0;  // Retrait d'un caratère LF
			iNbInstructions = atoi(szBuffer);

			// On saute la ligne PROG
			fgets(szBuffer, MAX_PATH*10, pFile);

			// pour chaque instruction
			for (i=0; (i<iNbInstructions) && (bFinBoucle==FALSE); i++)
			{
				// Lecture de la ligne
				if(fgets(szBuffer, MAX_PATH*10, pFile))
				{
					// Retrait d'un caratère LF
					szBuffer[strlen(szBuffer)-1]=0;  

					// S'il y a de la place dans le buffer
					if ((strlen(szBuffer)+1+strlen(pszResult)) < ulTailleMaxResult)
					{
						// Si le Buffer résultat n'est pas vide
						if (strlen(pszResult))
						{
							// On ajoute un séparateur
							strcat(pszResult,"|");

							// Ajout de l'instruction
							strcat(pszResult,szBuffer);
						}
						 
						// Ajout de l'instruction
						strcpy(pszResult,szBuffer);
					}
					else
					{
						bFinBoucle=TRUE;
					}
				}
				else
				{
					bFinBoucle=TRUE;
				}
			}

			// Si tout c'est bien passé (on n'est pas sorti sur une fin de boucle)
			if(!bFinBoucle)
			{
				usErreur = OK;
			}
		}

		fclose(pFile);
	}

	return usErreur;
}


USHORT CmpCreateFilePgm(PCHAR pszFicPgm, PCHAR pszInstruction)
{
	USHORT	usErreur=NOK;
	FILE	*pFile;
	INT		iNbBytesWritten;
	CHAR	*pcToken;
	CHAR	*pszLocalInstruction;

	// Ouverture du fichier en écriture
	pFile = fopen(pszFicPgm, "w");

	if (pFile)
	{
		// Allocation pour l'instruction qui doit être modifiée
		pszLocalInstruction = (CHAR*) malloc(strlen(pszInstruction)*2);

		if(pszLocalInstruction)
		{
			strcpy(pszLocalInstruction,pszInstruction);

			//
			// On place les '\n' , les '(' et les ')' dans l'instruction
			//

			// '\n' à la place des séparateurs d'instructions
			pcToken = strstr(pszLocalInstruction, SEPARATEUR_INSTRUCTIONS);
			while(pcToken != NULL)
			{
				*pcToken='\n';
				pcToken += strlen(SEPARATEUR_INSTRUCTIONS);
				pcToken = strstr(pcToken, SEPARATEUR_INSTRUCTIONS);
			}

			// '\n' après un THEN
			pcToken = strstr(pszLocalInstruction, MC_THEN);
			while(pcToken != NULL)
			{
				if(*(pcToken+strlen(MC_THEN)) == ' ')
				{
					*(pcToken+strlen(MC_THEN))='\n';

					// On se place à la suite du THEN et du '\n'
					pcToken += strlen(MC_THEN)+1;

					// Ajout d'une '(' pour l'instruction qui suit 
					// (avec décalage de 1 vers la droite)
					memmove(pcToken+1,pcToken,strlen(pcToken)+1);
					*pcToken = '(';
					pcToken += 1;
				}
				else
				{
					// On se place à la suite du THEN
					pcToken += strlen(MC_THEN);
				}
				pcToken = strstr(pcToken, MC_THEN);
			}
			pcToken = strstr(pszLocalInstruction, _strlwr(strdup(MC_THEN)));
			while(pcToken != NULL)
			{
				if(*(pcToken+strlen(MC_THEN)) == ' ')
				{
					*(pcToken+strlen(MC_THEN))='\n';

					// On se place à la suite du THEN et du '\n'
					pcToken += strlen(MC_THEN)+1;

					// Ajout d'une '(' pour l'instruction qui suit 
					// (avec décalage de 1 vers la droite)
					memmove(pcToken+1,pcToken,strlen(pcToken)+1);
					*pcToken = '(';
					pcToken += 1;
				}
				else
				{
					// On se place à la suite du THEN
					pcToken += strlen(MC_THEN);
				}
				pcToken = strstr(pcToken, _strlwr(strdup(MC_THEN)));
			}

			// '\n' avant et après un ELSE
			pcToken = strstr(pszLocalInstruction, MC_ELSE);
			while(pcToken != NULL)
			{
				if((pcToken!=pszLocalInstruction)&&(*(pcToken-1)== ' '))
				{
					*(pcToken-1)='\n';

					// Ajout d'une ')' pour l'instruction qui précède 
					// (avec décalage de 1 vers la droite)
					pcToken -=1;
					memmove(pcToken+1,pcToken,strlen(pcToken)+1);
					*pcToken=')';

					// On se place à la suite du ELSE
					pcToken += 2+strlen(MC_ELSE);
				}
				else
				{
					// On se place à la suite du ELSE
					pcToken += strlen(MC_ELSE);
				}

				if(*pcToken==' ')
				{
					// Ajout d'une '(' pour l'instruction qui suit
					*pcToken = '(';

					// Ajout du '\n' après '('
					// (avec décalage de 1 vers la droite)
					memmove(pcToken+1,pcToken,strlen(pcToken)+1);
					*pcToken = '\n';
					pcToken += 1;
				}
				pcToken = strstr(pcToken, MC_ELSE);
			}
			pcToken = strstr(pszLocalInstruction, _strlwr(strdup(MC_ELSE)));
			while(pcToken != NULL)
			{
				if((pcToken!=pszLocalInstruction)&&(*(pcToken-1)== ' '))
				{
					*(pcToken-1)='\n';

					// Ajout d'une ')' pour l'instruction qui précède 
					// (avec décalage de 1 vers la droite)
					pcToken -=1;
					memmove(pcToken+1,pcToken,strlen(pcToken)+1);
					*pcToken=')';

					// On se place à la suite du ELSE
					pcToken += 2+strlen(MC_ELSE);
				}
				else
				{
					// On se place à la suite du ELSE
					pcToken += strlen(MC_ELSE);
				}

				if(*pcToken==' ')
				{
					// Ajout d'une '(' pour l'instruction qui suit
					*pcToken = '(';

					// Ajout du '\n' après '('
					// (avec décalage de 1 vers la droite)
					memmove(pcToken+1,pcToken,strlen(pcToken)+1);
					*pcToken = '\n';
					pcToken += 1;
				}
				pcToken = strstr(pcToken, _strlwr(strdup(MC_ELSE)));
			}

			// '\n' avant et après un ENDIF
			pcToken = strstr(pszLocalInstruction, MC_ENDIF);
			while(pcToken != NULL)
			{
				if((pcToken!=pszLocalInstruction)&&(*(pcToken-1)== ' '))
				{
					*(pcToken-1)='\n';

					// Ajout d'une ')' pour l'instruction qui précède 
					// (avec décalage de 1 vers la droite)
					pcToken -=1;
					memmove(pcToken+1,pcToken,strlen(pcToken)+1);
					*pcToken=')';

					// on se place à la suite du ENDIF
					pcToken += 2+strlen(MC_ENDIF);
				}
				else
				{
					// on se place à la suite du ENDIF
					pcToken += strlen(MC_ENDIF);
				}

				if(*pcToken==' ')
				{
					*pcToken = '\n';
					pcToken += 1;
				}

				pcToken = strstr(pcToken, MC_ENDIF);
			}
			pcToken = strstr(pszLocalInstruction, _strlwr(strdup(MC_ENDIF)));
			while(pcToken != NULL)
			{
				if((pcToken!=pszLocalInstruction)&&(*(pcToken-1)== ' '))
				{
					*(pcToken-1)='\n';

					// Ajout d'une ')' pour l'instruction qui précède 
					// (avec décalage de 1 vers la droite)
					pcToken -=1;
					memmove(pcToken+1,pcToken,strlen(pcToken)+1);
					*pcToken=')';

					// on se place à la suite du ENDIF
					pcToken += 2+strlen(MC_ENDIF);
				}
				else
				{
					// on se place à la suite du ENDIF
					pcToken += strlen(MC_ENDIF);
				}

				if(*pcToken==' ')
				{
					*pcToken = '\n';
					pcToken += 1;
				}

				pcToken = strstr(pcToken, _strlwr(strdup(MC_ENDIF)));
			}

			// Ecriture du nom de programme
			iNbBytesWritten = fprintf(pFile, "PROG {PG_TEMP}\n%s\nENDPROG", pszLocalInstruction);

			if(iNbBytesWritten)
			{
				usErreur = OK;
			}

			free(pszLocalInstruction);
		}
		fclose(pFile);
	}

	return usErreur;
}


USHORT CmpInstruction(CMPINIT	sInit,       
					  PCHAR		pszInstruction, 
                      PCHAR		*ppszPseudoCode, 
					  PCHAR		*ppszErr,	  
					  PCHAR		pszPathTemp)
{
	USHORT usErreur = NOK;
	CHAR   szPathTemp[MAX_PATH];
	CHAR   szFicProg[MAX_PATH];
	CHAR   szFicResult[MAX_PATH];

	// On attend le MUTEX de protection
	WaitForSingleObject(hMutexProtection2,INFINITE);

	// Sauvegarde de la structure d'init
	memcpy(&StructInit, &sInit, sizeof(StructInit));

	// Init du buffer de pseudo code
	memset(szBufferPseudoCode,0,sizeof(szBufferPseudoCode));
	*ppszPseudoCode = szBufferPseudoCode;

	// Init du buffer d'erreur
	memset(szBufferErreur,0,sizeof(szBufferErreur));
	*ppszErr = szBufferErreur;
	
	// Si le chemin pour les fichiers temporaires est passé en paramètre
	if (pszPathTemp)
	{
		strcpy(szPathTemp, pszPathTemp);
	}
	else
	{
		// On prend le répertoire courant
		if (_getcwd(szPathTemp, MAX_PATH)==NULL)
		{
			szPathTemp[0]=0;
		}
	}

	// Si le chemin pour les fichiers temporaires existe
	if (strlen(szPathTemp))
	{
		// Nom du fichier programme (où l'on va écrire l'instruction)
		sprintf(szFicProg, "%s\\%s", szPathTemp,NOM_FIC_PROG_TEMP);

		// Nom du fichier qui contiendra le résultat de la compilation
		// (on change le nom du fichier "*.PGM" en "*.PSD"
		strcpy(szFicResult,szFicProg);
		strtok(szFicResult,".");
		strcat(szFicResult,".PSD");
		
		// Ecriture du fichier programme source
		usErreur = CmpCreateFilePgm(szFicProg, pszInstruction);

		if (usErreur == OK)
		{
			usErreur = CmpProgram(sInit,szFicProg);

			if(usErreur == OK)
			{
				usErreur = CmpGetResultCompileInstuction(szFicResult, 
														 szBufferPseudoCode,
														 (ULONG)sizeof(szBufferPseudoCode));
			}
		}

		// Destruction des fichiers temporaires
		DeleteFile(szFicProg);
		DeleteFile(szFicResult);
	}

	// On rend le MUTEX
	ReleaseMutex(hMutexProtection2);	

	return usErreur;
}


