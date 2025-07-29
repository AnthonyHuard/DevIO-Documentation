#include "LogStreamer.h"
#include "DevIOKit.h"


LogStreamer::LogStreamer(System::Net::Sockets::Socket ^socket,int aPort)
{
	BUFFER_SIZE = 1024;
	_buffer = gcnew array<System::Byte>(BUFFER_SIZE);
	iPort = aPort;
	try
    {
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nLogStreamer(%d): Initiating stream",iPort);
		int bytesSent = socket->Send(System::Text::Encoding::ASCII->GetBytes("TcSupport.Log StreamOn \r"));     //To toggle off you could send 'StreamOff'
		DevIOScreenMsg(DEVIO_SCR_GREEN,"\nLogStreamer(%d): Bytes sent = %s",iPort ,bytesSent.ToString());
		if (bytesSent != -1)
		{
			socket->BeginReceive(_buffer, 0, BUFFER_SIZE, System::Net::Sockets::SocketFlags::None, gcnew System::AsyncCallback(this,&LogStreamer::Data_Received), socket);
		}
	}
	catch(System::Net::Sockets::SocketException^ sEx)
	{
		DevIOScreenMsg(DEVIO_SCR_RED,"\nLogStreamer(%d):Unable initiate stream: ",iPort ,sEx->ToString());
	}
}

void LogStreamer::Data_Received(System::IAsyncResult ^result)
{
	System::Threading::Monitor::Enter(this);
	try    
    {
        System::Net::Sockets::Socket ^client = (System::Net::Sockets::Socket^) result->AsyncState;
        int bytesRead = client->EndReceive(result);
        if (bytesRead > 0)
        {
            if (MessageReceived != nullptr)
            {
                MessageReceived(this, gcnew MyEventArgs( System::Text::Encoding::ASCII->GetString(_buffer, 0, bytesRead) ) );
            }
        }
        client->BeginReceive(_buffer, 0, BUFFER_SIZE, System::Net::Sockets::SocketFlags::None, gcnew System::AsyncCallback(this,&LogStreamer::Data_Received), client);
    }
	finally
	{
		// Ensure that the lock is released.
		System::Threading::Monitor::Exit(this);
	}
};