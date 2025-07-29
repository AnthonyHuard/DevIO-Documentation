#include "WebHdfsClient.h"
#include <DevIOCreateThread.h>

#define _DEVIO_ARCHIVES_DB_
#define LOG_ERROR	"ERROR"
#define LOG_WARN	"WARN "
#define LOG_INFO	"INFO "
#define LOG_DEBUG	"DEBUG"


extern "C" {
#include "servren.h"	// APIRIC liens fonctions apiric
#include "serv.h"		// APIRIC services

}

#include <boost/format.hpp>
#include <boost/regex.hpp>
#include <direct.h>
#include <sys/timeb.h>

#include "Devio.h"
#include "DevioArchives.h"


/*
%1%		TableName
%2%		FormattedDate
%3%		Type
%4%		EquipmentName
%5%		NameSeparator
%6%		VariableName
%7%		Handle
%8%		StatusText
%9%		StatusNumber
%10%	Value
%11%	RecordType
%12%	Year
%13%	Month
%14%	Day
%15%	Hours
%16%	Minutes
%17%	Seconds
%18%	Millisecs
%19%	Argument
%20%	ServerName
%21%	ComputerName
%22%	OriginalTypeName
%23%	FinalTypeName
%24%	RecordTypeName
%25%	RecordFamilyName
%26%	Timestamp


Time|equip|name|id|value|status|type|record
*/

typedef std::map<std::string, int> NameToPositionMap;
const NameToPositionMap nameToPositionMap = {
		{"TableName", 1},
		{"FormattedDate", 2},
		{"Type", 3},
		{"EquipmentName", 4},
		{"NameSeparator", 5},
		{"VariableName", 6},
		{"Handle", 7},
		{"StatusText", 8},
		{"StatusNumber", 9},
		{"Value", 10},
		{"RecordType", 11},
		{"Year", 12},
		{"Month", 13},
		{"Day", 14},
		{"Hours", 15},
		{"Minutes", 16},
		{"Seconds", 17},
		{"Millisecs", 18},
		{"Argument", 19},
		{"ServerName", 20},
		{"ComputerName", 21},
		{"OriginalTypeName", 22},
		{"FinalTypeName", 23},
		{"RecordTypeName", 24},
		{"RecordFamilyName", 25},
		{"Timestamp", 26},
};

#define OBJ_DATA_LEN 255

struct HDFS_ARCHIVE_RECORD {
	std::string eqName;
	std::string varName;
	char separator;
	ULONG handle;
	USHORT milliSeconds;
	USHORT objectType;
	USHORT state;
	USHORT typeRecord;
	std::string stateTxt;
	std::string valueTxt;

	std::string finalTypeTxt;
	USHORT finalType;
	std::string originalTypeTxt;
	USHORT originalType;
	std::string typeRecordTxt;
	std::string familyRecordTxt;
};


std::string PrmOutputFile::FormatName(HDFS_ARCHIVE_RECORD* psRecord, struct tm* psTime, time_t timestamp, const char * pszTable)
{
	std::string formattedDate;
	if ((m_dateFieldUsage & PrmOutputFile::FormattedDate) != 0)
	{
		try {
			boost::format fmter(m_dateFormat);
			fmter.exceptions(boost::io::all_error_bits ^ (boost::io::too_many_args_bit));

			formattedDate = (fmter %
				(psTime->tm_year + 1900) %
				(psTime->tm_mon + 1) %
				psTime->tm_mday %
				psTime->tm_hour %
				psTime->tm_min %
				psTime->tm_sec %
				psRecord->milliSeconds %
				timestamp).str();
		}
		catch (std::exception&) {
			formattedDate = (boost::format("<%1%>,<%2%>,<%3%>,<%4%>,<%5%>,<%6%>,<%7%>,<%8%>") %
				(psTime->tm_year + 1900) %
				(psTime->tm_mon + 1) %
				psTime->tm_mday %
				psTime->tm_hour %
				psTime->tm_min %
				psTime->tm_sec %
				psRecord->milliSeconds %
				timestamp).str();
		}
	}

	std::string formattedRequest;
	try {
		boost::format fmter(m_nameFormat);
		fmter.exceptions(boost::io::all_error_bits ^ (boost::io::too_many_args_bit));
		for (auto ii = m_nameElements.begin(); ii != m_nameElements.end(); ++ii)
		{
			switch (*ii)
			{
			case PrmOutputFile::TableName:
				fmter % pszTable;
				break;
			case PrmOutputFile::FormattedDate:
				fmter % formattedDate;
				break;
			case PrmOutputFile::Type:
				fmter % psRecord->objectType;
				break;
			case PrmOutputFile::EquipmentName:
				fmter % psRecord->eqName;
				break;
			case PrmOutputFile::NameSeparator:
				fmter % psRecord->separator;
				break;
			case PrmOutputFile::VariableName:
				fmter % psRecord->varName;
				break;
			case PrmOutputFile::Handle:
				fmter % psRecord->handle;
				break;
			case PrmOutputFile::StatusText:
				fmter % psRecord->stateTxt;
				break;
			case PrmOutputFile::StatusNumber:
				fmter % psRecord->state;
				break;
			case PrmOutputFile::Value:
				fmter % psRecord->valueTxt;
				break;
			case PrmOutputFile::RecordType:
				fmter % psRecord->typeRecord;
				break;
			case PrmOutputFile::Year:
				fmter % (psTime->tm_year + 1900);
				break;
			case PrmOutputFile::Month:
				fmter % (psTime->tm_mon + 1);
				break;
			case PrmOutputFile::Day:
				fmter % psTime->tm_mday;
				break;
			case PrmOutputFile::Hours:
				fmter % psTime->tm_hour;
				break;
			case PrmOutputFile::Minutes:
				fmter % psTime->tm_min;
				break;
			case PrmOutputFile::Seconds:
				fmter % psTime->tm_sec;
				break;
			case PrmOutputFile::Millisecs:
				fmter % psRecord->milliSeconds;
				break;
			case PrmOutputFile::Argument:
				fmter % m_argument;
				break;
			case PrmOutputFile::ServerName:
				fmter % m_serverName;
				break;
			case PrmOutputFile::ComputerName:
				fmter % m_computerName;
				break;
			case PrmOutputFile::OriginalTypeName:
				fmter % psRecord->originalTypeTxt;
				break;
			case PrmOutputFile::FinalTypeName:
				fmter % psRecord->finalTypeTxt;
				break;
			case PrmOutputFile::RecordTypeName:
				fmter % psRecord->typeRecordTxt;
				break;
			case PrmOutputFile::RecordFamilyName:
				fmter % psRecord->familyRecordTxt;
				break;
			case PrmOutputFile::Timestamp:
				break;
			default:
				break;
			}
		}
		formattedRequest = fmter.str();
	}
	catch (std::exception&) {
	}

	return formattedRequest;
}


std::string PrmOutputFile::FormatData(HDFS_ARCHIVE_RECORD* psRecord, struct tm* psTime, time_t timestamp, const char * pszTable)
{
	PCHAR		pchSeparator = "";

	std::string formattedDate;
	if ((m_dateFieldUsage & PrmOutputFile::FormattedDate) != 0)
	{
		try {
			boost::format fmter(m_dateFormat);
			fmter.exceptions(boost::io::all_error_bits ^ (boost::io::too_many_args_bit));

			formattedDate = (fmter %
				(psTime->tm_year + 1900) %
				(psTime->tm_mon + 1) %
				psTime->tm_mday %
				psTime->tm_hour %
				psTime->tm_min %
				psTime->tm_sec %
				psRecord->milliSeconds %
				timestamp).str();
		}
		catch (std::exception&) {
			formattedDate = (boost::format("<%1%>,<%2%>,<%3%>,<%4%>,<%5%>,<%6%>,<%7%>,<%8%>") %
				(psTime->tm_year + 1900) %
				(psTime->tm_mon + 1) %
				psTime->tm_mday %
				psTime->tm_hour %
				psTime->tm_min %
				psTime->tm_sec %
				psRecord->milliSeconds %
				timestamp).str();
		}
	}

	std::string formattedRequest;
	for (auto ii = m_dataElements.begin(); ii != m_dataElements.end(); ++ii)
	{
		formattedRequest += m_sNewSep;

		switch (ii->first)
		{
		case PrmOutputFile::TableName:
			formattedRequest += pszTable;
			break;
		case PrmOutputFile::FormattedDate:
			formattedRequest += formattedDate;
			break;
		case PrmOutputFile::Type:
			formattedRequest += (boost::format(std::string("%1" + ii->second + "%")) % psRecord->objectType).str();
			break;
		case PrmOutputFile::EquipmentName:
			formattedRequest += psRecord->eqName;
			break;
		case PrmOutputFile::NameSeparator:
			formattedRequest += psRecord->separator;
			break;
		case PrmOutputFile::VariableName:
			formattedRequest += psRecord->varName;
			break;
		case PrmOutputFile::Handle:
			formattedRequest += (boost::format(std::string("%1" + ii->second + "%")) % psRecord->handle).str();
			break;
		case PrmOutputFile::StatusText:
			formattedRequest += psRecord->stateTxt;
			break;
		case PrmOutputFile::StatusNumber:
			formattedRequest += (boost::format(std::string("%1" + ii->second + "%")) % psRecord->state).str();
			break;
		case PrmOutputFile::Value:
			formattedRequest += psRecord->valueTxt;
			break;
		case PrmOutputFile::RecordType:
			formattedRequest += (boost::format(std::string("%1" + ii->second + "%")) % psRecord->typeRecord).str();
			break;
		case PrmOutputFile::Year:
			formattedRequest += (boost::format(std::string("%1" + ii->second + "%")) % (psTime->tm_year + 1900)).str();
			break;
		case PrmOutputFile::Month:
			formattedRequest += (boost::format(std::string("%1" + ii->second + "%")) % (psTime->tm_mon + 1)).str();
			break;
		case PrmOutputFile::Day:
			formattedRequest += (boost::format(std::string("%1" + ii->second + "%")) % psTime->tm_mday).str();
			break;
		case PrmOutputFile::Hours:
			formattedRequest += (boost::format(std::string("%1" + ii->second + "%")) % psTime->tm_hour).str();
			break;
		case PrmOutputFile::Minutes:
			formattedRequest += (boost::format(std::string("%1" + ii->second + "%")) % psTime->tm_min).str();
			break;
		case PrmOutputFile::Seconds:
			formattedRequest += (boost::format(std::string("%1" + ii->second + "%")) % psTime->tm_sec).str();
			break;
		case PrmOutputFile::Millisecs:
			formattedRequest += (boost::format(std::string("%1" + ii->second + "%")) % psRecord->milliSeconds).str();
			break;
		case PrmOutputFile::Argument:
			formattedRequest += m_argument;
			break;
		case PrmOutputFile::ServerName:
			formattedRequest += m_serverName;
			break;
		case PrmOutputFile::ComputerName:
			formattedRequest += m_computerName;
			break;
		case PrmOutputFile::OriginalTypeName:
			formattedRequest += psRecord->originalTypeTxt;
			break;
		case PrmOutputFile::FinalTypeName:
			formattedRequest += psRecord->finalTypeTxt;
			break;
		case PrmOutputFile::RecordTypeName:
			formattedRequest += psRecord->typeRecordTxt;
			break;
		case PrmOutputFile::RecordFamilyName:
			formattedRequest += psRecord->familyRecordTxt;
			break;
		case PrmOutputFile::Timestamp:
			formattedRequest += (boost::format(std::string("%1" + ii->second + "%")) % timestamp).str();
			break;
		default:
			break;
		}
	}
	formattedRequest.erase(0, m_sNewSep.length());

	/*









		try {
			boost::format fmter(pszRequestFormat);
			fmter.exceptions(boost::io::all_error_bits ^ (boost::io::too_many_args_bit));

			formattedRequest = (fmter %
				pszTable %
				formattedDate %
				psRecord->objectType %
				psRecord->eqName %
				psRecord->separator %
				psRecord->varName %
				psRecord->handle %
				psRecord->stateTxt %
				psRecord->state %
				psRecord->valueTxt %
				psRecord->typeRecord %
				(psTime->tm_year + 1900) %
				(psTime->tm_mon + 1) %
				psTime->tm_mday %
				psTime->tm_hour %
				psTime->tm_min %
				psTime->tm_sec %
				psRecord->milliSeconds %
				prmOutputFile.m_argument %
				prmOutputFile.m_serverName %
				prmOutputFile.m_computerName %
				psRecord->originalTypeTxt %
				psRecord->finalTypeTxt %
				psRecord->typeRecordTxt %
				psRecord->familyRecordTxt %
				timestamp).str();
		}
		catch (std::exception&) {
			formattedRequest = (boost::format("<%1%>,<%2%>,<%3%>,<%4%>,<%5%>,<%6%>,<%7%>,<%8%>,<%9%>,<%10%>,<%11%>,<%12%>,<%13%>,<%14%>,<%15%>,<%16%>,<%17%>,<%18%>,<%19%>,<%20%>,<%21%>,<%22%>,<%23%>,<%24%>,<%25%>,<%26%>") %
				pszTable %
				formattedDate %
				psRecord->objectType %
				psRecord->eqName %
				psRecord->separator %
				psRecord->varName %
				psRecord->handle %
				psRecord->stateTxt %
				psRecord->state %
				psRecord->valueTxt %
				psRecord->typeRecord %
				(psTime->tm_year + 1900) %
				(psTime->tm_mon + 1) %
				psTime->tm_mday %
				psTime->tm_hour %
				psTime->tm_min %
				psTime->tm_sec %
				psRecord->milliSeconds %
				prmOutputFile.m_argument %
				prmOutputFile.m_serverName %
				prmOutputFile.m_computerName %
				psRecord->originalTypeTxt %
				psRecord->finalTypeTxt %
				psRecord->typeRecordTxt %
				psRecord->familyRecordTxt %
				timestamp).str();
			error = true;
		}
		*/
	return formattedRequest;
}

Exception::Exception(const std::string &e)
	:std::runtime_error(std::string("WebHDFS client error: ") + e)
{
}

std::string details::OptionsBase::toQueryString() const
{
	std::string query;
	for (const auto &item : m_options)
	{
		query.append(item.first);
		query.append(item.second);
	}
	return query;
}



inline void checkCurl(CURLcode code)
{
	if (code != CURLE_OK)
	{
		const char *errInfo = curl_easy_strerror(code);
		throw Exception(errInfo ? errInfo : "Unknown");
	}
}

std::shared_ptr<CURL> createCurlEasyHandle()
{
	static std::once_flag curlInitFlag;

	call_once(curlInitFlag, []
	{
		if (curl_global_init(CURL_GLOBAL_ALL) != 0)
		{
			throw Exception("libcurl init failed");
		}
	});

	auto curlHandle = std::shared_ptr<CURL>(curl_easy_init(), curl_easy_cleanup);

	if (curlHandle.get() == nullptr)
	{
		throw Exception("libcurl easy object creation failed");
	}
	return curlHandle;
}

class Client::UrlBuilder
{
public:
	UrlBuilder(const std::string host, int port, const std::string &userName)
		: m_prefix(clientOptions.m_sHttpPrefix + host + ":" + std::to_string(port) + clientOptions.m_sHdfsRootDir)
		, m_userName(userName)
	{
	}

	std::string makeUrl(const std::string &remotePath, const std::string &operation)
	{
		std::stringstream oss;
		oss << m_prefix << urlEncode(remotePath);
		oss << "?";
		if (!m_userName.empty())
		{
			oss << "user.name=" << m_userName << "&";
		}
		oss << "op=" << operation;
		return oss.str();
	}

	std::string makeUrl(const std::string &remotePath, const std::string &operation,
		const details::OptionsBase &opts)
	{
		return makeUrl(remotePath, operation) + opts.toQueryString();
	}

private:
	static std::string urlEncode(const std::string &value)
	{
		std::ostringstream escaped;
		escaped.fill('0');
		escaped << std::hex;
		for (const auto &c : value)
		{
			// Keep alphanumeric and other accepted characters intact
			if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || c == '/')
			{
				escaped << c;
			}
			else
			{
				escaped << '%' << std::setw(2) << static_cast<int>(static_cast<unsigned char>(c));
			}
		}
		return escaped.str();
	}

private:
	std::shared_ptr<CURL> m_curl; // curl for remote path escaping
	const std::string m_prefix;
	const std::string m_userName;
};

static int curlDebug_cb(CURL *hcurl, curl_infotype itype, char *msg, size_t len, void *ptr)
{
	return curlDebugCallback(hcurl, itype, msg, len);
}

static int curlDebugCallback(CURL *hcurl, curl_infotype itype, char *msg, size_t len)
{
	if (itype >= 3)
		return 0;

	std::string t(msg, len);
	while (t.size() > 0 && std::string("\n\r").find(t[t.size() - 1]) != std::string::npos)
		t.erase(t.size() - 1);



	AddLineToLogFile(LOG_DEBUG, _snprintf(achLogMsg, LEN_LOG_MSG, "==> <%d> : <%s>", itype, t.c_str()));
	return 0;
}

class Client::HttpClient
{
	std::shared_ptr<CURL> m_curlHanlde;
	CURL *m_curl;
	std::shared_ptr<curl_slist> m_activeHttpHeaders;

public:
	HttpClient()
		: m_curlHanlde(createCurlEasyHandle())
		, m_curl(m_curlHanlde.get())
		, m_activeHttpHeaders()
	{
		if (prmOutputFile.m_blnDoLog)
		{
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_VERBOSE, 1L));
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_DEBUGFUNCTION, &curlDebug_cb));
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_DEBUGDATA, &debugdata));
		}
		checkCurl(curl_easy_setopt(m_curl, CURLOPT_USERAGENT, "DevIO/libcurl-agent/7.45.0"));
		checkCurl(curl_easy_setopt(m_curl, CURLOPT_USERNAME, clientOptions.m_userName.c_str()));
		checkCurl(curl_easy_setopt(m_curl, CURLOPT_PASSWORD, clientOptions.m_kpassword.c_str()));

		//** SSH adds
		if (clientOptions.m_SSHStatus == 1)
		{
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_SSH_AUTH_TYPES, CURLSSH_AUTH_PUBLICKEY | CURLSSH_AUTH_PASSWORD));
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_SSH_PUBLIC_KEYFILE, clientOptions.m_PubKpath.c_str()));
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_SSH_PRIVATE_KEYFILE, clientOptions.m_PrvKpath.c_str()));
		}
		//** SSL - TLS adds
		if (clientOptions.m_SSlStatus == 1)
		{
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_USE_SSL, clientOptions.m_SSlStatus));
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_CAPATH, clientOptions.m_capath.c_str()));
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_SSL_VERIFYHOST, 0));
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_SSL_VERIFYPEER, 0));
		}
		//** KERBEROS adds
		if (clientOptions.m_KeyrberosStatus == 1)
		{
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_HTTPAUTH, CURLAUTH_GSSNEGOTIATE));
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_KRBLEVEL, "safe"));
		}

	}

	void setConnectTimeout(int seconds)
	{
		checkCurl(curl_easy_setopt(m_curl, CURLOPT_CONNECTTIMEOUT, seconds));
	}

	void setDataTranfserTimeout(int seconds)
	{
		checkCurl(curl_easy_setopt(m_curl, CURLOPT_TIMEOUT, seconds));
	}

	struct Reply
	{
		static const long RESPONSE_CODE_CLIENT_ERROR = -1L; // code to indicate client error
		long responseCode = 0L;
		std::string unexpectedResponseContent;				// for error or other unexpected reply
		std::string clientError;							// to put an error occured in callback
		std::string redirectUrl;
	};

	struct Request
	{
		enum class Type { GET, PUT, };

		Type type = Type::GET;
		std::string url;
		bool followRedirect = false;
		std::ostream *pDataSink = nullptr;
		std::istream *pDataSource = nullptr;
		long expectedResponseCode = 0L;
	};

	Reply make(const Request &req)
	{
		Reply reply;
		ReplyHandler replyHandler{ reply, req.expectedResponseCode, req.pDataSink, m_curl };
		checkCurl(curl_easy_setopt(m_curl, CURLOPT_URL, req.url.c_str()));
		checkCurl(curl_easy_setopt(m_curl, CURLOPT_FOLLOWLOCATION, req.followRedirect ? 1L : 0L));
		checkCurl(curl_easy_setopt(m_curl, CURLOPT_CUSTOMREQUEST, NULL));
		checkCurl(curl_easy_setopt(m_curl, CURLOPT_UPLOAD, 1L));

		if (req.pDataSource == nullptr)
		{
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_INFILESIZE, 0));
			setHttpHeaders({ "Expect:", "Transfer-Encoding:" });
		}
		else
		{
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_INFILESIZE, -1));
			setHttpHeaders({ "Expect:", "Transfer-Encoding: chunked" });
		}

		checkCurl(curl_easy_setopt(m_curl, CURLOPT_WRITEFUNCTION, ReplyHandler::writeCallback));
		checkCurl(curl_easy_setopt(m_curl, CURLOPT_WRITEDATA, &replyHandler));

		if (req.pDataSource != nullptr)
		{
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_READFUNCTION, streamReadCallback));
			checkCurl(curl_easy_setopt(m_curl, CURLOPT_READDATA, req.pDataSource));
		}

		auto curlCode = curl_easy_perform(m_curl);


		if (curlCode != CURLE_OK)
		{
			// special errors handling to catch errors in client callbacks, indicated by
			if (reply.responseCode == Reply::RESPONSE_CODE_CLIENT_ERROR)
			{
				throw Exception(reply.clientError);
			}
			// main error handling
			else
			{
				checkCurl(curlCode);
			}
		}

		checkCurl(curl_easy_getinfo(m_curl, CURLINFO_RESPONSE_CODE, &reply.responseCode));
		if (!req.followRedirect)
		{
			const char *redirectUrl;
			checkCurl(curl_easy_getinfo(m_curl, CURLINFO_REDIRECT_URL, &redirectUrl));
			if (redirectUrl)
			{
				reply.redirectUrl = redirectUrl;
			}
		}

		// check remote error
		if (reply.responseCode != req.expectedResponseCode)
		{
			std::stringstream err;
			err << "unexpected server response code: " << reply.responseCode;
			if (!reply.unexpectedResponseContent.empty())
			{
				err << " (" << reply.unexpectedResponseContent << ")";
			}
			throw Exception(err.str());

		}
		return reply;
	}//reply


private:
	void setHttpHeaders(const std::vector<std::string> &headers = std::vector<std::string>())
	{
		// reset headers to default ones
		checkCurl(curl_easy_setopt(m_curl, CURLOPT_HTTPHEADER, nullptr));

		curl_slist *headersRaw = NULL;
		for (const auto &header : headers)
		{
			headersRaw = curl_slist_append(headersRaw, header.c_str());
			if (headersRaw == nullptr)
			{
				throw Exception("libcurl request headers setup failed");
			}
		}
		m_activeHttpHeaders.reset(headersRaw, curl_slist_free_all);
		checkCurl(curl_easy_setopt(m_curl, CURLOPT_HTTPHEADER, m_activeHttpHeaders.get()));
	}

	static size_t streamReadCallback(char *buffer, size_t size, size_t nitems, void *userdata)
	{
		auto pIStream = static_cast<std::istream *>(userdata);
		const auto dataSize = size * nitems;
		pIStream->read(buffer, dataSize);
		return pIStream->gcount();
	}

	struct ReplyHandler
	{
		Reply &reply;
		const long expectedResponseCodes;
		std::ostream *pDataSink;
		CURL *curl;

		static size_t writeCallback(char *buffer, size_t size, size_t nitems, void *userData)
		{
			auto self = static_cast<ReplyHandler *>(userData);
			auto &reply = self->reply;
			auto pDataSink = self->pDataSink;
			const auto dataSize = size * nitems;

			if (reply.responseCode == 0 &&
				curl_easy_getinfo(self->curl, CURLINFO_RESPONSE_CODE, &reply.responseCode) !=
				CURLE_OK)
			{
				reply.responseCode = Reply::RESPONSE_CODE_CLIENT_ERROR;
				reply.clientError = "libcurl getinfo failed";
				return 0;
			}

			if (self->expectedResponseCodes != reply.responseCode)
			{
				reply.unexpectedResponseContent.append(buffer, dataSize);
			}
			else if (pDataSink != nullptr)
			{
				pDataSink->write(buffer, dataSize);
				if (!pDataSink->good())
				{
					return 0;
				}
			}
			return dataSize;
		}
	};
};

Client::Client(const std::string &host, int port, const ClientOptions &opts)
	: m_urlBuilder(new UrlBuilder(host, port, opts.m_userName))
	, m_httpClient(new HttpClient)

{
	if (opts.m_connectionTimeout > 0)
	{
		m_httpClient->setConnectTimeout(opts.m_connectionTimeout);
	}

	if (opts.m_dataTransferTimeout > 0)
	{
		m_httpClient->setDataTranfserTimeout(opts.m_dataTransferTimeout);
	}
}

Client::Client(const std::string &host, const ClientOptions &opts)
	: Client(host, clientOptions.m_sPort, opts)
{
}

Client::~Client() = default;

void Client::writeFile(std::istream &dataSource, const std::string &remotePath, const WriteOptions &opts)
{
	using Request = HttpClient::Request;
	// étape 1. Get dataNodeUrl.
	Request req1;
	req1.type = Request::Type::PUT;
	req1.url = m_urlBuilder->makeUrl(remotePath, "CREATE", opts);
	req1.expectedResponseCode = 307L;// code 307 pour fichier créé et redirection ok

	if (prmOutputFile.m_blnDoLog)
		AddLineToLogFile(LOG_DEBUG, _snprintf(achLogMsg, LEN_LOG_MSG, "Send request #1 <%s>", req1.url.c_str()));

	auto reply = m_httpClient->make(req1);

	if (reply.redirectUrl.empty())
	{
		throw Exception("protocol error: no redirection to data node");
	}

	// étape 2. Put data
	Request req2;
	req2.type = Request::Type::PUT;
	req2.url = reply.redirectUrl;

	if (prmOutputFile.m_blnDoLog)
		AddLineToLogFile(LOG_DEBUG, _snprintf(achLogMsg, LEN_LOG_MSG, "Send request #2 <%s>", req2.url.c_str()));

	req2.pDataSource = &dataSource;
	req2.expectedResponseCode = 201L;// code 201 transfert vers le fichier OK
	m_httpClient->make(req2);
}

std::string GetTimeText(time_t ulTime, int mode)
{
	std::ostringstream oss;
	struct tm* psTime = localtime(&ulTime);

	if (!psTime)
		return "";
	switch (mode) {
	case 0:
		oss << psTime->tm_year + 1900 << "-"
			<< std::setw(2) << std::setfill('0') << psTime->tm_mon + 1 << "-" << std::setw(2) << std::setfill('0') << psTime->tm_mday << " "
			<< std::setw(2) << std::setfill('0') << psTime->tm_hour << ":" << std::setw(2) << std::setfill('0') << psTime->tm_min << ":"
			<< std::setw(2) << std::setfill('0') << psTime->tm_sec;// << "-" << setw(3) << setfill('0') << st.wMilliseconds;
		break;
	case 1:
		oss << psTime->tm_year + 1900
			<< std::setw(2) << std::setfill('0') << psTime->tm_mon + 1 << std::setw(2) << std::setfill('0') << psTime->tm_mday
			<< std::setw(2) << std::setfill('0') << psTime->tm_hour << std::setw(2) << std::setfill('0') << psTime->tm_min
			<< std::setw(2) << std::setfill('0') << psTime->tm_sec;
		break;
	}

	return oss.str();
}

std::string fChangeTS(s_DEVIO_TIME sDevioTime)
{
	std::string NewTS;
	time_t time = sDevioTime.ulTimeT;
	time_t tms = sDevioTime.usMs;
	int tm = time * 1000 + tms;
	NewTS = std::to_string(tm);
	return NewTS;
}

bool appendToLogFile(char* cat, int len, OPTIONAL bool header = false)
{
	time_t ulTime = 0;
	time(&ulTime);
	struct tm *psTime = localtime(&ulTime);
	if (len)
	{
		if (!Cfg.g_logFile.is_open())
			return false;
		Cfg.g_logFile << GetTimeText(ulTime, 0) << " " << cat << " ";

		if (!header)
			Cfg.g_logFile << achLogMsg;
		else
			Cfg.g_logFile << LogHeader;

		Cfg.g_logFile << "\n";
		Cfg.g_logFile.flush();
		return true;
	}
	return false;
}

bool OpenOrCreateFile(IN const std::string& filePath, OUT std::fstream& file, int mode = std::fstream::in | std::fstream::out | std::fstream::app)
{
	if (filePath.length() == 0)
		return false;

	file.open(filePath.c_str(), mode);

	if (file.good() && file.is_open())
		Cfg.g_loglength = Cfg.g_nbloglines - 1;

	return true;

	return false;
}

bool AddLineToLogFile(char* cat, int len)
{
	if (!Cfg.g_logFile.is_open()) {
		std::stringstream oss;
		time_t	lTime = 0;
		time(&lTime);
		oss << Cfg.g_PathLogDirectory << "\\log\\" << NAME_ARCHIVE << GetTimeText(lTime, 1) << ".log";
		Cfg.g_PathLogFile = oss.str();

		if (OpenOrCreateFile(Cfg.g_PathLogFile, Cfg.g_logFile)) {
			appendToLogFile(LOG_INFO, _snprintf(LogHeader, LEN_LOG_MSG, "Log File Created"), true);
		}
		else {
			return false;
		}
	}
	appendToLogFile(cat, len);
	Cfg.g_loglength--;

	if (Cfg.g_loglength <= 0) { Cfg.g_logFile.close(); }
	return true;
}

void makedir(std::string dir)
{
	if (dir.empty())
		return;

	std::string::size_type p = dir.rfind("\\");
	if (p != std::string::npos)
	{
		makedir(dir.substr(0, p));
	}
	mkdir(dir.c_str());
}

std::string ExpandPath(std::string input)
{
	std::string::size_type pos;
	while ((pos = input.find("%PATH_BIN%")) != std::string::npos)
	{
		input.replace(pos, 10, Cfg.g_PathBin);
	}
	while ((pos = input.find("%PATH_BASE%")) != std::string::npos)
	{
		input.replace(pos, 11, Cfg.g_PathDbBin);
	}

	if (input.length() > 1 && input[input.length() - 1] != '\\')
		input += "\\";

	makedir(input);
	return input;
}

bool ParseWebHdfsSection(const boost::property_tree::ptree& pt)
{
	bool XmlOk = true;
	BOOST_FOREACH(boost::property_tree::ptree::value_type const& v, pt)
	{

		if (v.first == "param") {
			std::string paramName = v.second.get<std::string>("name");
			std::string paramValue = v.second.get<std::string>("value");
			if (paramValue == "")
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file WebHdfs section: Incorrect value <%s>=<%s>", paramName.c_str(), paramValue.c_str()));
				return false;
			}
			else if (paramName == "Host")
				clientOptions.setHostName(paramValue);
			else if (paramName == "HdfsRootDir")
				clientOptions.setHdfsroot(paramValue);
			else if (paramName == "Node")
				clientOptions.setNodeName(paramValue);
			else if (paramName == "HttpPort")
			{
				int port = atoi(paramValue.c_str());
				if (port <= 0 || port > 65535)
				{
					AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file WebHdfs section: Incorrect value <%s>=<%s>", paramName.c_str(), paramValue.c_str()));
					return false;
				}
				clientOptions.setHttpPortNum(port);
			}
			else if (paramName == "HttpsPort")
			{
				int port = atoi(paramValue.c_str());
				if (port <= 0 || port > 65535)
				{
					AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file WebHdfs section: Incorrect value <%s>=<%s>", paramName.c_str(), paramValue.c_str()));
					return false;
				}
				clientOptions.setHttpsPortNum(port);
			}
			else if (paramName == "UserName")
				clientOptions.setUserName(paramValue);
			else if (paramName == "PassWord")
				clientOptions.setPassword(paramValue);
			else if (paramName == "SSL_CERT_PATH")
				clientOptions.setSSL_CERT_PATH(ExpandPath(paramValue));
			else if (paramName == "SSH_PUB_KEY")
				clientOptions.setSSH_PUB_KEY(ExpandPath(paramValue));
			else if (paramName == "SSH_PRV_KEY")
				clientOptions.setSSH_PRV_KEY(ExpandPath(paramValue));
			else
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file WebHdfs section : unexpected XML node <%s>", paramName.c_str()));
				return false;
			}
		}
	}
	return true;
}

bool ParseLocalSetupSection(const boost::property_tree::ptree& pt)
{
	bool XmlOk = true;
	BOOST_FOREACH(boost::property_tree::ptree::value_type const& v, pt)
	{

		if (v.first == "param")
		{
			std::string paramName = v.second.get<std::string>("name");
			std::string paramValue = v.second.get<std::string>("value");
			if (paramValue == "")
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file LocalSetup section: Incorrect value <%s>=<%s>", paramName.c_str(), paramValue.c_str()));
				return false;
			}
			else if (paramName == "FileSpoolDirectory")
				prmOutputFile.m_sFileSpoolDirectory = ExpandPath(paramValue);
			else if (paramName == "FileOutputFormat")
				prmOutputFile.m_sFileOutputFormat = paramValue;
			else if (paramName == "FileRootName")
			{
				prmOutputFile.m_sCsvBaseFileName = paramValue;
				prmOutputFile.prepareNameFormat();
			}
			else if (paramName == "FolderNameSeparator")
			{
				if (paramValue.length() != 1)
				{
					AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file LocalSetup section: Incorrect value <%s>=<%s>", paramName.c_str(), paramValue.c_str()));
					return false;
				}
				prmOutputFile.m_sFolderSep = paramValue;
			}
			else if (paramName == "PollingTime")
				prmOutputFile.m_nFtimeOut = atoi(paramValue.c_str());
			else if (paramName == "FileSentDirectory")
				prmOutputFile.m_sFileSentDirectory = ExpandPath(paramValue);
			else if (paramName == "keepSentFiles")
				prmOutputFile.m_blnkeepSentFiles = paramValue == "true";
			else if (paramName == "NbLogLines")
			{
				int nbloglines = atoi(paramValue.c_str());
				if (nbloglines <= 0)
				{
					AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file WebHdfs section: Incorrect value <%s>=<%s>", paramName.c_str(), paramValue.c_str()));
					return false;
				}
				else if (nbloglines <= 1000)
				{
					AddLineToLogFile(LOG_WARN, _snprintf(achLogMsg, LEN_LOG_MSG, "Performance warning: small number of lines in debug log files (<%s>=<%s>)", paramName.c_str(), paramValue.c_str()));
				}
				Cfg.g_nbloglines = nbloglines;
			}

			else if (paramName == "DebugLog")
				prmOutputFile.m_blnDoLog = paramValue == "true";
			else
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file LocalSetup section: unexpected XML node <%s>", paramName.c_str()));
				return false;
			}
		}
	}
	return true;
}

bool ParseFilesOptionsSection(const boost::property_tree::ptree& pt)
{
	bool XmlOk = true;
	BOOST_FOREACH(boost::property_tree::ptree::value_type const& v, pt)
	{
		if (v.first == "param")
		{
			std::string paramName = v.second.get<std::string>("name");
			std::string paramValue = v.second.get<std::string>("value");
			if (paramValue == "")
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file FilesOptions section: Incorrect value <%s>=<%s>", paramName.c_str(), paramValue.c_str()));
				return false;
			}
			else if (paramName == "NewSep")
				prmOutputFile.m_sNewSep = paramValue;
			else if (paramName == "MilliSecSep")
			{
				prmOutputFile.m_sMilliSecSep = paramValue;
				if (!prmOutputFile.prepareDateFormat())
				{
					AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file FilesOptions section: Incorrect value <%s>=<%s>", paramName.c_str(), paramValue.c_str()));
					return false;
				}
			}
			else if (paramName == "FormatTimeStamp")
			{
				prmOutputFile.m_sFormatTimeStamp = paramValue;
				if (!prmOutputFile.prepareDateFormat())
				{
					AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file FilesOptions section: Incorrect value <%s>=<%s>", paramName.c_str(), paramValue.c_str()));
					return false;
				}
			}
			else if (paramName == "OutputFilesNbLines")
			{
				int nCSVnbLines = atoi(paramValue.c_str());
				if (nCSVnbLines <= 0)
				{
					AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file WebHdfs section: Incorrect value <%s>=<%s>", paramName.c_str(), paramValue.c_str()));
					return false;
				}
				else if (nCSVnbLines <= 100)
				{
					AddLineToLogFile(LOG_WARN, _snprintf(achLogMsg, LEN_LOG_MSG, "Performance warning: small number of lines in csv files (<%s>=<%s>)", paramName.c_str(), paramValue.c_str()));
				}
				prmOutputFile.m_nCSVnbLines = nCSVnbLines;
			}
			else if (paramName == "HeaderFormatDevio")
				prmOutputFile.m_sDevioHeader = paramValue;
			else if (paramName == "DataFormatDevio")
			{
				prmOutputFile.m_sDevioData = paramValue;
				if (!prmOutputFile.prepareDataFormat())
				{
					AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file FilesOptions section: Incorrect value <%s>=<%s>", paramName.c_str(), paramValue.c_str()));
					return false;
				}
			}
			else if (paramName == "Argument")
				prmOutputFile.m_argument = paramValue;
			else if (paramName == "EquipmentsAllowed")
			{
				if (!prmOutputFile.equipmentList(paramValue, true))
				{
					AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file FilesOptions section: Incorrect value <%s>=<%s>", paramName.c_str(), paramValue.c_str()));
					return false;
				}
			}
			else if (paramName == "EquipmentsDenied")
			{
				if (!prmOutputFile.equipmentList(paramValue, false))
				{
					AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file FilesOptions section: Incorrect value <%s>=<%s>", paramName.c_str(), paramValue.c_str()));
					return false;
				}
			}
			else
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file FilesOptions section: unexpected XML node <%s>", paramName.c_str()));
				return false;
			}
		}
	}
	return true;
}

bool ParseWebHdfsOptionsSection(const boost::property_tree::ptree& pt)
{

	bool XmlOk = true;
	BOOST_FOREACH(boost::property_tree::ptree::value_type const& v, pt)
	{

		if (v.first == "param") {
			std::string paramName = v.second.get<std::string>("name");
			std::string paramValue = v.second.get<std::string>("value");
			if (paramValue == "") {
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file WebHdfsOptions section: Incorrect value <%s>=<%s>", paramName.c_str(), paramValue.c_str()));
				return false;
			}
			else if (paramName == "setOverwrite")
				writeOptions.setOverwrite(atoi(paramValue.c_str()) ? true : false);
			else if (paramName == "setBlockSize")
				writeOptions.setBlockSize(atoi(paramValue.c_str()));
			else if (paramName == "setReplication")
				writeOptions.setReplication(atoi(paramValue.c_str()));
			else if (paramName == "setPermission")
				writeOptions.setPermission(atoi(paramValue.c_str()));
			else if (paramName == "setBufferSize")
				writeOptions.setBufferSize(atoi(paramValue.c_str()));
			else if (paramName == "setConnectTimeout")
				clientOptions.setConnectTimeout(atoi(paramValue.c_str()));
			else if (paramName == "setDataTransferTimeout")
				clientOptions.setDataTransferTimeout(atoi(paramValue.c_str()));
			else if (paramName == "KerberosAuth")
				clientOptions.setKeyberos(atoi(paramValue.c_str()));
			else if (paramName == "TLS-SSL")
				clientOptions.setSSLsecu(atoi(paramValue.c_str()));
			else if (paramName == "SSH_LOGIN")
				clientOptions.setSSHsecu(atoi(paramValue.c_str()));
			else
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file WebHdfsOptions section: unexpected XML node <%s>", paramName.c_str()));
				return false;
			}
		}
	}
	return true;
}

bool ParseConfigFile(const std::string &pathXmlFile)
{
	try {
		boost::property_tree::ptree pt;
		boost::property_tree::read_xml(pathXmlFile, pt);

		std::string hdfsLog = pt.get("DevioArchivesHDFS.<xmlattr>.HDFSLog", "ERROR");
		BOOST_FOREACH(boost::property_tree::ptree::value_type const& v, pt.get_child("DevIOArchivesHDFS"))
		{
			if (v.first == "WebHdfs")
			{
				if (!ParseWebHdfsSection(v.second))
					return false;
			}
			else if (v.first == "LocalSetup")
			{
				if (!ParseLocalSetupSection(v.second))
					return false;
			}
			else if (v.first == "FilesOptions")
			{
				if (!ParseFilesOptionsSection(v.second))
					return false;
			}
			else if (v.first == "WebHdfsOptions")
			{
				if (!ParseWebHdfsOptionsSection(v.second))
					return false;
				if (clientOptions.m_SSlStatus == 0) {
					clientOptions.setPortNum(clientOptions.m_nPort);
					clientOptions.m_sHttpPrefix = "http://";
				}
				else {
					clientOptions.setPortNum(clientOptions.m_nSPort);
					clientOptions.m_sHttpPrefix = "https://";
				}
			}
			else if (v.first == "<xmlcomment>" || v.first == "<xmlattr>")
				;
			else
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse DevioArchivesHDFS.xml file: unexpected XML node <%s>", v.first.c_str()));
				return false;
			}
		}
	}
	catch (std::exception& e)
	{
		DevIOLogMsg("DevIOArchivesHDFS.ParseConfigFile", "Failed to parse DevioArchivesHDFS.xml file: Unexpected error <%s>", e.what());
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse DevioArchivesHDFS.xml file: Unexpected error <%s>", e.what()));
		return false;
	}

	return true;
}

extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBOpen(PSZ pszDevIOPathFileBin, PSZ pszDevIOPathFileDvo, PSZ pcArguments)
{
	// Sleep(30000);

	prmOutputFile.m_allowedSet = false;
	prmOutputFile.m_sNewSep = ",";
	prmOutputFile.m_sMilliSecSep = ".";
	prmOutputFile.m_sDevioData = "FormattedDate|EquipmentName|VariableName|Handle|Value|StatusNumber|Type|RecordType";
	prmOutputFile.m_sCsvBaseFileName = "DevIOData-{Timestamp}";
	prmOutputFile.m_sFormatTimeStamp = "~";
	prmOutputFile.prepareDataFormat();
	prmOutputFile.prepareDateFormat();
	prmOutputFile.prepareNameFormat();

	// On attend "servername computername" (cf DevIOArchiveStart)
	std::string args(pcArguments);
	if (!args.empty())
	{
		size_t pos = args.find(' ');
		prmOutputFile.m_serverName = args.substr(0, pos);
		prmOutputFile.m_computerName = args.substr(pos + 1);
	}

	USHORT		usError = DEVIO_OK;
	time_t	lTime = 0;
	std::stringstream oss;

	time(&lTime);
	Cfg.g_PathBin = pszDevIOPathFileBin;
	Cfg.g_PathDbBin = pszDevIOPathFileDvo;

	size_t found = Cfg.g_PathBin.rfind('\\');
	if (found == Cfg.g_PathBin.length() - 1)
	{
		Cfg.g_PathBin.erase(found);
		found = Cfg.g_PathBin.rfind('\\');
	}

	if (found == std::string::npos)
		return DEVIO_NO_OK;
	Cfg.g_PathLogDirectory = Cfg.g_PathBin.substr(0, found);
	Cfg.g_nbloglines = 5;// config xml pas encore lue
	oss.str("");
	oss << Cfg.g_PathBin << "\\" << NAME_ARCHIVE << ".xml";
	Cfg.g_PathXMLFile = oss.str();

	if (!ParseConfigFile(Cfg.g_PathXMLFile))
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Read Parameters from <%s> Error", Cfg.g_PathXMLFile.c_str()));
		return DEVIO_NO_OK;
	}
	else
	{
		AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Configuration file loaded <%s> ", Cfg.g_PathXMLFile.c_str()));


		Cfg.g_loglength = Cfg.g_nbloglines;
		found = Cfg.g_PathDbBin.rfind('\\');
		if (found == Cfg.g_PathDbBin.length() - 1)
		{
			Cfg.g_PathDbBin.erase(found);
		}

		g_HdfsManager.startExecutionThread();
	}

	return usError;
}

extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBClose(VOID)
{
	AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Closing. Waiting for %zu records to complete", g_HdfsManager.eventQueueSize()));
	g_HdfsManager.stopExecutionThread();

	g_HdfsManager.flushFiles();

	USHORT		usError = DEVIO_OK;
	Cfg.g_bclose = TRUE;
	return usError;
}


VOID DevIOValue2TextHDFS(std::string& valueTxt, USHORT usObjectType, _DEVIO_VALUE& sValue)
{
	std::ostringstream oss;

	if ((usObjectType & DEVIO_DATA_TYPE_2_DOUBLE) != 0 && usObjectType != DEVIO_UNSIGNIFIANT)
	{
		// il s'agit d'une E/S soumise à une formule => le résultat est forcé au
		// format DOUBLE
		oss << std::setprecision(20) << sValue.d;
	}
	else
	{
		switch (usObjectType)
		{
		case DEVIO_SERVER:
			oss << "Server";
			break;
		case DEVIO_CHANNEL_INTERFACE:
			oss << "ChannelInterface";
			break;
		case DEVIO_CHANNEL_PARAMETERS:
			oss << "ChannelParameters";
			break;
		case DEVIO_BOARD:
			oss << sValue.us;
			break;
		case DEVIO_CHANNEL:
			oss << sValue.us;
			break;
		case DEVIO_EQUIPMENT_INTERFACE:
			oss << sValue.us;
			break;
		case DEVIO_EQUIPMENT:
			oss << sValue.us;
			break;

		case DEVIO_BLOC:
			oss << sValue.us;
			break;
		case DEVIO_DATA_BOOL:
			oss << (USHORT)sValue.b;
			break;
		case DEVIO_DATA_BYTE:
			oss << (USHORT)sValue.by;
			break;
		case DEVIO_DATA_UCHAR:
			oss << (USHORT)sValue.c;
			break;
		case DEVIO_DATA_CHAR:
			oss << sValue.c;
			break;
		case DEVIO_DATA_USHORT:
			oss << sValue.us;
			break;
		case DEVIO_DATA_SHORT:
			oss << sValue.s;
			break;
		case DEVIO_DATA_UINT:
			oss << sValue.ui;
			break;
		case DEVIO_DATA_INT:
			oss << sValue.i;
			break;
		case DEVIO_DATA_ULONG:
			oss << sValue.ul;
			break;
		case DEVIO_DATA_LONG:
			oss << sValue.l;
			break;
		case DEVIO_DATA_FLOAT:
			oss << std::setprecision(20) << sValue.f;
			break;
		case DEVIO_DATA_DOUBLE:
			oss << std::setprecision(20) << sValue.d;
			break;
		case DEVIO_DATA_DAY_TIME:
			oss << "DayTime";
			break;
		case DEVIO_DATA_STRUCTURE:
			oss << "structure <" << sValue.sBuffer.usLengthMax << "><" << sValue.sBuffer.usLength << ">	";

			for (USHORT usCmp = 0; usCmp < sValue.sBuffer.usLength; usCmp++)
			{
				oss << "<" << std::hex << std::setfill('0') << std::setw(2) << ((PBYTE)(sValue.sBuffer.pvData))[usCmp] << ">";
			}
			break;
		case DEVIO_DATA_ARRAY:
			if ((sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE) ||
				(sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR) ||
				(sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR))
			{
				oss << std::setw(sValue.sBuffer.usLength) << (char*)sValue.sBuffer.pvData;
			}
			else
			{
				oss << "ARRAY <" << sValue.sBuffer.usLengthMax << "><" << sValue.sBuffer.usLength << ">";

				for (USHORT usCmp = 0; usCmp < sValue.sBuffer.usLength; usCmp++)
					oss << "<" << std::hex << std::setfill('0') << std::setw(2) << ((PBYTE)(sValue.sBuffer.pvData))[usCmp] << ">";
			}
			break;
		case DEVIO_DATA_STRING:
		{
			PUSHORT pusString = (PUSHORT)sValue.sBuffer.pvData;
			for (USHORT usCmp = 0; usCmp < sValue.sBuffer.usLength / 2; usCmp++)
			{
				oss << (CHAR)pusString[usCmp];
			}
		}
		break;

		case DEVIO_DATA_COUNTER:
			oss << "Counter";
			break;

		case DEVIO_DATA_CHRONOMETER:
			oss << "Chronometer";
			break;
		case DEVIO_DATA_HISTORICAL:
			oss << "Historical";
			break;
		case DEVIO_DATA_HISTORICALS_RECORDS:
			//sprintf(pszValeur,"?HistoricalRecords");
			// lorsque le type de donnee issu d'un historique n'est pas connu,
			// on se permet de recuperer la valeur passee sous forme de double
			oss << sValue.d;
			break;
		case DEVIO_DATA_FILE:
			oss << "File";
			break;
		case DEVIO_DATA_PHYSICAL:
			oss << sValue.d;
			break;
		case DEVIO_DATA_LOGICAL:
		case DEVIO_DATA_ALARM:
			oss << (USHORT)sValue.b;
			break;
		default:
			oss << "<?ObjectType:" << usObjectType << ">";
			break;
		}
	}

	valueTxt = oss.str();
}


extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBRecord(_DEVIO_HISTORICAL_ATTRIBUTS sHistorical,
	_DEVIO_TIME sDevioTime, ULONG ulHandle, PSZ pszName,
	PSZ pszDescription, _DEVIO_VALUE sValue, USHORT	usState, USHORT usType, PSZ pszOthersParameters, USHORT usTypeRecord)
{
	HDFS_ARCHIVE_RECORD		sArchiveRecord;

	// formatage de l'heure
	time_t devioTime = sDevioTime.ulTimeT;
	struct tm* psTime = gmtime(&devioTime);
	if (!psTime)
	{
		time_t now;
		time(&now);
		psTime = gmtime(&now);
	}


	sArchiveRecord.eqName = pszName;
	std::string::size_type p = sArchiveRecord.eqName.find('.');
	if (p == std::string::npos)
	{
		p = sArchiveRecord.eqName.find(':');
		if (p != std::string::npos)
		{
			sArchiveRecord.separator = ':';
			sArchiveRecord.varName = sArchiveRecord.eqName.substr(p + 1);
			sArchiveRecord.eqName.erase(p);
			p = sArchiveRecord.varName.find(':');
			if (p != std::string::npos)
				sArchiveRecord.varName.erase(0, p + 1);
		}
	}
	else
	{
		sArchiveRecord.separator = '.';
		sArchiveRecord.varName = sArchiveRecord.eqName.substr(p + 1);
		sArchiveRecord.eqName.erase(p);
		p = sArchiveRecord.varName.find('.');
		if (p != std::string::npos)
			sArchiveRecord.varName.erase(0, p + 1);
	}

	if (sArchiveRecord.varName.empty())
		sArchiveRecord.varName = "_State";

	if (!prmOutputFile.allowed(sArchiveRecord.eqName))
		return DEVIO_OK;

	sArchiveRecord.milliSeconds = sDevioTime.usMs;

	sArchiveRecord.handle = ulHandle;

	sArchiveRecord.objectType = usType;
	sArchiveRecord.originalTypeTxt = DevIOObjectType2Text((e_DEVIO_Objects)(usType & ~DEVIO_DATA_TYPE_2_DOUBLE));
	sArchiveRecord.finalTypeTxt = DevIOObjectType2Text((e_DEVIO_Objects)(usType&DEVIO_DATA_TYPE_2_DOUBLE ? DEVIO_DATA_DOUBLE : usType));
	sArchiveRecord.typeRecordTxt = DevIORecordType2Text(usTypeRecord);
	sArchiveRecord.familyRecordTxt = DevIORecordFamily2Text(usTypeRecord);
	sArchiveRecord.stateTxt = DevIOStatus2Text((e_DEVIO_Status)usState);

	sArchiveRecord.state = usState;
	sArchiveRecord.typeRecord = usTypeRecord;
	sArchiveRecord.originalType = (usType & ~DEVIO_DATA_TYPE_2_DOUBLE);
	sArchiveRecord.finalType = (usType & DEVIO_DATA_TYPE_2_DOUBLE ? DEVIO_DATA_DOUBLE : usType);

	// valeur
	//JR modif
	DevIOValue2TextHDFS(sArchiveRecord.valueTxt, usType, sValue);

	PSZ pszTable = "HISTORY";
	if (pszDescription)
	{
		if (strcmp(pszDescription, "REAL_TIME") == 0)
			pszTable = pszDescription;
	}

	bool error = false;
	time_t timestamp = sDevioTime.ulTimeT * 1000ULL + sDevioTime.usMs;
	std::string fileName = prmOutputFile.FormatName(&sArchiveRecord, psTime, timestamp, pszTable);
	std::string dataRecord = prmOutputFile.FormatData(&sArchiveRecord, psTime, timestamp, pszTable);

	if (error == false)
		prmOutputFile.procDevioLine(dataRecord, fileName);
	else
	{
		AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Error formatting data : %s", dataRecord.c_str()));
	}

	return DEVIO_OK;

}

extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBRealTime(_DEVIO_TIME sDevioTime, ULONG ulHandle, PSZ pszName, PSZ pszDescription, _DEVIO_VALUE sValue,
	USHORT	usState, USHORT usType, PSZ pszOthersParameters)
{
	USHORT	usError = DEVIO_OK;
	return (usError);
}

std::string fcUtimeStamp()
{
	static std::string lastName;
	static int lastCount = 0;

	struct timeb t;
	ftime(&t);
	std::ostringstream oss;
	oss << t.time << std::setw(3) << std::setfill('0') << t.millitm;
	std::string name = oss.str();
	if (name == lastName)
	{
		lastCount += 1;
		name += "-" + std::to_string(lastCount);
	}
	else
	{
		lastName = name;
		lastCount = 0;
	}

	return name;
}

bool PrmOutputFile::prepareDateFormat()
{
	if (m_sFormatTimeStamp == "ISO")
	{
		m_dateFormat = "%1$04u-%2$02u-%3$02uT%4$02u:%5$02u:%6$02u" + prmOutputFile.m_sMilliSecSep + "%7$03uZ";
		m_dateFieldUsage = Year | Month | Day | Hours | Minutes | Seconds | Millisecs;
	}
	else if (m_sFormatTimeStamp == "UNIX")
	{
		m_dateFormat = "%8%";
		m_dateFieldUsage = Timestamp;
	}
	else
	{
		m_dateFormat = prmOutputFile.m_sFormatTimeStamp;
		try {
			boost::format fmter(m_dateFormat);
		}
		catch (std::exception& e)
		{
			AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Error on timestamp format : %s (%s)", m_dateFormat.c_str(), e.what()));
			return false;
		}
	}

	return true;
}

bool PrmOutputFile::prepareDataFormat()
{
	m_dataElements.clear();

	std::vector<std::string> tokens;
	std::string token, line = m_sDevioData;

	while (!line.empty())
	{
		std::string::size_type p = line.find('|');
		if (p == std::string::npos)
		{
			token = line;
			line = "";
		}
		else
		{
			token = line.substr(0, p);
			line.erase(0, p + 1);
		}
		tokens.push_back(token);
	}

	m_dataFieldUsage = 0;
	std::ostringstream oss;
	bool firstLoop = true;
	for (size_t i = 0; i < tokens.size(); ++i)
	{
		std::string name, format;
		std::string::size_type p = tokens[i].find('$');
		if (p == std::string::npos)
			name = tokens[i];
		else
		{
			name = tokens[i].substr(0, p);
			format = tokens[i].substr(p);
		}
		NameToPositionMap::const_iterator ii = nameToPositionMap.find(name);
		if (ii == nameToPositionMap.end())
		{
			// Config error
			return false;
		}

		if (!firstLoop)
			oss << m_sNewSep;

		oss << "%" << ii->second << format << "%";
		m_dataElements.push_back(std::make_pair(Field(1 << (ii->second - 1)), format));

		firstLoop = false;

		m_dataFieldUsage |= (1 << (ii->second - 1));
	}
	m_dataFormat = oss.str();
	try {
		boost::format fmter(m_dataFormat);
	}
	catch (std::exception& e)
	{
		AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Error on data format : %s (%s)", m_dataFormat.c_str(), e.what()));
		return false;
	}

	return true;
}


bool PrmOutputFile::prepareNameFormat()
{
	std::string result = m_sCsvBaseFileName;
	m_nameElements.clear();
	boost::regex e("\\{([^}]*)\\}");
	boost::cmatch what;
	result.begin(); // Pour verrouiller la chaine
	m_nameFieldUsage = 0;
	int i = 0;
	while (boost::regex_search(result.c_str(), what, e))
	{
		char *pt = 0;
		const char *a1 = what[0].first;
		const char *a2 = what[0].second;
		std::string fieldName(what[1].first, what[1].second);
		std::string fieldValue;
		NameToPositionMap::const_iterator ii;
		if (fieldName != "Timestamp" && (ii = nameToPositionMap.find(fieldName)) != nameToPositionMap.end())
		{
			fieldValue = "%" + std::to_string(++i) + "%";
			m_nameFieldUsage |= (1 << (ii->second - 1));
			m_nameElements.push_back(Field(1 << (ii->second - 1)));
		}
		else if (fieldName == "Timestamp")
		{
			fieldValue = "@TS@";
			m_nameFieldUsage |= Timestamp;
		}

		std::string tmp = std::string(result.c_str(), what[0].first);
		tmp += fieldValue;
		tmp += std::string(what[0].second);
		result = tmp;
		result.begin(); // Pour verrouiller la chaine
	}

	m_nameFormat = result;
	return true;
}

bool PrmOutputFile::equipmentList(std::string values, bool allowed)
{
	EquipmentList& list = allowed ? m_equipmentsAllowed : m_equipmentsDenied;
	if (allowed)
		m_allowedSet = true;

	while (!values.empty())
	{
		std::string value;
		std::string::size_type p = values.find(',');
		if (p != std::string::npos)
		{
			value = values.substr(0, p);
			values.erase(0, p + 1);
		}
		else
		{
			value = values;
			values = "";
		}

		while (value.length() > 0 && (p = std::string(" \t\r\n").find(value[0])) != std::string::npos) value.erase(0, 1);
		while (value.length() > 0 && (p = std::string(" \t\r\n").find(value[value.length() - 1])) != std::string::npos) value.erase(value.length() - 1);

		if (!value.empty())
			list.insert(value);
	}

	return true;
}

bool PrmOutputFile::allowed(const std::string& eqName) const
{
	return (m_allowedSet && m_equipmentsAllowed.find(eqName) != m_equipmentsAllowed.end()) || (!m_allowedSet && m_equipmentsDenied.find(eqName) == m_equipmentsDenied.end());
}


int PrmOutputFile::appendToDataBuff(std::string pLineData, const std::string& fileName, HdfsManager::OpenFileDescPtr buffer)
{
	//store received data in data buffer then write the file
	int fileCHK = DEVIO_NO_OK;
	if (buffer.get() == 0)
		return DEVIO_NO_OK;
	if (buffer->nbLines == 0)
	{
		//*** nouveau fichier			
		Cfg.g_nbfiles++;
		//		m_rawfileName = m_sCsvBaseFileName + "-" + fcUtimeStamp() + ".tmp";	
		buffer->fileName = fileName + ".tmp";
		std::string::size_type p;
		if ((p = buffer->fileName.find("@TS@")) != std::string::npos)
			buffer->fileName.replace(p, 4, fcUtimeStamp());
		m_sCSVFullName = m_sFileSpoolDirectory + buffer->fileName;
		buffer->file.open(m_sCSVFullName, std::ios::out);
		g_HdfsManager.setRealFileName(fileName, buffer->fileName);
	}

	if (buffer->nbLines <= m_nCSVnbLines)
	{
		buffer->file << pLineData + '\n';
		buffer->nbLines++;
	}

	if (m_nFlush == 1)
	{
		//*** Forcage ecriture par Timeout
		if (buffer->nbLines <= 10)
		{
			AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Polling Timeout reached"));
			m_nFlush = 0;
		}
		else
		{
			buffer->nbLines = m_nCSVnbLines;
		}
	}

	if (buffer->nbLines == m_nCSVnbLines)
	{
		//*** nombre de lignes max atteint 			
		return flush(buffer);
	}

	return fileCHK;
}

int PrmOutputFile::flush(HdfsManager::OpenFileDescPtr buffer)
{
	if (buffer.get() == 0)
		return DEVIO_NO_OK;

	if (buffer->nbLines == 0)
		return DEVIO_OK;

	int fileCHK = DEVIO_NO_OK;
	buffer->file.close();
	m_nFlush = 0;
	if (!buffer->file.is_open())
	{
		fileCHK = DEVIO_OK;

		//		g_HdfsManager.sendEvent(std::make_pair(buffer->fileName, buffer->fileName));
		std::string src = prmOutputFile.m_sFileSpoolDirectory + buffer->fileName,
			dest = src.substr(0, src.length() - 4) + "." + prmOutputFile.m_sFileOutputFormat;
		MoveFile(src.c_str(), dest.c_str());
	}
	else
	{
		fileCHK = DEVIO_NO_OK;
	}
	buffer->nbLines = 0;
	return fileCHK;
}

void PrmOutputFile::procDevioLine(const std::string& rawLineData, const std::string& fileName)
{
	g_HdfsManager.sendEvent(std::make_pair(fileName, rawLineData));
	return;
}

int SendToHdfsSY(const std::string& hdfsFilename, const std::string& RawFileName)
{
	int error = DEVIO_OK;
	std::ifstream sourceData(RawFileName, std::ios::in);
	if (!sourceData.is_open())
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Fail to open datasource <%s> ", RawFileName.c_str()));
		error = DEVIO_NO_OK;
	}

	Client client(clientOptions.m_sHostname, clientOptions);

	try
	{
		client.writeFile(sourceData, clientOptions.m_sNodename + hdfsFilename, writeOptions);
	}
	catch (const std::runtime_error &e)
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Write to cluster Fail <%s> ", e.what()));
		sourceData.close();
		error = DEVIO_NO_OK;
	}

	if (error == DEVIO_OK)
	{
		AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "<%s> Write file success ", hdfsFilename.c_str()));
		sourceData.close();
	}

	return  error;
}

USHORT HdfsManager::startExecutionThread()
{
	if (m_running)
		return DEVIO_ALREADY;

	m_threadHnd = DevIOCreateThread(0, 0, (LPTHREAD_START_ROUTINE)&HdfsManager::executionThread, this, 0, &m_threadId);
	m_running = true;

	return 0;
}

void HdfsManager::stopExecutionThread()
{
	if (!m_running || m_stopping)
		return;

	m_stopping = true;
	WaitForSingleObject(m_threadHnd, INFINITE);

	m_running = false;
	m_stopping = false;
}

DWORD HdfsManager::executionThread()
{
	std::string sfullPath = prmOutputFile.m_sFileSpoolDirectory + "*.tmp";
	WIN32_FIND_DATA findData;
	HANDLE dirSearch = FindFirstFile(sfullPath.c_str(), &findData);
	while (dirSearch != INVALID_HANDLE_VALUE)
	{
		std::string src = prmOutputFile.m_sFileSpoolDirectory + findData.cFileName,
			dest = src.substr(0, src.length() - 4) + "." + prmOutputFile.m_sFileOutputFormat;
		MoveFile(src.c_str(), dest.c_str());

		if (!FindNextFile(dirSearch, &findData))
		{
			FindClose(dirSearch);
			dirSearch = INVALID_HANDLE_VALUE;
		}
	}
	DWORD wait = 0;
	int count = 0;
	while (!m_stopping || m_eventQueue.size() != 0)
	{
		DWORD ret = WaitForSingleObject(m_eventSemaphore, wait);
		if (ret == WAIT_OBJECT_0)
		{
			EventType ev;
			{
				HdfsScopedLock sl(m_eventMutex);

				ev = m_eventQueue.front();
				m_eventQueue.pop();
			}

			const char ccNewSep = *prmOutputFile.m_sNewSep.c_str();
			const char ccFmtHsep = '|';

			HdfsManager::OpenFileDescPtr buffer = g_HdfsManager.getBuffer(ev.first);

			if (buffer->nbLines == 0)
			{
				std::string header = prmOutputFile.m_sDevioHeader.empty() ? prmOutputFile.m_sDevioData : prmOutputFile.m_sDevioHeader;
				std::replace(header.begin(), header.end(), ccFmtHsep, ccNewSep);
				prmOutputFile.appendToDataBuff(header, ev.first, buffer);
			}

#define _SECOND ((ULONGLONG) 10000000)

			prmOutputFile.appendToDataBuff(ev.second, ev.first, buffer);
			GetSystemTimeAsFileTime(&buffer->lastAccess);

			if (!buffer->file.is_open())
			{
				g_HdfsManager.clean(ev.first);

				if (dirSearch != INVALID_HANDLE_VALUE)
				{
					// Recommencer un scan
					FindClose(dirSearch);
					dirSearch = INVALID_HANDLE_VALUE;
					wait = 0;
				}
			}
			else if (++count < 1000)
				continue;
			else
				count = 0;
		}

		if (m_stopping)
			continue;

		if (dirSearch == INVALID_HANDLE_VALUE)
		{
			sfullPath = prmOutputFile.m_sFileSpoolDirectory + "*." + prmOutputFile.m_sFileOutputFormat;
			dirSearch = FindFirstFile(sfullPath.c_str(), &findData);
			wait = 1000;
		}
		else if (!FindNextFile(dirSearch, &findData))
		{
			FindClose(dirSearch);
			dirSearch = INVALID_HANDLE_VALUE;
			wait = 1000;
		}

		if (dirSearch != INVALID_HANDLE_VALUE)
		{
			std::string dest = findData.cFileName,
				src = prmOutputFile.m_sFileSpoolDirectory + dest,
				saved = prmOutputFile.m_sFileSentDirectory + dest;

			std::replace(dest.begin(), dest.end(), prmOutputFile.m_sFolderSep[0], '/'); // A venir: gestion des sous répertoires et noms variables

			if (SendToHdfsSY("/" + dest + "/", src) == DEVIO_OK)
			{
				if (!prmOutputFile.m_blnkeepSentFiles)
					DeleteFile(src.c_str());
				else
					MoveFile(src.c_str(), saved.c_str());
				wait = 0;
			}
			else
			{
				FindClose(dirSearch);
				dirSearch = INVALID_HANDLE_VALUE;
				wait = 1000;
			}
		}

		if (dirSearch == INVALID_HANDLE_VALUE)
		{
			static ULONGLONG lastScan = 0ULL;
			FILETIME now;
			GetSystemTimeAsFileTime(&now);

			ULONGLONG nowUL = (((ULONGLONG)now.dwHighDateTime) << 32) + now.dwLowDateTime;

			if ((nowUL - lastScan) < _SECOND)
				continue;

			lastScan = nowUL;
			FileMap::iterator ii = m_fileMap.begin();
			while (ii != m_fileMap.end())
			{
				ULONGLONG fileDateUL = (((ULONGLONG)ii->second->lastAccess.dwHighDateTime) << 32) + ii->second->lastAccess.dwLowDateTime;

				if ((nowUL - fileDateUL) < prmOutputFile.m_nFtimeOut*_SECOND)
				{
					++ii;
					continue;
				}

				OpenFileDescPtr buffer = (ii++)->second;
				prmOutputFile.flush(buffer);
				if (!buffer->file.is_open())
					clean(buffer->fileName);
			}
		}
	}

	return 0;
}

DWORD HdfsManager::executionThread(LPVOID parameter)
{
	return static_cast<HdfsManager*>(parameter)->executionThread();
}

void HdfsManager::sendEvent(const EventType& e)
{
	HdfsScopedLock sl(m_eventMutex);
	m_eventQueue.push(e);
	ReleaseSemaphore(m_eventSemaphore, 1, 0);
}

HdfsManager::OpenFileDescPtr HdfsManager::getBuffer(const std::string& fileName)
{
	OpenFileDescPtr& r = m_fileMap[fileName];
	if (r.get() == 0)
		r.reset(new OpenFileDesc);
	return r;
}

void HdfsManager::setRealFileName(const std::string& fileName, const std::string& realFileName)
{
	m_realFileMap[realFileName] = fileName;
}

HdfsManager::OpenFileDescPtr HdfsManager::getRealFileBuffer(const std::string& fileName)
{
	RealFileMap::iterator ii = m_realFileMap.find(fileName);
	if (ii == m_realFileMap.end())
		return OpenFileDescPtr();
	return m_fileMap[ii->second];
}

void HdfsManager::clean(const std::string& fileName)
{
	RealFileMap::iterator ii = m_realFileMap.find(fileName);
	if (ii != m_realFileMap.end())
	{
		m_fileMap.erase(ii->second);
		m_realFileMap.erase(ii);
	}
	else
	{
		FileMap::iterator i2 = m_fileMap.find(fileName);
		if (i2 != m_fileMap.end())
		{
			m_realFileMap.erase(i2->second->fileName);
			m_fileMap.erase(i2);
		}
	}
}
