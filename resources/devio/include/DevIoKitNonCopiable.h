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

#ifndef DevIoKitNonCopiable_h
#define DevIoKitNonCopiable_h

//-----------------------------------------------------------------------------
/// @brief Une classe qui hérite de cette classe est non copiable
class DevIONonCopiable
{
	protected:
		DevIONonCopiable()
			{}

		~DevIONonCopiable()
			{}

	private:
		DevIONonCopiable(const DevIONonCopiable &);
		const DevIONonCopiable & operator=(const DevIONonCopiable &);
};

#endif // DevIoKitNonCopiable_h
