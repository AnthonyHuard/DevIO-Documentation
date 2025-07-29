#include "DevIOIEPeraxAddressMap.h"
#include "iostream"
#include "sstream"
#include <string>
#include <map>

DevIOIEPeraxAddressMap::DevIOIEPeraxAddressMap(void)
{
}

DevIOIEPeraxAddressMap::~DevIOIEPeraxAddressMap(void)
{
}

VOID DevIOIEPeraxAddressMap::splitString( std:: string &aucAddress,CHAR seperate, std::string &dataType , std::string &userAddress, std::string &fixAddress ) {
	
	std::string::iterator it;
	size_t position;
	std::string str2, str3;
	position  = aucAddress.find(seperate);		
	if (position !=4294967295 ) 
	{		
		//   "W10_TMA3"
		str2 =aucAddress.
			substr(0,position);
		fixAddress= aucAddress.substr(position+1,aucAddress.length());		 
	}
	else
	{
		str2= aucAddress;
	}
	for ( it = str2.begin();it!=str2.end();it++)
		{
			if (!isdigit(*it)) 
			{
				dataType = dataType + *it;
			}
			else  
			{	
				userAddress = userAddress + *it;
			}
		}
}

VOID DevIOIEPeraxAddressMap::initMapping(UINT peraxDeviceType){


	sAddrRule.fadd3.clear();
	sAddrRule.fadd1.clear();
	sAddrRule.faddDType.clear();
	sAddrRule.faddSpecailrule.clear();
	sAddrRule.fadd3IsReadWrite.clear();

	switch(peraxDeviceType){
		case P200XM:
	//P200XM
			sAddrRule.fadd1.insert(pair<string,USHORT>("B",0x1000));
			sAddrRule.fadd1.insert(pair<string,USHORT>("W",0x1400));
			sAddrRule.fadd1.insert(pair<string,USHORT>("D",0x1800));
			sAddrRule.fadd1.insert(pair<string,USHORT>("R",0x5000));
			sAddrRule.fadd1.insert(pair<string,USHORT>("WSP",0x2000));	
			sAddrRule.fadd1.insert(pair<string,USHORT>("RSP",0x2080));		

			sAddrRule.faddDType.insert(pair<string,USHORT>("1B",MODBUS_FCT_1_READ_BITS));
			sAddrRule.faddDType.insert(pair<string,USHORT>("1W",MODBUS_FCT_3_READ_WORDS));
			sAddrRule.faddDType.insert(pair<string,USHORT>("1D",MODBUS_FCT_3_READ_WORDS));
			sAddrRule.faddDType.insert(pair<string,USHORT>("1R",MODBUS_FCT_3_READ_WORDS));	
			sAddrRule.faddDType.insert(pair<string,USHORT>("1RS",MODBUS_FCT_3_READ_WORDS));	
			sAddrRule.faddDType.insert(pair<string,USHORT>("1WS",MODBUS_FCT_3_READ_WORDS));	
			sAddrRule.faddDType.insert(pair<string,USHORT>("0B",MODBUS_FCT_5_WRITE_ONE_BIT));	
			sAddrRule.faddDType.insert(pair<string,USHORT>("0W",MODBUS_FCT_6_WRITE_ONE_WORD));
			sAddrRule.faddDType.insert(pair<string,USHORT>("0D",MODBUS_FCT_16_WRITE_WORDS));	
			sAddrRule.faddDType.insert(pair<string,USHORT>("0R",MODBUS_FCT_16_WRITE_WORDS));	
			sAddrRule.faddDType.insert(pair<string,USHORT>("0RS",MODBUS_FCT_16_WRITE_WORDS));	
			sAddrRule.faddDType.insert(pair<string,USHORT>("0WS",MODBUS_FCT_16_WRITE_WORDS));	

			//sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W2D00/11",0x2D00));
			//  TELEPHONE NUMBERS (PHONE DIARY) (read or write)
			//sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W2700/60",0x2700));
			// TIME SLICES (I/O) (read or write)
			//sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W2800/16",0x2800));
			// TIME SLICES (TELEPHONE) (read or write)
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W2850/16",0x2850));
			// TIME TAGS
			//sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W2900/64",0x2900));
			
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
			break;
		case P400XI:

			sAddrRule.fadd1.insert(pair<string,USHORT>("B",0x1000));
			sAddrRule.fadd1.insert(pair<string,USHORT>("W",0x1600));	
			sAddrRule.fadd1.insert(pair<string,USHORT>("D",0x3000));	
			sAddrRule.fadd1.insert(pair<string,USHORT>("R",0x5000));	
			sAddrRule.fadd1.insert(pair<string,USHORT>("WSP",0x2000));	
			sAddrRule.fadd1.insert(pair<string,USHORT>("RSP",0x2080));	

			sAddrRule.faddDType.insert(pair<string,USHORT>("1B",MODBUS_FCT_1_READ_BITS));
			sAddrRule.faddDType.insert(pair<string,USHORT>("1W",MODBUS_FCT_3_READ_WORDS));
			sAddrRule.faddDType.insert(pair<string,USHORT>("1WS",MODBUS_FCT_3_READ_WORDS));	
			sAddrRule.faddDType.insert(pair<string,USHORT>("1D",MODBUS_FCT_3_READ_WORDS));
			sAddrRule.faddDType.insert(pair<string,USHORT>("1R",MODBUS_FCT_3_READ_WORDS));	
			sAddrRule.faddDType.insert(pair<string,USHORT>("1RS",MODBUS_FCT_3_READ_WORDS));	
			
			sAddrRule.faddDType.insert(pair<string,USHORT>("0B",MODBUS_FCT_5_WRITE_ONE_BIT));	
			sAddrRule.faddDType.insert(pair<string,USHORT>("0W",MODBUS_FCT_6_WRITE_ONE_WORD));
			sAddrRule.faddDType.insert(pair<string,USHORT>("0WS",MODBUS_FCT_6_WRITE_ONE_WORD));	
			sAddrRule.faddDType.insert(pair<string,USHORT>("0D",MODBUS_FCT_16_WRITE_WORDS));	
			sAddrRule.faddDType.insert(pair<string,USHORT>("0R",MODBUS_FCT_16_WRITE_WORDS));	
			sAddrRule.faddDType.insert(pair<string,USHORT>("0RS",MODBUS_FCT_16_WRITE_WORDS));	
			
			

			// DATE AND TIME OF THE APPARATUS 
			//sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W1/4",0x01));
			// STATION NAME (read only)
			//sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W2D00/12",0x2D00));

///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
			break;

		case P16XT:

////////////////////////////////
////////////////////////////////
//Define condition for read/write
////////////////////////////////
////////////////////////////////

			sAddrRule.fadd3IsReadWrite.insert(pair<string,USHORT>("TC",1));
			sAddrRule.fadd3IsReadWrite.insert(pair<string,USHORT>("TM",1));
			sAddrRule.fadd3IsReadWrite.insert(pair<string,USHORT>("DS",1));
			sAddrRule.fadd3IsReadWrite.insert(pair<string,USHORT>("PM",1));
			sAddrRule.fadd3IsReadWrite.insert(pair<string,USHORT>("WG",1));

		////////////////////////////////
		////////////////////////////////
		//Define fix address by block 3
		////////////////////////////////
		////////////////////////////////

		/////////////////////////////////
		//Bits (read only)
		/////////////////////////////////
			//• $1010 to $1017 : flow high FR<number>_H FR1_H to FR8_H
			sAddrRule.fadd3.insert(pair<string,USHORT>("H",0x1010));
			//• $1020 to $1027 : Flow low FR<number>_L FR1_L to FR8_L
			sAddrRule.fadd3.insert(pair<string,USHORT>("L",0x1020));

		/////////////////////////////////
		//Words (read only)
		/////////////////////////////////
			//• $1410 to $1417 : W1_MIN0 to W8_MIN0
			//• $1418 to $1419 : W9_MIN0 & W10_MIN0
			sAddrRule.fadd3.insert(pair<string,USHORT>("MIN0",0x1410));
			//• $1420 to $1427 : W1_MIN1 to W8_MIN1
			//• $1428 to $1429 : W9_MIN1 & W10_MIN1
			sAddrRule.fadd3.insert(pair<string,USHORT>("MIN1",0x1420));		
			//• $1430 to $1437 : W1_MIN2 to W8_MIN2
			//• $1438 to $1439 : W9_MIN2 & W10_MIN2
				sAddrRule.fadd3.insert(pair<string,USHORT>("MIN2",0x1430));
			//• $1440 to $1447 : W1_MIN3 to W8_MIN3
			//• $1448 to $1449 : W9_MIN3 & W10_MIN3
				sAddrRule.fadd3.insert(pair<string,USHORT>("MIN3",0x1440));
			//• $1450 to $1457 : W1_MAX0 to W8_MAX0
			//• $1458 to $1459 : W9_MAX0 & W10_MAX0
				sAddrRule.fadd3.insert(pair<string,USHORT>("MAX0",0x1450));
			//• $1460 to $1467 : W1_MAX1 to W8_MAX1
			//• $1468 to $1469 : W9_MAX1 & W10_MAX1
				sAddrRule.fadd3.insert(pair<string,USHORT>("MAX1",0x1460));
			//• $1470 to $1477 : W1_MAX2 to W8_MAX2
			//• $1478 to $1479 : W9_MAX2 & W10_MAX2
				sAddrRule.fadd3.insert(pair<string,USHORT>("MAX2",0x1470));
			//• $1480 to $1487 : W1_MAX3 to W8_MAX3
			//• $1488 to $1489 : W9_MAX3 & W10_MAX3
				sAddrRule.fadd3.insert(pair<string,USHORT>("MAX3",0x1480));
			//• $1498 to $1499 : W9_AVG0 & W10_AVG0
				sAddrRule.fadd3.insert(pair<string,USHORT>("AVG0",0x1490));
			//• $14A8 to $14A9 : W9_AVG1 & W10_AVG1
				sAddrRule.fadd3.insert(pair<string,USHORT>("AVG1",0x14A0));
			//• $14B8 to $14B9 : W9_AVG2 & W10_AVG2
				sAddrRule.fadd3.insert(pair<string,USHORT>("AVG2",0x14B0));
			//• $14C8 to $14C9 : W9_AVG3 & W10_AVG3
				sAddrRule.fadd3.insert(pair<string,USHORT>("AVG3",0x14C0));

		/////////////////////////////////
		//Double words (read only)
		/////////////////////////////////
			//• $1810 to $181F : DW1_T to DW8_T
				sAddrRule.fadd3.insert(pair<string,USHORT>("T",0x1810));
			//• $1820 to $182F : DW1_0 to DW8_0
				sAddrRule.fadd3.insert(pair<string,USHORT>("0",0x1820));
			//• $1830 to $183F : DW1_1 to DW8_1
				sAddrRule.fadd3.insert(pair<string,USHORT>("1",0x1830));
			//• $1840 to $184F : DW1_2 to DW8_2
				sAddrRule.fadd3.insert(pair<string,USHORT>("2",0x1840));
			//• $1850 to $185F : DW1_3 to DW8_3
				sAddrRule.fadd3.insert(pair<string,USHORT>("3",0x1850));

		/////////////////////////////////		
		//Word set points (read or write)
		/////////////////////////////////
			//• $2000 to $2007 : W1_TCP0 to W8_TCP0
				sAddrRule.fadd3.insert(pair<string,USHORT>("TCP0",0x2000));
			//• $2010 to $2017 : W1_TMI0 to W8_TMI0
			//• $2018 to $2019 : W9_TMI0, W10_TMI0
				sAddrRule.fadd3.insert(pair<string,USHORT>("TMI0",0x2010));
			//• $2020 to $2027 : W1_TMA0 to W8_TMA0
			//• $2028 to $2029 : W9_TMA0, W10_TMA0
			sAddrRule.fadd3.insert(pair<string,USHORT>("TMA0",0x2020));
			//• $2030 to $2037 : W1_TCP1 to W8_TCP1
			sAddrRule.fadd3.insert(pair<string,USHORT>("TCP1",0x2030));
			//• $2040 to $2047 : W1_TMI1 to W8_TMI1
			//• $2048 to $2049 : W9_TMI1, W10_TMI1
			sAddrRule.fadd3.insert(pair<string,USHORT>("TMI1",0x2040));
			//• $2050 to $2057 : W1_TMA1 to W8_TMA1
			//• $2058 to $2059 : W9_TMA1, W10_TMA1
			sAddrRule.fadd3.insert(pair<string,USHORT>("TMA1",0x2050));
			//• $2060 to $2067 : W1_TCP2 to W8_TCP2
			sAddrRule.fadd3.insert(pair<string,USHORT>("TCP2",0x2060));
			//• $2070 to $2077 : W1_TMI2 to W8_TMI2
			//• $2078 to $2079 : W9_TMI2, W10_TMI2
			sAddrRule.fadd3.insert(pair<string,USHORT>("TMI2",0x2070));
			//• $2080 to $2087 : W1_TMA2 to W8_TMA2
			//• $2088 to $2089 : W9_TMA2, W10_TMA2
			sAddrRule.fadd3.insert(pair<string,USHORT>("TMA2",0x2080));
			//• $2090 to $2097 : W1_TCP3 to W8_TCP3
			sAddrRule.fadd3.insert(pair<string,USHORT>("TCP3",0x2090));
			//• $20A0 to $20A7 : W1_TMI3 to W8_TMI3
			//• $20A8 to $20A9 : W9_TMI3, W10_TMI3
			sAddrRule.fadd3.insert(pair<string,USHORT>("TMI3",0x20A0));
			//• $20B0 to $20B7 : W1_TMA3 to W8_TMA3
			//• $20B8 to $20B9 : W9_TMA3, W10_TMA3
			sAddrRule.fadd3.insert(pair<string,USHORT>("TMA3",0x20B0));	

			// Word set points (read or write)
			// $2000 to $2007 : W1_TCP0 to W8_TCP0
			// $2010 to $2017 : W1_TMI0 to W8_TMI0
			// $2030 to $2037 : W1_TCP1 to W8_TCP1

			sAddrRule.fadd3.insert(pair<string,USHORT>("TCP0",0x2000));
			sAddrRule.fadd3.insert(pair<string,USHORT>("TMI0",0x2010));
			sAddrRule.fadd3.insert(pair<string,USHORT>("TCP1",0x2030));

		/////////////////////////////////
		//Real set points (read or write)
		/////////////////////////////////
			//• $2210 to $221F : W1_WG to W8_WG
			sAddrRule.fadd3.insert(pair<string,USHORT>("WG",0x2210));

			//For dataType like Read Coils, Holding Register, .....
			//each item's value is function code


		////////////////////////////////////////////
		////////////////////////////////////////////
		//Define datatype for function code, block 1
		////////////////////////////////////////////
		////////////////////////////////////////////

			sAddrRule.faddDType.insert(pair<string,USHORT>("1B",MODBUS_FCT_1_READ_BITS));
			sAddrRule.faddDType.insert(pair<string,USHORT>("1W",MODBUS_FCT_3_READ_WORDS));
			sAddrRule.faddDType.insert(pair<string,USHORT>("1D",MODBUS_FCT_3_READ_WORDS));		
			sAddrRule.faddDType.insert(pair<string,USHORT>("0W",MODBUS_FCT_6_WRITE_ONE_WORD));
			sAddrRule.faddDType.insert(pair<string,USHORT>("0D",MODBUS_FCT_16_WRITE_WORDS));		


		/////////////////////////////
		/////////////////////////////
		//Define fix address, block 1
		/////////////////////////////
		/////////////////////////////

			sAddrRule.fadd1.insert(pair<string,USHORT>("B",0x1000));
			sAddrRule.fadd1.insert(pair<string,USHORT>("W",0x1400));
		//Double set points (read or write)
			sAddrRule.fadd1.insert(pair<string,USHORT>("DSP",0x2200));
			sAddrRule.fadd1.insert(pair<string,USHORT>("DW",0x1800));

		/////////////////////////////////////
		/////////////////////////////////////
		//Define fix address for special rule
		/////////////////////////////////////
		/////////////////////////////////////
			//• $100A : battery defect BD
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("BD",0x100A));
			//• $140A : BAT battery voltage (0: 0V to 1023: 3.72 V) 
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("BAT",0x140A));
			//• $201A : BAT_TMI0
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("BAT_TMI0",0x201A));
			//• $2220 to $2221 : W9_PMI Wn physical min
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W9_PMI",0x2220));
			//• $1018 to $1019 : word high W9_H or W10_H
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W9_H",0x1018));
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W10_H",0x1019));		
			//• $1028 to $1029 : word low W9_L or W10_L
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W9_L",0x1028));
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W10_L",0x1029));		
			//• $1038 to $1039 : word feed low W9_FL or W10_FL
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W9_FL",0x1038));	
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W10_FL",0x1039));	
			//• $1048 to $1049 : no variation W9_NV or W10_NV
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W9_NV",0x1048));	
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W10_NV",0x1049));	
			//• $1008 to $1009 : sensor defect W9_SD or W10_SD
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W9_SD",0x1008));	
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W10_SD",0x1009));	
			//• $2222 to $2223 : W9_PMA Wn physical max	
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W9_PMA",0x2222));   
			//• $2224 to $2225 : W10_PMI
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W10_PMI",0x2224));
			//• $2226 to $2227 : W10_PMA
			sAddrRule.faddSpecailrule.insert(pair<string,USHORT>("W10_PMA",0x2226));

			break;

		default:
			
			break;
	}
	
}

//Function getFunctionCodeStartingAddress() will return: TRUE, if function return reference value successfully
//   FALE, on error or user input is correct or can't return value
BOOL DevIOIEPeraxAddressMap::getFunctionCodeStartingAddress(UINT peraxDeviceType,PUCHAR aucAddress, BOOL read, UCHAR &fct, USHORT &startingAddress,  USHORT &quantity) 
{

	//TODO HERE validate userAddress

//Start declaration
	USHORT fixAddress;	  //lower address of each rule . Ex: B5, fix address will be 0x1000
	//startingAddress will be 0x1000 + 5 - 1
	USHORT userAddress;   //   userAddress, according to Ex: B5 => userAddress = 5
	
	//Temporary for spliting aucAddress in to 3 block
	//char dataType[6];				//array of char . Store Data Type . Ex. B, W, DW, DSP
	//char chUserAddress[3];			//array of char . Store number like . 1,2,3,4...,10,12...
	//char chFixAddress[10];			//array of char . Store block 3. Ex aucAddress = W10_TMA3
													//			  =>  chFixAddress = TMA3
//Start declaration

	std::string sdataType;
	std::string sUserAddress;
	std::string sFixAddress;
	//temporary item for store all find() result from all mapping objects

	mapStrUshort::const_iterator item;

	std::string sAucAddress;
	std::istringstream iStraucAddress((char *)aucAddress);
	iStraucAddress >> sAucAddress;
	/* 
	for(int k=0 ; aucAddress[k] !=0 ; k++)
		sAucAddress += aucAddress[k];
	*/
/////////////////////////////
/////////////////////////////
//IF special rule===========
/////////////////////////////
/////////////////////////////		
	item =  sAddrRule.faddSpecailrule.find((CHAR *)aucAddress);				
	if(item != sAddrRule.faddSpecailrule.end()){			

		//P400XI and P200XM
		if(peraxDeviceType != P16XT){			
			sFixAddress = sAucAddress.substr(sAucAddress.find("/")+1,2);
			startingAddress = item->second;			
				fct = read ? MODBUS_FCT_3_READ_WORDS : MODBUS_FCT_16_WRITE_WORDS;				
				std::istringstream iStr(sFixAddress);
				iStr >> quantity;				
				return true;
			//}else{
			//	std::cout << std::endl << "Error Occur. Please check your in put. And turn your 'Caps Lock' on" << std::endl ;
			//	startingAddress = 0;
			//	fct = '\0';
			//	return false;
			//}
		}
		//P16XT
		// it is => BAT_TMI0


		//Special rule for read/write have only one so it will be the bellow test
		// it is => BAT_TMI0
		if(!read && !item->first.compare("BAT_TMI0")){
			fct = MODBUS_FCT_6_WRITE_ONE_WORD;
			startingAddress = 0x201A;
			return true;
		}
		
		//Special rule for read only
		startingAddress = item->second;	
		if( aucAddress[0]== 'B'){
			fct = MODBUS_FCT_1_READ_BITS;
			return true;
		}
		else if(aucAddress[0] == 'W'){
			fct = MODBUS_FCT_3_READ_WORDS;
			return true;
		}else{
			//	problem step in this block W9_PMA
			DevIOScreenMsg(DEVIO_SCR_RED,  "\nError Occur. Mapping address fails." );			
			startingAddress = 0;
			fct = '\0';
			return false;
		} 
	}



/////////////////////////////
//Split address into 3 blocks
/////////////////////////////
	//Ex.        "W10_TMA3"     =>          "W"         ,           "10"          ,          "TMA3"         
	
	splitString(sAucAddress,'_'       ,sdataType        ,       sUserAddress      ,       sFixAddress       );
	std::string chr;
	if (!read) 
	{
		if(sFixAddress.length() >=2)
		{
			chr = sFixAddress.substr(0,2); 
		}
		else
		{
			chr = sAucAddress.substr(0,2);
		}

		if (peraxDeviceType==P16XT &&sAddrRule.fadd3IsReadWrite.find(chr) == sAddrRule.fadd3IsReadWrite.end())
		{
			DevIOScreenMsg(DEVIO_SCR_RED,  "\nError Occur. Mapping address fails." );
			startingAddress = 0;
			fct = '\0';
			return false;
		}
	}
///////////////////////
//Retrieve user address
///////////////////////
	//convert from char[] to USHORT
	std::istringstream iStr(sUserAddress);
	iStr >> userAddress;   //Initiated
	//maxChanel store the end address range depend on device type
	INT maxChannel=0;
	//Work on switch case to get a specifice channel for each device
	switch (peraxDeviceType){
		case P400XI:  //Channel for P400XI	
			maxChannel = sdataType.compare("RSP")==0 ? 
					64 :
					sdataType.compare("WSP")==0 ? 
						128 :
						1500;   // for "B", "W", "D", "R"
			break;
		case P200XM:  //Channel for P200XM
			maxChannel = sdataType.compare("WSP")==0 ? 
					100 :
					sdataType.compare("RSP")==0 ? 
						50 :
						400;   // for "B", "W", "D", "R"
			break;
		case P16XT:   //Channel for P16XT
			maxChannel = sdataType.compare("W")==0 ? 
					10 :					
					8;  // for "FR", "DW", "DSP"
			break;
		default:
			maxChannel=0;
			break;
	}	
	
	if (userAddress <1 || userAddress >maxChannel ) {
			DevIOScreenMsg(DEVIO_SCR_RED,  "\nError Occur. Mapping address fails." );
			startingAddress = 0;
			fct = '\0';
			return false;
	}
//////////////////////////
// Retrieve function code
//////////////////////////
	
	chr = read +48;
	chr = chr + sdataType.substr(0,1);

	item = sAddrRule.faddDType.find(chr);

	//Verify user address range
	if ((peraxDeviceType == P16XT && (userAddress >=1 && userAddress <=10)) ||
		(((peraxDeviceType == P400XI) || (peraxDeviceType == P200XM)) && (userAddress >=1 && userAddress <=1500))
	){		
		fct = item->second%256 ;		
	}else{	
		DevIOScreenMsg(DEVIO_SCR_RED,  "\nError Occur. Mapping address fails." );
		startingAddress = 0;
		fct = '\0';
		return false;
	}

//////////////////////
//Retrieve fix address
//////////////////////

	if(sFixAddress.length() > 0){
		item = sAddrRule.fadd3.find(sFixAddress);		
		if (item != sAddrRule.fadd3.end()){		
			fixAddress = item->second;
		}else{			
			DevIOScreenMsg(DEVIO_SCR_RED,  "\nError Occur. Mapping address fails." );
			startingAddress = 0;
			fct = '\0';
			return false;
		}		
	}
	
	else{	
		item = sAddrRule.fadd1.find(sdataType);
		if (item != sAddrRule.fadd1.end()){		
			fixAddress = item->second;
		}else{	
			DevIOScreenMsg(DEVIO_SCR_RED,  "\nError Occur. Mapping address fails." );
			startingAddress = 0;
			fct = '\0';
			return false;
		}		
	}

/////////////////////////////////////////
/////////////////////////////////////////
//calulate starting address before return
/////////////////////////////////////////
/////////////////////////////////////////

	if(!sdataType.compare("B") || 
		(! sdataType.compare("W")&&
		sFixAddress.compare("WG") ) ||
		!sdataType.compare("WSP")  
	){
		startingAddress = fixAddress + userAddress -1;	

		
	}else if(!sdataType.compare("DW") ||
		!sdataType.compare("D") ||
		!sdataType.compare("DSP") || 
		!sFixAddress.compare("WG")||		
		!sdataType.compare("RSP") || 
		!sdataType.compare("R")  
	){
		startingAddress = fixAddress + 2*(userAddress -1);
		quantity = 2;
	}else{
		DevIOScreenMsg(DEVIO_SCR_RED,  "\nError Occur. Mapping address fails." );
		startingAddress = 0;
		fct = '\0';
		return false;
	}
	return true;     //function succeeds!!!!!!!!!!!
}


//Organize the respond frame from real device to devio studio or devio.exe
USHORT DevIOIEPeraxAddressMap::decodePDUData( BYTE abyPDU[], PDEVIO_SRV_READWRITE psSrvReadWrite, USHORT functionCode){
	USHORT state=DEVIO_NO_OK;
	//Verify that the respond frame returns correctly
	if(functionCode == 3 ){			//in case of reading multi register	
		state=DEVIO_OK;	//No error while decoding
		for(int i=0 ; i< psSrvReadWrite->usNumberOfData  ; i++){															
			//Return the respond data to Devio Studio Exploitation
			//Word[i]						
			psSrvReadWrite->sObject[i].sValue.us = 256 * abyPDU[i*2];		
			psSrvReadWrite->sObject[i].sValue.us +=      abyPDU[i*2+1];																												
		}
	}else if( functionCode == 1 ||  functionCode == 2 ){	//in case of reading coils
		state=DEVIO_OK;  //No error while decoding
		USHORT bResult = FALSE;
		for(int i=0 ; i< psSrvReadWrite->usNumberOfData  ; i++){															
			//Return the respond data to Devio Studio Exploitation
			//Word[i]						
			psSrvReadWrite->sObject[i].sValue.b = ((256 * abyPDU[i*2]) + abyPDU[i*2+1]) % 2;				
		}
	}
	return state;
}

//Oranize the the data send from devio studio to make frame and send to Device
USHORT DevIOIEPeraxAddressMap::encodePDUData(PDEVIO_SRV_READWRITE psSrvReadWrite, BYTE abyPDU[], USHORT functionCode, PUSHORT pusPDUSizeEncoded){
	USHORT state=DEVIO_NO_OK;
	if(functionCode == 16 ){		//in case of writing multi register	
		state=DEVIO_OK;  //No error while decoding
		for(int i=0 ; i< psSrvReadWrite->usNumberOfData  ; i++){															
			//Return the respond data to Devio Studio Exploitation
			//Word[i]
			*(PUSHORT)&abyPDU[i*2] = psSrvReadWrite->sObject[i].sValue.us;		
			std::swap( abyPDU[i*2], abyPDU[i*2+1] );			
		}
	}else if( functionCode == 15){  //in case of writing mutli coils
		state=DEVIO_OK;  //No error while decoding
		USHORT bResult = FALSE;
		for(int i=0 ; i< psSrvReadWrite->usNumberOfData ; i++){															
			//Return the respond data to Devio Studio Exploitation
			//Word[i]						
			*(PUSHORT)&abyPDU[i*2] = psSrvReadWrite->sObject[i].sValue.b % 256 ? 0 : 0xFF;		
			std::swap( abyPDU[i*2], abyPDU[i*2+1] );	
		}
	}
	*pusPDUSizeEncoded = 2*psSrvReadWrite->usNumberOfData;   //Number of byte to write
	return state;
}