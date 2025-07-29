#using <System.dll>

public ref class MyEventArgs : System::EventArgs {
    System::String^ message;
public:
    MyEventArgs(System::String^ arg) {
        message = arg;
    }
    property System::String^ Message {
        System::String^ get() { return message; }
    }
};

ref class LogStreamer
{
	private:	
	System::Int32 BUFFER_SIZE;
	array<System::Byte>^ _buffer;
	void Data_Received(System::IAsyncResult ^result);
	public:
	int iPort;
	LogStreamer(System::Net::Sockets::Socket ^socket,int aPort);
	System::EventHandler<MyEventArgs^>^ MessageReceived;
};