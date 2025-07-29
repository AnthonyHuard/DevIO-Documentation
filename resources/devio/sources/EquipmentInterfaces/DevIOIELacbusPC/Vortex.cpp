//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//						 Copyright (C) TECHNILOG 2015						  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#include "stdafx.h"
#include "Vortex.h"
#include "Interface.h"
#include "EventReadLacbusPCBloc.h"
#include "EventReadUIBloc.h"
#include "EventReadSms.h"

namespace DevIO { namespace LacbusPCIE {

bool DevIOVortex::init()
{
	eventManagerVortex.startEventProcessing();
	my_ctx = vortex_ctx_new ();
	// init the context
	 if (! vortex_init_ctx (my_ctx)) {
		  DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n failed to init the library..");
		  return false;
	 } 
	 vortex_connection_timeout(my_ctx,1000000);
	 vortex_connection_connect_timeout(my_ctx,5000000);
	 // connection ok, do some stuff
	 vortex_profiles_register(my_ctx,
						"http://sofrel.com/Lacbus-PC/FR2PC",
						this->start_channel_FR2PC_BACK,
						this,
						this->close_channel_FR2PC_BACK,
						this,
						this->frame_received_FR2PC_BACK,
						this);

	return true;
}

int DevIOVortex::getNumFR1000(VortexConnection * connection)
{
	for(itFr1000 it = FR1000s.begin();it != FR1000s.end() ;it++)
	{
		VortexConnection * Fr1000connection = it->second.get()->connection;
		if( vortex_connection_get_id(Fr1000connection) == vortex_connection_get_id(connection))
		{
			return it->second.get()->m_numFR1000;
		}
	}
	return -1;
}

void DevIOVortex::frame_received_FR2PC (VortexChannel    * channel,
                     VortexConnection * connection,
                     VortexFrame      * frame,
                     axlPointer           user_data)
{
		int NumFR1000 = getNumFR1000(connection);
		DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE,"\n (FR1000:%d) Received on Channel '%d' FR2PC Frame '%d' Size '%d'")% NumFR1000  % vortex_channel_get_number (channel) % vortex_frame_get_msgno(frame) % vortex_frame_get_payload_size (frame);
	
		LacbusPCMsg &mRecv = LacbusPCMsg::LacbusPCMsg( frame );
		if(mRecv.isLacbusPCMsg())
		{
			if(mRecv.decodeHeaderAndDataZone())
			{
				DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"%s") % mRecv.TraceHeaderAndDataZone().c_str();
				if(mRecv.header.HeaderLen != 33)
				{
					DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW,"\n Msg Header Len %d ") % (USHORT) mRecv.header.HeaderLen;
				}
				if(mRecv.header.MsgType == 'E')
				{
					DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW,"\n Msg Type '%c' Not Supported ") % mRecv.header.MsgType;
					if(!vortex_channel_send_rpy (channel,
                                  "<ok />",
								  strlen("<ok />"),
								  vortex_frame_get_msgno (frame)))
						DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n RPY to frame_received_FR2PC not send\n");
					return;
				}
				else if(mRecv.header.LacbusPCVersion != 1 )
				{
					DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW,"\n Protocol Version %d Not Supported ") % (USHORT) mRecv.header.LacbusPCVersion;
					if(!vortex_channel_send_rpy (channel,
                                  "<ok />",
								  strlen("<ok />"),
								  vortex_frame_get_msgno (frame)))
						DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n RPY to frame_received_FR2PC not send\n");
					return;
				}

				std::string sms;
				bool decodeUI=false;
				bool lacbus=false;
				bool decodeLacbusPC = false;
				bool decodeSms = false;
				switch(mRecv.header.ProtocoleSousJacent)
				{
					case LacbusPCMsg::ProtocoleSousJacent::LACBUS_RTU :
						if(mRecv.header.MsgType != 'U')
						{
							DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW,"\n Message Type '%c' Not Supported for LACBUS_RTU ") % mRecv.header.MsgType;
						}
						else
						{
							lacbus = true;
							decodeUI = true;
						}
					break;
					case LacbusPCMsg::ProtocoleSousJacent::SOFBUS_PL :
						if(mRecv.header.MsgType != 'U')
						{
							DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW,"\n Message Type '%c' Not Supported for SOFBUS_PL ") % mRecv.header.MsgType;
						}
						else
							decodeUI = true;
					break;
					case LacbusPCMsg::ProtocoleSousJacent::SMS :
						if(mRecv.header.MsgType != 'S')
						{
							DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW,"Message Type '%c' Not Supported for LACBUS/SOFBUS SMS") % mRecv.header.MsgType;
						}
						else
						{
							decodeSms = true;
							sms.assign( reinterpret_cast<const char *>(mRecv.pData), mRecv.header.MsgSize );
						}

						//To DO
					break;
					case LacbusPCMsg::ProtocoleSousJacent::LACBUS_PC_MODBUS :
						if(mRecv.header.MsgType != 'I')
						{
							DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW,"\n Message Type '%c' Not Supported for LACBUS PC/MODBUS") % mRecv.header.MsgType;
						}
						else
							decodeLacbusPC = true;
					break;
					default:
						DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW,"\n Unknown Underlying-Protocol : %d") % (USHORT) mRecv.header.ProtocoleSousJacent;
					break;
				}
				if(decodeUI)
				{
					UIParser &uiParser = UIParser::UIParser(lacbus);
					DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n Start Decode UI");
					try{
						mRecv >> uiParser;
					}
					catch ( LacbusPCMsg::MissingData &)
					{
						DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n Exception Missing data for Read UI");
						if(!vortex_channel_send_rpy (channel,
                                  "<ok />",
								  strlen("<ok />"),
								  vortex_frame_get_msgno (frame)))
							DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n RPY to frame_received_FR2PC not send\n");
						return;
					}
					UIParser::Header headerUI;
					if(uiParser.length() >= 8 ) //DDM6816 on a reçu au moins la longueur du header...
					{
						//...grace au header, on peut tester si c'est l'UI ou une partie d L'UI attendue!	
						/*if(mRecv.header.MsgType == 'U')
						{*/
						uiParser >> headerUI;
						
						if (  headerUI.localStationNr != mRecv.header.RTUnumber )
						{
							DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n RTU number of Msg(%d) != Local Station Number of UI(%d)")% mRecv.header.RTUnumber % headerUI.localStationNr;
							if(!vortex_channel_send_rpy (channel,
                                  "<ok />",
								  strlen("<ok />"),
								  vortex_frame_get_msgno (frame)))
							DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n RPY to frame_received_FR2PC not send\n");
							return;
						}
						//}
						UIParser::BlockList blocks;
						try {
							while ( 1 )
							{
								UIParser::BlockPtr block;
								uiParser >> block;
								blocks.push_back( block );
							}
						}
						catch ( UIParser::MissingData & )
						{
							DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n End UI position %d") % uiParser.position();
							// End of unit.
						}
						catch ( UIParser::ForbiddenBlock &b )
						{
							DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n Error Decode UI Unallowed block %c - length %u") % b.type() % b.dataLength();
							DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n End UI position %d") % uiParser.position();
						}
						catch ( UIParser::UnknownBlock &b )
						{
							DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n Error Decode UI UnknownBlock block %c - length %u") % b.type()% b.dataLength();
							DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n End UI position %d") % uiParser.position();
						}
						DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n Stop Decode UI");
						if(blocks.size()&& NumFR1000 > 0)
						{
							DevIOTime now = DevIOTime::now();

							do
							{
								UIParser::BlockPtr block = blocks[0];
								switch(mRecv.header.ProtocoleSousJacent)
								{
									case LacbusPCMsg::LACBUS_RTU:
										{
											switch(block.get()->type())
											{
												case 'B':
												case 'E':
												case 'F':
													Interface::global().eventManager.pushEvent(
														new EventReadUIBloc( 	mRecv.header.RTUnumber,
																				(LacbusPCMsg::ProtocoleSousJacent) mRecv.header.ProtocoleSousJacent,
																				block,
																				headerUI.type,now));
													break;

												default:
													break;
											}
										}
										break;
									case LacbusPCMsg::ProtocoleSousJacent::SOFBUS_PL:
										{
											if( headerUI.type == 'I' || headerUI.type == 'H' || headerUI.type == 'B' )
											{
												switch(block.get()->type())
												{
													case 'Z':
														if(headerUI.type == 'B')
														{
															//En SOFBUS_PL l'heure des BILAN se trouve dans le premier bloc de type 'Z' de l'UI_B
															UIParser::Block_ZS *bz = static_cast<UIParser::Block_ZS*>(block.get());
															FILETIME ft = bz->time;	
															now.ulTimeT = (ULONG) Interface::global().filetime_to_timet(ft);
															now.usMs = 0;
														}
														break;
													case 'A':
													case 'B':
													case 'C':
													case 'M':
													case 'L':
													case 'S':
													case 'D':
													case 'E':
													case 'F':
													case 'G':
													case 'I':
													case 'J':
														Interface::global().eventManager.pushEvent(
														new EventReadUIBloc( 	mRecv.header.RTUnumber,
																				(LacbusPCMsg::ProtocoleSousJacent) mRecv.header.ProtocoleSousJacent,
																				block,
																				headerUI.type,now));
														break;

													default:
														break;
												}
											}
										}
										break;
								}
								blocks.erase(blocks.begin());
							}while(blocks.size());
						}
					}
					else
					{
						DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n MSG TO SHORT size=%d ") % uiParser.length();
						if(!vortex_channel_send_rpy (channel,
                                  "<ok />",
								  strlen("<ok />"),
								  vortex_frame_get_msgno (frame)))
							DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n RPY to frame_received_FR2PC not send\n");
						return;
					}

				}
				else if(decodeLacbusPC)
				{
					LacbusPCParser &lpcParser = LacbusPCParser::LacbusPCParser(mRecv.header.MsgType);
					DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n Start Decode LACBUS_PC");
					try{
						mRecv >> lpcParser;
					}
					catch ( LacbusPCMsg::MissingData &)
					{
						DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n Exception Missing data for Read UI");
						if(!vortex_channel_send_rpy (channel,
                                  "<ok />",
								  strlen("<ok />"),
								  vortex_frame_get_msgno (frame)))
							DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n RPY to frame_received_FR2PC not send\n");
						return;
					}	
					LacbusPCParser::BlockList blocks;
					try {
						while ( 1 )
						{
							LacbusPCParser::BlockPtr block;
							lpcParser >> block;
							blocks.push_back( block );
						}
					}
					catch ( LacbusPCParser::MissingData & )
					{
						DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n End LACBUS_PC position %d") % lpcParser.position();
						// End of unit.
					}	
					catch ( LacbusPCParser::UnknownBlock &b )
					{
						DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n Error Decode UnknownBlock block %c - length %u") % b.type() % b.dataLength();
						DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n End LACBUS_PC position %d") % lpcParser.position();
					}
					catch ( LacbusPCParser::UnknownData )
					{
						DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n Error Decode UnknownData ");
						DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n End LACBUS_PC position %d") % lpcParser.position();
					}
					DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n Stop Decode LACBUS_PC");
					if(blocks.size()&& NumFR1000 > 0)
					{
						do
						{
							DevIOTime now = DevIOTime::now();

							LacbusPCParser::BlockPtr block = blocks[0];

							switch(block.get()->type())
							{
								case 'B':
									Interface::global().eventManager.pushEvent(
										new EventReadLacbusPCBloc( 	mRecv.header.RTUnumber,
																	block,
																	now));
								break;
								default:
								break;
							}
							blocks.erase(blocks.begin());
						}while(blocks.size());
					}
					
				}
				else if(decodeSms)
				{
					try
					{
						unsigned short constructor(0), numSite(0), numSms(0) ;

						getConstructeur( sms, constructor, numSms, numSite );

						if (constructor == SOFREL)
						{
							DevIOTime now = DevIOTime::now();		
							Interface::global().eventManager.pushEvent(new EventReadSms(mRecv.header.RTUnumber, sms, now) );
						}
					}
					catch( ErrorEndOfPdu &e )
					{
						DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n %s") % e;
					}
					catch( ErrorType &e)
					{
						DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n %s") % e;
					}
					catch( ErrorUnsupported &e )
					{
						DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n %s") % e;
					}
					catch( ... )
					{
						DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n SMS Erreur !!");
					}
				}
			}			
		}
        /* reply the peer client with the same content */
        if(!vortex_channel_send_rpy (channel,
                                  "<ok />",
								  strlen("<ok />"),
								  vortex_frame_get_msgno (frame)))
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n RPY to frame_received_FR2PC not send\n");

        return;
}



int      DevIOVortex::start_channel_FR2PC (int                channel_num, 
                        VortexConnection * connection, 
                        axlPointer           user_data)
{
        /* implement profile requirement for allowing starting a new
         * channel */
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n (FR1000:%d) Start Channel '%d' FR2PC")% getNumFR1000(connection) % channel_num;
        /* to return axl_false denies channel creation to return axl_true
         * allows create the channel */
        return axl_true;
}

int      DevIOVortex::close_channel_FR2PC (int                channel_num, 
                        VortexConnection * connection, 
                        axlPointer           user_data)
{
		DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n (FR1000:%d) Close Channel '%d' FR2PC")% getNumFR1000(connection) % channel_num;
        /* implement profile requirement for allowing to closeing a
         * the channel to return axl_false denies channel closing to
         * return axl_true allows to close the channel */
        return axl_true;
}

void DevIOVortex::ackRequest(DevIOAutoRequest<DEVIO_SRV_READWRITE> pReadWriteRequest,USHORT Quality)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < pReadWriteRequest->usNumberOfData; usDataIndex++ )
	{
		
		pReadWriteRequest->sObject[usDataIndex].usState = Quality;
		pReadWriteRequest->sObject[usDataIndex].sTime = now;
		
		if((strcmp((PSZ) pReadWriteRequest->sObject[usDataIndex].aucAddress, AD_SHUTDONE) == 0)||
		   (strcmp((PSZ) pReadWriteRequest->sObject[usDataIndex].aucAddress, AD_UPDATE_TIME) == 0))
		{
			pReadWriteRequest->sObject[usDataIndex].sValue.b = FALSE;
		}
		else if((strcmp((PSZ) pReadWriteRequest->sObject[usDataIndex].aucAddress, AD_CNX_CMD1) == 0)||
				(strcmp((PSZ) pReadWriteRequest->sObject[usDataIndex].aucAddress, AD_CNX_CMD2) == 0)	)
		{
			pReadWriteRequest->sObject[usDataIndex].sValue.b = FALSE;
			Interface::global().ResetCnxTimeData(std::string((PSZ) pReadWriteRequest->aucEquipmentAddress));
		}
	}
	return ;
}
void DevIOVortex::ackRequestEq(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> pConnectRequest,USHORT Quality)
{
	pConnectRequest->sEquipment[0].sStatus.usEquipment = Quality;
}

DevIOVortex::~DevIOVortex()
{
	//FR1000s.clear();
	while(!FR1000s.empty())
		Sleep(100);
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n ~DevIOVortex begin");
	eventManagerVortex.stopEventProcessing();	
	vortex_exit_ctx(my_ctx,true);
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n ~DevIOVortex end");
}

DevIOFR1000 * DevIOVortex::findFR1000(int num)
{
	DevIOFR1000 *fr1000 = NULL;
	itFr1000 it = FR1000s.find(num);
	if(it != FR1000s.end())
		fr1000 = (it->second).get();
	return fr1000;
}

void  DevIOVortex::eraseFR1000(int num)
{
	itFr1000 it = FR1000s.find(num);
	if(it != FR1000s.end())
		FR1000s.erase(it);
}
DevIOFR1000 * DevIOVortex::addFR1000(int num,std::string IP,std::string Port,std::string PC,DWORD	timeout)
{
	PtrFR1000 ptr = PtrFR1000( new DevIOFR1000(this,num,IP,Port,PC,timeout)); 
	FR1000s.insert(std::pair<int,PtrFR1000>(num,ptr));
	return ptr.get();
}

}}