//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef DevIOIENapbusChannels_h
#define DevIOIENapbusChannels_h

#include "DevIOIENapbusChannelId.h"
#include "DevIOIENapbusChannel.h"
#include <map>

typedef DevIOSharedPtr<DevIOIENapbusChannel> DevIOIENapbusChannelPtr;

//-----------------------------------------------------------------------------
/// @brief Représente la liste des canaux connectés.
class DevIOIENapbusChannels
{
	public:
		/// Supprime le canal référencé par id
		bool erase(const DevIOIENapbusChannelId & id);

		/// Supprime tous les canaux
		void clean();

		/// Connexion/Déconnexion d'un canal sur requête de DevIO
		USHORT connectDisconnect(USHORT usAction, const DevIOIENapbusChannelId & id);

		/// Demande d'émission d'une trame vers le canal
		USHORT sendRequest(PDevIOIENapbusSendReceive pSend);

		/// Traite un événement de canal
		void processEvent(const DevIOIENapbusEventChannel & channelEvent);
		void processEvent(const DevIOIENapbusEventTimer & timerEvent);

	private:
		typedef std::map<DevIOIENapbusChannelId, DevIOIENapbusChannelPtr> ChannelList;
		typedef std::pair<ChannelList::iterator, bool> GetChannelResult;

		/// Retourne un itérateur sur le canal connecté dont l'adresse
		/// complète est passée en paramètres.
		/// Si le canal n'existe pas, il est créé.
		GetChannelResult get(const DevIOIENapbusChannelId & id);

		ChannelList m_channels;
};

#endif // DevIOIENapbusChannels_h
