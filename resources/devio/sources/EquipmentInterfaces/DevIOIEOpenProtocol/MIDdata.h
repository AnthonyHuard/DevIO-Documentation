//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _IEOpPr_MIDdata_h_
#define _IEOpPr_MIDdata_h_

#include "ActionData.h"
#define NUL '\0'
#define BOOST_ASSIGN_MAX_PARAMS	10
#include "boost/assign.hpp"
#include "boost/regex.hpp"
#include "boost/lexical_cast.hpp"
#include <array>
#include <DevIoKitAutoRequest.h>
#include "boost/shared_array.hpp"
#include <vector>
#include <list>


namespace DevIO { namespace IEOpenProtocol {

	struct MidFieldDesc {
		MidFieldDesc() : position(0), size(0), index(-1) {}
		MidFieldDesc(int p, int s, int i = -1) : position(p), size(s), index(i) {}
		int position;
		int size;
		int index;
	};
	struct MidDataDescription {
		MidDataDescription()
			: usValueIdx(0), usValueType(0), usValueArray(0), usSizeElem(0), uslngValue(0), strValueDescr(""), usStride(0), usStrideGroup(0), usNbElem(0), isDate(false) { strDsRev.push_back("");  strDsRev.push_back(""); }
		MidDataDescription(	std::vector<int> const& fld, USHORT usLngVal, const std::string& strDesc)
			:usValueIdx(0), usValueType(DEVIO_DATA_USHORT), usValueArray(0), usSizeElem(0),
			uslngValue(usLngVal), strValueDescr(strDesc), usStride(0), usStrideGroup(0), usNbElem(0), isDate(false) {
			for (size_t i = 0; i < fld.size(); ++i) fieldsByRevision[boost::numeric_cast<int>(i+1)] = fld[i];
		}
		MidDataDescription(	std::map<size_t,int> const& fld, USHORT usLngVal, const std::string& strDesc)
			:usValueIdx(0), usValueType(DEVIO_DATA_USHORT), usValueArray(0), usSizeElem(0), fieldsByRevision(fld),
			uslngValue(usLngVal), strValueDescr(strDesc), usStride(0), usStrideGroup(0), usNbElem(0), isDate(false) {}
		MidDataDescription(USHORT usIdx, const std::string& strRev1, const std::string& strRev2, USHORT usLngVal, const std::string& strDesc, USHORT s = 0, USHORT g = 0, USHORT nb = 0)
			:usValueIdx(usIdx), usValueType(DEVIO_DATA_USHORT), usValueArray(0), usSizeElem(0), uslngValue(usLngVal), strValueDescr(strDesc), usStride(s), usStrideGroup(g), usNbElem(nb), isDate(false) { strDsRev.push_back(strRev1);  strDsRev.push_back(strRev2); }
		MidDataDescription(USHORT usIdx, USHORT usVtyp, std::vector<MidFieldDesc> const& fld, USHORT usLngVal, const std::string& strDesc, bool d)
			:usValueIdx(usIdx), usValueType(usVtyp), fieldsDesc(fld), usValueArray(0), usSizeElem(0), uslngValue(usLngVal), strValueDescr(strDesc), usStride(0), usStrideGroup(0), usNbElem(0), isDate(d) {}
		MidDataDescription(USHORT usIdx, USHORT usVtyp, std::vector<MidFieldDesc> const& fld, USHORT usLngVal, const std::string& strDesc, USHORT s = 0, USHORT g = 0, USHORT nb = 0)
			:usValueIdx(usIdx), usValueType(usVtyp), fieldsDesc(fld), usValueArray(0), usSizeElem(0), uslngValue(usLngVal), strValueDescr(strDesc), usStride(s), usStrideGroup(g), usNbElem(nb), isDate(false) {}
		MidDataDescription(USHORT usIdx, USHORT usVtyp, const std::string& strRev1, const std::string& strRev2, USHORT usLngVal, const std::string& strDesc, USHORT s = 0, USHORT g = 0, USHORT nb = 0)
			:usValueIdx(usIdx), usValueType(usVtyp), usValueArray(0), usSizeElem(0), uslngValue(usLngVal), strValueDescr(strDesc), usStride(s), usStrideGroup(g), usNbElem(nb), isDate(false) { strDsRev.push_back(strRev1);  strDsRev.push_back(strRev2); }
		MidDataDescription(USHORT usIdx, USHORT usVtyp, USHORT usVarr, USHORT usSelem, const std::string& strRev1, const std::string& strRev2, USHORT usLngVal, const std::string& strDesc)
			:usValueIdx(usIdx), usValueType(usVtyp), usValueArray(usVarr), usSizeElem(usSelem), uslngValue(usLngVal), strValueDescr(strDesc), usStride(0), usStrideGroup(0), usNbElem(0), isDate(false) { strDsRev.push_back(strRev1);  strDsRev.push_back(strRev2); }

		USHORT usValueIdx;
		USHORT usValueType;
		USHORT usValueArray;
		USHORT usSizeElem;
		USHORT usNbElem;
		std::vector<std::string> strDsRev;
		USHORT uslngValue;
		std::string strValueDescr;
		USHORT usStride;
		USHORT usStrideGroup;
		std::map<size_t,int> fieldsByRevision;
		std::vector<MidFieldDesc> fieldsDesc;
		bool isDate;
	};
	typedef std::vector<MidDataDescription> MidDataDescriptionList;
} }

#endif//_IEOpPr_MIDdata_h_