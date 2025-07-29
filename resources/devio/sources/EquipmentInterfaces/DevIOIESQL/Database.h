//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2015					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _sql_database_h_
#define _sql_database_h_

#include <ole2.h>
#include <stdio.H>
#include <oleauto.h>
#include <io.h>
#include <comdef.h>
#include <conio.h>
#include <map>
#include "DevIOKitTrace.h"
#include "DevIO.h"
#include "DevIOKit.h"
#include <memory>

#define CATCHERROR(ptr,a,m)	catch(_com_error &e)\
							{\
								if(m !="") DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n(%s) = Failed" ) %m;\
								ErrorHandler(e,m_ErrStr);\
								DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n(%s)" ) %m_ErrStr;\
								ptr=NULL;\
								return DataBase::Failed;\
							}

#define CATCHERRGET			catch(_com_error &e)\
							{\
								ErrorHandler(e,m_ErrStr);\
								sprintf(m_ErrStr,"\n***** %s ****",m_ErrStr);\
								DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n(%s)" ) %m_ErrStr;\
								return DataBase::Failed;\
							}

#import "..\..\..\..\vendors\Microsoft\redist\ado\msado60_Backcompat.tlb" rename("EOF", "EndOfFile")
//#import "c:\Program Files\Common Files\System\ADO\msado15.dll" \
             //rename("EOF", "EndOfFile")



namespace DevIO { namespace IESQL
{
	class Database;
	class Table;
	class ColumnInfos;

	typedef ADODB::_RecordsetPtr		RecPtr;
	typedef ADODB::_ConnectionPtr		CnnPtr;
	typedef ADODB::FieldPtr				FldPtr; 
	typedef std::vector<std::string>	stringVector;
	typedef std::vector<ColumnInfos>			columnVector;
	typedef std::map<std::string,std::string>	stringMap;
	typedef std::pair<std::string,std::string>	stringMap_pair;

	//STRUCTURE COLUMN
	class ColumnInfos
	{
		public:
			ColumnInfos(): columnName(""), bPrimaryKey(false), usDevIOObjectType(DEVIO_NO_DATA), usLengthMax(0), sqlType(VT_EMPTY) {}
			
			std::string columnName;
			bool		bPrimaryKey;
			USHORT		usDevIOObjectType;
			USHORT		usLengthMax;
			VARTYPE		sqlType;
	};

		//STRUCTURE COLUMN
	class Box
	{
		public:
			Box(): numRow(0), usLength(0) {}

			ColumnInfos		columnInfos;
			_variant_t		val;
			_DEVIO_VALUE	devVal;
			std::string		Id;
			USHORT			numRow;
			USHORT			usLength;
	};

//-----------------------------------------------------------------------------
// class DataBase
//-----------------------------------------------------------------------------

	class DataBase
	{
		public:

			enum Result
			{
				Not_Found,
				Success,
				Failed
			};

			DataBase();

			Result OpenSchema(Table& Tbl, _variant_t &Array, ADODB::SchemaEnum schemaId, BOOL IsMsg);
			Result OpenSchemaColumn(const std::string& tableName, Table& Tbl, BOOL IsMsg);
			Result OpenSchemaColumnConfKerwin(const std::string& tablesuff, Table& Tbl, BOOL IsMsg);
			Result OpenSchemaTable(const std::string& tableName, Table& Tbl, BOOL IsMsg);
			Result GetNamePrimaryColumn(const std::string& tableName, Table &tbl, BOOL IsMsg);
			Result GetTableNameKerwin(std::string& tableName,std::string suff,std::string ablelibelle, Table& tbl, BOOL IsMsgT, BOOL IsMsgF);
			Result Open(const std::string &UserName, const std::string &Pwd, const std::string &CnnStr, unsigned long timeout);
			Result OpenTbl(const int Mode, const char* CmdStr, Table& Tbl);
			Result Execute(const char* CmdStr, BOOL IsMsg);
			Result Execute(const std::string &CmdStr, Table& Tbl, BOOL IsMsg);
			void BeginTransa();
			void CommitTransa();
			void RollbackTransa();
		
			bool isConnected() const // indique uniquement l'état de la connexion côté client
			{ 
				if( m_Cnn->State == ADODB::adStateClosed)
					return false;

				return true;
			}

			CnnPtr getCnnPtr() const
				{ return m_Cnn; }
			void setCnnPtr( CnnPtr pCnn )
				{ m_Cnn = pCnn; }

			const DataBase& operator=(DataBase &dataBase);

			
		private:
			CnnPtr m_Cnn;
			char m_ErrStr[500]; //ERROR
	};typedef boost::shared_ptr<DataBase> DataBasePtr;

//-----------------------------------------------------------------------------
// class Table
//-----------------------------------------------------------------------------

	class Table
	{
		public:
			
			Table();

			HRESULT MoveNext();
			HRESULT MovePrevious();
			HRESULT MoveFirst();
			HRESULT MoveLast();

			int ISEOF();
			int AddNew();
			int Update();


			DataBase::Result GetColumnNameType(BOOL IsMsg);
			DataBase::Result GetColumnNameTypeConfKerwin(BOOL IsMsg);
			DataBase::Result GetTableName(std::string& tableName, BOOL IsMsg, bool = false);
			DataBase::Result GetTableName(const std::string& tableName, BOOL IsMsg);
			DataBase::Result Get(long index, FldPtr pField, BOOL IsMsgT);
			DataBase::Result GetCountFields(long &l);
			DataBase::Result Get(const std::string &FieldName, _variant_t& vtValue, BOOL IsMsg);

			RecPtr getRecPtr() const
				{ return m_Rec; }

			void setRecPtr( RecPtr pRec )
				{ m_Rec = pRec; }
			
			const Table& operator=(const Table &table);


			void SetColumnInfos( const columnVector &vColumn )
				{ m_vColumnInfos = vColumn; }

			void AddColumnInfos( const ColumnInfos &columnInfos)
			{	
				m_vColumnInfos.push_back(columnInfos);
			}
			void eraseColumnInfos()
			{ m_vColumnInfos.erase(m_vColumnInfos.begin(), m_vColumnInfos.end()); }

			void GetColumnInfos(columnVector& vColumn) const
				{ vColumn = m_vColumnInfos; }


			std::string getTableName() const
				{ return m_tableName; }

			void setTableName(const std::string &tableName)
				{ m_tableName = tableName; }

			void getPrimaryColumnsName(stringVector& vPrimaryColumnName) const
				{ vPrimaryColumnName = m_vPrimaryColumnName; }

			void setPrimaryColumnsName(const stringVector& PrimaryColumnsName)
				{ m_vPrimaryColumnName = PrimaryColumnsName; }

			void addPrimaryColumnsName(const std::string& PrimaryColumnName)
				{ m_vPrimaryColumnName.push_back(PrimaryColumnName); }

			void  getPrimaryColumnsVal(stringVector& vPrimaryColumn) const
				{  vPrimaryColumn = m_vPrimaryColumnVal; }

			void setPrimaryColumnsVal(const stringVector& PrimaryColumnsVal)
				{ m_vPrimaryColumnVal = PrimaryColumnsVal; }

			void addPrimaryColumnVal(const std::string& PrimaryColumnVal)
				{ m_vPrimaryColumnVal.push_back(PrimaryColumnVal); }

		private:
			RecPtr			m_Rec;
			columnVector	m_vColumnInfos;
			stringVector	m_vPrimaryColumnName;
			stringVector	m_vPrimaryColumnVal;
			std::string		m_tableName;
			char			m_primaryColumn[40];
			char			m_ErrStr[500]; //ERROR

	};
	typedef boost::shared_ptr<Table> TablePtr;

	class DecodeTools
	{
		public:
			static bool SqlToDevioType(const USHORT sqlType, USHORT &usDevIOObjectType);
			static void variant2string(IN std::string &buffer,	IN _variant_t *var);
			static void tokenize( stringVector &idField, std::string idString, std::string sep );
			static bool deleteSpaceChar(std::string &myString);
			static bool compareVectors( stringVector &field1, stringVector &field2);
			static bool SqlToDevioValue(_variant_t &Val, USHORT &usDevIOObjectType, _PDEVIO_VALUE sValue, USHORT &usLengthMax);
	};

}}

#endif

