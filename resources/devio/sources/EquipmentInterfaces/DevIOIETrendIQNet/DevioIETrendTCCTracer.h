ref class TCCTracer : Trend::TccSuite::TcSupportB::ITcTraceListener
{
public:  
		virtual void WriteLine(Trend::TccSuite::TcSupportB::TcTrace::TcListenerLevel level, System::String ^source, System::String ^message);
		virtual void WriteException(System::Exception ^exception);
};