#include "stdafx.h"
#include "DevioIETrendTCCTracer.h"

void TCCTracer::WriteLine(Trend::TccSuite::TcSupportB::TcTrace::TcListenerLevel level, System::String ^source, System::String ^message)
{
	DevIOScreenMsg(DEVIO_SCR_WHITE,"\nTCCTRACER(%s|%s|%s)",level.ToString(),source,message);	
}
void TCCTracer::WriteException(System::Exception ^exception)
{
	DevIOScreenMsg(DEVIO_SCR_RED,"\nTCCTRACER Exception(%s)",exception->ToString());
}