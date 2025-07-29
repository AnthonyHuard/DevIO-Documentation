#include <ansi_c.h>

//			/////////////////////////////////////
//			// Équation de Callendar-Van Dusen //
//			/////////////////////////////////////
//
// Les détecteurs de température à résistance (RTD) en platine utilisent 
// un tracé de linéarisation, plus connue sous le nom d'équation de 
// Callendar et Van Dusen, pour mesurer la température des RTD. 
// L'équation se présente sous la forme suivante :
//
// Températures inférieures à 0 °C :
// 
// RT = R0[1 + A × T + B × T2 + C × T3 × (T - 100 °C)]
// 
// Températures supérieures à 0 °C :
// 
// RT = R0[1 + A × T + B × T2]
// 
// T = température en degrés Celsius
// 
// RT = résistance du RTD à une température T
// 
// R0 = résistance nominale du RTD à 0 °C
// 
// A, B, et C = coefficients


//              //////////////////////////
//				// Types de RTD platine //
//              //////////////////////////
// 
// Le tableau suivant dresse la liste des types de RTD platine courants et des normes associées. Tous ces types de RTD sont supportés par NI-DAQmx. Notez que certaines normes sont partagées. Les coefficients CTR et Callendar-Van Dusen sont plus importants que les normes.
// 
// Normes 			Matériau 	CTR 	Typical R0 (O)  Coefficient de Callendar	Remarques 
// 													    et Van Dusen
// 													  				
// IEC-751			Platine		3851	 100			A = 3,9083 × 10-3			RTD les plus courants
// DIN 43760 							 1000			B = -5,775×10-7
// BS 1904 												C = -4,183×10-12
// ASTM-E1137 
// EN-60751       
// 
// 
// RTD bas prix 	  Platine   3750	 1000			A = 3,81 × 10-3				RTD bas prix
// qui se conforme 										B = -6,02×10-7
// aux spécifications 									C = -6,0×10-12
// du fabricant   
// 
// JISC 1604  		  Platine    3916    100            A = 3,9739 × 10-3 			Surtout utilisé
// 												    	B = -5,870×10-7 			au Japon
// 														C = -4,4 ×10-12               
// 													
// Norme US 		  Platine	 3920	 100			A = 3,9787 × 10-3			RTD bas prix
// Industrial 											B = -5,8686×10-7
// Standard D-100 										C = -4,167 ×10-12
// États-Unis       
//  
//   
// Norme US 		  Platine	 3911	 100			A = 3,9692 × 10-3			RTD bas prix
// Industrial 											B = -5,8495×10-7
// Standard 											C = -4,233 ×10-12
// États-Unis       
//  
//   
// ITS-90  		       Platine    3928    100 

  

// résistance nominale
#define	R0	100

// Coefficients de l'Équation de Callendar-Van Dusen pour RTD de type 3851
#define A	3.9083e-3
#define B	-5.775e-7
#define C 	-4.183e-12 // non utilisé pour T° positive

long SCXIOhmToDegreeCelcius (double *pRT, double *pT)
{
	long	lError=0;
	double	a,b,c;
	
	if(*pRT>=R0 && *pRT<500)
	{
			a = R0*B;
			b = R0*A;
			c = R0-*pRT;
 			*pT = (-b + sqrt(pow(b,2) - 4*a*c))/(2*a);
 	}													 
	else if(*pRT<R0 && *pRT>(R0-1))
	{
		*pT = 0;
		*pRT = 100;
 	}													 
	else
	{
		*pT = -1;
		*pRT = -1;
		lError=-1;
	}
	
	return lError;
}
