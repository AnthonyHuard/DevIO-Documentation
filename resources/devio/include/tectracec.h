#ifndef tectracec_h
#define tectracec_h

#ifndef TECH_TRACE_ACTIVE
	#define TECH_PROFILE_MAIN_FUNC_BEGIN( nomModule )
	#define TECH_PROFILE_MAIN_FUNC_END
	#define TECH_PROFILE_FUNC_BEGIN( nomFct )
	#define TECH_PROFILE_FUNC_END
	#define TECH_PROFILE_OUT( text )
	#define TECH_PROFILE_OUT1( text, arg1 )
	#define TECH_PROFILE_OUT2( text, arg1, arg2 )
	#define TECH_PROFILE_OUT3( text, arg1, arg2, arg3 )
	#define TECH_PROFILE_OUT4( text, arg1, arg2, arg3, arg4 )
	#define TECH_PROFILE_OUT5( text, arg1, arg2, arg3, arg4, arg5 )
	#define TECH_PROFILE_DUMP( pointer, length )
#else
	#define TECH_PROFILE_MAIN_FUNC_BEGIN( nomModule ) \
		void * aTProfileMain; \
		void * aTTraceFunc; \
		TTraceSetNomModule(nomModule); \
		aTProfileMain = TProfileMainBegin(); \
		aTTraceFunc = TTraceFuncBegin("main", __FILE__, __LINE__);

	#define TECH_PROFILE_MAIN_FUNC_END \
		TTraceFuncEnd(aTTraceFunc); \
		TProfileMainEnd(aTProfileMain)

	#define TECH_PROFILE_FUNC_BEGIN( nomFct ) \
		const char * aTTraceNomFct = nomFct; \
		void * aTTraceFunc = TTraceFuncBegin(aTTraceNomFct, __FILE__, __LINE__)

	#define TECH_PROFILE_FUNC_END \
		TTraceFuncEnd(aTTraceFunc)

	#define TECH_PROFILE_OUT( text ) \
		TTraceOut(aTTraceFunc, aTTraceNomFct, __LINE__, text)

	#define TECH_PROFILE_OUT1( text, arg1 ) \
		TTraceOut(aTTraceFunc, aTTraceNomFct, __LINE__, text, arg1)

	#define TECH_PROFILE_OUT2( text, arg1, arg2 ) \
		TTraceOut(aTTraceFunc, aTTraceNomFct, __LINE__, text, arg1, arg2)

	#define TECH_PROFILE_OUT3( text, arg1, arg2, arg3 ) \
		TTraceOut(aTTraceFunc, aTTraceNomFct, __LINE__, text, arg1, arg2, arg3)

	#define TECH_PROFILE_OUT4( text, arg1, arg2, arg3, arg4 ) \
		TTraceOut(aTTraceFunc, aTTraceNomFct, __LINE__, text, arg1, arg2, arg3, arg4)

	#define TECH_PROFILE_OUT5( text, arg1, arg2, arg3, arg4, arg5 ) \
		TTraceOut(aTTraceFunc, aTTraceNomFct, __LINE__, text, arg1, arg2, arg3, arg4, arg5)

	#define TECH_PROFILE_DUMP( pointer, length ) \
		TTraceDumpPointer(aTTraceFunc, aTTraceNomFct, pointer, length)


	#ifdef TECH_BUILD_TRACEC
		#define TECH_EXPORT_TRACEC __declspec (dllexport)
	#else
		#define TECH_EXPORT_TRACEC __declspec (dllimport)
	#endif

	TECH_EXPORT_TRACEC void TTraceSetNomModule(const char * nomModule);

	TECH_EXPORT_TRACEC void * TProfileMainBegin();

	TECH_EXPORT_TRACEC void TProfileMainEnd(void * aTProfileMain);

	TECH_EXPORT_TRACEC void * TTraceFuncBegin(const char * fonction, const char * fichier, int ligne);

	TECH_EXPORT_TRACEC void TTraceFuncEnd(void * aTTraceFunc);

	TECH_EXPORT_TRACEC void TTraceOut(void * aTTraceFunc, const char * fonction, int ligne, const char * text, ...);

	TECH_EXPORT_TRACEC void TTraceDumpPointer(void * aTTraceFunc, const char * fonction, const void *pointer, size_t length);
#endif

#endif // tectracec_h
