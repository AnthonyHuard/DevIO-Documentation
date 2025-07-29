
#ifndef _APIARCH_DLL
	#define _APIARCH_DLL

#if !defined(_APIARCH_)
	#ifdef APIARCH_DLL
		#define APIARCH
	#else
		#define APIARCH __declspec(dllimport) // Fonctions importées
	#endif
#else
    #define 	APIARCH __declspec(dllexport) // Fonctions exportées
#endif





#endif