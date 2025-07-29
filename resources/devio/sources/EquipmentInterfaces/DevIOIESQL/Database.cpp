//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifdef _MSC_VER
   #pragma warning( disable : 4146 4251 4786 4275 4503 )
#endif

#include <ole2.h>
#include <stdio.h>
#include <oleauto.h>
#include <bitset>
#include <comdef.h>
#include <conio.h>
#include "Database.h"
#include "Interface.h"

#include "OleAuto.h"
namespace DevIO { namespace IESQL {


void ErrorHandler(_com_error &e, char* ErrStr)
{
	sprintf(ErrStr,"Error:\n");
	sprintf(ErrStr,"%sCode = %08lx\n",ErrStr ,e.Error());
	sprintf(ErrStr,"%sCode meaning = %s\n", ErrStr, (char*) e.ErrorMessage());
	sprintf(ErrStr,"%sSource = %s\n", ErrStr, (char*) e.Source());
	sprintf(ErrStr,"%sDescription = %s",ErrStr, (char*) e.Description());
}

DataBase::DataBase()
{
	m_Cnn=NULL;
	sprintf(m_ErrStr,"NULL POINTER");
}

//************************** Connection DataBase ********************************************
DataBase::Result DataBase::Open(const std::string &UserName, const std::string &Pwd, const std::string &CnnStr, unsigned long timeout)
{
	try
	{
		HRESULT hr;
		hr = m_Cnn.CreateInstance( __uuidof( ADODB::Connection ) );

		if ( FAILED( hr ) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nCreateInstance Error" );
			return Failed;
		}

		m_Cnn->CursorLocation = ADODB::adUseClient;
		m_Cnn->ConnectionString = _bstr_t(const_cast<char*>(CnnStr.c_str()));
		m_Cnn->ConnectionTimeout = timeout;
		m_Cnn->Open("", _bstr_t(const_cast<char*>(UserName.c_str())), _bstr_t(const_cast<char*>(Pwd.c_str())), NULL);
	}
	
	CATCHERROR(m_Cnn,Failed,"Open DataBase")

	sprintf(m_ErrStr,"Success");
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n(Open DataBase = %s)" ) %m_ErrStr;
	return Success;
}
//****************** beginTrans - Begins a new transaction *****************
void DataBase::BeginTransa()
{
	m_Cnn->BeginTrans(); 
}
//****************** CommitTrans - Save the changes ************************
void DataBase::CommitTransa()
{
	m_Cnn->CommitTrans();   
}
//****************** RollbackTrans - Unsave the changes*********************
void DataBase::RollbackTransa()
{
	m_Cnn->RollbackTrans();   
}
//****************** Open Table in DataBase ********************************
DataBase::Result DataBase::OpenTbl(const int Mode, const char* CmdStr, Table &Tbl)
{
	if(m_Cnn==NULL)
	{
		Tbl.getRecPtr()=NULL;
		sprintf(m_ErrStr,"Invalid Connection");
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( Open Table (DB not fount) = %s)" ) %m_ErrStr;
		return Failed;
	}

	RecPtr t_Rec=NULL;
	std::string m = (boost::format("Open Table( Cmd = %1% )") % CmdStr).str();
	try
	{
		t_Rec.CreateInstance( __uuidof( ADODB::Recordset ) );
		t_Rec->Open(CmdStr,_variant_t((IDispatch *) m_Cnn, true), ADODB::adOpenStatic, ADODB::adLockOptimistic, Mode);
	}
	
	CATCHERROR(Tbl.getRecPtr(),Failed,m)

	Tbl.setRecPtr(t_Rec);
	sprintf(m_ErrStr,"Success");
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n(%s = %s)" ) %m %m_ErrStr;
	return Success;
}
//********************* Excute Commandes in DataBase (V1) ***************************************
DataBase::Result DataBase::Execute(const char* CmdStr, BOOL IsMsg)
{
	RecPtr t_Rec=NULL;
	std::string m = (boost::format("DataBase Execute (%1%)") % CmdStr).str();
	try
	{
		m_Cnn->Execute(CmdStr,NULL,1);
	}

	CATCHERROR(t_Rec,Failed,m);
	if(IsMsg)
	{
		sprintf(m_ErrStr,"Success");
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n( %s = %s)" ) %m %m_ErrStr;
	}

	return Success;
}

//********************* Excute Commandes in DataBase (V2) ***************************************
DataBase::Result DataBase::Execute(const std::string &CmdStr, Table& Tbl, BOOL IsMsg)
{
	RecPtr t_Rec=NULL;
	std::string m = (boost::format("DataBase Execute (%1%)") % CmdStr).str();
	try
	{
		t_Rec = m_Cnn->Execute(_bstr_t(const_cast<char*>(CmdStr.c_str())),NULL,1);
	}

	CATCHERROR(Tbl.getRecPtr(),Failed,m)

	Tbl.setRecPtr(t_Rec);
	if(IsMsg)
	{
		sprintf(m_ErrStr,"Success");
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n( %s = %s)" ) %m %m_ErrStr;
	}
	return Success;
}
//****************** Open Schema Generique DataBase **********************************************************
DataBase::Result DataBase::OpenSchema(Table& Tbl, _variant_t &Array, ADODB::SchemaEnum schemaId, BOOL IsMsg)
{	
	RecPtr t_Rec=NULL;
	try
	{
		t_Rec =m_Cnn->OpenSchema(schemaId, &Array);
	}

	CATCHERROR(Tbl.getRecPtr(),Failed,"DataBase OpenSchema")

	Tbl.setRecPtr(t_Rec);
	if(IsMsg)
	{
		sprintf(m_ErrStr,"Success");
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n( DataBase OpenSchema = %s)" ) %m_ErrStr;
	}
	return Success;
}
//****************** Open Schema Column in Table DataBase **********************************************************
DataBase::Result DataBase::OpenSchemaColumn(const std::string& tableName, Table& tbl, BOOL IsMsg)
{
	RecPtr		t_Rec = NULL;
	std::string m = (boost::format("DataBase OpenSchema Column from (%1%)") % tableName).str();
	_variant_t  var;
	_variant_t  Array;
	long ix;

	try
	{
		SAFEARRAY FAR* psa = NULL;
		SAFEARRAYBOUND rgsabound;
		rgsabound.lLbound = 0;
		rgsabound.cElements = 4;
		psa = SafeArrayCreate(VT_VARIANT, 1, &rgsabound);
		var.vt = VT_EMPTY;
		
		ix = 0;
		SafeArrayPutElement(psa, &ix, &var);

		ix= 1;
		SafeArrayPutElement(psa, &ix, &var);

		ix = 2;
		var.vt = VT_BSTR;
		size_t wLength = MultiByteToWideChar( CP_UTF8, 0, tableName.c_str(), (int)tableName.length(), 0, 0 );
		var.bstrVal= SysAllocStringLen(NULL, wLength);
		MultiByteToWideChar( CP_UTF8, 0, tableName.c_str(), (int)tableName.length(), var.bstrVal, (int)wLength );
		SafeArrayPutElement(psa, &ix, &var);

		ix = 3;
		var.vt = VT_EMPTY;
		SafeArrayPutElement(psa, &ix, &var);

		Array.vt = VT_ARRAY|VT_VARIANT;
		Array.parray = psa;

		t_Rec =m_Cnn->OpenSchema(ADODB::adSchemaColumns, &Array);

		tbl.setRecPtr(t_Rec);
		tbl.eraseColumnInfos();

		if(!tbl.ISEOF())
		{
			tbl.MoveFirst();
		}

		while(!tbl.ISEOF())
		{
			if(tbl.GetColumnNameType(IsMsg) == DataBase::Failed)
			{
				sprintf(m_ErrStr,"Failed");
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( %s = %s)" ) %m %m_ErrStr;
				return Failed;
			}

			tbl.MoveNext();
		}
	}

	CATCHERROR(tbl.getRecPtr(),Failed,m)
	if(IsMsg)
	{
		sprintf(m_ErrStr,"Success");
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n( %s = %s)" ) %m %m_ErrStr;
	}
	return Success;
}
//****************** Open Schema Column in Table DataBase Conf Kerwin **********************************************************
DataBase::Result DataBase::OpenSchemaColumnConfKerwin(const std::string& tableName, Table& tbl, BOOL IsMsg)
{
	RecPtr		t_Rec = NULL;
	std::string m = (boost::format("DataBase OpenSchema Column from (%1%)") % tableName).str();
	_variant_t  var;
	_variant_t  Array;
	long ix;

	try
	{
		SAFEARRAY FAR* psa = NULL;
		SAFEARRAYBOUND rgsabound;
		rgsabound.lLbound = 0;
		rgsabound.cElements = 4;
		psa = SafeArrayCreate(VT_VARIANT, 1, &rgsabound);
		var.vt = VT_EMPTY;
		
		ix = 0;
		SafeArrayPutElement(psa, &ix, &var);

		ix= 1;
		SafeArrayPutElement(psa, &ix, &var);

		ix = 2;
		var.vt = VT_BSTR;
		size_t wLength = MultiByteToWideChar( CP_UTF8, 0, tableName.c_str(), (int)tableName.length(), 0, 0 );
		var.bstrVal= SysAllocStringLen(NULL, wLength);
		MultiByteToWideChar( CP_UTF8, 0, tableName.c_str(), (int)tableName.length(), var.bstrVal, (int)wLength );
		SafeArrayPutElement(psa, &ix, &var);

		ix = 3;
		var.vt = VT_EMPTY;
		SafeArrayPutElement(psa, &ix, &var);

		Array.vt = VT_ARRAY|VT_VARIANT;
		Array.parray = psa;

		t_Rec =m_Cnn->OpenSchema(ADODB::adSchemaColumns, &Array);

		tbl.setRecPtr(t_Rec);
		tbl.eraseColumnInfos();

		if(!tbl.ISEOF())
		{
			tbl.MoveFirst();
		}

		while(!tbl.ISEOF())
		{
			if(tbl.GetColumnNameTypeConfKerwin(IsMsg) == DataBase::Failed)
			{
				sprintf(m_ErrStr,"Failed");
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( %s = %s)" ) %m %m_ErrStr;	
				return Failed;
			}

			tbl.MoveNext();
		}
	}

	CATCHERROR(tbl.getRecPtr(),Failed,m)
	if(IsMsg)
	{
		sprintf(m_ErrStr,"Success");
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n( %s = %s)" ) %m %m_ErrStr;
	}
	return Success;
}
//****************** Open Schema Table in DataBase **********************************************************
DataBase::Result DataBase::OpenSchemaTable(const std::string& tableName, Table& tbl, BOOL IsMsg)
{
	RecPtr		t_Rec = NULL;
	std::string m = (boost::format("Get Table Name(%1%) from DataBase") % tableName).str();
	_variant_t  var;
	_variant_t  Array;
	long ix;

	try
	{
		SAFEARRAY FAR* psa = NULL;
		SAFEARRAYBOUND rgsabound;
		rgsabound.lLbound = 0;
		rgsabound.cElements = 4;
		psa = SafeArrayCreate(VT_VARIANT, 1, &rgsabound);
		var.vt = VT_EMPTY;
		
		ix = 0;
		SafeArrayPutElement(psa, &ix, &var);

		ix = 1;
		SafeArrayPutElement(psa, &ix, &var);

		ix = 2;
		SafeArrayPutElement(psa, &ix, &var);

		ix = 3;
		SafeArrayPutElement(psa, &ix, &var);

		Array.vt = VT_ARRAY|VT_VARIANT;
		Array.parray = psa;

		t_Rec = m_Cnn->OpenSchema(ADODB::adSchemaTables, &Array);
		tbl.setRecPtr(t_Rec);

		if(!tbl.ISEOF())
		{
			tbl.MoveFirst();
		}

		while(!tbl.ISEOF())
		{
			if(tbl.GetTableName(tableName, IsMsg) == DataBase::Success)
			{
				if(IsMsg)
				{
					sprintf(m_ErrStr,"Success");
					DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n(%s = %s)" ) %m %m_ErrStr;
				}
				return Success;
				
			}
			tbl.MoveNext();
		}
	}

	CATCHERROR(tbl.getRecPtr(),Failed,m)
	sprintf(m_ErrStr,"Failed");
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( %s = %s)" ) %m %m_ErrStr;
	return Failed;
}
//****************** Open Schema Table in DataBase - Kerwin **********************************************************
DataBase::Result DataBase::GetTableNameKerwin(std::string& tableName, std::string suff, std::string tablelibelle, Table& tbl, BOOL IsMsgT, BOOL IsMsgF)
{
	RecPtr		t_Rec = NULL;
	std::string m = (boost::format("Get Table where file name (%1%)") % tablelibelle).str();
	_variant_t  var;
	_variant_t  Array;
	long ix;

	try
	{
		std::string tablet =(boost::format("t%1%") %suff).str();
		std::string tableT =(boost::format("T%1%") %suff).str();
		SAFEARRAY FAR* psa = NULL;
		SAFEARRAYBOUND rgsabound;
		rgsabound.lLbound = 0;
		rgsabound.cElements = 4;
		psa = SafeArrayCreate(VT_VARIANT, 1, &rgsabound);
		var.vt = VT_EMPTY;
		
		ix = 0;
		SafeArrayPutElement(psa, &ix, &var);

		ix= 1;
		SafeArrayPutElement(psa, &ix, &var);

		ix = 2;
		SafeArrayPutElement(psa, &ix, &var);

		ix = 3;
		SafeArrayPutElement(psa, &ix, &var);

		Array.vt = VT_ARRAY|VT_VARIANT;
		Array.parray = psa;

		t_Rec =m_Cnn->OpenSchema(ADODB::adSchemaTables, &Array);
		tbl.setRecPtr(t_Rec);

		if(!tbl.ISEOF())
		{
			tbl.MoveFirst();
		}

		while(!tbl.ISEOF())
		{
			if(tbl.GetTableName(tablet,IsMsgT) == DataBase::Success)
			{
				tableName = tablet;
				if(IsMsgT)
				{
				sprintf(m_ErrStr,"Success");
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n(%s = %s)" ) %m %m_ErrStr;
				}
				return Success;
				
			}
			else if (tbl.GetTableName(tableT,IsMsgT) == DataBase::Success)
			{
				tableName=tableT;
				if(IsMsgT)
				{
					sprintf(m_ErrStr,"Success");
					DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n(%s = %s)" ) %m %m_ErrStr;
				}
				return Success;
			}
		
			tbl.MoveNext();
		}
	}

	CATCHERROR(tbl.getRecPtr(),Failed,m)
	if(IsMsgF)
	{
		sprintf(m_ErrStr,"Failed");
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( %s = %s)" ) %m %m_ErrStr;
	}
	return Failed;
			
}
//****************** Get Name of primary Columns in Table **********************************************************
DataBase::Result DataBase::GetNamePrimaryColumn(const std::string& tableName, Table &tbl, BOOL IsMsg)
{	
	RecPtr		t_Rec = NULL;
	_variant_t  var;
	_variant_t  Array;
	long		ix;
	stringVector vPrimaryColumnName;

	try
	{
		SAFEARRAY FAR* psa = NULL;
		SAFEARRAYBOUND rgsabound;
		rgsabound.lLbound = 0;
		rgsabound.cElements = 3;
		psa = SafeArrayCreate(VT_VARIANT, 1, &rgsabound);
		var.vt = VT_EMPTY;

		ix = 0;
		SafeArrayPutElement(psa, &ix, &var);

		ix= 1;
		SafeArrayPutElement(psa, &ix, &var);

		ix = 2;
		var.vt = VT_BSTR;
		size_t wLength = MultiByteToWideChar( CP_UTF8, 0, tableName.c_str(), (int)tableName.length(), 0, 0 );
		var.bstrVal= SysAllocStringLen(NULL, wLength);
		MultiByteToWideChar( CP_UTF8, 0, tableName.c_str(), (int)tableName.length(), var.bstrVal, (int)wLength );
		SafeArrayPutElement(psa, &ix, &var);

		Array.vt = VT_ARRAY|VT_VARIANT;
		Array.parray = psa;

		t_Rec =m_Cnn->OpenSchema(ADODB::adSchemaPrimaryKeys, &Array);

		tbl.setRecPtr(t_Rec);

		if(!tbl.ISEOF())
		{
			tbl.MoveFirst();
		}

		while(!tbl.ISEOF())
		{
			_variant_t  vIntegerType;
			_bstr_t		bstrNameItem;
			long count = tbl.getRecPtr()->Fields->GetCount();

			for(int i= 1; i<count; ++i )
			{
				FldPtr pField;
			
				vIntegerType.vt = VT_I2; //Variant type for Integer
				vIntegerType.intVal = i;
				tbl.getRecPtr()->Fields->get_Item(vIntegerType, &pField);
				bstrNameItem = pField->GetName();
				var = tbl.getRecPtr()->Fields->GetItem(bstrNameItem)->GetValue();

				if ( wcscmp(bstrNameItem, L"COLUMN_NAME") == 0 )
				{
					_variant_t  vtValue;

					vtValue = tbl.getRecPtr()->Fields->GetItem(bstrNameItem)->GetValue();

					int size_needed = WideCharToMultiByte(CP_UTF8, 0, &vtValue.bstrVal[0], (int)wcslen(vtValue.bstrVal), NULL, 0, NULL, NULL);
					std::string sBuf( size_needed, 0 );
					WideCharToMultiByte(CP_UTF8, 0, &vtValue.bstrVal[0], (int)wcslen(vtValue.bstrVal), &sBuf[0], size_needed, NULL, NULL);

					vPrimaryColumnName.push_back(sBuf);		
				}
			}
			tbl.MoveNext();
		}

		if( vPrimaryColumnName.size() != 0 )
		{
			tbl.setPrimaryColumnsName(vPrimaryColumnName);
			if(IsMsg)
			{
				sprintf(m_ErrStr,"Success");
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n( get Name Primary Columns from (%s) = %s)" ) %tableName %m_ErrStr;
			}
			return Success;
		}
	}
	catch(_com_error &e)
	{
		ErrorHandler(e,m_ErrStr);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n get Name Primary Column (%s)" )  %m_ErrStr;
		return Failed;
	}

	sprintf(m_ErrStr,"Failed");
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( get Name Primary Column from (%s) = %s)" ) %tableName %m_ErrStr;
	return Failed;
}
//****************************************************
const DataBase& DataBase::operator=(DataBase &dataBase)
{
	this->m_Cnn = NULL;
	this->m_Cnn = dataBase.getCnnPtr();
	return *this;
}

//-----------------------------------------------------------------------------
// class Table
//-----------------------------------------------------------------------------

Table::Table()
{
	m_Rec=NULL;
}

//******************
int Table::ISEOF()
{
	int rs;

	if(m_Rec==NULL)
	{
		sprintf(m_ErrStr,"Invalid Record");
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n(%s)" ) %m_ErrStr;
		return -1;
	}
	try
	{
		rs = m_Rec->EndOfFile;
	}
	
	CATCHERROR(m_Rec,-2,"")
	return rs;
}
//***************** Count Fields *********************************
DataBase::Result Table::GetCountFields(long &l)
{
	try
	{
		l = m_Rec->Fields->GetCount();
		return DataBase::Success;
	}

	CATCHERROR(m_Rec,Failed,"");
}
//************** Get Fields from Table V1 **************************
DataBase::Result Table::Get(long index, FldPtr pField, BOOL IsMsg)
{
	try
	{
		_variant_t	vIntegerType;

		pField = NULL;
		vIntegerType.vt = VT_I2; //Variant type for Integer
		vIntegerType.intVal = index;

		m_Rec->Fields->get_Item(vIntegerType, &pField);
	}

	CATCHERRGET
	if(IsMsg){
	sprintf(m_ErrStr,"Success");
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n( Table get (%i) = %s)" ) %index %m_ErrStr;
	}
	return DataBase::Success;
}
//************** Get Fields from Table V2 **************************
DataBase::Result Table::Get(const std::string &FieldName, _variant_t& vtValue, BOOL IsMsg)
{
	try
	{
		_bstr_t		bstrNameItem;
		long		count = 0;

		GetCountFields(count);
		for(int i= 0; i<count; ++i )
		{
			FldPtr pField;
			_variant_t  vIntegerType;

			vIntegerType.vt = VT_I2; //Variant type for Integer
			vIntegerType.intVal = i;

			m_Rec->Fields->get_Item(vIntegerType, &pField);
			bstrNameItem = pField->GetName();

			if( wcscmp(bstrNameItem, _bstr_t(const_cast<char*>(FieldName.c_str())) ) == 0 )
			{
				VariantCopy(&vtValue, &(m_Rec->Fields->GetItem(bstrNameItem)->GetValue()));
				if(IsMsg)
				{
					sprintf(m_ErrStr,"Success");
					DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n( Table get (%s) = %s)" ) %FieldName %m_ErrStr;
				}
				return DataBase::Success;
			}
		}
	}

	CATCHERRGET

	sprintf(m_ErrStr,"Not_Found");
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( Table get (%s) = %s)" ) %FieldName %m_ErrStr;
	return DataBase::Not_Found;
}

//************** Get Column Name && Type ************************************
DataBase::Result Table::GetColumnNameType(BOOL IsMsg)
{
	try
	{
		_variant_t		vIntegerType;
		std::string		sName;
		_bstr_t			bstrNameItem;
		USHORT			usDevIOObjectType = DEVIO_NO_DATA;
		long			count = 0;
		ColumnInfos		columnInfos;

		GetCountFields(count);

		for(int i= 1; i < count; ++i )
		{
			FldPtr pField;
			_variant_t  vtValue;
		
			vIntegerType.vt = VT_I2; //Variant type for Integer
			vIntegerType.intVal = i;

			m_Rec->Fields->get_Item(vIntegerType, &pField);
			bstrNameItem = pField->GetName();

			//NAME COLUMN
			if ( wcscmp(bstrNameItem, L"COLUMN_NAME") == 0 )
			{	
				vtValue = m_Rec->Fields->GetItem(bstrNameItem)->GetValue();

				int size_needed = WideCharToMultiByte(CP_UTF8, 0, &vtValue.bstrVal[0], (int)wcslen(vtValue.bstrVal), NULL, 0, NULL, NULL);
				std::string sBuf( size_needed, 0 );
				WideCharToMultiByte(CP_UTF8, 0, &vtValue.bstrVal[0], (int)wcslen(vtValue.bstrVal), &sBuf[0], size_needed, NULL, NULL);

				sName = sBuf;

				for(size_t i=0; i<m_vPrimaryColumnName.size(); i++ )
				{
					if( m_vPrimaryColumnName[i] == sName )
					{
						columnInfos.bPrimaryKey = true;
					}
				}

				columnInfos.columnName = sName;
			}

			// DATA TYPE COLUMN
			if( wcscmp(bstrNameItem, L"DATA_TYPE") == 0 )
			{		
				vtValue = m_Rec->Fields->GetItem(bstrNameItem)->GetValue();
				columnInfos.sqlType = vtValue.uiVal;

				if ( !DecodeTools::SqlToDevioType(vtValue.uiVal, usDevIOObjectType) )
				{
					sprintf(m_ErrStr,"Not_Found");
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( Type Column To DevIO Type = %s)" ) %m_ErrStr;
					return DataBase::Not_Found;
				}
				else
				{
					columnInfos.usDevIOObjectType = usDevIOObjectType;
				}
			}

			// CHAR LENGTH MAX COLUMN
			if( wcscmp(bstrNameItem, L"CHARACTER_MAXIMUM_LENGTH") == 0 )
			{
				vtValue = m_Rec->Fields->GetItem(bstrNameItem)->GetValue();
				columnInfos.usLengthMax = vtValue.uiVal;
			}

			// CHAR LENGTH COLUMN
			/*if( wcscmp(bstrNameItem, L"CHARACTER_OCTET_LENGTH") == 0 )
			{
				vtValue = m_Rec->Fields->GetItem(bstrNameItem)->GetValue();
				column.usLengthMax = vtValue.uiVal*2;
			}*/
		}

		if( columnInfos.usDevIOObjectType != DEVIO_NO_DATA && columnInfos.sqlType != VT_EMPTY )
		{ 
			AddColumnInfos(columnInfos);
			if(IsMsg)
			{
				sprintf(m_ErrStr,"Success");
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n( Table get Column Name (%s) = %s)" ) %sName %m_ErrStr;
			}
			return DataBase::Success;	
		}
	}

	CATCHERRGET

	sprintf(m_ErrStr,"Not_Found");
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( Table get Column Name = %s)" ) %m_ErrStr;
	return DataBase::Not_Found;
}
//************** Get Column Name && Type Database Conf Kerwin************************************
DataBase::Result Table::GetColumnNameTypeConfKerwin(BOOL IsMsg)
{
	try
	{
		_variant_t		vIntegerType;
		std::string		sName;
		_bstr_t			bstrNameItem;
		USHORT			usDevIOObjectType = DEVIO_NO_DATA;
		long			count = 0;
		ColumnInfos		columnInfos;

		GetCountFields(count);

		for(int i= 1; i < count; ++i )
		{
			FldPtr pField;
			_variant_t  vtValue;
		
			vIntegerType.vt = VT_I2; //Variant type for Integer
			vIntegerType.intVal = i;

			m_Rec->Fields->get_Item(vIntegerType, &pField);
			bstrNameItem = pField->GetName();

			//NAME COLUMN
			if ( wcscmp(bstrNameItem, L"COLUMN_NAME") == 0 )
			{	
				vtValue = m_Rec->Fields->GetItem(bstrNameItem)->GetValue();

				int size_needed = WideCharToMultiByte(CP_UTF8, 0, &vtValue.bstrVal[0], (int)wcslen(vtValue.bstrVal), NULL, 0, NULL, NULL);
				std::string sBuf( size_needed, 0 );
				WideCharToMultiByte(CP_UTF8, 0, &vtValue.bstrVal[0], (int)wcslen(vtValue.bstrVal), &sBuf[0], size_needed, NULL, NULL);

				sName = sBuf;

				for( int i=0; i<m_vPrimaryColumnName.size(); i++ )
				{
					if( m_vPrimaryColumnName[i] == sName )
					{
						columnInfos.bPrimaryKey = true;
					}
				}

				columnInfos.columnName = sName;
				
			}
			// DATA TYPE COLUMN
			if( wcscmp(bstrNameItem, L"DATA_TYPE") == 0 )
			{		
				vtValue = m_Rec->Fields->GetItem(bstrNameItem)->GetValue();
				columnInfos.sqlType = vtValue.uiVal;

				if ( !DecodeTools::SqlToDevioType(vtValue.uiVal, usDevIOObjectType) )
				{
					sprintf(m_ErrStr,"Not_Found");
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( Type Column To DevIO Type = %s)" ) %m_ErrStr;
					return DataBase::Not_Found;
				}
				else
				{
					columnInfos.usDevIOObjectType = usDevIOObjectType;
				}
			}

			// CHAR LENGTH MAX COLUMN
			if( wcscmp(bstrNameItem, L"CHARACTER_MAXIMUM_LENGTH") == 0 )
			{
				vtValue = m_Rec->Fields->GetItem(bstrNameItem)->GetValue();
				columnInfos.usLengthMax = vtValue.uiVal;
			}

		}

		if( columnInfos.usDevIOObjectType != DEVIO_NO_DATA && columnInfos.sqlType != VT_EMPTY )
		{ 
			if(columnInfos.columnName =="n"|columnInfos.columnName == "libelle")
			{
				AddColumnInfos(columnInfos);
				if(IsMsg)
				{
					sprintf(m_ErrStr,"Success");
					DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n( Table get Column Name (%s) = %s)" ) %sName %m_ErrStr;
				}
			}
			return DataBase::Success;	
		}
	}

	CATCHERRGET
	if(IsMsg)
	{
		sprintf(m_ErrStr,"Not_Found");
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( Table get Column Name = %s)" ) %m_ErrStr;
	}
	return DataBase::Not_Found;
}

//************ Find Table Name in OpenShema Table *************************
DataBase::Result Table::GetTableName(std::string& tableName, BOOL IsMsgT, bool)
{
	try
	{
		_variant_t		vIntegerType;
		long			count = 0;

		GetCountFields(count);

		for(int i= 1; i < count; ++i )
		{
			FldPtr pField;
		
			vIntegerType.vt = VT_I2; //Variant type for Integer
			vIntegerType.intVal = i;
			m_Rec->Fields->get_Item(vIntegerType, &pField);

			if ( wcscmp(pField->GetName(), L"TABLE_NAME") == 0 )
			{
				_variant_t  vtValue;

				vtValue = m_Rec->Fields->GetItem(pField->GetName())->GetValue();

				int size_needed = WideCharToMultiByte(CP_UTF8, 0, &vtValue.bstrVal[0], (int)wcslen(vtValue.bstrVal), NULL, 0, NULL, NULL);
				std::string sBuf( size_needed, 0 );
				WideCharToMultiByte(CP_UTF8, 0, &vtValue.bstrVal[0], (int)wcslen(vtValue.bstrVal), &sBuf[0], size_needed, NULL, NULL);

				if( _stricmp(tableName.c_str(), sBuf.c_str()) == 0)
				{
					tableName = sBuf;
					if(IsMsgT)
					{
						sprintf(m_ErrStr,"Success");
						DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n( Get Table Name (%s) = %s)" ) %sBuf %m_ErrStr;
					}
					return DataBase::Success;	
				}
			}	
		}
	}

	CATCHERRGET
	return DataBase::Not_Found;
}

DataBase::Result Table::GetTableName(const std::string& tableName, BOOL IsMsgT)
{
	std::string tmp = tableName;
	return GetTableName(tmp, IsMsgT, false);
}

//************************************************************************************
HRESULT Table::MoveNext()
{
	HRESULT hr;
	try
	{
		hr=m_Rec->MoveNext();
	}
	catch(_com_error &e)
	{
		ErrorHandler(e,m_ErrStr);
		return -2;
	}
	return hr;
}

HRESULT Table::MovePrevious()
{
	HRESULT hr;
	try
	{
		hr=m_Rec->MovePrevious();
	}
	catch(_com_error &e)
	{
		ErrorHandler(e,m_ErrStr);
		return -2;
	}

	return hr;
}

HRESULT Table::MoveFirst()
{
	HRESULT hr;
	try
	{
		hr=m_Rec->MoveFirst();
	}
	catch(_com_error &e)
	{
		ErrorHandler(e,m_ErrStr);
		return -2;
	}

	return hr;
}

HRESULT Table::MoveLast()
{
	HRESULT hr;
	try
	{
		hr=m_Rec->MoveLast();
	}
	catch(_com_error &e)
	{
		ErrorHandler(e,m_ErrStr);
		return -2;
	}

	return hr;
}

const Table& Table::operator=(const Table &table)
{
	this->m_Rec = NULL;
	this->m_Rec = table.getRecPtr();
	this->m_tableName = table.getTableName();
	table.GetColumnInfos(this->m_vColumnInfos);
	table.getPrimaryColumnsName(this->m_vPrimaryColumnName);
	table.getPrimaryColumnsVal(this->m_vPrimaryColumnVal);

	return *this;
}

//*****************************************************************************************************************
bool DecodeTools::SqlToDevioType(const USHORT sqlType, USHORT &usDevIOObjectType)
{
	bool valid = true;

	switch (sqlType)
	{
	case ADODB::adBigInt:
	case ADODB::adUnsignedBigInt:
	case ADODB::adCurrency:
	case ADODB::adDecimal:
	case ADODB::adDouble:
	case ADODB::adNumeric:
	case ADODB::adSingle:
		usDevIOObjectType = DEVIO_DATA_DOUBLE;
		break;

	case ADODB::adUnsignedInt:
		usDevIOObjectType = DEVIO_DATA_ULONG;
		break;

	case ADODB::adInteger:
		usDevIOObjectType = DEVIO_DATA_LONG;
		break;

	case ADODB::adBoolean:
		usDevIOObjectType = DEVIO_DATA_BOOL;
		break;

	case ADODB::adFileTime:
	case ADODB::adDBTime:
	case ADODB::adDBTimeStamp:
	case ADODB::adBSTR:
	case ADODB::adChar:
	case ADODB::adWChar:
	case ADODB::adDate:
	case ADODB::adVarWChar:
	case ADODB::adLongVarWChar:
	case ADODB::adGUID:
		usDevIOObjectType = DEVIO_DATA_STRING;
		break;

	case ADODB::adUnsignedTinyInt:
		usDevIOObjectType = DEVIO_DATA_UCHAR;
		break;

	case ADODB::adTinyInt:
		usDevIOObjectType = DEVIO_DATA_CHAR;
		break;

	case ADODB::adUnsignedSmallInt:
		usDevIOObjectType = DEVIO_DATA_USHORT;
		break;

	case ADODB::adSmallInt:
		usDevIOObjectType = DEVIO_DATA_SHORT;
		break;

	case ADODB::adBinary: // Tableau de bool dans DevIO
	case ADODB::adLongVarBinary: 
	case ADODB::adVarBinary: 
		usDevIOObjectType = DEVIO_DATA_ARRAY;
		break;

	default:
		usDevIOObjectType = DEVIO_NO_DATA;
		valid = false;
		break;
	}
	return valid;
}

void DecodeTools::variant2string(IN std::string &buffer, IN _variant_t *var)		// variant
{
	switch (var->vt)
	{
	case VT_EMPTY:
	case VT_NULL:
		buffer = "";
		break;

	case VT_I1:
	{
		short sVal = (short)var->cVal;
		buffer = (boost::format("%1%") %sVal ).str();
		break;
	}

	case VT_UI1:
	{
		unsigned short usVal = (unsigned short)var->bVal & 0xFF;
		buffer = (boost::format("%1%") %usVal ).str();
		break;
	}
	
	case VT_I2:
		buffer = (boost::format("%i") %var->iVal ).str();			
		break;

	case VT_UI2:
		buffer = (boost::format("%u") %var->uiVal ).str();			
		break;

	case VT_I4:
		buffer = (boost::format("%li") %var->lVal).str();			
		break;

	case VT_UI4:
		buffer = (boost::format("%lu") %var->ulVal ).str();			
		break;

	case VT_INT:
		buffer = (boost::format("%li") %var->intVal ).str();		
		break;

	case VT_UINT:
		buffer = (boost::format("%lu") %var->uintVal ).str();		
		break;

	case VT_BOOL:
		buffer = (boost::format("%1%") %var->boolVal ).str();		
		break;


	case VT_BSTR:
		{
			int size_needed = WideCharToMultiByte(CP_UTF8, 0, &var->bstrVal[0], (int)wcslen(var->bstrVal), NULL, 0, NULL, NULL);
			std::string sBuf( size_needed, 0 );
			WideCharToMultiByte(CP_UTF8, 0, &var->bstrVal[0], (int)wcslen(var->bstrVal), &sBuf[0], size_needed, NULL, NULL);
			buffer = (boost::format("%s") %sBuf).str();
		}
		break;

	case VT_DATE:
	{	
		SYSTEMTIME t;
		if(::VariantTimeToSystemTime(var->date, &t))
		{
			buffer = (boost::format("%02d/%02d/%04d %02d:%02d:%02d.%03d") %t.wDay %t.wMonth %t.wYear %t.wHour %t.wMinute %t.wSecond %t.wMilliseconds ).str();
		}
		else
		{
			buffer="";
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( Variant Date to string Error");
		}
		break;
	}
	
	case VT_R4:
		buffer = (boost::format("%20g") %var->fltVal ).str();		
		break;
	case VT_R8:
        buffer = (boost::format("%20g") %var->dblVal ).str();		
		break;
	case VT_DECIMAL:
	case VT_CY:
	case VT_I8:
	case VT_UI8:
	{	
		_variant_t bstr;
		::VariantInit(&bstr);

		if( SUCCEEDED(::VariantChangeTypeEx(&bstr, (LPVARIANT)var, LOCALE_SYSTEM_DEFAULT, 0, VT_BSTR)) )
		{
			int size_needed = WideCharToMultiByte(CP_UTF8, 0, &bstr.bstrVal[0], (int)wcslen(bstr.bstrVal), NULL, 0, NULL, NULL);
			std::string sBuf( size_needed, 0 );
			WideCharToMultiByte(CP_UTF8, 0, &bstr.bstrVal[0], (int)wcslen(bstr.bstrVal), &sBuf[0], size_needed, NULL, NULL);
			buffer = (boost::format("%s") %sBuf).str();
			::VariantClear(&bstr);
		}
		else
		{
			buffer="";
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( Variant Double to string Error");
		}
		break;
	}
	
	default:
		buffer="";
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( Variant to string Error");
		break;
	}
}

//***********************************************************************************************
void DecodeTools::tokenize( stringVector &idField, std::string idString, std::string sep )
{
	while (idString.size() != 0)
	{
		std::string::size_type p = idString.find( sep );
		if (p == std::string::npos)
		{
			idField.push_back(idString);
			idString = "";
		}
		else
		{
			if(p == 0)
			{
				idField.push_back("");
				idString.erase( 0, p + 1 );
			}
			else
			{
				idField.push_back(idString.substr( 0, p )) ;
				idString.erase( 0, p + 1 );
			}
		}
	}
}
//****************************************************************************************************************************************
bool DecodeTools::SqlToDevioValue(_variant_t &Val, USHORT &usDevIOObjectType, _PDEVIO_VALUE sValue, USHORT &usLengthMax)
{
	bool test = true;

	if( Val.vt != VT_NULL && Val.vt != VT_EMPTY )
	{
		switch(usDevIOObjectType)
		{
		case DEVIO_DATA_BOOL :
			sValue->b = Val.boolVal ;
			break;

		case DEVIO_DATA_BYTE :
			sValue->by = Val.bVal ;
			break;

		case DEVIO_DATA_UCHAR :
			sValue->uc = Val.bVal;
			break;

		case DEVIO_DATA_CHAR :
			sValue->c = Val.cVal ;
			break;

		case DEVIO_DATA_USHORT :
			sValue->us = Val.uiVal ;
			break;

		case DEVIO_DATA_SHORT :
			sValue->s = Val.iVal ;
			break;

		case DEVIO_DATA_UINT :
			sValue->ui = Val.uintVal;
			break;

		case DEVIO_DATA_INT :
			sValue->i = Val.intVal ;
			break;

		case DEVIO_DATA_ULONG :
			{
				sValue->ul = Val.ulVal;
			}
			break;

		case DEVIO_DATA_LONG :
			sValue->l = Val.lVal;
			break;

		case DEVIO_DATA_DOUBLE :
			{
				std::string buffer;
				variant2string(buffer, &Val);
				
				if( buffer.length() != 0 )
				{
					std::istringstream iss( buffer );
					iss >> sValue->d;
				}
				else
				{
					test = false;
				}
			}
			break;

		case DEVIO_DATA_STRING:
			{	
				std::string sBuf;
				usLengthMax = BUFFER_LENGTH_MAX;
				variant2string(sBuf, &Val);

				if( sBuf.length() != 0 && sBuf.length()<usLengthMax )
				{
					size_t wLength = MultiByteToWideChar( CP_UTF8, 0, sBuf.c_str(), (int)sBuf.length(), 0, 0 );
					std::wstring wBuf( wLength, L'\0' );
					MultiByteToWideChar( CP_UTF8, 0, sBuf.c_str(), (int)sBuf.length(), &wBuf[0], (int)wBuf.length() );

					usDevIOObjectType = DEVIO_DATA_STRING;
					sValue->sBuffer.usObjectType = DEVIO_DATA_USHORT;
					sValue->sBuffer.usLengthMax = usLengthMax*sizeof(USHORT);
					sValue->sBuffer.usLength = static_cast<USHORT>(wcslen(wBuf.c_str())*sizeof(USHORT));
					memcpy ( sValue->sBuffer.pvData, wBuf.c_str(), sValue->sBuffer.usLength);
				}
				else
				{
					test = false;
				}
			}
			break;

	/*	case DEVIO_DATA_DAY_TIME: //Stocker les dateTime en string
			{
				std::string sBuf;
				usLengthMax = BUFFER_LENGTH_MAX;
				variant2string(sBuf, &Val);

				if( sBuf.length() != 0 && sBuf.length()<usLengthMax )
				{
					size_t wLength = MultiByteToWideChar( CP_UTF8, 0, sBuf.c_str(), (int)sBuf.length(), 0, 0 );
					std::wstring wBuf( wLength, L'\0' );
					MultiByteToWideChar( CP_UTF8, 0, sBuf.c_str(), (int)sBuf.length(), &wBuf[0], (int)wBuf.length() );

					usDevIOObjectType = DEVIO_DATA_STRING;
					sValue->sBuffer.usObjectType = DEVIO_DATA_USHORT;
					sValue->sBuffer.usLengthMax = usLengthMax;
					sValue->sBuffer.usLength = wcslen(wBuf.c_str())*2;
					memcpy ( sValue->sBuffer.pvData, wBuf.c_str(), sValue->sBuffer.usLength);
				}
				else
				{
					test = false;
				}
			}
			break;*/

		case DEVIO_DATA_ARRAY: //Stocker les tableaux binaires en ARRAY de BOOL
			{
				sValue->sBuffer.usObjectType = DEVIO_DATA_BOOL;

				variant_t bstr;
				std::string sBuf;
				std::string binary;

				::VariantInit(&bstr);

				if( SUCCEEDED(::VariantChangeTypeEx(&bstr, (LPVARIANT)&Val, LOCALE_SYSTEM_DEFAULT, 0, VT_BSTR)) )
				{
					int size_needed = WideCharToMultiByte(CP_UTF8, 0, &bstr.bstrVal[0], (int)wcslen(bstr.bstrVal), NULL, 0, NULL, NULL);
					std::string sBuf( size_needed, 0 );
					WideCharToMultiByte(CP_UTF8, 0, &bstr.bstrVal[0], (int)wcslen(bstr.bstrVal), &sBuf[0], size_needed, NULL, NULL);
					
					for (std::size_t i = 0; i < sBuf.size(); ++i)
					{
						bitset<8> b(sBuf.c_str()[i]);
						binary += b.to_string();
					}

					sValue->sBuffer.usLength = static_cast<USHORT>(binary.length()*sizeof(BOOL));

					if( sValue->sBuffer.usLength < sValue->sBuffer.usLengthMax )
					{
						for (size_t i = 0; i < binary.length(); ++i)
						{
							if ( binary[i] == '1' )
								PBOOL(sValue->sBuffer.pvData)[i]	= 0xFFFFFFFF;
							else
								PBOOL(sValue->sBuffer.pvData)[i]	= 0x00000000;
						}
						::VariantClear(&bstr);
					}
					else
					{
						test = false;
					}
				}
				else
				{
					test = false;
				}
			}
			break;

		default:
			test = false;
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n( Sql Value to DevIo Value Error");
			break;
		}
	}
	else
		test = false;

	return test;
}

//**************************************************************************
bool DecodeTools::compareVectors( stringVector &field1, stringVector &field2)
{
	for(size_t i=0; i<field1.size(); i++)
	{
		if( std::find(field2.begin(), field2.end(), field1[i]) == field2.end() )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n CompareParameters:: Parameters are not the same !!!");
			return false;
		}
	}
	return true;
}
//************************************************************
bool DecodeTools::deleteSpaceChar(std::string &myString)
{
	size_t found1 = myString.find_first_of("\t ");

	if( found1 != std::string::npos )
	{
		if( found1 == 0 )
		{
			found1 = myString.find_first_not_of("\t ");

			myString = myString.substr(found1);
		}

		size_t found2 = myString.find_last_not_of("\t ");
		found1 = myString.find_last_of("\t ");

		if( found1 != std::string::npos && found2 != std::string::npos )
		{
			if( found1 > found2 )
			{
				myString = myString.substr(0, found1);
				return deleteSpaceChar(myString);
			}
		}
	}
	return true;
}

}}