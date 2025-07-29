#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "ActionDiscovery.h"
#include "Equipment.h"
#include <algorithm>
#include <vector>


namespace DevIO { namespace IEOpcClient {


ActionDiscovery::ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action( equipment )
	, m_discoveryRequest( discoveryRequest )
	, m_counter(0)
{
}

std::string ActionDiscovery::traceName() const
{
	return "discovering equipment";
}

void ActionDiscovery::clean()
{
	Action::clean();
}

Action::Result ActionDiscovery::start()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Discovery Processing ........");

	if( discovery())
	{
		return Completed;
	}

	return Failed;
}
//*************** Discovery *****************************************************************
bool ActionDiscovery::discovery()
{

	if (! m_equipment.serverConnected() )
	{
		m_discoveredEquipment.setState( DEVIO_NO_DATA );
		m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;
		return false;
	}

	//BrowseServer
	SOCmnPointer<SOCltBrowseObject> pBranchObject = m_equipment.getBranchEquip();
	pBranchObject.addRef();

	if( pBranchObject.isNotNull() )
	{
		std::string nameBranche = (const char*)pBranchObject->getDisplayName();

		if(  !parseBranch(nameBranche, pBranchObject, true) )
		{
			m_discoveredEquipment.setState( DEVIO_NO_DATA );
			m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;
			return false;
		}

		std::map<std::string, Bloc >::iterator it;
		std::ostringstream oss;
		oss  << m_discoveryRequest->aucEquipmentAddress;
		m_discoveredEquipment[ DEVIO_ID_PARAMETER_DESCRIPTION ] = oss.str();

		if( m_blocData.size() != 0)
		{
			for (it = m_blocData.begin(); it != m_blocData.end(); ++it)
			{
				std::string sDescBloc = it->second.get()[ DEVIO_ID_PARAMETER_DESCRIPTION ] ;
				setNameData(sDescBloc);

				DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n xml : <Blocks Mnemonic=\"%s\" Description=\"%s\" Address=\"%s\" Parameters=\"%s\" Periodicity=\"1000\" IOType=\"2\" Event=\"0\" OPC=\"1\" SNMP=\"0\" Archive=\"0\" LastValue=\"0\" Flags=\"0\" ResultatDecouverte=\"0\">") 
					%sDescBloc %sDescBloc  %it->second.get().sHeaderIO.aucAddress  %it->second.get().sHeaderIO.aucParameters;

				std::vector<DevIO::kit::DiscoveredData> vData = it->second.getData();

				for( size_t i=0; i<vData.size(); i++)
				{
					std::string sDescDescData = vData[i][ DEVIO_ID_PARAMETER_DESCRIPTION ];
					setNameData(sDescDescData);

					if( vData[i].getType() == DEVIO_DATA_STRING || DEVIO_DATA_ARRAY )
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n xml : <IO Mnemonic=\"%s\" Description=\"%s\" Address=\"%s\" Periodicity=\"100\" IOType=\"%i\" Type=\"%i\" Format=\"i\" Elements=\"i\" Parameters=\"\" Event=\"0\" OPC=\"1\" SNMP=\"0\" Archive=\"0\" LastValue=\"0\" Start=\"0\" Flags=\"0\" ResultatDecouverte=\"0\"/>")
							%sDescDescData %sDescDescData %vData[i].sHeaderIO.aucAddress %vData[i].sHeaderIO.usIOType %vData[i].getType() %vData[i].sElectricalValue.sBuffer.usObjectType %vData[i].sElectricalValue.sBuffer.usLengthMax;
					}
					else
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n xml : <IO Mnemonic=\"%s\" Description=\"%s\" Address=\"%s\" Periodicity=\"100\" IOType=\"%i\" Type=\"%i\" Parameters=\"\" Event=\"0\" OPC=\"1\" SNMP=\"0\" Archive=\"0\" LastValue=\"0\" Start=\"0\" Flags=\"0\" ResultatDecouverte=\"0\"/>")
							%sDescDescData %sDescDescData %vData[i].sHeaderIO.aucAddress %vData[i].sHeaderIO.usIOType %vData[i].getType();
					}
				}

				DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n xml : </Blocks>");
				m_discoveredEquipment.add( (*it).second.get() );
			}

			m_discoveredEquipment.setState( DEVIO_OK );
			m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_OK;
			m_discoveredEquipment.apply( m_discoveryRequest.data() );
			return true;
		}
		else
		{
			m_discoveredEquipment.setState( DEVIO_NO_DATA );
			m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_NOT_FOUND;

		}		
	}

	m_discoveredEquipment.setState( DEVIO_BAD_OBJECT );
	m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_BAD_OBJECT;
	return false;
}

//******************* Parse Branche ********************************************************************************
bool ActionDiscovery::parseBranch(std::string &block, SOCmnPointer<SOCltBrowseObject> &pBrowser, bool brancheEquipment)
{	
	if( pBrowser->isExpandable() )
	{
		SOCmnList<SOCltBrowseObject> objectList;
		pBrowser->expand(SOCMNOBJECT_TYPE_NODE | SOCMNOBJECT_TYPE_TAG, objectList);
		SOCmnListPosition pos = objectList.getStartPosition();
		std::vector<std::string> vTagsName; getListTagsName(pBrowser, vTagsName);
		std::vector<std::string> vTagsNameTemp = vTagsName;
		std::sort( vTagsNameTemp.begin(), vTagsNameTemp.end() );
		vTagsNameTemp.erase( unique( vTagsNameTemp.begin(), vTagsNameTemp.end() ), vTagsNameTemp.end() );
		std::vector<std::string>::iterator vIt;

		while(pos)
		{
			SOCmnPointer<SOCltBrowseObject> pNext = objectList.getNext(pos);
			pNext.addRef();

			if( pNext.isNotNull() )
			{
				SOCmnString SOCmnName = pNext->getDisplayName();
				SOCmnString SOCmnPath = pNext->getPath();

				if( SOCmnName.isEmpty() || SOCmnPath.isEmpty() )
				{
					return false;
				}

				std::string name = (const char*)SOCmnName;
				std::string path = (const char*)SOCmnPath;
				block = path;
				block = deletePrefix(block, m_equipment.getAddress());//Supprimer l(adresse équipement+séparateur du début

				switch( pNext->getObjectType())
				{
					case SOCMNOBJECT_TYPE_NODE : //Branche
						{
							if (std::find(vTagsName.begin(), vTagsName.end(), name) == vTagsName.end() )
							{
								if(pNext->isExpandable())
								{
									if( !parseBranch(block, pNext, false) ) // Parse Sous-Branches
										return false;
								}
							}
						}
						break;

					case SOCMNOBJECT_TYPE_TAG://Item
						{
							vIt = std::find(vTagsNameTemp.begin(), vTagsNameTemp.end(), name.c_str());

							if ( vIt != vTagsNameTemp.end())
							{
								vTagsNameTemp.erase(vIt);

								if (brancheEquipment)
								{
									block = DEFAULT_BLOC_NAME_ADDRESS;
								}

								std::string sep = Interface::global().getSeparator();
								size_t found;
								if ((found = block.rfind(sep + name)) != std::string::npos && found + name.length() + sep.length() == block.length())
									block = block.erase(found);
								else if ((found = block.rfind(name)) != std::string::npos && found + name.length() == block.length())
									block = block.erase(found);

								parseTag(block, name, path, pNext); //Parse l'Item
							}
						}
						break;
				}
			}
		}
		objectList.destroy();
	}

	return true;
}
//*************************** Parse Tag *****************************************************************
void ActionDiscovery::parseTag(std::string &block, std::string &name, std::string &path, SOCmnPointer<SOCltBrowseObject> &pBrowser)
{
	//DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Tag (%s)") %path;

	DevIO::kit::DiscoveredData devioDataItem;
	std::map<std::string, Bloc >::iterator it;
	SOCmnList<SODaCPropertyData> propertyList;
	USHORT	typeOpc = 0;
	USHORT periodicity=0;
	DWORD	accessRights = 0;
	std::string mnemonic, nameBloc, addressBloc, nameItem, addressItem, pathProp, unit="", max="", min="";
	std::string empty(""), itemDelim(Interface::global().getSeparator());
	std::ostringstream oss, oss2;

	it = m_blocData.find(block); 

	if( it == m_blocData.end() ) // Si le bloc n'existe pas ====> incrémenter le compteur pour des mnémoniques uniques
		m_counter++;

	if( block != DEFAULT_BLOC_NAME_ADDRESS)
	{
		oss.str("");
		oss << "B" << m_counter << "_" << name;
		nameItem = oss.str(); // Pour ne pas avoir de doublons NameItem = NAME bloc + nom de l'item
		addressBloc = block; //AdresseBloc = chemin  de la branche
		oss2 << "B" << m_counter << "_" << block;
		nameBloc = oss2.str();
		if (Interface::global().addressID())
			addressItem = (const char*)pBrowser->getPath();
		else
			addressItem	= name; // Nom de l'item
	}
	else // Données directement sous la branche équipement les regrouper dans un bloc par défaut (Niveau 0)
	{
		nameBloc = block;
		nameItem = name; // Noms unique pour les items qui n'ont pas de sous branche
		addressBloc = block; //AdresseBloc = chemin de la branche
		if (Interface::global().addressID())
			addressItem = (const char*)pBrowser->getPath();
		else
			addressItem	= name; // Nom de l'item
	}
	
	if ( checkSizeFieldAddress(addressBloc, addressItem, itemDelim) )// Verifier si on dépasse pas la taille max de l'adresse
	{
		if( checkSizeFieldMnemo(nameBloc, nameItem, itemDelim) ) // Verifier si on dépasse pas la taille max du mnémonique
		{
			if( Interface::global().getServer()->queryAvailableProperties((LPCTSTR)path.c_str(), propertyList) == S_OK )
			{
				if( SUCCEEDED(Interface::global().getServer()->getPropertiesData((LPCTSTR)path.c_str(), SODAC_PROPDATA_VALUE, propertyList))) //Extraire les property de chaque Item
				{
					SOCmnListPosition pos = propertyList.getStartPosition();

					while(pos)
					{
						SODaCPropertyData* pNext = propertyList.getNext(pos);

						if( pNext )
						{
							SOCmnString outputValue;
							SOCmnVariant valOpc;

							switch(pNext->m_propertyID)
							{
							case 1: //Item Canonical DataType
									variant2string(&outputValue,pNext->m_value); 
									typeOpc = atoi((const char*)outputValue);
								break;

							case 5: //Item Access Rights
									variant2string(&outputValue,pNext->m_value); 
									accessRights = atol((const char*)outputValue);
								break;

							case 6: //Server Scan Rate
									variant2string(&outputValue,pNext->m_value); 
									periodicity = atoi((const char*)outputValue);
									if (periodicity < 500)
										periodicity = 500;
								break;

							case 100: //UNIT
									variant2string(&outputValue,pNext->m_value); 
									unit = (const char *)outputValue;
								break;

							case 102://HIGH
									variant2string(&outputValue,pNext->m_value); 
									max = (const char *)outputValue;
								break;

							case 103://LOW
									variant2string(&outputValue,pNext->m_value); 
									min = (const char *)outputValue;
								break;

							default:
								break;
							}
						}
					}
					propertyList.destroy();
				}
			}

			if ( setData(devioDataItem, nameItem, addressItem, typeOpc, accessRights, periodicity, unit, min, max) )
			{
				addDataToBlock(block, nameBloc, addressBloc, devioDataItem);	
				return;
			}

		}
	}
}
//************************************************************************
std::string ActionDiscovery::deletePrefix(std::string &name, const std::string& prefix)
{
	size_t found = name.find(prefix);

	if( found == 0 )
		return name.substr(prefix.length()+1); //Supprimer l'adresse équipement du début (branche principale)

	return name;
}

//****************************************************************************
bool ActionDiscovery::setData( DevIO::kit::DiscoveredData &devioData, std::string name,  std::string address, VARTYPE typeOpc, DWORD accessRights, USHORT &periodicity, std::string &unit, std::string &min, std::string &max )
{
	USHORT			dataTypeIO = 0;
	USHORT			type = 0;
	USHORT			sizeObject = 0;
	USHORT			sizeObjectTemp = 0;
	e_DEVIO_Objects dataType;
	std::string		empty("");

	DecodeTools::OpcToDevioType(typeOpc, type, sizeObject);
	DecodeTools::OpcToDevioTypeIO(accessRights, dataTypeIO);
	dataType = (e_DEVIO_Objects)type;

	if( dataType == DEVIO_MAX_OBJECTS || dataTypeIO == DEVIO_MAX_IOTYPE) //TypeData et/ou TypeIO inconnu
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Discovery :: Unknown Data Type Or Data IO Type !!") ;
		return false;
	}

	devioData.setAddress( address );
	devioData.setType( dataType );
	devioData.sHeaderIO.usIOType = dataTypeIO;
	devioData.sHeaderIO.ulPeriodicity = periodicity;
	devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = name;

	if( unit.length() != 0 )
		devioData[ DEVIO_ID_PARAMETER_UNIT ] = unit;
	if( min.length() != 0 )
		devioData[ DEVIO_ID_PARAMETER_MAXIMUM_PHYS ] = min;
	if( max.length() != 0 )
		devioData[ DEVIO_ID_PARAMETER_MAXIMUM_ELEC ] = max;
	

	devioData.setInfoFlags(DEVIO_NO_FLAG);

	if( (Interface::global().isNoString() && dataType == DEVIO_DATA_ARRAY) || (Interface::global().isNoString() && dataType == DEVIO_DATA_STRING) )
		return false;

	if( dataType == DEVIO_DATA_ARRAY )
	{
		USHORT usObjectType;
		DecodeTools::OpcToDevioType(typeOpc & (~VT_ARRAY), usObjectType, sizeObjectTemp);

		if( usObjectType == DEVIO_MAX_OBJECTS) //Type Inconnu
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Discovery :: Unknown data type for ARRAY!!") ;
			return false;
		}

		devioData.sElectricalValue.sBuffer.usObjectType = usObjectType;
		devioData.sElectricalValue.sBuffer.usLength = 0;
		devioData.sElectricalValue.sBuffer.usLengthMax = Interface::global().arraySize() * sizeObject;
	}
	else if( dataType == DEVIO_DATA_STRING )
	{
		devioData.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		devioData.sElectricalValue.sBuffer.usLength = 0;
		devioData.sElectricalValue.sBuffer.usLengthMax = Interface::global().arraySize() * sizeObject;
	}
	return true;
}
//***********************  Ajouter  Data au Bloc   ************************************
void ActionDiscovery::addDataToBlock(std::string &branchName, std::string &blocName, std::string &blocAddress, DevIO::kit::DiscoveredData devioData)
{
	std::map<std::string, Bloc >::iterator it;
	it = m_blocData.find(branchName);

	if( it != m_blocData.end() )
	{
		(*it).second.addData(devioData);
		(*it).second.addDataToBlock(devioData);
		(*it).second.setBlocperiodicity();
	}
	else
	{
		m_blocData[branchName] = Bloc(blocName,blocAddress,DEVIO_INPUT_OUTPUT);
		m_blocData[branchName].addDataToBlock(devioData);
		m_blocData[branchName].addData(devioData);
		m_blocData[branchName].setBlocperiodicity();
	}
}

///****************************** Verification de la taille de l'adresse *****************************************
bool ActionDiscovery::checkSizeFieldAddress(std::string &blockAddress, std::string &itemAddress, std::string &delim)
{
	std::ostringstream oss;
	std::string empty("");

	if( blockAddress.length() != 0 ) //Test BlocAddress
	{
		oss << blockAddress;

		if( blockAddress.length() <=  SIZE_MAX_ADDRESS )
		{
			if(itemAddress.length() <= SIZE_MAX_ADDRESS )
				return true; //Address bloc OK !!!
		}
		else
		{
			StringList addressField;
			std::ostringstream oss2;
			DecodeTools::tokenize(addressField, blockAddress, delim);

			for( int i=0; i < addressField.size()-1; i++) //Ajouter de le dernier champd de l'adresse bloc au début de l'adresse de la donnée
			{
				oss2 << addressField[i];

				if( i != addressField.size()-1 )
				{
					oss2 << delim;
				}
			}

			blockAddress = oss2.str();
			oss2.str("");
			oss2 << addressField[addressField.size()-1] << delim << itemAddress;
			itemAddress  = oss2.str();

			if ( checkSizeFieldAddress(empty, itemAddress, delim) )
			{
				return checkSizeFieldAddress(blockAddress, itemAddress, delim);
			}
		}
	}
	else
	{
		if( itemAddress.length() <= SIZE_MAX_ADDRESS )
		{
			return true;
		}
	}

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Discovery :: Address too long !!") ;
	return false;
}

//*****************       Check size Mnemonique                ***********************************************
bool ActionDiscovery::checkSizeFieldMnemo(std::string &blockName, std::string &itemName, std::string &delim)
{
	if( blockName.length() > SIZE_MAX_MNEMO ) //Mnemo OK!!
	{
		while( blockName.length() > SIZE_MAX_MNEMO )
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\n Discovery :: Trunk Bloc Name (%s)") %blockName ;
			blockName.erase(0,1);
		}
	}
	
	if( itemName.length() > SIZE_MAX_MNEMO ) //Mnemo OK!!
	{
		while( itemName.length() > SIZE_MAX_MNEMO )
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\n Discovery :: Trunk Item Name (%s)") %itemName ;
			itemName.erase(0,1);
		}
	}

	return true;	
}

void ActionDiscovery::getListTagsName(SOCmnPointer<SOCltBrowseObject> &pBrowser, std::vector<std::string>& vTagsName)
{
	if( pBrowser->isExpandable() )
	{
		SOCmnList<SOCltBrowseObject> objectList;
		pBrowser->expand(SOCMNOBJECT_TYPE_TAG, objectList);
		SOCmnListPosition pos = objectList.getStartPosition();

		while(pos)
		{
			SOCmnPointer<SOCltBrowseObject> pNext = objectList.getNext(pos);
			pNext.addRef();

			if( pNext.isNotNull() &&  pNext->getObjectType() == SOCMNOBJECT_TYPE_TAG)
			{
				std::string name = (const char*)pNext->getDisplayName();
				vTagsName.push_back(name);
			}
		}
		objectList.destroy();
	}
}


void ActionDiscovery::setNameData( std::string &sName )
{
	size_t found;

	while((found = sName.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")) != std::string::npos)
	{
		sName.replace(found, 1, "_");
	}

	while ((found = sName.find("__")) != std::string::npos)
	{
		sName.erase(found, 1);
	}

	sName.erase(0, sName.find_first_not_of('_')); //Supprimer les "_" du début
	sName.erase(sName.find_last_not_of('_')+1);  // Supprimer les "_" de la fin
}

} }